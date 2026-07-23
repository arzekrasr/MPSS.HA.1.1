/*=========================================================================*//**
    @file  eth_ring2Ipa_sm.cpp

    @brief This file implements the State machine that manages the GSI to eth Ring state machine.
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
#include "gsi.h"
#include "ring.h"
#include "doorbell.h"
#include "cpu_comm.h"
#include "comdef.h"
#include "eth.h"
#include "eth_rx_ring_to_ipa_sm.h"
#include "eth_ipa_to_eth_ring_sm.h"
#include "offload_cpu_comm.h"

/*------------------------------------------------------------------------------
  Structure that defines the building blocks of the State machine that manages
  the Tx and Rx 's GSI FIFO to ETH Ring.
 
  In Tx Direction : Moves the Tx packets from IPA to Eth Host
  In Rx Direction : Moves the Free desc pointing to free buffers from Rx buff pool 
                            to Eth Host Rx Ring.
------------------------------------------------------------------------------*/
typedef struct
{
  uint8_t                              vir_ch_id;
  eth_rx_ring2Ipa_sm_state_type        ring_sm_state; 
  uint8_t                              ipa_to_ring_idx; 
  /* Index of this Rx channel into the ipa_eth array ( IPA to ring SM) */

  //Buff Pool related entries
  uint8_t                              buff_pool_cnt; 
  /* No of buff pool elements in cache. Valid only when in state WAIT_GSI or WAIT_ETH_INT */
  uint8_t                              buff_pool_cache_index;
  /* Index into the buffer pool cache from where the next buff pool entry should be taken */
  uint32_t                             buff_pool_cache[ETH_QMB_MAX_NUM_BUFF_POOL_ELEMENTS];
  uint32_t                             buff_pool_base_pa; /* Buffer Pool base physical address */
  uint8_t                              buff_pool_size; /* size of the Buff pool in DDR */
  uint8_t                              buff_pool_cp_index; 
  /* current pointer index into the DDR buff pool - indicating the point from where the next entry should be read */

  uint8_t                              re_cache_cnt;
  uint8_t                              re_cache_index;
  eth_rx_wb_desc_type                  re_cache[ETH_IPA_MAX_NUM_RX_WB_DESC];

  uint8_t                              outstanding_qmb;  
  uint8_t                              num_unexpected_int;  
  #ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsETHChInfoData_t            *pDebug; //pointer to debug info
  #endif //UC_ENABLE_DEBUG_LOGGING

}eth_rx_ring2Ipa_sm_type;


static eth_rx_ring2Ipa_sm_type     rx_ring2ipa_sm[IPA_HW_MAX_ETH_RX_CHANNELS];

/*------------------------------------------------------------------------------
  Macro to test if we are in a running state
------------------------------------------------------------------------------*/
#define ETH_RX_SM_RUNNING_STATE_MASK 0x10

#define ETH_RX_SM_IS_RUNNING_STATE(state) (state & ETH_RX_SM_RUNNING_STATE_MASK)

 /*******************************************************************************
  * Function Name    : eth_rx_ring2Ipa_sm_init
  *
  * Functionality    :  Performs the init functionality of the Ring to IPA state machine
  *
  * Args             : None
  *
  *Return type       : None
  *
 *********************************************************************************/
void eth_rx_ring2Ipa_sm_init()
{
  for ( uint8 index = 0 ; index < IPA_HW_MAX_ETH_RX_CHANNELS; index++)
  {
    eth_rx_ring2Ipa_sm_deinit_ch(index);
  }
}

/*******************************************************************************
  * Function Name : eth_rx_ring2Ipa_sm_init_ch
  * Functionality :  Performs the init functionality of the Rx Ring to IPA state machine
  * Args          : Index in to the sm_array (return this value after calculatin),
  *               : Buff pool base pa : Rx Buffer pool base physical address in DDR 
  *               : Number of buffers : Size of Rx Buffer pool array
  *               : vir_ch_id : Handle to GSI
  *               : ipa_to_ring_idx : index into the SM for ipa_to_ring for this channel  
  * Return type      : Uint8_t  0 : Success
  *                         :   1 : Failure
 *********************************************************************************/
