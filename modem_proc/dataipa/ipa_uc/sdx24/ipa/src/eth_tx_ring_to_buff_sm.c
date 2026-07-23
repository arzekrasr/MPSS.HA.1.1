/*=========================================================================*//**
    @file  eth_tx_ring_to_buff_sm.cpp

    @brief This file implements the State machine that manages the Tx RING completion 
               descriptors closed by ETH and moves them to TX buff pool
*/
/****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2016 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_ETH

#include "comdef.h"
#include "ipa_hw_interface_eth.h"
#include "cpu_comm.h"
#include "ring.h"

#include "eth.h"
#include "eth_ipa_to_eth_ring_sm.h"
#include "eth_tx_buff_to_ipa_sm.h"
#include "eth_tx_ring_to_buff_sm.h"

/*   Structure that defines the TX eth ring to Buff pool State machine   */
typedef struct
{
  eth_tx_wb_desc_type                  re_cache[ETH_IPA_MAX_NUM_TX_WB_DESC];
                                        //Cache that holds the ring elements from Tx comp ring    
  eth_tx_ring_to_buff_sm_state_type    tx_comp_ring_state;
                                        //state of ETH TX Ring to Buff Pool state machine
  uint8_t                              re_cache_count;  
										//Count of the ring elements present in cache
  uint8_t                              ipa_to_ring_idx; 
										//index into the ETH to IPA SM
  #ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsETHChInfoData_t            *pDebug; //pointer to debug info
  #endif //UC_ENABLE_DEBUG_LOGGING
  uint32_t                              error_pkts;
  uint32_t                              num_unexpected_db;
} eth_tx_ring_to_buff_sm;

static eth_tx_ring_to_buff_sm           eth_tx_ring_to_buff[IPA_HW_MAX_ETH_TX_CHANNELS];

 /*******************************************************************************
  * Function Name : eth_tx_ring_get_num_re_to_read
  *
  * Functionality : Gets the number of REs that can be brought to cache from DDR
  *
  * Args          : Index in to the sm_array,
  *
  * Return type   : Number of consecutive REs that can be read
  *
*********************************************************************************/

