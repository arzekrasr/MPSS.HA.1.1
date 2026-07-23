/*=========================================================================*//**
    *file  eth_buff_to_ipa_sm.cpp

    *brief This file implements the State machine that manages the Tx Buff pool to IPA (GSI) state machine.
.....The ring is used by 
*/
/****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2016 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_ETH
#include "ring.h"
#include "cpu_comm.h"
#include "comdef.h"
#include "eth.h"
#include "gsi.h"
#include "eth_tx_buff_to_ipa_sm.h"
#include "doorbell.h"


#define  TX_BUFF_POOL_EMPTY 1

/*------------------------------------------------------------------------------
  Structure that defines the building blocks of the State machine that manages
  the Tx Buff pool to IPA FIFO (GSI).
 
  In Tx Direction : Moves the Tx packets from IPA to Eth Host

------------------------------------------------------------------------------*/
typedef struct
{
  uint8_t                      vir_ch_id; //given by the GSI driver (vir ch idx). Used in all subsequent API to GSI drv
  tx_buff2Ipa_state_type       ring_sm_state;//state of  TX Buff pool to GSI FIFO ring state machine
  
  uint8_t                      buff_cache_rp; //Read pointer into the RE cache
  uint8_t                      buff_cache_cnt; //Count of the Tx buff pool ptrs present in local cache                               
  uint32_t 					   buff_cache[ETH_QMB_MAX_NUM_BUFF_POOL_ELEMENTS];//Cache that holds the Tx buff pool ptrs 
  ring_struct                  buff_pool;//Ring where free buffers available
  uint8_t                      ipa_to_ring_idx; //index into the IPA to ring 
  #ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsETHChInfoData_t *pDebug; //pointer to debug info
  #endif //UC_ENABLE_DEBUG_LOGGING

} tx_buff2Ipa_sm_type;


tx_buff2Ipa_sm_type       tx_buff2Ipa_sm[IPA_HW_MAX_ETH_TX_CHANNELS];

uint8_t eth_tx_buff2Ipa_get_buff_ptrs(uint8_t index);
void    eth_tx_buff2Ipa_process_buff_cache(uint8_t index);
 /*******************************************************************************
  * Function Name : eth_tx_buff2Ipa_sm_init
  *
  * Functionality :  Performs the init functionality of the Tx buff2ipa state machine
  *
  * Args          : None
  *
  *Return type    : None
  *
 *********************************************************************************/
void eth_tx_buff2Ipa_sm_init()
{
  for ( uint8_t index = 0 ; index < IPA_HW_MAX_ETH_TX_CHANNELS; index++)
  {
    eth_tx_buff2Ipa_sm_deinit_ch(index);
  }
}

/*******************************************************************************
  * Function Name : eth_tx_buff2Ipa_sm_init_ch
  *
  *Functionality    :  Initializes a TX channel and sets up the associated tx_buff2ipa sm
  *
  * Args            : Index in to the sm_array is calculated ,
                    : vir ch idx : handle to GSI
                    : Buff pool base pa : Tx Buffer pool base physical address in DDR 
                    : Number of buffers : Size of Tx Buffer pool array
                    : index into the ETH to IPA ring SM
  *
  *Return type      : Uint8_t  1 : Success
                    :          0 : Failure
  *
 *********************************************************************************/