uint8_t eth_rx_ring2Ipa_sm_init_ch ( uint8_t   *index,
                                       uint64_t   buff_pool_base_pa,
                                       uint16_t   num_buffers,
                                       uint8_t    vir_ch_id,
                                       uint8_t    ipa_to_ring_idx
                                     )
{
   uint8_t    ret_val = 1;
   uint8_t    idx=0;
   
   for (  idx = 0; idx < IPA_HW_MAX_ETH_RX_CHANNELS; idx++)
   {
     if (rx_ring2ipa_sm[idx].vir_ch_id== GSI_INVALID_VIRT_CH)
     {
       *index = idx;
       break;
     }
   }

   MemClear((uint32_t)&rx_ring2ipa_sm[idx], sizeof(eth_rx_ring2Ipa_sm_type) );

   rx_ring2ipa_sm[idx].vir_ch_id= vir_ch_id;
   rx_ring2ipa_sm[idx].ring_sm_state=ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_ETH_INT;
   rx_ring2ipa_sm[idx].buff_pool_base_pa = buff_pool_base_pa ;
   rx_ring2ipa_sm[idx].buff_pool_cp_index = 0;
   rx_ring2ipa_sm[idx].buff_pool_size  = num_buffers;
   rx_ring2ipa_sm[idx].ipa_to_ring_idx = ipa_to_ring_idx;
   rx_ring2ipa_sm[idx].pDebug   = &(gIpaStats.ethStats.rx_ch_stats[idx]);

   for ( idx = 0 ; idx < ETH_QMB_MAX_NUM_BUFF_POOL_ELEMENTS ; idx++)
   {
     rx_ring2ipa_sm[*index].buff_pool_cache[idx] = 0xFF;
   }

   return ret_val ;
}
/*******************************************************************************
  * Function Name : eth_rx_ring2Ipa_advance_buff_pool_cp
  * Functionality :  Advance Buffer pool current pointer
  * Args          : Index in to the sm_array,
  *               : Count of number of buffer pool elements read 
  * Return type      : None
 *********************************************************************************/
void  eth_rx_ring2Ipa_advance_buff_pool_cp(uint8_t index,uint16_t cnt )
{
  rx_ring2ipa_sm[index].buff_pool_cp_index = 
                  (rx_ring2ipa_sm[index].buff_pool_cp_index + cnt)
                           %rx_ring2ipa_sm[index].buff_pool_size;
}

/*******************************************************************************
  * Function Name    : eth_rx_ring_to_ipa_sm_deinit_ch
  * Functionality    :  Performs the de-init functionality of the Ring to IPA state machine
  * Args             : Index in to the sm_array,
  * Return type      : None
 *********************************************************************************/
void      eth_rx_ring2Ipa_sm_deinit_ch(uint8_t index)
{
  rx_ring2ipa_sm[index].vir_ch_id = GSI_INVALID_VIRT_CH;
  #ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsETHChInfoData_t*  pDebug = &(gIpaStats.ethStats.rx_ch_stats[index]);
  MemClear((uint32_t)pDebug, sizeof(IpaHwStatsETHChInfoData_t));
  #endif //UC_ENABLE_DEBUG_LOGGING  
}

/*******************************************************************************
  * Function Name : eth_rx_ring2Ipa_get_curr_state
  * Functionality :  Gets current state of Rx Ring to IPA state machine
  * Args          : Index in to the sm_array,
  * Return type   : eth_rx_ring2Ipa_sm_state_type  
 *********************************************************************************/
eth_rx_ring2Ipa_sm_state_type eth_rx_ring2Ipa_get_curr_state(uint8_t index)
{
  if ( index >= IPA_HW_MAX_ETH_RX_CHANNELS)
  {
    assert_ex(0);
    return ETH_RX_RING_TO_IPA_STATE_INVALID;
  }
  else
  {
    return  rx_ring2ipa_sm[index].ring_sm_state; 
  }
}
/*******************************************************************************
  * Function Name : eth_rx_get_num_re_to_read
  *
  * Functionality : Returns the number of Rx Eth ring elements that can be brought in to
  *                 local cache.
  * Args          : Index in to the sm_array,
  *  
  * Return type   : Uint8_t  0 : Success
  *               :          1 : Failure
  *  
 *********************************************************************************/
uint8_t eth_rx_ring2Ipa_get_num_re_to_read(uint8_t index)
{
  uint8_t ret_val = 0;
  ret_val = eth_ipa_to_ring_get_NumConsecPendElem(rx_ring2ipa_sm[index].ipa_to_ring_idx);
  return ret_val;
} //eth_rx_ring2Ipa_get_num_re_to_read

/*******************************************************************************
  * Function Name    :  eth_rx_ring2Ipa_get_RE_and_BuffPool_to_cache
  *
  * Functionality    : Gets the Ring elements of ETH Rx Ring and Rx buff pool ptrs
  *                    in to local cache.
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
 *********************************************************************************/

