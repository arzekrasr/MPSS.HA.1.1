/*=========================================================================*//**
    @file  ipa_ucp.cpp

    @brief Implements the xlat and ethernet bridging processing 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_XLAT

#include "ipa_ucp.h"
#include "hal.h"
#include "nvic_drv.h"
#include <assert.h>

#ifdef UC_FEATURE_UT
#include "cpu_comm.h"
#include "ipa_uc_mem_layout.h"
#endif /* UC_FEATURE_UT */

/* Must be aligned to 8 bytes */
/* Current size is 32bit * 15 so we take some extra space (32bit * 20) */
// command info
uint64_t gPacketProcessingContentParameterTable[10] = {0};
/* Size is according to threshold + L2 source header size + 64 bytes. Max is 256 + 64 + 64 bytes */

//input header + payload
uint64_t gPacketProcessingContentPacketContent[0x30] = {0};  // (i.e 384  bytes = 48 X 8 byte units)
/* Size of the copied header is 128bytes = 0x80 */

//template header
uint64_t gPacketProcessingContentHeader[0x10] = {0}; //(i.e 128  bytes = 16 X 8 byte units)

//command info
PacketHeaderProcessingContextType* pContext = (PacketHeaderProcessingContextType *)gPacketProcessingContentParameterTable;

/* -----------------------------------------------------------------------
**                              DEFINES
** ----------------------------------------------------------------------- */

#define IPV6_EXT_HEADER_FRAG_SIZE	8
#define IPV6_FIXED_HEADER_SIZE		0x28
#define ETH_II_HEADER_LENGTH            14
#define ETHERTYPE_OFFSET_ETHERNET_FRAME 12 // offset of Ethertype within Ethernet frame
#define WLAN_802_3_HEADER_LENGTH        26
#define WLAN_ETH_HEADER_LENGTH          26

#define L2TP_HEADER_LENGTH              8
#define L2TP_ETH_COMBINED_LEN           L2TP_HEADER_LENGTH + ETH_II_HEADER_LENGTH
#define TOTAL_LEN_OFFSET_IPV4           2 //offset of "total length" field in IPV4 header 
#define PAYLOAD_LEN_OFFSET_IPV6         4//offset of "Payload length" field in IPV6 header 

/* 0x02: binary - 0000010, 2nd processing pass */
#define UCP_RESUME_SECOND_PASS_PROCESS 0x02

/* 0x42: binary - 1000010, blind checksum fix + 2nd processing pass*/
#define UCP_RESUME_IPH2_BLIND_CHECKSUM 0x42

/* 0x52: binary - 1010010, IP + blind checksum fix + 2nd processing pass*/
#define UCP_RESUME_IPH2_IP_BLIND_CHECKSUM 0x52

/* 0x62: binary - 1100010, TCP/UDP + blind checksum fix + 2nd processing pass*/
#define UCP_RESUME_IPH2_TCP_UDP_BLIND_CHECKSUM 0x62

/* 0x72: binary - 1110010, IP + TCP/UDP + blind checksum fix + 2nd processing pass*/
#define UCP_RESUME_IPH2_IP_TCP_UDP_BLIND_CHECKSUM 0x72

/* V6 Source Address offset in bytes inside the IPV6 Header */
#define UCP_V6_SRC_ADDR_OFFSET   8

/* V6 Destination Address offset in bytes inside the IPV6 Header */
#define UCP_V6_DEST_ADDR_OFFSET 24

/* Max packet payload supported in V6 (assuming V6 MTU = 1280) without any fragmentation
   i.e 1280 – ipv6 base (40) - frag ext header(8) + ipv4 header(20) = 1252*/
#define UCP_MAX_V6_PAYLOAD_LEN  1252

/*-----------------------------------------------------------------------
                           BYTE ORDER REVERSAL 
  -----------------------------------------------------------------------
     All the headers are in BE format. 
     E.g: The first 16 bits in the V6 header is 0b0000111111110000 (0x0FF0)
     and is stored in BE format 
 
     i.e     0F F0
         0 <-|  |
         1 <----|
 
     When this value is copied into a variable locally, it'll see it like
     this (since our CPU is LE)
 
             F0  0F    
             |   |-> 0
             |-----> 1
 
     So the actual data gets reversed and becomes 0xF00F. Hence to do
     computations on the actual intended data (0x0FF0), we need to
     explicity reverse the byte order, so it looks like this
 
            0F   F0    
             |   |-> 0
             |-----> 1
 
     So the data to work on becomes 0x0FF0 
 
-----------------------------------------------------------------------*/

#define LE_TO_BE_16(in, out) BE_TO_LE_16(in, out)
#define BE_TO_LE_16(in, out) __asm ("REV16 " #out ", " #in)

#define LE_TO_BE_32(in, out) BE_TO_LE_32(in, out)
#define BE_TO_LE_32(in, out) __asm ("REV " #out ", " #in)

/* -----------------------------------------------------------------------
**                           ENUMERATIONS
** ----------------------------------------------------------------------- */

/**
 * @brief   Values that represent UCP commands Id. 
*/
typedef enum
{
   CLAT_UL_ID                        = 0,
   CLAT_DL_ID	                     = 1,
   MAP_T_UL_FMR_BMR_ID               = 2,
   MAP_T_DL_FMR_BMR_ID               = 3,
   MAP_T_UL_DMR_ID                   = 4,
   MAP_T_DL_DMR_ID                   = 5,
   BRIDGING_802_3_TO_802_3_ID        = 6,
   BRIDGING_802_3_TO_ETH_II_ID       = 7,
   BRIDGING_ETH_II_TO_802_3_ID       = 8,
   BRIDGING_ETH_II_To_ETH_II_ID      = 9,
   L2TP_HEADER_ADD                   = 10,
   L2TP_HEADER_REMOVE                = 11,
   IPA_UCP_COMMAND_ID_MAX
} IpaUcpCommandId;

/**
 * @brief   List of IP protocol numbers (prefix IP_PROTO_, suffix in accordance to the protocol's keyword)
 * @note    See http://en.wikipedia.org/wiki/List_of_IP_protocol_numbers
*/
typedef enum IpaIpProtocol
{
   IP_PROTO_HOPOPT      = 0x0,   /* 0     - IPv6 Hop-by-Hop Option                              */
   IP_PROTO_ICMP        = 0x01,  /* 1     - Internet Control Message Protocol                   */
   IP_PROTO_IGMP        = 0x02,  /* 2     - Internet Group Management Protocol                  */
   IP_PROTO_IPV4        = 0x04,  /* 4     - IPv4 (encapsulation)                                */
   IP_PROTO_TCP         = 0x06,  /* 6     - Transmission Control Protocol                       */
   IP_PROTO_UDP         = 0x11,  /* 17    - User Datagram Protocol                              */
   IP_PROTO_IPV6        = 0x29,  /*	41    - IPv6 encapsulation 	                              */
   IP_PROTO_IPV6_ROUTE  = 0x2B,  /*	43    - Routing Header for IPv6                             */
   IP_PROTO_IPV6_FRAG   = 0x2C,  /*	44    - Fragment Header for IPv6                            */
   IP_PROTO_ESP         = 0x32,  /*	50    - Encapsulating Security Payload                      */
   IP_PROTO_AH          = 0x33,  /*	51    - Authentication Header                               */
   IP_PROTO_IPV6_ICMP   = 0x3A,  /* 58    - Internet Control Message Protocol for IPv6          */
   IP_PROTO_IPV6_NONXT  = 0x3B,  /*	59    - No Next Header for IPv6                             */
   IP_PROTO_IPV6_OPTS   = 0x3C,  /* 60    - Destination Options for IPv6                        */
   IP_PROTO_OSPF        = 0x59,  /* 89    - Open Shortest Path First                            */
   IP_PROTO_SCTP        = 0x84,  /* 132   - Stream Control Transmission Protocol                */
   IP_PROTO_MOBILITY    = 0x87,  /*	135   - Mobility Extension Header for IPv6                  */

   IP_PROTO_INVALID     = 0xFF,  /* Special key that used to sign "NON-SPECIFIED" IP Protocol,
                                    and should not be present in a IP Header                    */ 
   IP_PROTO_RESERVED    = 0xFF   /* 255   - Reserved                                            */
} IpaIpProtocol;

