/*=========================================================================*//**
    @file  gsi.h

    @brief GSI specification definitions
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef GSI_H_
#define GSI_H_

#include "ipa_if.h"
#include "comdef.h"
#include "ring.h"
#include "ipa.h"

#define GSI_GENERAL_MAX_TRIES    10
#define GSI_INIT_MAX_TRIES       10
#define GSI_EVNT_INTI_MAX_TRIES  20
#define GSI_CHNL_INIT_MAX_TRIES  10
#define GSI_PRODUCER_NUM_RESET_WA   2
// Assumming CPI of 2 and 200 Mhz, gives us a delay of 10 uSeconds
#define GSI_NUM_BUSYSPIN_NOPS    1000
#define GSI_IEOB_IRQ_MSK         0x7

#define SIZE_OF_WORD_IN_BYTES 4
#define IPA_HW_RAM_GSI_RING_SIZE_BYTES  ((IPA_HW_RAM_GSI_RING_ADDR_END + SIZE_OF_WORD_IN_BYTES) - IPA_HW_RAM_GSI_RING_ADDR_START)

/* GSI Transfer Ring */
#define GSI_NUM_OF_TR                     6
#define GSI_TR_ID_FIRST                   0
#define GSI_TR_ID_LAST                    (GSI_NUM_OF_TR - 1)
#define GSI_NUM_OF_CONSUMER_TR_ELEMENTS   32
#define GSI_NUM_OF_PRODUCER_TR_ELEMENTS   32
#define GSI_NUM_OF_TR_ELEMENTS            (GSI_NUM_OF_CONSUMER_TR_ELEMENTS)
#define GSI_TR_ELEMENT_SIZE_IN_BYTES      16  
#define GSI_TR_ELEMENT_SIZE_IN_EXPONENT   4 //2^4 = 16
#define GSI_TR_SIZE_IN_BYTES              (GSI_NUM_OF_TR_ELEMENTS * GSI_TR_ELEMENT_SIZE_IN_BYTES)

/* GSI Event Ring */
#define GSI_NUM_OF_ER                     3
#define GSI_ER_ID_FIRST                   0
#define GSI_ER_ID_LAST                    (GSI_NUM_OF_ER - 1)
#define GSI_NUM_OF_CONSUMER_ER_ELEMENTS   32
#define GSI_NUM_OF_PRODUCER_ER_ELEMENTS   32
#define GSI_NUM_OF_ER_ELEMENTS            (GSI_NUM_OF_PRODUCER_ER_ELEMENTS + GSI_NUM_OF_CONSUMER_ER_ELEMENTS)
#define GSI_ER_ELEMENT_SIZE_IN_BYTES      16 //bytes
#define GSI_ER_ELEMENT_SIZE_IN_EXPONENT   4 //2^4 = 16
#define GSI_ER_SIZE_IN_BYTES              (GSI_NUM_OF_ER_ELEMENTS * GSI_ER_ELEMENT_SIZE_IN_BYTES)

/* GSI Mappings */
#define GSI_xHCI_ER_ID        GSI_ER_ID_FIRST   
#define GSI_WDI_ER_ID         (GSI_xHCI_ER_ID + 1)
#define GSI_11AD_ER_ID        (GSI_WDI_ER_ID + 1)


#define GSI_NUM_OF_CH         GSI_NUM_OF_TR
#define GSI_NUM_OF_PROTOCOLS  3
#define GSI_NUM_OF_CH_PER_ER  (GSI_NUM_OF_CH / GSI_NUM_OF_PROTOCOLS)
#define GSI_INVALID_VIRT_CH   0x20  //Invalid virtual channel number

#define GSI_DIR_CONSUMER      0
#define GSI_DIR_PRODUCER      1

#define GSI_NUM_RE_PER_EV_REQ 1

#define GSI_MAX_CH   32
#define GSI_MAX_EV   16

#ifdef GSI_MSI_WA

#define GSI_MBOX_m          0

#define GSI_MBOX_n         24

