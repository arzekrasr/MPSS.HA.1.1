#ifndef ETH_H_
#define ETH_H_

#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "comdef.h"

#ifdef UC_FEATURE_ETH
/*------------------------------------------------------------------------------
          
 ************************   Tx Descriptors Data stuctures   ****************************
                                            
------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
  Structure defining the Tx ETH Normal descriptor in ETH Tx path
------------------------------------------------------------------------------*/
typedef struct
{
  /* word 0  - TDES0*/
  uint32 buff_ptr;
    
  /* word 1 - TDES1 */   
  uint32 buff2_addr;
  /*  Buffer 2 address  */
    
  /* word 2  - TDES2*/
  uint32 buff_len:14;
  
  uint32 vtir:2;
  /* VLAN Tag Insertion or Replacement    */

  uint32 buf2len:14;
  /* Buffer 2 length */

  uint32 ttse:1;
  /*  This bit enables the IEEE1588 time stamping for Transmit packet referenced by the
             descriptor.*/

  uint32 ioc:1;
  /* Interrupt on completion 
        This bit sets the TC bit in the DMA_TXCH#STS register after the present packet has been transmitted. */
/*
  31 30 29 28 27:26 25:23 22:19 18 17:16 15 14:0
  OWN CTXT FD LD CPC SAIC SLOTNUM or THL TSE CIC/TPL TPL FL/TPL
  */

  /* word 3 - TDES3*/
  uint32 pkt_len:15;   
  uint32 rsvd:1;
  uint32 cic:2; /* CIC or TPL - checksum insertion control or TCP payload len. 0 - CIC disabled */
    
  uint32 rsvd2:8;

  uint32 cpc:2;
  /* CRC pad control. */	
  /*2'b00: CRC and Pad Insertion The MAC appends the cyclic redundancy check (CRC) at the end of the
    transmitted packet of length greater than or equal to 60 bytes. The MAC automatically appends padding and CRC
    to a packet with length less than 60 bytes. 
  */
   
  uint32 ld:1;    /* Last desc */
   
  uint32 fd:1;    /* First desc */   
  
  uint32 ctxt:1;
  /*Context type . Should be 0 for normal desc */  

  uint32 own:1;   /*   Own Bit When this bit is set, it indicates that the DMA owns the descriptor. */
} eth_tx_normal_desc_type;

/*------------------------------------------------------------------------------

                      Structure defining the Tx ETH Transmit Descriptor Write-Back
                     
------------------------------------------------------------------------------*/

typedef struct
{
  /* word 0 */
  uint32 ttsl;        /*  31:0 TTSL Transmit Packet Timestamp Low */

 
  /* word 1 */ 
  uint32 ttsh;      /*  31:0 TTSH Transmit Packet Timestamp High */
     
  /* word 2       */
  uint32 resvd;    

  /* word 3 */
  /*  
31   30  29 28 27:18 17   16  15 14 13 12   11 10 9  8 7:4 3  2  1  0
OWN CTXT FD LD Rsvd TTSS Rsvd ES JT FF PCE LoC NC LC EC CC ED UF DB IHE  
    */
  uint32 ihe:1;   /*    IP Header Error      */
  
  uint32 rsvd:9;   
   
  uint32 nc:1;     /*   No Carrier    */
   
  uint32 loc:1;   /* Loss of Carrier      */
   
  uint32 pce:1;   /* Payload Checksum Error     */
   
  uint32 ff:1;    /*    Packet Flushed    */
     
  uint32 jt:1;   /*    Jabber Timeout    */
   
  uint32 es:1;    /*    Error Summary   */
   
  uint32 rsvd1:1;    
   
  uint32 ttss:1;     /*          Tx Timestamp Status     */
   
  uint32 rsvd2:10;    
   
  uint32 ld:1;    /* Last desc */
   
  uint32 fd:1;    /* First desc */ 
  
  uint32 ctxt:1;    /*   This bit should be set to 'b0 for Normal descriptor. */
   
  uint32 own:1;
  /*    When this bit is set, it indicates that the DWC_ether_qos DMA owns the descriptor. The DMA
         clears this bit when it completes the packet transmission. After the write-back is complete, this
         bit is set to 'b0.  
    */

 } eth_tx_wb_desc_type;