/* Enumeration of IP protocol revisions in common use. Used in L2TP header add/remove APIs
*/
typedef enum {
	IPV4 = 0,
	IPV6 = 1
}IpaIpVersion;

/* -----------------------------------------------------------------------
**                     Structure Definitions
** ----------------------------------------------------------------------- */

/**
 * @brief   Structure holding the parameters for IpaXlatProcParamsData_t 
 *          
*/
typedef union IpaXlatProcParamsData_t
{
   struct IpaClatProcParams
   {
      uint32_t BR_PrefixLenInBytes    :4;      /**< The BR Prefix Length in Bytes */
      uint32_t Dev_PrefixLenInBytes   :4;      /**< The devices' Prefix Length in Bytes */
      uint32_t IgnoreTOS_TC           :1;      /**< Administrative option to skip TOS <-> TC translation */
      uint32_t reserved               :23;
   }clat;

   struct IpaMaptProcParams
   {
      uint32_t PSID_PortOffset    :4;      /**< Specifies 'a' bits in the port that indicates the offset */
      uint32_t PSID_BitLen        :4;      /**< Specifies 'k' bits in the port that indicates the PSID field length */
      uint32_t EA_Start_BitOffset :6;      /**< Specifies 'n' bits: The offset at which the EA needs to be inserted 
                                                into the End-User V6 prefix */
      uint32_t EA_V4_Suffix_Len   :5;      /**< Specifies '32 - r' bits: The IPV4 suffix length that is inserted in EA */
      uint32_t IgnoreTOS_TC       :1;      /**< Administrative option to skip TOS <-> TC translation */
      uint32_t reserved           :12;
   }mapt;
   
   struct Ipa_L2TP_Header_Remove_ProcParams
   {
  	uint32_t	  hdr_len_remove	  :8;	  /**< Specifies in bytes how much of the header needs to be removed*/
  	uint32_t	  eth_hdr_retained	  :1;	   /**< Specifies if Ethernet header is retained or not */

  	uint32_t	  reserved	          :23;
   }l2tp_remove;

   struct Ipa_L2TP_Header_Add_ProcParams
   {
  	uint32_t	  eth_hdr_retained	  :1;	   /**< Specifies if Ethernet header is retained or not */
  	uint32_t	  input_ip_version	  :1;		/**< Specifies if Input header is IPV4(0) or IPV6(1)*/ 
  	uint32_t	  output_ip_version   :1;	   /**< Specifies if template header's outer IP is IPV4(0) or IPV6(1)*/ 
  	uint32_t	  reserved			  :29;
   }l2tp_add;
   


   uint32_t raw32b;
}IpaXlatProcParamsData_t;

/**
 * @brief   Structure holding the parameters for Ipa_ucp_stats_data_t 
 *          
*/
typedef union Ipa_ucp_stats_data_t 
{
   struct {
   uint32_t CLAT_UL_ID;
   uint32_t CLAT_DL_ID;	
   uint32_t MAP_T_UL_FMR_BMR_ID;
   uint32_t MAP_T_DL_FMR_BMR_ID;
   uint32_t MAP_T_UL_DMR_ID;
   uint32_t MAP_T_DL_DMR_ID;
   uint32_t BRIDGING_802_3_TO_802_3_ID;
   uint32_t BRIDGING_802_3_TO_ETH_II_ID;
   uint32_t BRIDGING_ETH_II_TO_802_3_ID;
   uint32_t BRIDGING_ETH_II_To_ETH_II_ID;
   uint32_t L2TP_HEADER_ADD;
   uint32_t L2TP_HEADER_REMOVE; 	
   }stats_cmd_count;

   uint32_t      cmd_count[IPA_UCP_COMMAND_ID_MAX];
}Ipa_ucp_stats_data_t ;

//global variable to count the number of times each UCP
//command is invoked
Ipa_ucp_stats_data_t  ipa_ucp_stats;


/* -----------------------------------------------------------------------
                             V4 Header Format
   -----------------------------------------------------------------------
 
      0                   1                   2                   3   
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  0  |Version|  IHL  |Type of Service|          Total Length         |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  1  |         Identification        |Flags|      Fragment Offset    |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  2  |  Time to Live |    Protocol   |         Header Checksum       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  3  |                       Source Address                          |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  4  |                    Destination Address                        |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  5  |                    Options                    |    Padding    |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 
** ----------------------------------------------------------------------- */

/* -----------------------------------------------------------------------
                             V6 Header Format
   -----------------------------------------------------------------------
 
      0                   1                   2                   3   
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1  
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  0  |Version| Traffic Class |           Flow Label                  |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  1  |         Payload Length        |  Next Header  |   Hop Limit   |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  2  |                                                               |
     +                                                               +
  3  |                                                               |
     +                         Source Address                        +
  4  |                                                               |
     +                                                               +
  5  |                                                               |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  6  |                                                               |
     +                                                               +
  7  |                                                               |
     +                      Destination Address                      +
  8  |                                                               |
     +                                                               +
  9  |                                                               |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 
   ----------------------------------------------------------------------- */ 

/* -----------------------------------------------------------------------
                          V6 Frag Header Format
   -----------------------------------------------------------------------
 
      0                   1                   2                   3   
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  0  |  Next Header  |   Reserved    |      Fragment Offset    |Res|M|
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
  1  |                         Identification                        |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+ 
 
   ----------------------------------------------------------------------- */ 
 
/* -----------------------------------------------------------------------
**                           FUNCTIONS
** ----------------------------------------------------------------------- */

void UCP_Init(void)
{
#ifndef UC_FEATURE_UT

    /* Enable uCP INT through the SW events IRQ */
    HWIO_OUTF(IPA_PROC_UCP_CFG, IPA_UCP_IRQ_SW_EVENTS_UC_MUX_EN, 0x1);
    NVIC_EnableIrq (NVIC_DRV_SW_EVENT_IRQ);

    /* Set IRQ priority */
    //TODO - set NVIC_IPRn to enable higher priority for SW events


    /* Set base address for packet-context (parameter table) */
    HWIO_OUTF(IPA_UC_PKT_PROCESS_BASE_ADDR_0, IPA_UC_PKT_PROCESS_CONTEXT_BASE,
        (uint32_t)gPacketProcessingContentParameterTable);
    /* Set base address for packet as copied to uC-RAM */
    HWIO_OUTF(IPA_UC_PKT_PROCESS_BASE_ADDR_1, IPA_UC_PKT_PROCESS_PKT_BASE,
        (uint32_t)gPacketProcessingContentPacketContent);
    /* Set base address for new header */
    HWIO_OUTF(IPA_UC_PKT_PROCESS_BASE_ADDR_2, IPA_UC_PKT_PROCESS_HDR_BASE,
        (uint32_t)gPacketProcessingContentHeader);
#else
    
   uint32_t procCtxt, templateHdr, pktBuf;

   IpaHwSharedMemUTMapping_t *sharedMem = 
     (IpaHwSharedMemUTMapping_t *)gCpuCommDb.pSharedMem;

   procCtxt = (uint32_t)&gPacketProcessingContentParameterTable;
   sharedMem->test_param1 = IPA_UC_IRAM_OFFSET + (uint16_t)procCtxt;

   pktBuf = (uint32_t)&gPacketProcessingContentPacketContent;
   sharedMem->test_param2 =  IPA_UC_IRAM_OFFSET + (uint16_t)pktBuf;

   templateHdr = (uint32_t)&gPacketProcessingContentHeader;
   sharedMem->test_param3 =  IPA_UC_IRAM_OFFSET + (uint16_t)templateHdr;

   //clear interrupt 1 (Q6->uC)
   HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 1 ,1);
   NVIC_ClearIrq(NVIC_DRV_IPA_1_IRQ);

   //enable interrupt 1 (Q6->uC)
   HWIO_OUTI(IPA_UC_IPA_INT_EN_n, 1 ,1);
   NVIC_EnableIrq(NVIC_DRV_IPA_1_IRQ);
#endif /* UC_FEATURE_UT */
}