uint8_t eth_tx_buff2Ipa_sm_init_ch(uint8 *index,
                                     uint64_t buff_pool_base_pa,
                                     uint16_t num_buffers,
                                     uint8_t  vir_ch_id,
                                     uint8_t  ipa_to_ring_idx
                                     )
{
  uint8_t  ret_val      = 1;
  uint8_t  idx          = 0;
  uint64_t ring_size    = (uint64_t)(num_buffers*ETH_IPA_BUFF_POOL_ELEM_SZ);

  /* Find a free idx to store the channel info */
  for ( idx = 0 ; idx < IPA_HW_MAX_ETH_TX_CHANNELS ;idx ++)
  {
    if ( tx_buff2Ipa_sm[idx].vir_ch_id == GSI_INVALID_VIRT_CH )
    {
      *index = idx;
       break;
    }
  }

  /* Assert if no free ch could be found */
  if ( idx == IPA_HW_MAX_ETH_TX_CHANNELS)
  {
    assert_ex(0);  
  }
  
  do
  {
    tx_buff2Ipa_sm[idx].vir_ch_id = vir_ch_id;
	tx_buff2Ipa_sm[idx].ipa_to_ring_idx = ipa_to_ring_idx;

    if (ring_init(&tx_buff2Ipa_sm[idx].buff_pool,
		          buff_pool_base_pa,
                  ring_size,
                  ETH_IPA_BUFF_POOL_ELEM_SZ_IN_EXP,
                  buff_pool_base_pa,
                  FALSE) != TRUE)
    {
      ret_val = 0 ;
      break;
    }
    tx_buff2Ipa_sm[idx].buff_cache_rp = 0;
    tx_buff2Ipa_sm[idx].buff_cache_cnt = 0;	
	//increment Ri to indicate that the buff_pool is full. Wi = 0 and Ri = 1
    ring_setRi(&tx_buff2Ipa_sm[idx].buff_pool,1);
    tx_buff2Ipa_sm[idx].ring_sm_state = Tx_BUFF_TO_IPA_STATE_INITED_DISABLED;
    if(eth_tx_buff2Ipa_get_buff_ptrs(idx) == TX_BUFF_POOL_EMPTY )
    {
      assert_ex(0);
    }		
	#ifdef UC_ENABLE_DEBUG_LOGGING
    tx_buff2Ipa_sm[idx].pDebug   = &(gIpaStats.ethStats.tx_ch_stats[idx]);
	#endif
  }while(0);
  return ret_val;
}

/*******************************************************************************
  * Function Name : eth_tx_buff2Ipa_get_buff_ptrs
  *
  * Functionality    :  Gets the Tx buff pool pointers from DDR via QMB 
                        and update state to wait for QMB notification.
                        If no buffers are avail , move to WAIT_REFILL and
                        wait for GSI notifcation from the other 2 SMs
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : Uint8_t  return 0 - if QMB was programmed to bring
                       in elements,  non-zero(TX_BUFF_POOL_EMPTY) if the
                       Tx buff pool is empty

   Ri to Wi are the free buffers in buff pool
   Wi to Ri are the buffers in GSI Fifo/ ETH Ring

 *********************************************************************************/
uint8_t eth_tx_buff2Ipa_get_buff_ptrs(uint8_t index)
{

  uint8_t num_elems = 0;

  /* get consecutive elements between Ri and Wi */
  uint8_t num_buff_elements_avail =
                 (uint8_t)ring_getNumConsecutivePendElem(&tx_buff2Ipa_sm[index].buff_pool);

  num_elems = MIN ( ETH_QMB_MAX_NUM_BUFF_POOL_ELEMENTS , num_buff_elements_avail);

  if (num_elems == 0 )
  {
    tx_buff2Ipa_sm[index].ring_sm_state = Tx_BUFF_TO_IPA_STATE_RUN_WAIT_REFILL;
    return TX_BUFF_POOL_EMPTY ; //No more free tx buff ptrs available;
  } 	
  /*------------------------------------------------------------------------
  Program QMB to bring in the Buff pool elements
  ------------------------------------------------------------------------*/
  QmbNotifParams_t qmb_param = {ETH_TX_BUFF_TO_IPA, index};
    
  QMB_SendTransfer(ring_getRp(&tx_buff2Ipa_sm[index].buff_pool),
                   (uint32_t)(&tx_buff2Ipa_sm[index].buff_cache),
                   num_elems*ETH_IPA_BUFF_POOL_ELEM_SZ,
                   QMB_OPERATION_READ,
                   qmb_param);
  
  tx_buff2Ipa_sm[index].ring_sm_state = Tx_BUFF_TO_IPA_STATE_RUN_WAIT_QMB;
  /* Update cache cnt in anticipation */
  tx_buff2Ipa_sm[index].buff_cache_cnt = num_elems;  

  return 0;
}
/*******************************************************************************
  *
  * Function Name : eth_tx_buff2Ipa_handle_qmb
  *
  * Functionality    :  Handles notification that QMB of buff pool elements is
  *                     complete. Pend_elems keeps track of how many elements 
  *                     were being read. Advance Ri by the same amount.
                        prepare IPA desc  submit it to the (IPA) PRODUCER fifo
  *
  * Args             : Index in to the Tx buff 2 IPA sm_array,
  *
  * Return type      : None
  *
 *********************************************************************************/
