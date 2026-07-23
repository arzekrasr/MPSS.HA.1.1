/*=========================================================================*//**
    @file  mhi.h

    @brief MHI specification definitions
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef MHI_H_
#define MHI_H_

#include "global_defs.h"
#include "ipa_hw_interface_mhi.h"

#define MHI_RING_ELEMENT_SIZE_IN_BYTES       16 // size of ring element (transfer or event) in bytes
#define MHI_RING_ELEMENT_SIZE_IN_EXPONENT     4 //2^4 = 16
#define MHI_MAX_NUM_OF_CHANNELS              IPA_HW_MAX_NUMBER_OF_CHANNELS
#define MHI_MAX_NUM_OF_EVENT_RING            IPA_HW_MAX_NUMBER_OF_EVENTRINGS

#define MHI_CHANNEL_MBOX_GROUP               0
#define MHI_EVENT_MBOX_GROUP                 2

typedef enum
{
	MHI_RING_ELEMENT_INVALID               = 0,
	MHI_RING_ELEMENT_NO_OP                 = 1,  /* Not applicable to TR and ER */
	MHI_RING_ELEMENT_TRANSFER              = 2,
	MHI_RING_ELEMENT_RES_CHAN              = 16, /*Reset channel command*/
	MHI_RING_ELEMENT_STOP_CHAN             = 17, /*Stop channel command*/
	MHI_RING_ELEMENT_START_CHAN            = 18, /*Start channel command*/
	MHI_RING_ELEMENT_MHI_STATE_CHANGE      = 32, /*MHI state change notification*/
	MHI_RING_ELEMENT_CMD_COMPLETE          = 33,
	MHI_RING_ELEMENT_TRANSFER_EVENT        = 34
}MHI_RING_ELEMENT_TYPE;

typedef enum
{
	MHI_COMPLETION_CODE_INVLAID            = 0,  /*Undefined completion code*/
	MHI_COMPLETION_CODE_SUCCESS            = 1,  /*Undefined completion code*/
	MHI_COMPLETION_CODE_EOT                = 2,  /*Successful completion of transfer operation; however the number of bytes transferred from device to host was less than the original TD transfer size*/
	MHI_COMPLETION_CODE_OVERFLOW           = 3,  /*Overflow completion code to indicate a transfer unit (e.g IP packet) could not be contained in a single transfer descriptor*/
	MHI_COMPLETION_CODE_EOB                = 4,  /*Successful completion of operation and EOB condition encountered in the transfer element */
	MHI_COMPLETION_CODE_OOB                = 5,  /*Out of Buffer condition encountered in the Inbound Transfer Ring */
	MHI_COMPLETION_CODE_DB_MODE            = 6,  /*Indicates device is waiting for Doorbell from host */
	MHI_COMPLETION_CODE_UNDEF_ERR          = 16, /*Generic error code used by device when any other error code does not apply*/
	MHI_COMPLETION_CODE_RING_ELEM_ERR      = 17, /*Ring element parameter error, such as out-of-range values or invalid parameters*/
}MHI_COMPLETION_CODES;

#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

typedef struct MhiChannelContextArray
{
	uint32_t	chstate; 	// channel state
	struct CHTYPE {
		typedef enum {
			NOT_VALID=0,
			OUTBOUND=1,
			INBOUND=2
		}e;
	};
	uint32_t	chtype; 	// channel type (inbound/outbound)
	uint32_t	erindex; 	// event ring index
	uint64_t	rbase;		// ring base address in the host address space
	uint64_t	rlen;		// ring length in bytes
	uint64_t	rp;			// read pointer in the host system address space
	uint64_t	wp;			// write pointer in the host system address space
} MhiChannelContextArray_t;

typedef struct MhiEventContextArray
{
	uint16_t	reserved;
	uint16_t	intmodt; // Interrupt moderation timer (in microseconds)
	struct ERTYPE {
		typedef enum {
			NOT_VALID=0,
			VALID=1
		}e;
	};
	uint32_t	ertype; 	// event ring type (valid/invalid)
	uint32_t	msivec; 	// MSI vector for interrupt (MSI data)
	uint64_t	rbase;	// ring base address in host address space
	uint64_t	rlen;		// ring length in bytes
	uint64_t	rp;		// read pointer in the host system address space
	uint64_t	wp;		// write pointer in the host system address space
} MhiEventContextArray_t;

typedef struct 
{
	uint64_t	ptr;		// pointer to buffer in the host system address space
	uint16_t	len;		// transaction length in bytes
	uint16_t	reserved0;
	union {
		struct {
			uint16_t		chain          : 1;
			uint16_t		reserved_7_1   : 7;
			uint16_t		ieob           : 1;
			uint16_t		ieot           : 1;
			uint16_t		bei 		   : 1;
			uint16_t		reserved_15_11 : 5;
		} bits;
		uint16_t	word;
	}	word_C;
	uint8_t		type;
	uint8_t		reserved1;
} MhiTransferRingElement_t;