inline void UCP_SendResponse(uint32_t resumeValue)
{
#ifndef UC_FEATURE_UT
  HWIO_OUT(IPA_UCP_RESUME, resumeValue);
#else
  IpaHwSharedMemUTMapping_t *sharedMem = 
     (IpaHwSharedMemUTMapping_t *)gCpuCommDb.pSharedMem;

  sharedMem->test_param4 = resumeValue;
#endif /* UC_FEATURE_UT */
}

/* 
Assumptions:
 - Header addition contains appropriate IPv6 header + IPv6 fragment extension header. No other IPv6 extensions.
 - All statically configured fields are pre-populated, including 'empty' IPv6 frag ext header. 
 - IPv6 header's next header value points to the IPv6 fragment extension header (value of 44)
 - Simplification: EA is 32 bits or less (is this a valid simplification?)
 - Interface id is always the same format and contains full IPv4 address

Checksum Update:

   Packet Type        | IP checksum update | TCP/UDP checksum update | Blind checksum update |
   -------------------------------------------------------------------------------------------
   Non Fragment       |       NO           |          YES            |         YES           |
   Primary fragment   |       NO           |          YES            |         YES           |
   Secondary fragment |       NO           |          NO             |         YES           |
   Non TCP/UDP        |       NO           |          NO             |         YES           |
 
V4 -> V6 XLAT: 
   +--------------------------------+--------------------------------+
   |   Original IPv4 Pointer Value  | Translated IPv6 Pointer Value  |
   +--------------------------------+--------------------------------+
   |  0  | Version/IHL              |  0  | Version/Traffic Class    |
   |  1  | Type Of Service          |  1  | Traffic Class/Flow Label |
   | 2,3 | Total Length             |  4  | Payload Length           |
   | 4,5 | Identification           | n/a |                          |
   |  6  | Flags/Fragment Offset    | n/a |                          |
   |  7  | Fragment Offset          | n/a |                          |
   |  8  | Time to Live             |  7  | Hop Limit                |
   |  9  | Protocol                 |  6  | Next Header              |
   |10,11| Header Checksum          | n/a |                          |
   |12-15| Source Address           |  8  | Source Address           |
   |16-19| Destination Address      | 24  | Destination Address      |
   +--------------------------------+--------------------------------+
*/