void eth_tx_buff2Ipa_handle_qmb(uint8_t index)
{
  if ( tx_buff2Ipa_sm[index].ring_sm_state != Tx_BUFF_TO_IPA_STATE_RUN_WAIT_QMB)
  {
    assert_ex(0);
  }

  /*--------------------------------------------------------------------------
      Advance the read pointer in the ring as we have successfully brought these 
      these Tx buff pool pointers to local cache
    --------------------------------------------------------------------------*/
  ring_advanceRi(&tx_buff2Ipa_sm[index].buff_pool,tx_buff2Ipa_sm[index].buff_cache_cnt);

  tx_buff2Ipa_sm[index].ring_sm_state = Tx_BUFF_TO_IPA_STATE_RUN;

  eth_tx_buff2Ipa_process_buff_cache(index);
}

/*******************************************************************************
  *
  * Function Name : eth_tx_buff2Ipa_process_buff_cache
  *
  * Functionality    :  Prepare IPA desc from buff pool cache and submit it to IPA 
                        PRODUCER pipe( if buff pool cache is not empty)
                        If the buff pool cache still has elements after all GSI spots
                        are filled, move to WAIT_REFILL state (and new GSI avail notif
                        to continue processing)

                        If buff cache cnt becomes zero in this process or was
                        already zero to begin with - try to bring buff pool entries
                        to the cache.
                        if this attempt is successful - move to WAIT_QMB 
                        if the buff pool is empty - move to WAIT_REFILL 
                        
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
 *********************************************************************************/
void eth_tx_buff2Ipa_process_buff_cache(uint8_t index)
{
  uint8_t num_gsi_desc_avail = 
                 GSI_ChannelGetNumAvailableDescriptors(tx_buff2Ipa_sm[index].vir_ch_id);

  /*--------------------------------------------------------------------------
    Compute the number of REs that can be translated to GSI descriptors. This
    is the minimum of the two values.
  --------------------------------------------------------------------------*/
  uint8_t num_re_to_translate = MIN(num_gsi_desc_avail, tx_buff2Ipa_sm[index].buff_cache_cnt);

  //Initialize the local read pointer into the RE cache
  uint8_t cache_rp = tx_buff2Ipa_sm[index].buff_cache_rp;

  for(int loop_index = 0; loop_index < num_re_to_translate; loop_index++) 
  {
    /*------------------------------------------------------------------------
      Translate the Ring element into GSI descriptor.
      Since this is a producer pipe, no descriptor flags are set.             
                                                                                                                                                                                                  .
    ------------------------------------------------------------------------*/
    GSI_ChannelQueueTransfer(tx_buff2Ipa_sm[index].vir_ch_id,
                            	(uint16_t)(ETH_IPA_TX_PKT_BUF_MAX_SZ),
                            	(tx_buff2Ipa_sm[index].buff_cache[cache_rp]),
                            	(uint8_t)GSI_DESC_FLAG_NONE);


    //Increment the read pointer to the RE cache
    cache_rp++;

    /*--------------------------------------------------------------------------
     Subtract the num_re_to_translate from the re_cache_count
    --------------------------------------------------------------------------*/
    tx_buff2Ipa_sm[index].buff_cache_cnt--; 
  } //loop to queue descriptors

 //Indicate to GSI via IPA_GSI_TOP_EE_n_GSI_CH_k_DOORBELL that it has new
 //elements queued to it
  if(num_re_to_translate > 0) 
  {
    GSI_Channel_TriggerDoorbell(tx_buff2Ipa_sm[index].vir_ch_id);
  }

 /*--------------------------------------------------------------------------
    Check if we still have more RE in cache. If yes, then we should move to
    a state where we wait for GSI to become available
  --------------------------------------------------------------------------*/
  if(tx_buff2Ipa_sm[index].buff_cache_cnt > 0)
  {
    /*------------------------------------------------------------------------
      Store the read pointer in the tx_buff2Ipa_sm. When gsi becomes available,
      we have to start processing buff ptrs from this index in the BUFF pool cache
    ------------------------------------------------------------------------*/

    tx_buff2Ipa_sm[index].buff_cache_rp = cache_rp;

    /*------------------------------------------------------------------------
      We have free buff elements in cache but are unable to move them to GSI pipe.
      Move the  TX SM to a state where it is waiting for space to become
      available in the descriptor FIFO.
      Update the state indicating we are waiting for one of the conditions to happen;
             1. Free buff available in Tx buff pool ( Tx ETH to Tx Buff Pool --> buff avail)
             2. GSI to avail , free buffs can be submitted to GSI FIFO . RIght now gsi full ( Tx GSI to ETH --- > GSI AVAIL)
          ------------------------------------------------------------------------*/

    tx_buff2Ipa_sm[index].ring_sm_state = Tx_BUFF_TO_IPA_STATE_RUN_WAIT_REFILL;
  } //re_cache_count > 0
  else
  {
    /*------------------------------------------------------------------------
      Reset the re_cache_rp in the state machine as it will be used as the
      read pointer when new free buff ptrs are brought into cache
    ------------------------------------------------------------------------*/
    tx_buff2Ipa_sm[index].buff_cache_rp = 0;

    /*------------------------------------------------------------------------
      Bring in more free buff ptrs into cache and move to state WAIT_QMB.
      If no free buffers are available, move to state WAIT_REFILL and 
      wait for the Tx ring to buff SM to send a notification    

    ------------------------------------------------------------------------*/
    (void) eth_tx_buff2Ipa_get_buff_ptrs(index);


  } // re_cache_count = 0

}
/*******************************************************************************
  *
  * Function Name : eth_tx_buff2Ipa_sm_deinit_ch
  *
  * Functionality    :  Resets the tx_buff2IPA sm for a given Tx channel
  *
  * Args             : Index in to the sm_array,
  * Return type      : None
 *********************************************************************************/