#define GSI_MBOX_IDX     (GSI_MBOX_n  % 16)
#define GSI_MAILBOX_MASK (1 << GSI_MBOX_IDX)

#endif //GSI_MSI_WA

//*******************************************************************************************************************************/
// GSI Ring Allocation in IPA HW RAM                                                                                             /
//*******************************************************************************************************************************/
/* WDI Rings */
#define  GSI_WDI_TR_CON_BASE_ADDR      IPA_HW_RAM_GSI_RING_ADDR_START                           // 0x27B65400
#define  GSI_WDI_TR_CON_SIZE_BYTES     GSI_TR_SIZE_IN_BYTES                                     // 0x200
                                                                                                
#define  GSI_WDI_TR_PRO_BASE_ADDR      GSI_WDI_TR_CON_BASE_ADDR   + GSI_WDI_TR_CON_SIZE_BYTES   // 0x27B65600
#define  GSI_WDI_TR_PRO_SIZE_BYTES     GSI_TR_SIZE_IN_BYTES                                     // 0x200

// ER needs to be placed in shared mem to avoid access violation 
#define  GSI_WDI_ER_BASE_ADDR          0x27B48C00                                               // 0x27B48C00
#define  GSI_WDI_ER_SIZE_BYTES         GSI_ER_SIZE_IN_BYTES                                     // 0x400

/* xHCI Rings */
#define  GSI_xHCI_TR_CON_BASE_ADDR     GSI_WDI_ER_BASE_ADDR       + GSI_WDI_ER_SIZE_BYTES       // 0x27B53400
#define  GSI_xHCI_TR_CON_SIZE_BYTES    GSI_TR_SIZE_IN_BYTES                                     // 0x0200

#define  GSI_xHCI_TR_PRO_BASE_ADDR     GSI_xHCI_TR_CON_BASE_ADDR  + GSI_xHCI_TR_CON_SIZE_BYTES  // 0x27B53600 
#define  GSI_xHCI_TR_PRO_SIZE_BYTES    GSI_TR_SIZE_IN_BYTES                                     // 0x200

#define  GSI_xHCI_ER_BASE_ADDR         GSI_xHCI_TR_PRO_BASE_ADDR  + GSI_xHCI_TR_PRO_SIZE_BYTES  // 0x27B53800
#define  GSI_xHCI_ER_SIZE_BYTES        GSI_ER_SIZE_IN_BYTES                                     // 0x400 

/* 11AD Rings */
#define  GSI_11AD_TR_CON_BASE_ADDR     GSI_xHCI_ER_BASE_ADDR      + GSI_xHCI_ER_SIZE_BYTES      // 0x27B53C00                                                                                                     
#define  GSI_11AD_TR_CON_SIZE_BYTES    GSI_TR_SIZE_IN_BYTES                                     // 0x0200   

#define  GSI_11AD_TR_PRO_BASE_ADDR     GSI_11AD_TR_CON_BASE_ADDR  + GSI_11AD_TR_CON_SIZE_BYTES  // 0x27B53E00     
#define  GSI_11AD_TR_PRO_SIZE_BYTES    GSI_TR_SIZE_IN_BYTES                                     // 0x200 

#define  GSI_11AD_ER_BASE_ADDR         GSI_11AD_TR_PRO_BASE_ADDR  + GSI_11AD_TR_PRO_SIZE_BYTES  // 0x27B54000
#define  GSI_11AD_ER_SIZE_BYTES        GSI_ER_SIZE_IN_BYTES                                     // 0x400
// ------------------------------------------------------------------------------------------------------------------------------|

// Sanity Checks
//#if IPA_HW_RAM_GSI_RING_SIZE_BYTES < ((GSI_NUM_OF_TR * GSI_TR_SIZE_IN_BYTES) + (GSI_NUM_OF_ER * GSI_ER_SIZE_IN_BYTES))
//#error "Not Enough Space allocated in IPA HW RAM for GSI Rings"
//#endif 