void XLAT_v4_v6(void)
{  
   /* Read IPv4 header fields */
   uint16_t v4TotalLength = *((uint16_t*)(&pContext->pPacket[2])); /* 2B from IPv4 header + 2B offset */

   /* CM3 is set to be LE and the data provided in IP headers are in BE. So when we copy the 
      data to a variable, the order gets reversed implicitly. Hence before working on the data, the byte
      order needs to be reversed - Refer BYTE ORDER REVERSAL comment above */

   uint16_t v4TotalLengthBE;  BE_TO_LE_16(v4TotalLength, v4TotalLengthBE);
   uint32_t v4DestAddr = *((uint32_t*)(&pContext->pPacket[16])); /* 4B from IPv4 header + 16B offset*/
   uint8_t  v4TTL = pContext->pPacket[8]; /* 1B from IPv4 header start + 8B offset */
   uint8_t  v4TOS = pContext->pPacket[1]; /* 1B from IPv4 header start + 1B offset */
   uint8_t  v4Protocol = pContext->pPacket[9]; /* 1B from IPv4 header start + 9B offset */
   uint16_t v6TCExtended;
   uint8_t  ignoreTOS_TC = 0;

   assert_ex(v4Protocol == pContext->protocol);

   uint32_t resumeValue = UCP_RESUME_IPH2_TCP_UDP_BLIND_CHECKSUM;

   if ((IP_PROTO_UDP != v4Protocol) && (IP_PROTO_TCP != v4Protocol))
   {
      resumeValue = UCP_RESUME_IPH2_BLIND_CHECKSUM;
   }

   /* Calculate IPv6 header fields: */
   uint16_t v6PayloadLengthBE = v4TotalLengthBE - (uint16_t)(pContext->pPacketPayload - pContext->pPacket); 
   uint8_t v6HopLimit = v4TTL-1;
   uint8_t v6NextHeader = v4Protocol;
        
   uint16_t v4FragmentIdentification = *((uint16_t*)(&pContext->pPacket[4])); /* 2B from IPv4 header start + 4B offset */     
           
   /* Fragment handling, 3 cases: frag packet, non frag with DF, non frag without DF */
   if (0 != pContext->pPacketFrag)
   {
      uint16_t v4FragmentOffset = *((uint16_t*)(&pContext->pPacket[6])); /* 2B from IPv4 header start + 6B offset */
      uint16_t v4FragmentOffsetBE; LE_TO_BE_16(v4FragmentOffset, v4FragmentOffsetBE);
      uint8_t  v6FragNextHeader = v4Protocol;
      uint16_t v6FragFragmentOffsetBE = v4FragmentOffsetBE << 3;
      uint8_t  v6FragFragmentMFlagBE = (v4FragmentOffsetBE >> 13) & 0x1;

      /* If secondary fragment, no TCP/UDP header */
      if (0 != v6FragFragmentOffsetBE)
      {
         resumeValue = UCP_RESUME_IPH2_BLIND_CHECKSUM;
      }

      uint16_t v6FragFragmentOffsetAndFlagsBE = v6FragFragmentOffsetBE | v6FragFragmentMFlagBE;
      uint16_t v6FragFragmentOffsetAndFlags; BE_TO_LE_16(v6FragFragmentOffsetAndFlagsBE, v6FragFragmentOffsetAndFlags);

      v6NextHeader = IP_PROTO_IPV6_FRAG;
      v6PayloadLengthBE = v6PayloadLengthBE + IPV6_EXT_HEADER_FRAG_SIZE;

      /* Write frag values to IPv6 Frag Extension header */ //Arunn: Frag Extension Header written as LE ???
      pContext->pNewHdr[40] = v6FragNextHeader; /* Write 1B to IPv6 ext fragment header */
      *((uint16_t*)(&pContext->pNewHdr[40+2])) = v6FragFragmentOffsetAndFlags; /* 2B to IPv6 ext fragment header + 42B offset */
      *((uint16_t*)(&pContext->pNewHdr[40+6])) = v4FragmentIdentification; /* 2B to IPv6 ext fragment header + 46B offset */
   }
   else if (0 == (pContext->pPacket[6] & 0x40)) /*If DF flag not set*/
   {
      uint8_t v6FragNextHeader = v4Protocol;

      v6NextHeader = IP_PROTO_IPV6_FRAG;
      v6PayloadLengthBE = v6PayloadLengthBE + IPV6_EXT_HEADER_FRAG_SIZE;
      pContext->pNewHdr[40] = v6FragNextHeader; /* 1B to IPv6 ext fragment header (assume ipv6 header in header addition is 40B and then frag ext header) */

      /*use template frag header values if the payload length is <= UCP_MAX_V6_PAYLOAD_LEN*/

      /* Update frag id in frag header if the payload len is > UCP_MAX_V6_PAYLOAD_LEN */
      if (v4TotalLengthBE > UCP_MAX_V6_PAYLOAD_LEN)
      {
        *((uint16_t*)(&pContext->pNewHdr[40+6])) = v4FragmentIdentification; /* 2B to IPv6 ext fragment header + 46B offset */
      }
   }
   else {
      /* Remove frag ext header in inserted header. Only IPv6 header remains with no ext headers */
      pContext->newHdrLen = IPV6_FIXED_HEADER_SIZE;
   }

   /* Destination address handling */
   switch (pContext->commandId)
   {
      case MAP_T_UL_FMR_BMR_ID:
      {
         /* Read input parameter */     
         IpaXlatProcParamsData_t* MaptProcParams = (IpaXlatProcParamsData_t*)(&pContext->procParams);

         //ToDo: For Now, assigning these bit fields to a uint8 variable. Once we add test cases to verify,
         //skip using uint8 variables and directly operate on bit fields

#if 0
         uint8_t PSID_PortOffset = ((uint8_t*)(&pContext->procParams))[0];
         uint8_t PSID_BitSize = ((uint8_t*)(&pContext->procParams))[1];
         uint8_t EA_Start_BitOffset = ((uint8_t*)(&pContext->procParams))[2];
         uint8_t EA_V4_Suffix_BitSize = ((uint8_t*)(&pContext->procParams))[3]; /* TODO - this might start in a bit offset, rather then a byte offset! may not be aligned to a byte!*/
#endif

         uint8_t PSID_PortOffset = (uint8_t)MaptProcParams->mapt.PSID_PortOffset;
         uint8_t PSID_BitSize = (uint8_t)MaptProcParams->mapt.PSID_BitLen;
         uint8_t EA_Start_BitOffset = (uint8_t)MaptProcParams->mapt.EA_Start_BitOffset;
         uint8_t EA_V4_Suffix_BitSize = (uint8_t)MaptProcParams->mapt.EA_V4_Suffix_Len; /* TODO - this might start in a bit offset, rather then a byte offset! may not be aligned to a byte!*/

         uint8_t EA_StartOffsetInBytes = EA_Start_BitOffset >> 3;
         
         ignoreTOS_TC = (uint8_t)MaptProcParams->mapt.IgnoreTOS_TC;

         /* Calculate IPv4 SUFFIX */ 
         uint32_t v4DestAddrBE; LE_TO_BE_32(v4DestAddr, v4DestAddrBE);
         uint32_t EA_V4_Suffix_BE = v4DestAddrBE << PSID_BitSize; /* Assume that EA is IPv4 Suffix + full PSID */

         /* Calculate PSID. Unused bits must be zero */
         uint16_t EA_PSID = *((uint16_t*)(&pContext->pPacketPayload[2])); /* Destination port, 2B from payload offset + 2B */ //Arunn: Is this correct even for a fragmented packet?
         uint16_t EA_PSID_BE; BE_TO_LE_16(EA_PSID, EA_PSID_BE);
        
         /* Extract K bits (i.e PSID_BitSize) from the destination port */
         EA_PSID_BE = EA_PSID_BE << PSID_PortOffset;
         EA_PSID_BE = EA_PSID_BE >> (16 - PSID_BitSize);

         BE_TO_LE_16(EA_PSID_BE, EA_PSID);

         /* Calculate EA, assuming simplification that EA is 32 bits or less. Unused bits must be zero */ 
         uint32_t EA_BE = (EA_V4_Suffix_BE | EA_PSID_BE) << (32 - EA_V4_Suffix_BitSize - PSID_BitSize);
         uint32_t EA; BE_TO_LE_32(EA_BE, EA);
        
         /* Write EA, assuming simplification that EA is 32 bits or less */
         /*TODO - this might start in a bit offset, rather then a byte offset! may not be aligned to a byte!*/
         /*TODO - may be unaligned to 32B!*/
         *((uint32_t*)(&pContext->pNewHdr[24 + EA_StartOffsetInBytes])) = EA; /* 4B to IPv6 header start + 24 + EA start offset */

         /* Write Interface ID to IPv6 destination address */
         *((uint32_t*)(&pContext->pNewHdr[34])) = v4DestAddr; /* 4B to IPv6 header start + 34B offset */
         *((uint16_t*)(&pContext->pNewHdr[38])) = EA_PSID; /* 2B to IPv6 header start + 38B offset */
      }
      break;
           
      /* CLAT and MAP_T BMR use same address mapping */
      case MAP_T_UL_DMR_ID:
      case CLAT_UL_ID:
      {  
         /* Read input parameter */     
         IpaXlatProcParamsData_t* ClatProcParams = (IpaXlatProcParamsData_t*)(&pContext->procParams);

         ignoreTOS_TC = (uint8_t)ClatProcParams->clat.IgnoreTOS_TC;

         /* 24 == Byte offset of Destination Addr in the V6 header */
         uint8_t BRPrefix_Offset = 24 + ClatProcParams->clat.BR_PrefixLenInBytes; 

         /* Write 4B to IPv6 header start + 24B + byte prefix length, taking into account fixed zero byte 9 */
         switch (ClatProcParams->clat.BR_PrefixLenInBytes)
         {
            case 4:
            case 12:
               *((uint32_t*)(&pContext->pNewHdr[BRPrefix_Offset])) = v4DestAddr;
               break;
               
            case 5:
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset    ])) = ((uint8_t*)(&v4DestAddr))[0];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 1])) = ((uint8_t*)(&v4DestAddr))[1];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 2])) = ((uint8_t*)(&v4DestAddr))[2];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 4])) = ((uint8_t*)(&v4DestAddr))[3];
               break;
            
            case 6:
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset    ])) = ((uint8_t*)(&v4DestAddr))[0];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 1])) = ((uint8_t*)(&v4DestAddr))[1];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 3])) = ((uint8_t*)(&v4DestAddr))[2];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 4])) = ((uint8_t*)(&v4DestAddr))[3];
               break;
            
            case 7:
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset    ])) = ((uint8_t*)(&v4DestAddr))[0];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 2])) = ((uint8_t*)(&v4DestAddr))[1];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 3])) = ((uint8_t*)(&v4DestAddr))[2];
               *((uint8_t*)(&pContext->pNewHdr[BRPrefix_Offset + 4])) = ((uint8_t*)(&v4DestAddr))[3];
               break;
            
            case 8:
               *((uint32_t*)(&pContext->pNewHdr[BRPrefix_Offset + 1])) = v4DestAddr; 
               break;

            //Arunn: There is no default case? There is also a 96 bit (12 byte) prefix option that is not supported (since it is not allowed 
            // in 3GPP). Don't we need to check for that? -- Refer 4.6.1 UL Processing (IPv4->IPv6) in arch doc
         }
       }
       break;
   }
   
   /* Write IPv6 header fields, except dest address: */
   uint16_t v6PayloadLength; 
   BE_TO_LE_16(v6PayloadLengthBE, v6PayloadLength);

   *((uint16_t*)(&pContext->pNewHdr[4])) = v6PayloadLength; /* 2B to IPv6 header start + 4B offset */
   pContext->pNewHdr[6] = v6NextHeader; /* 1B to IPv6 header start + 6B offset */
   pContext->pNewHdr[7] = v6HopLimit; /* 1B to IPv6 header start + 7B offset */

   /* Administrative option to ignore TOS->TC translation */
   if (0 == ignoreTOS_TC)
   {
     uint16_t v4TOSExtendedForIpv6 = v4TOS; /* Extend IPv4 TOS to 16 bits and move to the middle for incorporation into IPv6 TC */
     v4TOSExtendedForIpv6 = v4TOSExtendedForIpv6 << 4;
     
     v6TCExtended = *((uint16_t*)(&pContext->pNewHdr[0])); /* 1B from IPv6 start + 4 bits, read 2B full uint8_ts to simplify */
     uint16_t v6TCExtendedBE; 
     BE_TO_LE_16(v6TCExtended, v6TCExtendedBE);
     v6TCExtendedBE = v6TCExtendedBE & 0xF00F;   //Clear out the TC bits (i.e Bit 4-12) from the V6 IP hdr
     v6TCExtendedBE = v6TCExtendedBE | v4TOSExtendedForIpv6; //Embed the V4 TOS into V6 TC
     BE_TO_LE_16(v6TCExtendedBE, v6TCExtended);
     *((uint16_t*)(&pContext->pNewHdr[0])) = v6TCExtended; /* 1B from IPv6 start + 4 bits, write 2 full bytes to simplify */
   }
   

   /* Remove IPv4 header */
   pContext->pPacket = pContext->pPacketPayload;
    
   UCP_SendResponse(resumeValue);
}