//defines the only used index into the RX and TX state machines ( since there is only 1 RX and TX channel as of now)
#define ETH_RX_INDEX                               0
#define ETH_TX_INDEX                               0

#define ETH_IPA_TX_NORMAL_DESC_SZ                  sizeof(eth_tx_normal_desc_type) /* 16bytes */
#define ETH_IPA_TX_NORMAL_DESC_SZ_IN_EXP           4 //2^4 = 16 = sizeof(eth_tx_desc_type)
#define ETH_IPA_TX_NORMAL_DESC_RING_SZ             1024 /* no. of desc */
#define ETH_IPA_TX_WB_DESC_RING_SZ                 1024

#define ETH_IPA_MAX_NUM_DESC                       (IPA_UC_QMB_MAX_TRANSFER_SIZE >> ETH_IPA_TX_NORMAL_DESC_SZ_IN_EXP )

#define ETH_IPA_BUFF_POOL_ELEM_SZ                  4
#define ETH_IPA_BUFF_POOL_ELEM_SZ_IN_EXP           2 //2^2 = 4 
#define ETH_QMB_MAX_NUM_BUFF_POOL_ELEMENTS        (IPA_UC_QMB_MAX_TRANSFER_SIZE >> ETH_IPA_BUFF_POOL_ELEM_SZ_IN_EXP )
// (128 bytes (Max qmb size)/ 4 bytes (sz of buff ptr)

#define ETH_IPA_TX_IPA_DESC_SZ                       4 /* bytes */
#define ETH_IPA_TX_ETHR_PKT_MAX_SZ                1518 /* bytes */
#define ETH_IPA_TX_PKT_BUF_MAX_SZ                  2048 /* bytes */


#define ETH_IPA_TX_WB_DESC_SZ                  sizeof(eth_tx_wb_desc_type) /* bytes */
#define ETH_IPA_TX_WB_DESC_SZ_IN_EXP           4 //2^4 = 16 = sizeof(eth_tx_wb_desc_type)
#define ETH_IPA_MAX_NUM_TX_WB_DESC             (IPA_UC_QMB_MAX_TRANSFER_SIZE >> ETH_IPA_TX_WB_DESC_SZ_IN_EXP )

#define ETH_IPA_RX_WB_DESC_SZ                  sizeof(eth_rx_wb_desc_type) /* bytes */
#define ETH_IPA_RX_WB_DESC_SZ_IN_EXP           4 //2^4 = 16 = sizeof(eth_tx_wb_desc_type)
#define ETH_IPA_MAX_NUM_RX_WB_DESC             (IPA_UC_QMB_MAX_TRANSFER_SIZE >> ETH_IPA_RX_WB_DESC_SZ_IN_EXP )


#define ETH_IPA_NORMAL_DESC_SZ                      ETH_IPA_TX_NORMAL_DESC_SZ 
#define  ETH_IPA_NORMAL_DESC_SZ_IN_EXP              ETH_IPA_TX_NORMAL_DESC_SZ_IN_EXP


/*------------------------------------------------------------------------------
          
 ************************   Rx Descriptors Data stuctures   ****************************
                                            
------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------

                       Structure defining the Rx ETH Normal descriptor in ETH Rx path
                       
------------------------------------------------------------------------------*/

