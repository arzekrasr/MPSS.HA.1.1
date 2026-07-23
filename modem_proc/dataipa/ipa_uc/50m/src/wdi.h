
/*=========================================================================*//**
    @file  wdi.h

    @brief WDI specific internal definitions
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef WDI_H_
#define WDI_H_

#include "global_defs.h"
#include "ipa_hw_interface_i.h"

#define WDI_TX_VALIDATE_CH_INDEX(index) (index < IPA_HW_MAX_WDI_TX_CHANNELS)
#define WDI_RX_VALIDATE_CH_INDEX(index) (index < IPA_HW_MAX_WDI_RX_CHANNELS)

//Needed only for RING_MAX_QMB_TRANSFER_SIZE. consider moving
#include "ring.h"

#define WDI_CONVERT_TX_MBOX_TO_CHANNEL(mbox_num) \
        ((MBOX_MAX_REG_PER_GROUP * IPA_HW_WDI_MBOX_GROUP) + mbox_num \
                                               - IPA_HW_WDI_TX_MBOX_START_INDEX)

#define WDI_CONVERT_RX_MBOX_TO_CHANNEL(mbox_num) \
        ((MBOX_MAX_REG_PER_GROUP * IPA_HW_WDI_MBOX_GROUP) + mbox_num \
                                               - IPA_HW_WDI_RX_MBOX_START_INDEX)

/*==============================================================================
  Tx Packet pool related definitions
==============================================================================*/
#define WDI_IPA_TX_PKT_POOL_SZ                      1023 /* packets */

/*------------------------------------------------------------------------------
  Offset into the packet from where IPA has to write data. The first 20 bytes
  contain the HTT desc and 4 bytes of the frag_desc
------------------------------------------------------------------------------*/
#define WDI_IPA_TX_OFFSET_FROM_PKT_START            20 /* bytes */
#define WDI_CE_LEN                                  60 /* bytes */


/*------------------------------------------------------------------------------
  Structure defining the FRAG descriptor in WDI Tx path
------------------------------------------------------------------------------*/
typedef struct
{
    /* word 0 */
    uint32_t frag_buf_ptr; 

    /* word 1 */ //WDI_IPA_TX_OFFSET_FROM_PKT_START points to frag len
    uint32_t frag_len:   16;
    uint32_t reserved:   16;

    /* word 2 */
    uint32_t fixed_val_zero; 
} wdi_ipa_tx_frag_desc_t;

/*------------------------------------------------------------------------------
  Structure defining the IPA descriptor in WDI Tx path
------------------------------------------------------------------------------*/
typedef struct
{
    /* word 0 */
    uint32_t  vdev_id:      8;
    uint32_t reserved:     24;
} wdi_ipa_tx_ipa_desc_t;

/*------------------------------------------------------------------------------
  Define the sizes of the HTT, FRAG and IPA descriptors
  Define the sizes of ethernet packet and max TX buf size
------------------------------------------------------------------------------*/
#define WDI_IPA_TX_HTT_DESC_SZ                      16 /* bytes */
#define WDI_IPA_TX_FRAG_DESC_SZ                     12 /* bytes */
//#define WDI_IPA_TX_FRAG_DESC_SZ      sizeof(wdi_ipa_tx_frag_desc_t)
//#define WDI_IPA_TX_IPA_DESC_SZ       sizeof(wdi_ipa_tx_ipa_desc_t)
#define WDI_IPA_TX_IPA_DESC_SZ                       4 /* bytes */
#define WDI_IPA_TX_ETHR_PKT_MAX_SZ                1518 /* bytes */
#define WDI_IPA_TX_PKT_BUF_MAX_SZ                 2048 /* bytes */