/* 
Assumptions:
 - Header addition contains appropriate IPv4 header, no ipv4 options.
 - All statically configured fields are pre-populated (Arunn: E.g IHL) and dynamically populated fields are pre-populated with zeros.
   Note that DF should be set to 1.
  
Checksum Update:

   Packet Type        | IP checksum update | TCP/UDP checksum update | Blind checksum update |
   -------------------------------------------------------------------------------------------
   Non Fragment       |       YES          |          YES            |         YES           |
   Primary fragment   |       YES          |          YES            |         YES           |
   Secondary fragment |       YES          |          NO             |         YES           |
   Non TCP/UDP        |       YES          |          NO             |         YES           |
*/
inline void XLAT_v6_v4_clat
(
  uint32_t* pV4Addr,
  uint8_t*  pV6Hdr,
  uint8_t   PrefixLenInBytes,
  uint8_t   Prefix_Offset
)
{
   /* Point to the Start of the V4 Embedded Address within the V6 IP Address */
   uint8_t * pV4EmbAddrStart = pV6Hdr + Prefix_Offset;

   switch (PrefixLenInBytes)
   {
      case 4:
      case 12:
         *pV4Addr = *((uint32_t*)(pV4EmbAddrStart));
         break;
         
      case 5:
         ((uint8_t*)(pV4Addr))[0] = *(pV4EmbAddrStart);
         ((uint8_t*)(pV4Addr))[1] = *(pV4EmbAddrStart + 1);
         ((uint8_t*)(pV4Addr))[2] = *(pV4EmbAddrStart + 2);
         ((uint8_t*)(pV4Addr))[3] = *(pV4EmbAddrStart + 4);
         break;
      
      case 6:
         ((uint8_t*)(pV4Addr))[0] = *(pV4EmbAddrStart);
         ((uint8_t*)(pV4Addr))[1] = *(pV4EmbAddrStart + 1);
         ((uint8_t*)(pV4Addr))[2] = *(pV4EmbAddrStart + 3);
         ((uint8_t*)(pV4Addr))[3] = *(pV4EmbAddrStart + 4);
         break;
      
      case 7:
         ((uint8_t*)(pV4Addr))[0] = *(pV4EmbAddrStart);
         ((uint8_t*)(pV4Addr))[1] = *(pV4EmbAddrStart + 2);
         ((uint8_t*)(pV4Addr))[2] = *(pV4EmbAddrStart + 3);
         ((uint8_t*)(pV4Addr))[3] = *(pV4EmbAddrStart + 4);
         break;
      
      case 8:
         *pV4Addr = *((uint32_t*)(pV4EmbAddrStart + 1));
         break;
   }

} /* XLAT_v6_v4_clat */

void XLAT_v6_v4(void)
{  
   /*Read IPv6 header fields:*/
   uint16_t v6PayloadLength = *((uint16_t*)(&pContext->pPacket[4])); /*2B from IPv6 header start + 4B offset*/
   uint8_t  v6NextHeader    = pContext->protocol;        /*Protocol value provided by IPA HW IPv6 Parsing*/
   uint8_t  v6HopLimit      = pContext->pPacket[7];      /*1B from IPv6 header start + 7B offset*/
   uint16_t v6TCExtended    = *((uint16_t*)(&pContext->pPacket[0])); /*1B from IPv6 header start + 4 bits, read 2 full bytes to simplify*/
   uint8_t  ignoreTOS_TC    = 0;

   /*Calculate IPv4 header fields:   */
   uint16_t v6PayloadLengthBE; 
   LE_TO_BE_16(v6PayloadLength, v6PayloadLengthBE);
   
   /*v6 payload length field included ext headers so reduce the size between IP header and transport layer, then add the IPv4 fixed size header*/
   /*Note - calculation can be simplified, in case of no ipv6 frag just add ipv4 header size to ipv6 payload. 
   In case of ipv6 frag do the same + decrease length by ipv6 frag size (8)*/
   uint16_t v4TotalLengthBE = v6PayloadLengthBE - (uint16_t)(pContext->pPacketPayload - 40 - pContext->pPacket) + 20; 
   
   uint8_t v4TTL = v6HopLimit-1;
   uint8_t v4Protocol = v6NextHeader;

   uint32_t resumeValue = UCP_RESUME_IPH2_IP_TCP_UDP_BLIND_CHECKSUM;

   if ((IP_PROTO_UDP != v4Protocol) && (IP_PROTO_TCP != v4Protocol))
   {
      resumeValue = UCP_RESUME_IPH2_IP_BLIND_CHECKSUM;
   }
   
   /*Frag handling, 2 cases: frag packet or non frag   */
   if (0 != pContext->pPacketFrag)
   {
      /*Eead frag values from IPv6 Frag Extension header*/
	  uint16_t v6FragmentIdentificationLowBits = *((uint16_t*)(&pContext->pPacketFrag[6])); /*2B from IPv6 ext fragment header + 6B offset*/
	  uint16_t v6FragFragmentOffsetAndFlags =  *((uint16_t*)(&pContext->pPacketFrag[2])); /*2B from IPv6 ext fragment header + 2B offset  */
	  
	  uint16_t v6FragFragmentOffsetAndFlagsBE; 
	  LE_TO_BE_16(v6FragFragmentOffsetAndFlags, v6FragFragmentOffsetAndFlagsBE);
	  
	  /*Prepare IPv4 header frag values*/
	  uint16_t v4FragmentOffsetBE = v6FragFragmentOffsetAndFlagsBE >> 3;
	  uint8_t v4FragFragmentMFlag = v6FragFragmentOffsetAndFlagsBE & 0x1;

     /*If secondary fragment, no TCP/UDP header*/
     if (0 != v4FragmentOffsetBE)
     {   
        resumeValue = UCP_RESUME_IPH2_IP_BLIND_CHECKSUM;
     }
	  
	  /*DF is unset, MF is copied*/
	  uint16_t v4FragmentOffsetAndFlagsBE = v4FragFragmentMFlag << 13;
	  v4FragmentOffsetAndFlagsBE = v4FragmentOffsetAndFlagsBE | v4FragmentOffsetBE;
	  
	  uint16_t v4FragmentOffsetAndFlags;
	  BE_TO_LE_16(v4FragmentOffsetAndFlagsBE, v4FragmentOffsetAndFlags);
	  
	  /*Write IPv4 header frag values*/
      *((uint16_t*)(&pContext->pNewHdr[4])) = v6FragmentIdentificationLowBits; /* 2B to IPv4 header start + 4B offset*/
      *((uint16_t*)(&pContext->pNewHdr[6])) = v4FragmentOffsetAndFlags; /* 2B to IPv4 header start + 6B offset*/
   }
   else {
      /*Nothing to do, identification, frag offset and MF should be pre-set to zero. DF should be preset to 1.*/
   }
   
   uint32_t v4SourceAddr = 0;
   uint32_t v4DestAddr = 0;
   
   /*Source address calculation*/
   switch (pContext->commandId)
   {
      case MAP_T_DL_FMR_BMR_ID:
      {
         /*TODO: read port number and calc its PSID, compare it vs PSID in address.
           if different raise exception!*/
         /*uint8_t PSID_PortOffset = ((uint8_t*)(&pContext->procParams))[0];
         uint8_t PSID_BitSize = ((uint8_t*)(&pContext->procParams))[1];*/

         /* Read input parameter */     
         IpaXlatProcParamsData_t* MaptProcParams = (IpaXlatProcParamsData_t*)(&pContext->procParams);

         ignoreTOS_TC = (uint8_t)MaptProcParams->mapt.IgnoreTOS_TC;

         /*IPv4  address should be in the middle of the ipv6 interface id address part*/
         v4SourceAddr = *((uint32_t*)(&pContext->pPacket[18]));   
      }
      break;
         
      /*CLAT and MAP_T BMR use same address mapping  */
      case MAP_T_DL_DMR_ID:
      case CLAT_DL_ID:
      {
         /* Read input parameter */     
         IpaXlatProcParamsData_t* ClatProcParams = (IpaXlatProcParamsData_t*)(&pContext->procParams);

         ignoreTOS_TC = (uint8_t) ClatProcParams->clat.IgnoreTOS_TC;

         /* Convert V6 Src to V4 Src Addr
            Prefix_Offset = 8 + ClatProcParams->clat.BR_PrefixLenInBytes */
         XLAT_v6_v4_clat(&v4SourceAddr, pContext->pPacket, 
                         ClatProcParams->clat.BR_PrefixLenInBytes, 
                         (UCP_V6_SRC_ADDR_OFFSET + ClatProcParams->clat.BR_PrefixLenInBytes));

         /* Convert V6 Dest to V4 Dest Addr
            DevPrefix_Offset = 24 + ClatProcParams->clat.Dev_PrefixLenInBytes */
         XLAT_v6_v4_clat(&v4DestAddr, pContext->pPacket, 
                         ClatProcParams->clat.Dev_PrefixLenInBytes, 
                         (UCP_V6_DEST_ADDR_OFFSET + ClatProcParams->clat.Dev_PrefixLenInBytes));     
      }
      break;
      
   }
   
   /*Write Source address*/
   *((uint32_t*)(&pContext->pNewHdr[12])) = v4SourceAddr; /*Occupies 4B from (IPv4 header start + 12B offset) */

   /*Write Destination address : Note that only for CLAT we are translating the V4 Dest Addr */
   if (v4DestAddr != 0)
   {
      *((uint32_t*)(&pContext->pNewHdr[16])) = v4DestAddr; /*Occupies 4B from (IPv4 header start + 16B offset) */
   }
   
   /*Write non frag IPv4 header fields:*/
   uint16_t v4TotalLength; 
   BE_TO_LE_16(v4TotalLengthBE, v4TotalLength);
  
   *((uint16_t*)(&pContext->pNewHdr[2])) = v4TotalLength; /*Occupies 2B from (IPv4 header + 2B offset) */

   if (0 == ignoreTOS_TC)
   {
      uint16_t v6TCExtendedBE; 
      LE_TO_BE_16(v6TCExtended, v6TCExtendedBE);

      /*Take the traffic class byte and apply it as V4TOS*/
      pContext->pNewHdr[1] = (uint8_t) ((v6TCExtendedBE >> 4) & 0xff); /*Occupies 1B from (IPv4 header start + 1B offset) */
   }

   pContext->pNewHdr[8] = v4TTL; /*Occupies 1B from (IPv4 header start + 8B offset) */
   pContext->pNewHdr[9] = v4Protocol; /*Occupies 1B from (IPv4 header start + 9B offset) */

   /*Remove IPv6 header*/
   pContext->pPacket = pContext->pPacketPayload;
   
   UCP_SendResponse(resumeValue);
}