uint8_t eth_tx_ring_get_num_re_to_read(uint8_t index)
{
  uint8_t ret_val = 0;
  /*----------------------------------------------------------------------------
      Get the number of ring elements that can be brought in.
  ----------------------------------------------------------------------------*/
  ret_val = (uint8_t) eth_ipa_to_ring_get_NumConsecPendElem( eth_tx_ring_to_buff[index].ipa_to_ring_idx);
 
  return ret_val;
} //eth_tx_ring_get_num_re_to_read

 /*******************************************************************************
  * Function Name : eth_tx_ring_sm_get_ring_elements_to_cache
  *
  * Functionality   :  Get ETH ring elements into the cache. If there are 
  *                    elements to bring in to cache, move to state WAIT_QMB
  *                    If none, go back to state WAIT_ETH_INT
  *
  * Args            : Index in to the sm_array,
  *
  * Return type     : None
  *
*********************************************************************************/
void eth_tx_ring_sm_get_ring_elements_to_cache(uint8_t index)
{

  /*--------------------------------------------------------------------------
    Get the number of ring elements that can be brought in. Update it in the
    State machine
  --------------------------------------------------------------------------*/
  uint8_t re_cache_count = eth_tx_ring_get_num_re_to_read(index);
  
  eth_tx_ring_to_buff[index].re_cache_count = MIN(re_cache_count, 
  	                                              ETH_IPA_MAX_NUM_TX_WB_DESC) ;
  
  if(eth_tx_ring_to_buff[index].re_cache_count != 0) 
  {
    /*------------------------------------------------------------------------
      Program QMB to bring in the Tx Ring elements
    ------------------------------------------------------------------------*/
    QmbNotifParams_t qmb_param = {ETH_TX_RING_TO_BUFF, index};
  
    QMB_SendTransfer(eth_ipa_to_ring_get_rp(eth_tx_ring_to_buff[index].ipa_to_ring_idx),
                     (uint32_t)(&eth_tx_ring_to_buff[index].re_cache),
                     re_cache_count*ETH_IPA_TX_WB_DESC_SZ,
                     QMB_OPERATION_READ,
                     qmb_param);
    eth_tx_ring_to_buff[index].tx_comp_ring_state = ETH_TX_RING_STATE_RUN_WAIT_QMB;	
  }
  else
  {
    /*------------------------------------------------------------------------
      There are no more items in the Ring to be moved to GSI. Move the channel
      to state Waiting for DB
    ------------------------------------------------------------------------*/
    eth_tx_ring_to_buff[index].tx_comp_ring_state = ETH_TX_RING_STATE_RUN_WAIT_ETH_INT;
    
  }
 
} //eth_tx_ring_sm_get_ring_elements_to_cache

 /*******************************************************************************
  * Function Name : eth_tx_ring_to_buff_sm_process_int
  *
  * Functionality    :  Processes the interrupt from ETH and reads the REs to cache
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
*********************************************************************************/
void eth_tx_ring_to_buff_sm_process_int(uint8_t index)
{
  /* Hardcoded index to 0. no need to validate
  if(!ETH_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }
  */

  if (eth_tx_ring_to_buff[index].tx_comp_ring_state == ETH_TX_RING_STATE_UNINITIALIZED)
  {
    return ;
  }

  #ifdef UC_ENABLE_DEBUG_LOGGING
  //Log the Tx Completion ring state 
  eth_ipa_to_eth_ring_logRingState(eth_tx_ring_to_buff[index].ipa_to_ring_idx);  
  eth_tx_ring_to_buff[index].pDebug->num_db++;
  #endif //UC_ENABLE_DEBUG_LOGGING

  /* read status register*/  
  //eth_ipa_to_ring_read_stats_reg(eth_tx_ring_to_buff[index].ipa_to_ring_idx);

  if(eth_tx_ring_to_buff[index].tx_comp_ring_state == ETH_TX_RING_STATE_RUN_WAIT_ETH_INT) 
  {
    eth_tx_ring_sm_get_ring_elements_to_cache(index);
  }
  else
  {
	  /*------------------------------------------------------------------------
		Ignore DB and record the number of times this happened.
		We can get this if a DB notification was pushed in just after we
		processed suspend and moved to Suspended state
	  ------------------------------------------------------------------------*/
	  eth_tx_ring_to_buff[index].num_unexpected_db++;

  }

} /* eth_tx_ring_to_buff_process_doorbell */

 /*******************************************************************************
  * Function Name : eth_tx_ring_to_buff_process_re_cache
  *
  * Functionality    :  Processes the Tx ring elements fetched to cache .
  *                   If some are IPA owned, advance Ring Rp by that amount and 
  *                   buff pool Wp by the same amount. Notify IPA-ring SM about the
  *                   freed up pool if it is in state WAIT_FOR_REFILL.
  *                   If all elements brought to cache were IPA owned , check if more
  *                   can be read and move to state WAIT_QMB if required.
  *                   otherwise, clear the cache cnt (remaining ones are ETH owned)
  *                   and move to state WAIT_ETH_INT
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
 *********************************************************************************/