typedef struct
{
  /* word 0 */
  uint32 buff_ptr; 

  /* word 1 */ 
  uint32 rsvd_0;
    
  /* word 2       */
  uint32 rsvd_1;

  /* word 3 */
  /*
  31  30  29:26 25    24    23:0
  OWN IOC Rsvd BUF2V BUF1V  Rsvd 
  */

  uint32 rsvd_2:24;
  /* Reserved (Please write 0 to these bits). */

  uint32 buf1_valid:1;
  /* Buffer 1 is valid*/

  uint32 rsvd_3:5;
  /* Reserved (Please write 0 to these bits). */  

  uint32 ioc:1; //dont set it to 1.
  /* Interrupt Enabled on Completion
        When this bit is set, an interrupt is issued to the application when the DMA closes this
        descriptor. */
        
  uint32 own:1;    
  /* Own Bit
        When this bit is set, it indicates that the DWC_ether_qos DMA owns the descriptor. When this
        bit is reset, it indicates that the application owns the descriptor. The DMA clears this bit when
        either of the following conditions is true:
        1. The DMA completes the packet reception
        2. The buffers associated with the descriptor are full */

} eth_rx_normal_desc_type;

/*------------------------------------------------------------------------------

                      Structure defining the Rx ETH  Descriptor Write-Back
                      
------------------------------------------------------------------------------*/


/*  Figure 10-9 Receive Normal Descriptor (Write-Back Format)
      | Inner VLAN Tag[31:16]                                 |   Outer VLAN Tag[15:0] |
      =========================================================
      | OAM code, or MAC Control Opcode [31:16]   |   Extended Status                  |
      =========================================================
      | [31:16] MAC filter status| VF| [14:12] Rsvd |ARPstatus [10:11] |Header Length [9:0]  |
      =========================================================
      |own|ctxt| FD| LD|Status (27:15)                  | ES|Packet Length[14:0]       |
      =========================================================
      */

/*------------------------------------------------------------------------------
Structure defining the Rx ETH Receive Descriptor Write-Back
------------------------------------------------------------------------------*/
   