void L2TP_header_remove(void)
{  

   /* Read input parameter */     
  IpaXlatProcParamsData_t* L2tp_rem_params = (IpaXlatProcParamsData_t*)(&pContext->procParams);
  uint32_t                 resumeValue = 0;


  if(L2tp_rem_params->l2tp_remove.eth_hdr_retained == 0 )
  {
    /* Set the template header length to 0 to indicate to the HW not to append the template hdr to the
    ** packet before 2nd pass processing. This is router mode and IPA will attach the required WLAN hdr */
    pContext->newHdrLen = 0 ;
    
    resumeValue = UCP_RESUME_SECOND_PASS_PROCESS; /* Indicate that IPA should do 2nd pass processing  */
  }
  else
  {
    /* In bridge mode, the ethernet header needs to be copied to the template header */
	uint8*					 pNewHeader 	 = pContext->pNewHdr; 
	uint8*					 pPacket		 = pContext->pPacket;
	
	
	/* Copy the input inner Ethernet header to the template WLAN eth header */
	uint32_t SrcHeaderOffset = L2tp_rem_params->l2tp_remove.hdr_len_remove - ETH_II_HEADER_LENGTH;
	uint32_t DestHeaderOffset = pContext->newHdrLen - ETH_II_HEADER_LENGTH;    
	
	/* In bridge mode , copy the entire incoming ethernet header to the template*/
	/* copy 1st 12 bytes - Dest MAC +SRC MAC . Last 2 bytes - Ether type */
	*(reinterpret_cast<uint32*>(&pNewHeader[DestHeaderOffset]))   = *(reinterpret_cast<uint32*>(&pPacket[SrcHeaderOffset]));
	*(reinterpret_cast<uint32*>(&pNewHeader[DestHeaderOffset+4]))   = *(reinterpret_cast<uint32*>(&pPacket[SrcHeaderOffset+4]));
	*(reinterpret_cast<uint32*>(&pNewHeader[DestHeaderOffset+8]))   = *(reinterpret_cast<uint32*>(&pPacket[SrcHeaderOffset+8]));	
	*(reinterpret_cast<uint16*>(&pNewHeader[DestHeaderOffset+12]))  = *(reinterpret_cast<uint16*>(&pPacket[SrcHeaderOffset+12]));	
	
     resumeValue = 0 ; /* No second pass processing */	
  }

  /* Remove  the L2TP header by incrementing pPacket by the no. of bytes indicated in hdr_len_remove
  */
  pContext->pPacket += L2tp_rem_params->l2tp_remove.hdr_len_remove;
  UCP_SendResponse(resumeValue);

}


/*
Input IPV4 total length  = iTotal_len = bytes 2 and 3 of ipv4 header ;
Input IPV6 payload length  = iPayload_len = bytes 4 and 5 of ipv6 header;
Sizeof IPV6 header = 40 bytes (IPV6_hSize)
IP version 0 = IPV4 , IP Version 1 = IPV6
NewHDRLen = sizeof ( inner Eth +L2TP + outer IP hdr) = pcontext->newHDRLen
Partial new Header length = p_newHdrlen = sizeof (Ethernet inner + L2TP) = 14+8 = 22 

+--------------------------------+-------------------------------------+
|input IPversion | output IP | length 
+--------------------------------+-------------------------------------+
|  0             |	0        | v4Total_len + newHDRLen                 |
|  0    		 |	1        | v4Total_len + p_newHdrlen               |
|  1    		 |	0        | v6Payload_len + IPV6_hSize + newHDRLen  |
|  1    		 |  1        | v6Payload_len +IPV6_hSize + p_newHdrlen |
+--------------------------------+-------------------------------------+
*/
void L2TP_header_add(void)
{  

   /* Read input parameter */     
  IpaXlatProcParamsData_t* L2tp_add_params = (IpaXlatProcParamsData_t*)(&pContext->procParams);
  uint8*                   pPacketL2Local = (pContext->pPacket) - ETH_II_HEADER_LENGTH; 
  uint8*                   pNewHeader     = pContext->pNewHdr; 

  /* -------------------------------------------------------------------------------------------------*/
  /* update Ether type from input Eth to output Eth template frame */
  uint16_t EtherType = *(reinterpret_cast<uint16*>(&pPacketL2Local[ETHERTYPE_OFFSET_ETHERNET_FRAME])); 
  uint32_t dest_ethertype_offset = pContext->newHdrLen - ETH_II_HEADER_LENGTH + ETHERTYPE_OFFSET_ETHERNET_FRAME;
  /* Set EtherType in the header*/
  *(reinterpret_cast<uint16*>(&pNewHeader[ dest_ethertype_offset])) = EtherType; 

  /* -------------------------------------------------------------------------------------------------*/

  /* Determine the output IP header length  ( based on input and output IP versions ) 
  1. Read the input length 
  2. Add 40 if input is IPV6 ( to include ipv6 header size ) 
  3  Add newHDR len or partial hdr len = L2TP_ETH_COMBINED_LEN (if output is ipv4 vs ipv 6)
  */

  uint32_t output_ip_len_offset = L2tp_add_params->l2tp_add.output_ip_version == IPV6 ? PAYLOAD_LEN_OFFSET_IPV6 : TOTAL_LEN_OFFSET_IPV4;
  uint32_t input_ip_len_offset  = L2tp_add_params->l2tp_add.input_ip_version == IPV6? PAYLOAD_LEN_OFFSET_IPV6 : TOTAL_LEN_OFFSET_IPV4;    
  //step 1
  uint16_t iLength = *(reinterpret_cast<uint16_t*>(&pContext->pPacket[input_ip_len_offset])); 
  uint16_t iLengthBE;
  LE_TO_BE_16(iLength, iLengthBE);  
  //step 2 
  uint16_t output_hdr_len = L2tp_add_params->l2tp_add.input_ip_version == IPV6 ? IPV6_FIXED_HEADER_SIZE : 0;  
  //step 3
  output_hdr_len += L2tp_add_params->l2tp_add.output_ip_version == IPV6 ? L2TP_ETH_COMBINED_LEN : pContext->newHdrLen;
  uint16_t output_length = iLengthBE + output_hdr_len;
  uint16_t output_length_BE;  
  BE_TO_LE_16(output_length,output_length_BE); 

  //update this value to the new HDR
  *(reinterpret_cast<uint16_t*>(&pContext->pNewHdr[output_ip_len_offset])) = output_length_BE; 
  
  /* -------------------------------------------------------------------------------------------------*/
  /* If Ethernet header needs to be retained, copy the Src and Dest MAC addresses 
  */
  if(L2tp_add_params->l2tp_add.eth_hdr_retained)
  {
    /* the dest and src addresses are from byte 4 -11 in the ethernet header */
    uint32_t newL2HeaderOffset = pContext->newHdrLen - ETH_II_HEADER_LENGTH  ; 		
	*(reinterpret_cast<uint32*>(&pNewHeader[newL2HeaderOffset]))  = *(reinterpret_cast<uint32*>(&pPacketL2Local[0]));
	*(reinterpret_cast<uint32*>(&pNewHeader[4+newL2HeaderOffset]))  = *(reinterpret_cast<uint32*>(&pPacketL2Local[4]));
	*(reinterpret_cast<uint32*>(&pNewHeader[8+newL2HeaderOffset]))  = *(reinterpret_cast<uint32*>(&pPacketL2Local[8]));	
  }
  /* -------------------------------------------------------------------------------------------------*/  

  UCP_SendResponse(UCP_RESUME_SECOND_PASS_PROCESS ); /* Indicate that IPA should do 2nd pass processing  */

}