void eth_tx_ring_to_buff_process_re_cache (uint8_t index)
{
  uint8_t loop_index = 0;
  uint8_t re_cache_cnt=0;
  
  re_cache_cnt = eth_tx_ring_to_buff[index].re_cache_count;

  // Loop through each Cache element until it reaches one that is
  // ETH owned or till the end of the loop is reached
  for ( loop_index = 0;loop_index < re_cache_cnt ; loop_index++)
  {
    if ( eth_tx_ring_to_buff[index].re_cache[loop_index].own != IPA_OWNED )
    {
      break;
    } 
    else
    {
      if(eth_tx_ring_to_buff[index].re_cache[loop_index].es == 1)
      {
        eth_tx_ring_to_buff[index].error_pkts++;//read the error stats if present
      }
    }
  }
  //the value of loop_index would indicate the number of buffers freed by the ETH
  //Advance the Ri by that amount
  eth_ipa_to_ring_advanceRp(eth_tx_ring_to_buff[index].ipa_to_ring_idx,loop_index);
  eth_tx_buff2Ipa_advanceWp(index,loop_index);

  // if txbuff2ipa SM is waiting for refill, send a notification
  if ( loop_index !=0 &&
  	   Tx_BUFF_TO_IPA_STATE_RUN_WAIT_REFILL== eth_tx_buff2Ipa_get_state(index))
  {
    notif_t newNotif = {ETH_TX_BUFF_TO_IPA, 
                        ETH_GSI_AVAIL,
                        index,0};
    NOTIF_Push(newNotif, TRUE);
  }


  if ( loop_index == re_cache_cnt)
  {
    /* Bring in more completed Tx wb desc in to local cache , in case 
	more are IPA OWNED and can be submitted back to GSI .
	if there are no more ring elements that can be brought to cache
	the sm will move to state WAIT_ETH_INT 
	*/
    eth_tx_ring_sm_get_ring_elements_to_cache(index); 
  }
  else 
  {
    // Clear the cache count, so that those elements can be read again
    eth_tx_ring_to_buff[index].re_cache_count = 0;
    /*--------------------------------------------------------------------------
     No more tx ring elements closed in TX WB DESC. Wait for doorbell from ETH Tx Ring
    --------------------------------------------------------------------------*/
    eth_tx_ring_to_buff[index].tx_comp_ring_state = ETH_TX_RING_STATE_RUN_WAIT_ETH_INT;
  }
}

 /*******************************************************************************
  * Function Name : eth_tx_ring_to_buff_handle_qmb
  *
  * Functionality    :  Handles notification that Tx ring elements are read to the
  *                     cache.
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
 *********************************************************************************/
void eth_tx_ring_to_buff_handle_qmb(uint8_t index)
{
  if(!ETH_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    assert_ex(0);
  }

  if(eth_tx_ring_to_buff[index].tx_comp_ring_state == ETH_TX_RING_STATE_RUN_WAIT_QMB)
  {
    /*--------------------------------------------------------------------------
      Process the ring elements in cache. This function bring in more RE if
      needed.
      It also transitions the State machine to the appropriate state after
      processing the RE in the ring / cache
    --------------------------------------------------------------------------*/
    eth_tx_ring_to_buff_process_re_cache(index);
  }

}


 /*******************************************************************************
  * Function Name : eth_tx_ring_to_buff_sm_init
  *
  * Functionality    :  Performs the init functionality of the Tx Ring to buff state machine
  *
  * Args             : Index in to the sm_array
  *
  * Return type      : None

 *********************************************************************************/

void    eth_tx_ring_to_buff_sm_init(uint8_t index,
                                                    uint8_t ipa2ringidx)
{
  MemClear((uint32_t)&eth_tx_ring_to_buff[index],sizeof(eth_tx_ring_to_buff_sm));
  eth_tx_ring_to_buff[index].tx_comp_ring_state = ETH_TX_RING_STATE_RUN_WAIT_ETH_INT;
  eth_tx_ring_to_buff[index].ipa_to_ring_idx = ipa2ringidx;
  #ifdef UC_ENABLE_DEBUG_LOGGING
  eth_tx_ring_to_buff[index].pDebug = &(gIpaStats.ethStats.tx_ch_stats[index]);
  #endif
  
}
 /*******************************************************************************
  * Function Name : eth_tx_ring_to_buff_sm_deinit_ch
  *
  * Functionality    :  Performs the de-init functionality of the Tx Ring to buff state machine
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
 *********************************************************************************/

void eth_tx_ring_to_buff_sm_deinit_ch(uint8_t index)
{
  eth_tx_ring_to_buff[index].tx_comp_ring_state = ETH_TX_RING_STATE_UNINITIALIZED;
}
#endif