typedef struct
{
  /* Word 0 */
  uint32 ovt:16;
  /*  Outer VLAN Tag
         This field contains the Outer VLAN tag of the received packet if 
         the RS0V bit of RDES3 is set */
           
  uint32 ivt:16;    
  /* Inner VLAN Tag
        This field contains the Inner VLAN tag of the received packet if the RS0V bit of RDES3 is set.
        This is valid only when Double VLAN tag processing and VLAN tag stripping are enabled */  

  /* word 1 */
  /* 
  31:16 15 14  13 12  11:8  7     6    5   4    3    2:0
    OPC TD TSA PV PFT PMT  IPCE IPCB IPV6 IPV4 IPHE   PT
  */
     
  uint32 pt:2;    
  /*      Payload Type  */

  uint32 iphe:1;
  /*      IP Header Error  */

  uint32 ipv4:1;
  /*       IPV4 Header Present  */

  uint32 ipv6:1;
  /*       IPv6 header Present  */

  uint32 ipcb:1;
  /*       IP Checksum Bypassed  */

  uint32 ipce:1;
  /*     IP Payload Error  */

  uint32 pmt:4;
  /*       These bits are encoded to give the type of the message received:  */

  uint32 pft:1;
  /*  PTP Packet Type*/
  
  uint32 pv:1;
  /*PTP Version */

  uint32 tsa:1;
  /* Timestamp Available */
  
  uint32 td:1;
   /* Timestamp Dropped */
   
  uint32 opc:16;
  /* OAM Sub-Type Code, or MAC Control Packet opcode  */

  /*  word 2*/

  /*
   31:29   28   27  26:19 18 17   16 15   14 13:11 10    9:0
   L3L4FM L4FM L3FM MADRM HF DAF SAF OTS ITS Rsvd  ARPNR HL
  */
  uint32 rsvd_0:15;    
  uint32 ots:1;
  /*OTS - VLAN Filter Status
        When this bit is set, it indicates that the VLAN Tag of received packet passed the VLAN filter.
      */
  uint32 saf:1;
  /*
        SA Address Filter Fail
        When this bit is set, it indicates that the packet failed the SA Filter in the MAC.
      */
  uint32 daf:1;
  /*
        Destination Address Filter Fail
        When this bit is set, it indicates that the packet failed the DA Filter in the MAC.
    */
 	uint32 hf:1;
  /*
       Hash Filter Status
       When this bit is set, it indicates that the packet passed the MAC address hash filter.
        Bits[26:19] indicate the hash value.
    */
 	uint32 madrm:8;
  /*
        MAC Address Match or Hash Value
        When the HF bit is reset, this field contains the MAC address register number that matched
        the Destination address of the received packet. This field is valid only if the DAF bit is reset.
        when the HF bit is set, this field contains the hash value computed by the MAC. A packet
        passes the hash filter when the bit corresponding to the hash value is set in the hash filter
        register.
    */
 	uint32 rsvd_1:5;
 	
  /* 31   30  29 28  27   26   25  24 23  22 21 20 19 18:16 15 14:0
     OWN CTXT FD LD RS2V RS1V RS0V CE GP RWT OE RE DE   LT  ES  PL
  */
  /* word 3*/
  uint32 pkt_len:15; 
  /* 14:0 PL Packet Length*/

  uint32 es:1;
  /*        15 ES Error Summary     */
  
  uint32 lt:3;
  /*         18:16 LT Length/Type Field  */

  uint32 de:1;
  /*         Dribble Bit Error    */
  uint32 re:1;
  /*        20 RE Receive Error     */
  uint32 oe:1;
  /*        21 OE Overflow Error    */
  uint32 rwt:1;
  /*        22 RWT Receive Watchdog Timeout 	      */

  uint32 gp:1;
  /*  Giant Packet         */
    
  uint32 ce:1;
  /*  CRC Error */
    
  uint32 rs0v:1;  /*          Receive Status RDES0 Valid   */
         
  uint32 rs1v:1;  /*         Receive Status RDES1 Valid   */
   
  uint32 rs2v:1;  /*         Receive Status RDES2 Valid    */

  uint32 ld:1;  //  28 LD Last Descriptor

  uint32 fd:1;  //29 first  Descriptor

  uint32 ctxt:1;   /*        Receive Context Descriptor  When this bit is set, it indicates that the current descriptor is a context type descriptor. The
                                              DMA writes 1'b0 to this bit for normal receive descriptor    */

  uint32 own:1;  /*        Own Bit    */
}eth_rx_wb_desc_type;

#define ETH_IPA_RX_NORMAL_DESC_SZ                  sizeof(eth_rx_normal_desc_type) /* bytes */
#define ETH_IPA_RX_NORMAL_DESC_SZ_IN_EXP           4 //2^2 = 4 = sizeof(eth_rx_desc_type)
#define ETH_IPA_RX_NORMAL_DESC_RING_SZ             1024 /* no. of desc */


/*------------------------------------------------------------------------------
  Offset into the packet from where IPA has to write data. The first 20 bytes
  contain the HTT desc and 4 bytes of the frag_desc
------------------------------------------------------------------------------*/
#define ETH_IPA_TX_OFFSET_FROM_PKT_START            20 /* bytes */

#define ETH_IPA_RX_OFFSET_FROM_PKT_START            20 /* bytes */

#define ETH_IPA_INVALID 0

typedef enum
{
  ETH_IPA_TX     =   1,
  ETH_IPA_RX     =  2,
}ETH_DIR;


#define ETH_OWNED       1
#define IPA_OWNED       0

#define ETH_VALIDATE_CH_INDEX(index) (index < IPA_HW_MAX_ETH_CHANNELS)
#define ETH_RX_VALIDATE_CH_INDEX(index) (index < IPA_HW_MAX_ETH_RX_CHANNELS)
#define ETH_TX_VALIDATE_CH_INDEX(index) (index < IPA_HW_MAX_ETH_TX_CHANNELS)

#endif /* UC_FEATURE_ETH */
#endif