/* 802.3 header to 802.3 header processing for L2 bridging:
   +--------------------------------+--------------------------------+
   |   Original 802.3 header        | Translated 802.3 header        |
   +--------------------------------+--------------------------------+
   |  0  | Reserved1                |  0  | Reserved1                |
   |  1  | Reserved2                |  1  | Reserved2                |  
   |  2  | Interface ID             |  2  | Interface ID             |
   |  3  | STA ID                   |  3  | STA ID                   |
   | 4-9 | DST MAC             =>   | 4-9 | DST MAC                  |
   |10-15| SRC MAC             =>   |10-15| SRC MAC                  |
   |16-17| Length                   |16-17| Length **                |
   |  18 | DSAP                     |  18 | DSAP                     |
   |  19 | SSAP                     |  19 | SSAP                     |
   |  20 | CTL                      |  20 | CTL                      |
   |21-23| ORG code                 |21-23| ORG code                 |
   |24-25| ETHtype             =>   |24-25| ETHtype                  |
   +--------------------------------+--------------------------------+

 (=>) marks copied fields
 (**) marks fields set by header insertion
*/
void Ethernet_Bridging_802_3_To_802_3(void)
{  
   /*Read L2 header fields:*/
   /*TODO: should be optimized to 3 reads and writes rather then 4 each!*/
   uint8* pPacketL2Local = (pContext->pPacket) - WLAN_802_3_HEADER_LENGTH;
   uint32 newL2HeaderOffset = (pContext->newHdrLen) - WLAN_802_3_HEADER_LENGTH;
   uint8* pNewHeader = pContext->pNewHdr;

   uint32 destMAC_p1 = *(reinterpret_cast<uint32*>(&pPacketL2Local[4])); /* Get first 4B of destination MAC from L2 header */
   uint16 destMAC_p2 = *(reinterpret_cast<uint16*>(&pPacketL2Local[8])); /* Get remaining 2B of destination MAC from L2 header */
   uint16 srcMAC_p1 = *(reinterpret_cast<uint16*>(&pPacketL2Local[10])); /* Get first 2B of source MAC from L2 header */
   uint32 srcMAC_p2 = *(reinterpret_cast<uint32*>(&pPacketL2Local[12])); /* Get remaining 4B of source MAC from L2 header */
   
   uint16 EtherType = *(reinterpret_cast<uint16*>(&pPacketL2Local[24])); /* Get EtherType field from WLAN header */
   
   *(reinterpret_cast<uint32*>(&pNewHeader[4+newL2HeaderOffset])) = destMAC_p1; /* Set destination MAC in WLAN header (4B + 2B) */
   *(reinterpret_cast<uint16*>(&pNewHeader[8+newL2HeaderOffset])) = destMAC_p2; 
   *(reinterpret_cast<uint16*>(&pNewHeader[10+newL2HeaderOffset])) = srcMAC_p1; /* Set Source MAC in WLAN header (2B + 4B) */
   *(reinterpret_cast<uint32*>(&pNewHeader[12+newL2HeaderOffset])) = srcMAC_p2; 

   *(reinterpret_cast<uint16*>(&pNewHeader[24+newL2HeaderOffset])) = EtherType; /* Set EtherType in WLAN header*/
	
   UCP_SendResponse(0x0); /* finish processing */
}

/* ETH header to ETH header processing for L2 bridging:
   +--------------------------------+--------------------------------+
   |  ETH  header                   | Translated ETH header          |
   +--------------------------------+--------------------------------+
   | 0-5 | DST MAC           =>     | 0-5 | DST MAC                  |
   | 6-11| SRC MAC           =>     | 6-11| SRC MAC                  |
   |12-13| ETHtype           =>     |12-13| ETHtype                  |
   +--------------------------------+--------------------------------+

 (=>) marks copied fields
 (**) marks fields set by header insertion
*/

void Ethernet_Bridging_ETH_II_To_ETH_II(void)
{  
  /*Read L2 header fields:*/
  /*TODO: should be optimized to 3 reads and writes rather then 4 each!*/
  uint8* pPacketL2Local = (pContext->pPacket) - ETH_II_HEADER_LENGTH;
  uint32 newL2HeaderOffset = (pContext->newHdrLen) - ETH_II_HEADER_LENGTH;   
  uint8* pNewHeader = pContext->pNewHdr;

  uint32 destMAC_p1 = *(reinterpret_cast<uint32*>(&pPacketL2Local[0])); /* Get first 4B of destination MAC from L2 header */
  uint16 destMAC_p2 = *(reinterpret_cast<uint16*>(&pPacketL2Local[4])); /* Get remaining 2B of destination MAC from L2 header */
  uint16 srcMAC_p1 = *(reinterpret_cast<uint16*>(&pPacketL2Local[6]));  /* Get first 2B of source MAC from L2 header */
  uint32 srcMAC_p2 = *(reinterpret_cast<uint32*>(&pPacketL2Local[8]));  /* Get remaining 4B of source MAC from L2 header */

  uint16 EtherType = *(reinterpret_cast<uint16*>(&pPacketL2Local[12])); /* Get EtherType field from ETH header */

  *(reinterpret_cast<uint32*>(&pNewHeader[newL2HeaderOffset])) = destMAC_p1; /* Set destination MAC in ETH header (4B + 2B) */
  *(reinterpret_cast<uint16*>(&pNewHeader[4 + newL2HeaderOffset])) = destMAC_p2; 
  *(reinterpret_cast<uint16*>(&pNewHeader[6 + newL2HeaderOffset])) = srcMAC_p1; /* Set Source MAC in ETH header (2B + 4B) */
  *(reinterpret_cast<uint32*>(&pNewHeader[8 + newL2HeaderOffset])) = srcMAC_p2; 

  *(reinterpret_cast<uint16*>(&pNewHeader[12 + newL2HeaderOffset])) = EtherType; /* Set EtherType in ETH header*/

  UCP_SendResponse(0x0); /* Finish processing */
}