/**
 * @brief   Values that represent mask type bit for Context 
 *          Types 
*/
typedef enum
{
   GSI_CNTXT_IRQ_TYPE_GENERAL          =  0x6,
   GSI_CNTXT_IRQ_TYPE_INTER_EE_EV_CTRL =  0x5,
   GSI_CNTXT_IRQ_TYPE_INTER_EE_CH_CTRL =  0x4,
   GSI_CNTXT_IRQ_TYPE_IEOB             =  0x3,
   GSI_CNTXT_IRQ_TYPE_GLOB_EE          =  0x2,
   GSI_CNTXT_IRQ_TYPE_EV_CTRL          =  0x1,
   GSI_CNTXT_IRQ_TYPE_CH_CTRL          =  0x0,
}GSI_CNTXT_TYPE_IRQ_MSK;

/**
 * @brief   Values that represent interrupt types
*/
typedef enum
{
   GSI_INT_TYPE_MSI =   0x0,
   GSI_INT_TYPE_IRQ =   0x1,    
}GSI_INT_TYPE;

/**
 * @brief   Channel State - Value reflecting the momentary state
 *          of the channel.
*/
typedef enum
{
   GSI_CH_STATE_NOT_ALLOCATED  =  0x0,  /* Applicable to GCCA and ECCA */
   GSI_CH_STATE_ALLOCATED      =  0x1,  /* Applicable to GCCA and ECCA */
   GSI_CH_STATE_STARTED        =  0x2,  /* Applicable to GCCA and ECCA */
   GSI_CH_STATE_STOPED         =  0X3,  /* Applicable to GCCA and ECCA */

   GSI_CH_STATE_STOP_IN_PROC   =  0x4,  /* Applicable ONLY to GCCA */
   GSI_CH_STATE_ERROR          =  0xF,  /* Applicable ONLY to GCCA */
}GSI_CH_STATE_t;

/**
 * @brief   Channel State - Value reflecting the momentary state
 *          of the channel.
*/
typedef enum
{
   GSI_CMD_OPCODE_ALLOCATE     =  0x0,  //Channel Cmd and Event Cmd
   GSI_CMD_OPCODE_START        =  0x1,  //Channel Cmd
   GSI_CMD_OPCODE_STOP         =  0x2,  //Channel Cmd
   GSI_CMD_OPCODE_RESET        =  0x9,  //Channel Cmd and Event Cmd
   GSI_CMD_OPCODE_DEALLOCATE   =  0xA,  //Channel Cmd and Event Cmd
   GSI_CMD_OPCODE_DB_STOP      =  0xB,  //Channel Cmd
}GSI_CMD_OPCODE_t;

/**
 * @brief GSI interface type
*/
typedef enum
{
   GSI_INTERFACE_MHI       =  0x0,
   GSI_INTERFACE_XHCI      =  0x1,
   GSI_INTERFACE_GPI       =  0x2,
   GSI_INTERFACE_XDCI      =  0x3,
}GSI_INTERFACE_t;

/**
 * @brief GSI Channel Direction type
*/
typedef enum
{
   GSI_CH_DIR_INBOUND       =  0x0,
   GSI_CH_DIR_OUTBOUND      =  0x1,
}GSI_CH_DIR_t;

typedef enum
{
   GSI_USE_DB_ENG_DIRECT_MODE    =  0x0,
   GSI_USE_DB_ENG_DOORBELL_MODE  =  0x1,
}GSI_USE_DB_ENG_t;

typedef enum
{
   GSI_MAX_PREFETCH_ONE_PF_SEG   =  0x0,
   GSI_MAX_PREFETCH_TWO_PF_SEG   =  0x1,
}GSI_MAX_PREFETCH_t;

typedef enum
{
   GSI_WRR_WEIGHT_LO_LO =  0x0,
   GSI_WRR_WEIGHT_LO_HI =  0x1,
   GSI_WRR_WEIGHT_HI_LO =  0x2,
   GSI_WRR_WEIGHT_HI_HI =  0x3,
}GSI_WRR_WEIGHT_t;

typedef enum
{
   GSI_CNTXT_EVENT     =  0,
   GSI_CNTXT_CHANNEL   =  1,
}GSI_CNTXT_t;