void      eth_tx_buff2Ipa_sm_deinit_ch(uint8_t index)
{
  MemClear((uint32_t)&tx_buff2Ipa_sm[index],sizeof(tx_buff2Ipa_sm_type));
  tx_buff2Ipa_sm[index].vir_ch_id       = GSI_INVALID_VIRT_CH;
  #ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsETHChInfoData_t* pDebug  = &(gIpaStats.ethStats.tx_ch_stats[index]);
  MemClear((uint32_t)pDebug, sizeof(IpaHwStatsETHChInfoData_t));
  #endif //UC_ENABLE_DEBUG_LOGGING    
}

/*******************************************************************************
  *
  * Function Name : eth_tx_buff2Ipa_smhandle_gsi_avail_notif
  *
  * Functionality    :  Handle GSI avail notif in state -WAIT_FOR_REFILL 
  *                     from either ( GSI indicating it has avail space or
  *                     ETH ring indicating some buffers have been made available)
  *
  * Args             : Index in to the sm_array
  * Return type      : None 
  *
 *********************************************************************************/
void eth_tx_buff2Ipa_smhandle_gsi_avail_notif(uint8_t index)
{
  if(!ETH_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    assert_ex(0);
  }
  if (tx_buff2Ipa_sm[index].ring_sm_state == Tx_BUFF_TO_IPA_STATE_UNINITIALIZED)
  {
    return ;
  }
  #ifdef UC_ENABLE_DEBUG_LOGGING
  //Log the GSI pipe state
  GSI_LogFifoState(tx_buff2Ipa_sm[index].vir_ch_id, 
                  					 &(tx_buff2Ipa_sm[index].pDebug->gsi_stats));


  #endif //UC_ENABLE_DEBUG_LOGGING


  if(tx_buff2Ipa_sm[index].ring_sm_state == Tx_BUFF_TO_IPA_STATE_RUN_WAIT_REFILL)
  {
    /*--------------------------------------------------------------------------
      If we are in WAIT_FOR_REFILL state, it indicates that we have some REs in
      cache already or we are waiting for ETH ring to have free buffers available
    --------------------------------------------------------------------------*/
    eth_tx_buff2Ipa_process_buff_cache(index);
  }
} /* eth_tx_buff2Ipa_smhandle_gsi_avail_notif */

/*******************************************************************************
  *
  * Function Name : eth_tx_buff2Ipa_advanceWp
  *
  * Functionality    :  Advance Write index of the buffer pool in DDR by the  
  *                     amount in "elemcount"
  *
  * Args             : Index in to the sm_array
  *                    Elemcount- no of elements that have been freed by ETH
  * Return type      : None 
  *
 *********************************************************************************/

void  eth_tx_buff2Ipa_advanceWp(uint8_t index,uint8_t elemCount)
{
  ring_advanceWi( &tx_buff2Ipa_sm[index].buff_pool,elemCount);  
}
 /*******************************************************************************
   *
   * Function Name : eth_tx_buff2Ipa_get_state
   *
   * Functionality	  :  Returns current state of the tx_buff2IPA SM
   *
   * Args			  : Index in to the sm_array
   * Return type	  : tx_buff2Ipa_state_type
   *
  *********************************************************************************/

 tx_buff2Ipa_state_type  eth_tx_buff2Ipa_get_state(uint8_t index)
 {
   return tx_buff2Ipa_sm[index].ring_sm_state;  
 }

 #endif