/* ETH II header to 802.3 header processing for L2 bridging:
   +--------------------------------+--------------------------------+
   | Original ETH II header         |    Translated 802.3 header     |   
   +--------------------------------+--------------------------------+
   | n/a |                          |  0  | Reserved1                |
   | n/a |                          |  1  | Reserved2                |  
   | n/a |                          |  2  | Interface ID             |
   | n/a |                          |  3  | STA ID                   |
   | 0-5 | DST MAC           =>     | 4-9 | DST MAC                  |
   | 6-11| SRC MAC           =>     |10-15| SRC MAC                  |
   | n/a |                          |16-17| Length **                  |
   | n/a |                          |  18 | DSAP                     |
   | n/a |                          |  19 | SSAP                     |
   | n/a |                          |  20 | CTL                      |
   | n/a |                          |21-23| ORG code                 |
   |12-13| ETHtype           =>     |24-25| ETHtype                  |
   +--------------------------------+--------------------------------+

 (=>) marks copied fields
 (**) marks fields set by header insertion
*/
void Ethernet_Bridging_ETH_II_To_802_3(void)
{  
   /*Read L2 header fields:*/
   /*TODO: should be optimized to 3 reads and writes rather then 4 each!*/
   uint8* pPacketL2Local = (pContext->pPacket) - ETH_II_HEADER_LENGTH;
   uint32 newL2HeaderOffset = (pContext->newHdrLen) - WLAN_802_3_HEADER_LENGTH;   
   uint8* pNewHeader = pContext->pNewHdr;

   uint32 destMAC_p1 = *(reinterpret_cast<uint32*>(&pPacketL2Local[0])); /* Get first 4B of destination MAC from L2 header */
   uint16 destMAC_p2 = *(reinterpret_cast<uint16*>(&pPacketL2Local[4])); /* Get remaining 2B of destination MAC from L2 header */
   uint16 srcMAC_p1 = *(reinterpret_cast<uint16*>(&pPacketL2Local[6]));  /* Get first 2B of source MAC from L2 header */
   uint32 srcMAC_p2 = *(reinterpret_cast<uint32*>(&pPacketL2Local[8]));  /* Get remaining 4B of source MAC from L2 header */
   
   uint16 EtherType = *(reinterpret_cast<uint16*>(&pPacketL2Local[12])); /* Get EtherType field from ETH header */
   
   *(reinterpret_cast<uint32*>(&pNewHeader[4+newL2HeaderOffset])) = destMAC_p1; /* Set destination MAC in WLAN header (4B + 2B) */
   *(reinterpret_cast<uint16*>(&pNewHeader[8+newL2HeaderOffset])) = destMAC_p2; 
   *(reinterpret_cast<uint16*>(&pNewHeader[10+newL2HeaderOffset])) = srcMAC_p1; /* Set Source MAC in WLAN header (2B + 4B) */
   *(reinterpret_cast<uint32*>(&pNewHeader[12+newL2HeaderOffset])) = srcMAC_p2; 
 
   *(reinterpret_cast<uint16*>(&pNewHeader[24+newL2HeaderOffset])) = EtherType; /* Set EtherType in WLAN header */
	
   UCP_SendResponse(0x0); /* Finish processing */
}

/* 802.3 header to ETH II header processing for L2 bridging:
   +--------------------------------+--------------------------------+
   |   Original 802.3 header        | Translated ETH II header       |
   +--------------------------------+--------------------------------+
   |  0  | Reserved1                | n/a |                          |
   |  1  | Reserved2                | n/a |                          |  
   |  2  | Interface ID             | n/a |                          |
   |  3  | STA ID                   | n/a |                          |
   | 4-9 | DST MAC             =>   | 0-5 | DST MAC                  |
   |10-15| SRC MAC             =>   | 6-11| SRC MAC                  |
   |16-17| Length                   | n/a |                          |
   |  18 | DSAP                     | n/a |                          |
   |  19 | SSAP                     | n/a |                          |
   |  20 | CTL                      | n/a |                          |
   |21-23| ORG code                 | n/a |                          |
   |24-25| ETHtype             =>   |12-13| ETHtype                  |
   +--------------------------------+--------------------------------+

 (=>) marks copied fields
 (**) marks fields set by header insertion
*/

void Ethernet_Bridging_802_3_To_ETH_II(void)
{  
   /*Read L2 header fields:*/
   /*TODO: should be optimized to 3 reads and writes rather then 4 each!*/
   uint8* pPacketL2Local = (pContext->pPacket) - WLAN_802_3_HEADER_LENGTH;
   uint32 newL2HeaderOffset = (pContext->newHdrLen) - ETH_II_HEADER_LENGTH;
   uint8* pNewHeader = pContext->pNewHdr;
   
   uint32 destMAC_p1 = *(reinterpret_cast<uint32*>(&pPacketL2Local[4])); /* Get first 4B of destination MAC from L2 header */
   uint16 destMAC_p2 = *(reinterpret_cast<uint16*>(&pPacketL2Local[8])); /* Get remaining 2B of destination MAC from L2 header */
   uint16 srcMAC_p1 = *(reinterpret_cast<uint16*>(&pPacketL2Local[10])); /* Get first 2B of source MAC from L2 header */
   uint32 srcMAC_p2 = *(reinterpret_cast<uint32*>(&pPacketL2Local[12])); /* Get remaining 4B of source MAC from L2 header */
   
   uint16 EtherType = *(reinterpret_cast<uint16*>(&pPacketL2Local[24])); /* Get EtherType field from WLAN header */
   
   *(reinterpret_cast<uint32*>(&pNewHeader[0+newL2HeaderOffset])) = destMAC_p1; /* Set destination MAC in ETH header (4B + 2B) */
   *(reinterpret_cast<uint16*>(&pNewHeader[4+newL2HeaderOffset])) = destMAC_p2; 
   *(reinterpret_cast<uint16*>(&pNewHeader[6+newL2HeaderOffset])) = srcMAC_p1;  /* Set Source MAC in ETH header (2B + 4B) */
   *(reinterpret_cast<uint32*>(&pNewHeader[8+newL2HeaderOffset])) = srcMAC_p2;  
   
   *(reinterpret_cast<uint16*>(&pNewHeader[12+newL2HeaderOffset])) = EtherType; /* 2B to new L2 header start + 12B offset*/
   
   UCP_SendResponse(0x0); /*Finish processing */
}

typedef void (*proc_ptr)(void);

/* Table of pointers to processing commands, for ARM Cortex M3, must be odd for thumb instructions*/
proc_ptr ucp_proc_ptr_table[]= 
{
    XLAT_v4_v6,                              /*CLAT_UL_ID*/
    XLAT_v6_v4,                              /*CLAT_DL_ID*/
    XLAT_v4_v6,                              /*MAP_T_UL_FMR_BMR_ID*/
    XLAT_v6_v4,                              /*MAP_T_DL_FMR_BMR_ID*/
    XLAT_v4_v6,                              /*MAP_T_UL_DMR_ID*/
    XLAT_v6_v4,                              /*MAP_T_DL_DMR_ID*/
    Ethernet_Bridging_802_3_To_802_3,        /*BRIDGING_802_3_TO_802_3_ID*/
    Ethernet_Bridging_802_3_To_ETH_II,       /*BRIDGING_802_3_TO_ETH_II_ID*/
    Ethernet_Bridging_ETH_II_To_802_3,       /*BRIDGING_ETH_II_TO_802_3_ID*/
    Ethernet_Bridging_ETH_II_To_ETH_II,      /*BRIDGING_ETH_II_To_ETH_II*/
    L2TP_header_add,                         /*L2TP_HEADER_ADD*/
    L2TP_header_remove                       /*L2TP_HEADER_REMOVE*/    
};

void UCP_handle_irq(void)
{
    // update the Stats object to indicate how many times the cmd was invoked
	ipa_ucp_stats.cmd_count[pContext->commandId]++;

	proc_ptr processingFuncPtr = (proc_ptr)(ucp_proc_ptr_table[pContext->commandId]);
	processingFuncPtr();
}

void sw_events_Handler(void)  __irq
{
  UCP_handle_irq();

  //Since External PIC is bypassed, Interrupt is cleared 
  //automatically when jumping to ISR by internal M3 NVIC

  //HWIO_OUT(IPA_UC_SWEV_INT_CLR ,1);

}

#ifdef UC_FEATURE_UT
void ipa1Int_Handler(void) __irq
{
  IpaHwSharedMemUTMapping_t *sharedMem = 
     (IpaHwSharedMemUTMapping_t *)gCpuCommDb.pSharedMem;

  if (sharedMem->test_cmd == IPA_HW_TEST_CMD_XLAT)
  {
    UCP_handle_irq();
  }

  HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 1 ,1);
}
#endif /* UC_FEATURE_UT */

#endif /* UC_FEATURE_XLAT */