typedef enum
{
   GSI_INT_MODC_VALUE_DEFAULT = 0x10,
   GSI_INT_MODC_VALUE_xHCI    = 0x10,
   GSI_INT_MODC_VALUE_WDI     = 0x10,
   GSI_INT_MODC_VALUE_11AD    = 0x10,
}GSI_INT_MODC_VALUE_t;

typedef enum
{
   GSI_INT_MODT_VALUE_DEFAULT =  8, //NOTE: set to .25 msec (sleep clock) 
   GSI_INT_MODT_VALUE_xHCI    =  8, //NOTE: set to .25 msec (sleep clock) 
   GSI_INT_MODT_VALUE_WDI     =  8, //NOTE: set to .25 msec (sleep clock)
   GSI_INT_MODT_VALUE_11AD    =  8, //NOTE: set to .25 msec (sleep clock)
}GSI_INT_MODT_VALUE_t;

/**
 * @brief   Flags for transfer descriptor. 
*/
typedef enum 
{
   GSI_DESC_FLAG_NONE     = 0x00,
   GSI_DESC_FLAG_EOT      = 0x40,    /**< Generate End-Of-Transfer Notification. */
   GSI_DESC_FLAG_INT      = 0x80,    /**< Generate notification for the frame.   */
   GSI_DESC_FLAG_IMM_CMD  = 0x01,    /**< Flag to indicate Immediate Command     */
} GSI_DESC_FLAGS;

typedef struct GSI_EV_Ctx_info_t
{
   uint8_t int_modc;
   uint8_t int_modt;
}GSI_EV_Ctx_info_t;

typedef struct GSI_CompletionsMgr_t
{
   ring              EventRing;
   GSI_EV_Ctx_info_t evCtxInfo;
}GSI_CompletionsMgr_t;

typedef struct GSI_HW_PTR_t
{
   uint32_t lsb;
   uint32_t msb;
}GSI_HW_PTR_t;

typedef struct GSI_ChannelMgr_t
{
   uint8_t        vir_ch_id;     // Virtual Channel ID
   uint8_t        notif_hdlr;    // Used to identify the module that has to handle the notification
   uint8_t        notif_data;    // User data that has to be passed to the notification handler
   uint8_t        counter;       // Used to determine when to request an event
   ring           transferRing;  // Transfer Ring
   IPAIF_Desc_t   desc;          // Holds desc which GSI_ChannelGetNextCompletionInfo returns address of
}GSI_ChannelMgr_t;

typedef struct gGsiDb_t
{
   GSI_CompletionsMgr_t CompletionsMgr[GSI_NUM_OF_ER];
   GSI_ChannelMgr_t     ChannelMgr[GSI_NUM_OF_CH]; 
   uint32_t nextERToServe;
   uint32_t firstResetFail;
}gGsiDb_t;

typedef enum
{
   GSI_CLIENT_WDI,
   GSI_CLIENT_xHCI,
}GSI_CLIENT_t;

typedef struct 
{
   uint64_t ptr;        // pointer to buffer in the HW RAM
   uint16_t len;        // transaction length in bytes
   uint16_t reserved0;
   union {
      struct {
            uint16_t    chain          : 1;
            uint16_t    reserved_7_1   : 7;
            uint16_t    ieob           : 1;
            uint16_t    ieot           : 1;
            uint16_t    bei            : 1;
            uint16_t    reserved_15_11 : 5;
      } bits;
      uint16_t word;
   } word_C;
   uint8_t  type;
   uint8_t reserved1;
} GpiTransferRingElement_t;