void  eth_rx_ring2Ipa_get_RE_and_BuffPool_to_cache(uint8_t index)
{

  if(rx_ring2ipa_sm[index].re_cache_cnt == 0)
  {  
    /*--------------------------------------------------------------------------
     Get the number of ring elements that can be brought in. Update it in the
     State machine. For a desc size of 16 bytes, this is a max of 8.
    --------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].re_cache_cnt = MIN(eth_rx_ring2Ipa_get_num_re_to_read(index),
                                             ETH_IPA_MAX_NUM_RX_WB_DESC);
  
    if(rx_ring2ipa_sm[index].re_cache_cnt != 0) 
    {
      /*------------------------------------------------------------------------
        Program QMB to bring in the Ring elements
       ------------------------------------------------------------------------*/
      QmbNotifParams_t qmb_param = {ETH_RX_RING_TO_IPA, index};
      QMB_SendTransfer(eth_ipa_to_ring_get_rp(rx_ring2ipa_sm[index].ipa_to_ring_idx),
                        (uint32_t)(&rx_ring2ipa_sm[index].re_cache),
                        rx_ring2ipa_sm[index].re_cache_cnt*ETH_IPA_RX_WB_DESC_SZ,
                        QMB_OPERATION_READ,
                        qmb_param);
      
      rx_ring2ipa_sm[index].outstanding_qmb++;  
    }        
  }  	

  //Get buff pool elements to cache
  if( rx_ring2ipa_sm[index].buff_pool_cnt == 0 )
  {
    /*--------------------------------------------------------------------------
      Get the number of buff pool elements that can be brought in from Rx buff pool
      Update it in the state machine. Max of 32
    --------------------------------------------------------------------------*/
  
    rx_ring2ipa_sm[index].buff_pool_cnt = MIN ( ETH_QMB_MAX_NUM_BUFF_POOL_ELEMENTS, //32
                                                (rx_ring2ipa_sm[index].buff_pool_size - 
                                                 rx_ring2ipa_sm[index].buff_pool_cp_index));

   if ( rx_ring2ipa_sm[index].buff_pool_cnt != 0)
   {
    /*------------------------------------------------------------------------
      Program QMB to bring in the Ring elements
    ------------------------------------------------------------------------*/     
      QmbNotifParams_t qmb_param = {ETH_RX_BUFF_POOL, index};
      QMB_SendTransfer( (rx_ring2ipa_sm[index].buff_pool_base_pa+
                        (rx_ring2ipa_sm[index].buff_pool_cp_index*ETH_IPA_BUFF_POOL_ELEM_SZ)),
                      (uint32_t)(&rx_ring2ipa_sm[index].buff_pool_cache),
                      rx_ring2ipa_sm[index].buff_pool_cnt*ETH_IPA_BUFF_POOL_ELEM_SZ,
                      QMB_OPERATION_READ,
                      qmb_param);
      rx_ring2ipa_sm[index].outstanding_qmb++;
  	  /* Advance the buff pool current pointer */
  	  eth_rx_ring2Ipa_advance_buff_pool_cp(index,rx_ring2ipa_sm[index].buff_pool_cnt);
    }
    else
    {
      assert_ex(0);
    }
  }

  /* transition the state machine - wait for qmb or wait for db state */
  if (rx_ring2ipa_sm[index].outstanding_qmb)
  {
      /*--------------------------------------------------------------------------
        Successfully programmed QMB to bring in elements
        Update the state to indicate that we're waiting for QMB transfer to
        complete
      --------------------------------------------------------------------------*/
      rx_ring2ipa_sm[index].ring_sm_state = ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_QMB;
  }
  else
  { 
    /*------------------------------------------------------------------------
      There are no more items in the Ring to be moved to IPA (GSI). Move the channel
      to state Waiting for ETH INT
     ------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].ring_sm_state  = ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_ETH_INT;       
  }

} //ETH_rx_sm_get_ring_elements_to_cache

/*******************************************************************************
  * Function Name : eth_rx_ring2Ipa_process_int
  * Functionality :  Processes interrupt rung by ETH when it has Rx data to be processed
  * Args          : Index in to the sm_array,
  * Return type   : None
 *********************************************************************************/
void eth_rx_ring2Ipa_process_int(uint8_t index)
{
/*
  if(!ETH_RX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }
  */

  if (rx_ring2ipa_sm[index].ring_sm_state == ETH_RX_RING_TO_IPA_STATE_UNINITIALIZED)
  {
    return;
  }

  /* Read the status register -EMAC_DMA_DEBUG_STATUS0 */
  //eth_ipa_to_ring_read_stats_reg(rx_ring2ipa_sm[index].ipa_to_ring_idx);

  #ifdef UC_ENABLE_DEBUG_LOGGING
  rx_ring2ipa_sm[index].pDebug->num_db++;
  #endif //UC_ENABLE_DEBUG_LOGGING 
  
  if(rx_ring2ipa_sm[index].ring_sm_state == ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_ETH_INT) 
  {
     eth_rx_ring2Ipa_get_RE_and_BuffPool_to_cache(index);
  }
  else
  {
    rx_ring2ipa_sm[index].num_unexpected_int++;
  }    
 
}

/*******************************************************************************
  * Function Name    : eth_rx_ring2Ipa_process_re_cache
  *
  * Functionality    : Moves Re cache elements into the GSI transfer ring
  *                    in to local cache.
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
 *********************************************************************************/
void eth_rx_ring2Ipa_process_re_cache(uint8_t index)
{
  uint32_t num_re_translated = 0;

  /*----------------------------------------------------------------------------
    Get the number of GSI descriptors available  
  ----------------------------------------------------------------------------*/
  uint8_t num_desc_avail = 
       GSI_ChannelGetNumAvailableDescriptors(rx_ring2ipa_sm[index].vir_ch_id);


  //Initialize the local read pointer into the RE cache
  uint8_t re_cache_index  = rx_ring2ipa_sm[index].re_cache_index;
  uint8_t buff_pool_index = rx_ring2ipa_sm[index].buff_pool_cache_index;

  while( (rx_ring2ipa_sm[index].re_cache[re_cache_index].own == IPA_OWNED)&&
          (num_desc_avail > 0) &&
          (rx_ring2ipa_sm[index].re_cache_cnt > 0) &&
          (rx_ring2ipa_sm[index].buff_pool_cnt > 0)
       )
  {
    /*------------------------------------------------------------------------
        Translate the Ring element into GSI descriptor.
    ------------------------------------------------------------------------*/
    GSI_ChannelQueueTransfer( rx_ring2ipa_sm[index].vir_ch_id,
                              rx_ring2ipa_sm[index].re_cache[re_cache_index].pkt_len,
                              rx_ring2ipa_sm[index].buff_pool_cache[buff_pool_index],
                              (uint8_t)GSI_DESC_FLAG_EOT); 


    //Increment the read pointer to the RE cache
    re_cache_index++;

    //Increment the Buff pool cache index
    buff_pool_index++;

    /*------------------------------------------------------------------------
    Decrement the re_cache_count
    ------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].re_cache_cnt--;
    /*------------------------------------------------------------------------
    Decrement the buff pool cache count
    ------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].buff_pool_cnt--;
  
    /*------------------------------------------------------------------------
      Increment the number of RE translated in this call to this function
    ------------------------------------------------------------------------*/
    num_re_translated++;
    num_desc_avail--;
  } //loop to queue descriptors

  /*----------------------------------------------------------------------------
    Trigger GSI doorbell 
  ----------------------------------------------------------------------------*/
  if(num_re_translated)
  {
    GSI_Channel_TriggerDoorbell(rx_ring2ipa_sm[index].vir_ch_id);

    /*--------------------------------------------------------------------------
      Advance the read pointer in the ring as we have pushed the RE to GSI.
    --------------------------------------------------------------------------*/
    eth_ipa_to_ring_advanceRp(rx_ring2ipa_sm[index].ipa_to_ring_idx,num_re_translated);
  }

  #ifdef UC_ENABLE_DEBUG_LOGGING
  //Log the GSI FIFO state
  GSI_LogFifoState(rx_ring2ipa_sm[index].vir_ch_id, 
                   &(rx_ring2ipa_sm[index].pDebug->gsi_stats));

  //Log the Rx Indication ring state
  eth_ipa_to_eth_ring_logRingState(rx_ring2ipa_sm[index].ipa_to_ring_idx);
  #endif ///UC_ENABLE_DEBUG_LOGGING

  if (rx_ring2ipa_sm[index].buff_pool_cnt > 0)
  {
    /*------------------------------------------------------------------------
      When GSI becomes available, we have to start processing Buff pointers 
      from this index in the Buff pool cache
    ------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].buff_pool_cache_index = buff_pool_index;
  }
  else
  {
    /*------------------------------------------------------------------------
      Reset the buff_pool_cache_index in the state machine as it will be used as the
      read pointer in buff pool cache when new REs are brought into cache
    ------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].buff_pool_cache_index = 0;
  }
  /*--------------------------------------------------------------------------
    Check if we still have more RE in cache. If yes, then we should move to
    a state where we wait for GSI to become available
  --------------------------------------------------------------------------*/
  if(rx_ring2ipa_sm[index].re_cache_cnt > 0)
  {
    /*------------------------------------------------------------------------
      When GSI becomes available, start processing RE from this index in the 
      RE cache. We have ring elements in cache but are unable to move them to 
      GSI pipe.
    ------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].re_cache_index = re_cache_index;

  } //re_cache_count > 0
  else
  {
    /*------------------------------------------------------------------------
      Reset the re_cache_rp in the state machine as it will be used as the
      read pointer when new REs are brought into cache
    ------------------------------------------------------------------------*/
    rx_ring2ipa_sm[index].re_cache_index = 0;

  }

  /* If either re cache or buff pool cache is empty, read them
  */
  if ( (rx_ring2ipa_sm[index].re_cache_cnt  == 0) ||
       (rx_ring2ipa_sm[index].buff_pool_cnt == 0)
      )
  {
    /*------------------------------------------------------------------------
      Bring in more Rx buff pool pointers and/or Rx ring elements into cache     
    ------------------------------------------------------------------------*/
     eth_rx_ring2Ipa_get_RE_and_BuffPool_to_cache(index);

  } // re_cache_count = 0 || buff pool cnt == 0 
  else if (num_desc_avail > 0)
  {
    /* If this is the case, IPA has free space (num desc avail > 0) and 
    ** both Re cache and buff pool cache contain elements. The only reason
    ** for not submitting them is that the OWN bit indicates that there are 
    ** no IPA owned RE's remaining. So clear the current Re cache and
    ** wait for ETH INT to indicate that new IPA OWNED RE's should be read from 
    ** DDR */

    rx_ring2ipa_sm[index].ring_sm_state = ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_ETH_INT;
    rx_ring2ipa_sm[index].re_cache_cnt    = 0;
    rx_ring2ipa_sm[index].re_cache_index = 0;

  }
  else
  {
    /* GSI FIFO FULL  wait for GSI avail notif from IPA TO ETH */
    rx_ring2ipa_sm[index].ring_sm_state = ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_GSI;
  }
}
/*******************************************************************************
  * Function Name : eth_rx_ring2Ipa_process_qmb_completion
  * Functionality :  Performs indication that QMB of Ring or buff pool is complete
  *                 If all outstanding QMBs are complete ,start processing REs
  * Args          : Index in to the sm_array,
  * Return type   : None
 *********************************************************************************/
void eth_rx_ring2Ipa_process_qmb_completion(uint8_t index)
{
  if(!ETH_RX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    assert_ex(0);
  }

  if (rx_ring2ipa_sm[index].ring_sm_state == ETH_RX_RING_TO_IPA_STATE_UNINITIALIZED)
  {
    return;
  }
  
  if (rx_ring2ipa_sm[index].ring_sm_state   != ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_QMB ) 
  {  
	assert_ex(0);
  }
  
  rx_ring2ipa_sm[index].outstanding_qmb--;

  /*--------------------------------------------------------------------------
  Process the ring elements in cache. This function bring in more RE if
  needed.
  It also transitions the State machine to the appropriate state after
  processing the RE in the ring / cache
  --------------------------------------------------------------------------*/
  if (rx_ring2ipa_sm[index].outstanding_qmb == 0)
  {
    eth_rx_ring2Ipa_process_re_cache(index);
  }


}

/*******************************************************************************
  * Function Name : eth_rx_ring2Ipa_process_GSI_avail
  * Functionality : SM is in this state - RUN_WAIT_GSI if it has REs in cache and 
  *                 Buff pool elements in cache, but is unable to send to GSI 
  *                 since GSI has no empty space. When IPA to ring SM gets a 
  *                 notification that GSI has free space it will trigger the 
  *                 ETH GSI avail notification to this SM and this API get invoked
  *                 It processes the Re cache and submits GSI descriptors to GSI
  * Args          : Index in to the sm_array,
  * Return type   : None
 *********************************************************************************/
void eth_rx_ring2Ipa_process_gsi_avail(uint8_t index)
{
  if(!ETH_RX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    assert_ex(0);
  }

  if(rx_ring2ipa_sm[index].ring_sm_state == ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_GSI)
  {
    /*--------------------------------------------------------------------------
      If we are in WAIT_FOR_GSI state, it indicates that we have some REs in
      cache already
    --------------------------------------------------------------------------*/
    eth_rx_ring2Ipa_process_re_cache(index);
  }


}
#endif // UC_FEATURE_ETH