typedef struct 
{
	uint64_t	ptr;		// pointer to ring element that generated event in the host system address space
	union {
		struct {
			uint32_t	len : 16;
			uint32_t	reserved_23_16 : 8;
			uint32_t	code : 8;
		} bits;
		uint32_t	dword;
	} dword_8;
	uint16_t	reserved;
	uint8_t		type;
	uint8_t		chid;
} MhiEventRingElement_t;

/**
 *
 * @brief   MHI registers: MHI configuration registers, control registers, status registers, pointers to doorbell arrays, pointers to channel and event context arrays. 
*/

typedef struct 
{
   uint32_t	mhireglen;	      //MHI register length; total length (in bytes) of the MHI registers set; initialized by the device after reset.
   uint32_t	reserved_08_04;
   uint32_t	mhiver;		      //MHI version number
   uint32_t	reserved_10_0c;
   struct 
   {
		uint8_t		nch;        //Maximum number of channels supported by the device; range is 0 to 255; initialized by the device after reset. Also represents maximum size of the channel doorbell array.
		uint8_t		reserved_15_8; 
		uint8_t		ner;        //Maximum number of event rings supported by device; at least two event rings must be supported; range is 2 to 255. Initialized by the device after reset; also represents the maximum size of the event ring doorbell array.
		uint8_t		reserved_31_23;
   } mhicfg;                  //MHI configuration parameters
   
   uint32_t	reserved_18_14;	
   uint32_t	chdboff;          //Offset (in bytes) of the channel doorbell array from the MMIO base address; initialized by the device after reset.
   uint32_t	reserved_20_1C;
   uint32_t	erdboff;          //Offset (in bytes) of the event ring doorbell array from the MMIO base address; initialized by the device after reset.
   uint32_t	reserved_28_24;		
   uint32_t bhioff;           //Boot host interface registers offset (in bytes)
   uint32_t	reserved_30_2C;
   uint32_t debugoff;         //Debug registers offset (in bytes)
   uint32_t	reserved_38_34;
   
   struct 
   {
		uint32_t reserved_1_0 : 1;
		uint32_t reset : 1;     //MHI reset is used by host to reset MHI in device; all configuration and operational registers are set to their initial values; cleared by the device when the reset process is complete (default value after reset is 0)
		uint32_t reserved_7_2 : 6;
		uint32_t mhistate : 8;  // MHI state transition command. Host uses this field to request the device to transition to a specific MHI state.
		uint32_t reserved_31_16 : 16;
   } mhictrl;                 //MHI control register
   
   uint64_t	reserved_44_3c;
   uint32_t	reserved_48_44;
   
   struct 
   {
		uint32_t ready : 1;     //MHI ready; cleared by device after a hardware reset and set to 1 when host is allowed to set MMIO registers. 0: not ready (default after reset) 1: ready
		uint32_t reserved_1_1 : 1;
		uint32_t syserr : 1;    //MHI system error; device sets this to 1 when a system error is detected, either internal to device or during a host system memory access. 0: default value after reset
		uint32_t reserved_7_3 : 5;   
		uint32_t mhistate : 8;  // MHI state indication. Device updates this field when changing MHI state.
		uint32_t reserved_31_16 : 16;
   } mhistatus;               //MHI status register

   uint32_t	reserved_50_4c;

   uint32_t	mhierror;	      //MHI error status register

   uint32_t	reserved_58_54;

   uint64_t	ccabap;	         //64-bit pointer to the channel context array in the host memory space; host sets the pointer to the channel context array during initialization.
   uint64_t	ecabap;	         //64-bit pointer to the event context array in the host memory space; host sets the pointer to the event context array during initialization
   uint64_t crcbap;           //Command ring base address; during MHI initialization, the host sets this as the 64-bit base address of command ring in host memory space.
   uint64_t crdb;             //Command ring doorbell; host sets the latest command ring write pointer to this doorbell register to request the device to execute commands from the command ring.

   uint64_t	reserved_80_78;

   struct 
   {
		uint64_t mhicrtlbase;  	//Base address (64-bit) of the memory region in the host address space where the MHI control data structures are allocated by the host, including channel context array, event context array, and rings. The device uses this information to set up its internal address translation tables; value must be aligned to 4 Kbytes.
		uint64_t mhictrllimit; 	//Upper limit address (64-bit) of the memory region in the host address space where the MHI control data structures are allocated by the host. The device uses this information to setup its internal address translation tables. The most significant 32 bits of MHICTRLBASE and MHICTRLLIMIT registers must be equal.
		uint64_t reserved_18_10;
		uint64_t mhidatabase;	//Base address (64-bit) of the memory region in the host address space where the MHI data buffers are allocated by the host. The device uses this information to setup its internal address translation tables; value must be aligned to 4 Kbytes.
		uint64_t mhidatalimit; 	//Upper limit address (64-bit) of the memory region in the host address space where the MHI data buffers are allocated by the host. The device uses this information to setup its internal address translation tables; the most significant 32 bits of MHIDATABASE and MHIDATALIMIT registers must be equal.
		uint64_t reserved_30_28;
   } mhiaddr;                 //MHI host memory space allocations.

}MhiMmioRegisterSet_t;


#pragma pack(pop) /* Revert alignment to what it was previously*/

#endif /* MHI_H_ */