typedef struct
{
   union {
      struct {
            GSI_INTERFACE_t   CHTYPE_PROTOCOL   : 3;  //[ 2: 0]
            GSI_CH_DIR_t      CHTYPE_DIR        : 1;  //[ 3: 3]
            uint32_t          EE                : 4;  //[ 7: 4]
            uint32_t          CHID              : 5;  //[12: 8]
            uint32_t          reserved_13       : 1;  //[13:13]
            uint32_t          ERINDEX           : 5;  //[18:14] 
            uint32_t          reserved_19       : 1;  //[19:19]
            GSI_CH_STATE_t    CHSTATE           : 4;  //[23:20]
            uint32_t          ELEMENT_SIZE      : 8;  //[31:24]
      } fields;
      uint32_t word;
   } GSI_CH_CNTXT_0;          //GSI_CH_CNTXT_0
   uint32_t R_LENGTH;         //GSI_CH_CNTXT_1
   uint32_t R_BASE_ADDR_LSBS; //GSI_CH_CNTXT_2
   uint32_t R_BASE_ADDR_MSBS; //GSI_CH_CNTXT_3
   uint32_t READ_PTR_LSB;     //GSI_CH_CNTXT_4
   uint32_t READ_PTR_MSB;     //GSI_CH_CNTXT_5
   uint32_t WRITE_PTR_LSB;    //GSI_CH_CNTXT_6
   uint32_t WRITE_PTR_MSB;    //GSI_CH_CNTXT_7
   uint32_t MISC[24]; //24 word spacer to the next channel context
}Gsi_Ch_Cxt_t;

typedef struct
{
   Gsi_Ch_Cxt_t GSI_Channels[31];
}GSI_Channel_Region_t;

typedef struct
{
   union {
      struct {
            GSI_INTERFACE_t CHTYPE  : 4; //[ 3: 0]
            uint32_t EE             : 4; //[ 7: 4]
            uint32_t EVCHID         : 8; //[15: 8]
            GSI_INT_TYPE INTYPE     : 1; //[16:16]
            uint32_t reserved_17_19 : 3; //[17:19]
            GSI_CH_STATE_t CHSTATE  : 4; //[23:20]
            uint32_t ELEMENT_SIZE   : 8; //[31:24]
      } fields;
      uint32_t word;
   } GSI_EV_CNTXT_0;             //GSI_EV_CNTXT_0
   uint32_t R_LENGTH;            //GSI_EV_CNTXT_1
   uint32_t R_BASE_ADDR_LSBS;    //GSI_EV_CNTXT_2
   uint32_t R_BASE_ADDR_MSBS;    //GSI_EV_CNTXT_3
   uint32_t READ_PTR_LSB;        //GSI_EV_CNTXT_4
   uint32_t READ_PTR_MSB;        //GSI_EV_CNTXT_5
   uint32_t WRITE_PTR_LSB;       //GSI_EV_CNTXT_6
   uint32_t WRITE_PTR_MSB;       //GSI_EV_CNTXT_7
   union {
      struct {
            uint32_t INT_MODT       : 16; //[15: 0]
            uint32_t INT_MODC       :  8; //[23:16]
            uint32_t INT_MOD_CNT    :  8; //[31:24]
      } fields;
      uint32_t word;
   } GSI_EV_CNTXT_8;             //GSI_EV_CNTXT_8
   uint32_t INTVEC;              //GSI_EV_CNTXT_9
   uint32_t MSI_ADDR_LSB;        //GSI_EV_CNTXT_10
   uint32_t MSI_ADDR_MSB;        //GSI_EV_CNTXT_11
   uint32_t RP_UPDATE_ADDR_LSB;  //GSI_EV_CNTXT_12
   uint32_t RP_UPDATE_ADDR_MSB;  //GSI_EV_CNTXT_13
   uint32_t MISC[18]; //18 word spacer to the next event context
}Gsi_Ev_Cxt_t;

typedef struct
{
   Gsi_Ev_Cxt_t GSI_Events[16];
}GSI_Event_Region_t;

typedef struct 
{
   uint64_t   ptr;    // pointer to ring element that generated event in the host system address space
   union {
      struct {
         uint32_t len : 16;
         uint32_t reserved_23_16 : 8;
         uint32_t code : 8;
      } bits;
      uint32_t dword;
   } dword_8;
   uint16_t reserved;
   uint8_t  type;
   uint8_t  chid;
}GpiEventRingElement_t;