/*------------------------------------------------------------------------------
  Defines the strucure of the Tx Packet buffer
------------------------------------------------------------------------------*/
typedef struct
{
    uint8_t                htt_desc[WDI_IPA_TX_HTT_DESC_SZ];
    wdi_ipa_tx_frag_desc_t frag_desc;
    wdi_ipa_tx_ipa_desc_t  ipa_desc;
    uint8_t                ethr_pkt[WDI_IPA_TX_ETHR_PKT_MAX_SZ];
} wdi_ipa_tx_pkt_buf_t;

#define WDI_IP_TX_PKT_BUF_SZ sizeof(wdi_ipa_tx_pkt_buf_t)

/*
#if (sizeof(wdi_ipa_tx_pkt_buf_t) > WDI_IPA_TX_PKT_BUF_MAX_SZ)
#error "Pkt buffer size exceeding max allowed size"
#endif

#if (sizeof(wdi_ipa_tx_frag_desc_t) > 12)
#error
#endif

#if (sizeof(wdi_ipa_tx_ipa_desc_t) > 4)
#error
#endif 
*/ 
/*==============================================================================
  Tx Copy Engine (CE) Ring related definitions
==============================================================================*/
/**
 * @brief WDI_IPA_TX_CE_DESC 
 *
 *     |31            24|23            16|15             8|7              0|
 *     |----------------+----------------+----------------+----------------|
 *     |                              src ptr                              |
 *     |-------------------------------------------------------------------|
 *     |           meta data         |S|G|             src buf len         |
 *     |-------------------------------------------------------------------|
 *
 * Header fields:
 * Header fields:
 *   - SRC_PTR 
 *     Bits 31:0
 *     Purpose: Specify pointer to the starting of Pacet Buf 
 *   - SRC_BUF_LEN
 *     Bits 15:0          
 *     Purpose: Specify number of bytes to be copied by Copy Engine 
 *   - G
 *     Bits 16          
 *     Purpose: Enable gather of multiple CE descriptors to one destination
 *        Always 0 (disable) for WDI_IPA data path
 *   - S
 *     Bits 17
 *     Purpose: Enable byte swap for endian conversation.
 *         Always 0 (disable) for WDI_IPA data path.
 *     META_DATA
 *     Bits 31:18
 *     Purpose: unused  
 */    

/*------------------------------------------------------------------------------
  Defines the structure of the Copy Engine Source Ring element
------------------------------------------------------------------------------*/
typedef struct
{
    /* word 0 */
    uint32_t src_ptr;
    
    /* word 1 */ 
    uint32_t src_buf_len:   16;
    uint32_t g:             1;
    uint32_t s:             1;
    uint32_t meta_data:     14;
} wdi_ipa_tx_ce_desc_t;

//#define WDI_IPA_TX_CE_RING_DESC_SZ                 sizeof(wdi_tx_comp_re_type) /* bytes */
#define WDI_IPA_TX_CE_RING_DESC_SZ                 8 /* bytes */
#define WDI_IPA_TX_CE_RING_DESC_SZ_IN_EXP          3 //2^3 = 8
#define WDI_IPA_TX_CE_RING_RE_CACHE_MAX_SIZE       (IPA_UC_QMB_MAX_TRANSFER_SIZE >> WDI_IPA_TX_CE_RING_DESC_SZ_IN_EXP)
#define WDI_IPA_TX_CE_RING_INVALID_NUM_RE_TO_CACHE (WDI_IPA_CE_RING_RE_CACHE_MAX_SIZE + 1)
#define WDI_IPA_TX_CE_RING_SZ                      1024 /* no. of desc */

/*
#if (WDI_IPA_TX_CE_RING_DESC_SZ > 8)
#error
#endif 
*/ 
/*==============================================================================
  Tx Completion Ring related definitions
==============================================================================*/
/*------------------------------------------------------------------------------
  Strucure defining the TX Completion ring element
------------------------------------------------------------------------------*/
typedef struct
{
  uint32_t pkt_buf_addr;
} wdi_tx_comp_re_type;