typedef enum
{
   GPI_RING_ELEMENT_INVALID               = 0,
   GPI_RING_ELEMENT_NO_OP                 = 1,  /* Not applicable to TR and ER */
   GPI_RING_ELEMENT_TRANSFER              = 2,
   GPI_RING_ELEMENT_IMM_CMD               = 3,
   GPI_RING_ELEMENT_RES_CHAN              = 16, /*Reset channel command*/
   GPI_RING_ELEMENT_STOP_CHAN             = 17, /*Stop channel command*/
   GPI_RING_ELEMENT_START_CHAN            = 18, /*Start channel command*/
   GPI_RING_ELEMENT_GPI_STATE_CHANGE      = 32, /*GPI state change notification*/
   GPI_RING_ELEMENT_CMD_COMPLETE          = 33,
   GPI_RING_ELEMENT_TRANSFER_EVENT        = 34,
   GPI_RING_ELEMENT_IMM_CMD_COMP_EVENT    = 35,
}GPI_RING_ELEMENT_TYPE;

typedef enum
{
   GPI_COMPLETION_CODE_INVLAID            = 0,  /*Undefined completion code*/
   GPI_COMPLETION_CODE_SUCCESS            = 1,  /*Undefined completion code*/
   GPI_COMPLETION_CODE_EOT                = 2,  /*Successful completion of transfer operation; however the number of bytes transferred from device to host was less than the original TD transfer size*/
   GPI_COMPLETION_CODE_OVERFLOW           = 3,  /*Overflow completion code to indicate a transfer unit (e.g IP packet) could not be contained in a single transfer descriptor*/
   GPI_COMPLETION_CODE_EOB                = 4,  /*Successful completion of operation and EOB condition encountered in the transfer element */
   GPI_COMPLETION_CODE_OOB                = 5,  /*Out of Buffer condition encountered in the Inbound Transfer Ring */
   GPI_COMPLETION_CODE_DB_MODE            = 6,  /*Indicates device is waiting for Doorbell from host */
   GPI_COMPLETION_CODE_UNDEF_ERR          = 16, /*Generic error code used by device when any other error code does not apply*/
   GPI_COMPLETION_CODE_RING_ELEM_ERR      = 17, /*Ring element parameter error, such as out-of-range values or invalid parameters*/
}GPI_COMPLETION_CODES;

/**
 * @brief   Initialize the NVIC for interrupts used by GSI 
 *          This function must be run on EVERY boot (warm or
 *          cold)
*/
void GSI_EveryBootConfig(void);

/**
 * @brief   Initialize GSI Driver 
*/
void GSI_Init(void);



uint8_t           GSI_Channel_Init(uint8_t ipa_ep_id, uint8_t notif_hdlr, uint8_t notif_data,IPAIF_DIR dir);
void              GSI_Channel_Reset(uint8_t vir_ch_id);
void              GSI_Channel_Start(uint8_t vir_ch_id, IPAIF_DIR dir);
void              GSI_Channel_Deinit(uint8_t pipe_hdl);
IPAIF_RET_CODE_t  GSI_Channel_Stop(uint8_t vir_ch_id);
uint32_t          GSI_ChannelGetNumAvailableDescriptors(uint8_t vir_ch_id);
uint32_t          GSI_ChannelGetNumPendingDescriptors(uint8_t vir_ch_id);
void              GSI_ChannelQueueTransfer(  uint8_t vir_ch_id,
                                          uint16_t bufferSize,
                                          uint64_t bufferAddress,
                                          IPAIF_DescFlag_t  flags);
void              GSI_Channel_TriggerDoorbell(uint8_t id);
IPAIF_Desc_t*     GSI_ChannelGetNextCompletionInfo(uint8_t vir_ch_id);
void              GSI_ProcessCompletionNotification(notif_t& curNotif);
void              GSI_LogFifoState(uint8_t hPipe, IpaHwBamStats_t* phwDebug);
IPAIF_STATE_t     GSI_GetChState(uint8_t vir_ch_id);
void GSI_HandleInterruptNotification(notif_t& curNotif);
void GSI_HandleMSINotification(notif_t& curNotif);

#endif /* GSI_H_ */