#define WDI_IPA_TX_COMP_DESC_SZ                  sizeof(wdi_tx_comp_re_type) /* bytes */
#define WDI_IPA_TX_COMP_DESC_SZ_IN_EXP           2 //2^2 = 4 = sizeof(wdi_tx_comp_re_type)
#define WDI_IPA_TX_COMP_RE_CACHE_MAX_SIZE        (IPA_UC_QMB_MAX_TRANSFER_SIZE >> WDI_IPA_TX_COMP_DESC_SZ_IN_EXP)
#define WDI_IPA_TX_COMP_INVALID_NUM_RE_TO_CACHE  (WDI_IPA_TX_COMP_RE_CACHE_MAX_SIZE + 1)
#define WDI_IPA_TX_COMP_RING_SZ                  1024 /* no. of desc */


/*
  Sanity checks
*/

#if (WDI_IPA_TX_CE_RING_SZ <= WDI_IPA_TX_PKT_POOL_SZ)
#error "Tx path pkt pool bigger than CE ring size. Could overflow ring"
#endif
 
#if (WDI_IPA_TX_COMP_RING_SZ <= WDI_IPA_TX_PKT_POOL_SZ)
#error "Tx path pkt pool bigger than Tx comp ring size. Could overflow ring"
#endif 

/*==============================================================================
  Rx Path Ring related definitions
==============================================================================*/
/*------------------------------------------------------------------------------
  Strucure defining the Rx path ring element
------------------------------------------------------------------------------*/
/**
 * @brief WDI_IPA RX_IND_DESC 
 *
 *     |31            24|23            16|15             8|7              0|
 *     |----------------+----------------+----------------+----------------|
 *     |                             Packet Ptr                            |
 *     |-------------------------------------------------------------------|
 *     |    Reserved    |    vdev id     |            Packet Length        |
 *     |-------------------------------------------------------------------|
 *
 * Header fields:
 * Header fields:
 *   - PKT_PTR 
 *     Bits 31:0
 *     Purpose: Specify pointer to starting of Ethernet Packet
 *   - PKT_LENGTH 
 *     Bits 15:0
 *     Purpose: Specify length Ethernet Packet
 *   - VDEV_ID
 *     Bits 23:16
 *     Purpose: Specify the VDEV ID corrsponding the the packet
 */    
typedef struct 
{
  /* Word 0 */
  uint32_t pkt_ptr;

  /* Word 1 */
  uint32_t pkt_len:16;
  uint32_t vdev_id:8;
  uint32_t fw_desc:8;

}wdi_rx_re_type;

typedef struct 
{
  uint32_t num_WDI_TX_SET_UP;
  uint32_t num_WDI_RX_SET_UP;
  uint32_t num_WDI_RX_EXT_CFG;
  uint32_t num_WDI_CH_ENABLE;
  uint32_t num_WDI_CH_DISABLE;
  uint32_t num_WDI_CH_SUSPEND;
  uint32_t num_WDI_CH_RESUME;
  uint32_t num_WDI_TEAR_DOWN;
  uint32_t num_DISABLE_RET_CODE_FAILURES;
}wdi_dbg_counters_t;

#define WDI_IPA_RX_RING_DESC_SZ                  sizeof(wdi_rx_re_type) /* bytes */
#define WDI_IPA_RX_RING_DESC_SZ_IN_EXP           3 //2^3 = 8 = sizeof(wdi_rx_re_type)
#define WDI_IPA_RX_RING_RE_CACHE_MAX_SIZE        (IPA_UC_QMB_MAX_TRANSFER_SIZE >> WDI_IPA_RX_RING_DESC_SZ_IN_EXP)
#define WDI_IPA_RX_RING_INVALID_NUM_RE_TO_CACHE  (WDI_IPA_RX_RING_RE_CACHE_MAX_SIZE + 1)
#define WDI_IPA_RX_RING_SZ                       512 /* no. of desc */
#endif /* WDI_H_ */
