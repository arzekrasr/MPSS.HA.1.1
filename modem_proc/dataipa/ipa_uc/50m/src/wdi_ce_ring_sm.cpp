/*=========================================================================*//**
    @file  wdi_ce_ring_sm.cpp

    @brief This file implements the State machine that manages the Copy engine
           Ring. The Copy Engine ring is used by the WLAN FW to transmit data
           over the WLAN inerface towards WLAN stations
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_WDI

#include "ring.h"
#include "cpu_comm.h"
#include "comdef.h"
#include "ipa_if.h"
#include "bam.h"
#include "wdi.h"
#include "wdi_tx_sm.h"
#include "gsi.h"

/*------------------------------------------------------------------------------
  Macro to test if we are in a running state
------------------------------------------------------------------------------*/
#define WDI_CE_RING_SM_RUNNING_STATE_MASK 0x10

#define WDI_CE_RING_SM_IS_RUNNING_STATE(state) \
                                     (state & WDI_CE_RING_SM_RUNNING_STATE_MASK)

/*------------------------------------------------------------------------------
  Enumeration for the different states of WDI_TX_COMP_RING_SM
------------------------------------------------------------------------------*/
typedef enum{
  WDI_TX_CE_RING_STATE_UNINITIALIZED   = 0x0,
  WDI_TX_CE_RING_STATE_INITED_DISABLED = 0x1,
  WDI_TX_CE_RING_STATE_ENABLED_SUSPEND = 0x2,
  WDI_TX_CE_RING_STATE_ERROR           = 0x4,

  //Running states have bit 5 set to 1
  WDI_TX_CE_RING_STATE_RUN_WAIT_BAM    = 0x12,
  WDI_TX_CE_RING_STATE_RUN_WAIT_QMB    = 0x13,
  
  WDI_TX_CE_RING_STATE_INVALID         = 0x20
} wdi_tx_ce_ring_state_type;

/*------------------------------------------------------------------------------
  Structure that defines the building blocks of the State machine that manages
  the Copy Engine Ring.
 
  IPA WDI FW is the producer of data for the WLAN FW in Tx path. We advance the
  Write pointer of this ring.
------------------------------------------------------------------------------*/
typedef struct
{
  uint8_t                   bam_pipe_num;
  uint8_t                   bam_pipe_hdl;
  wdi_tx_ce_ring_state_type ce_ring_sm_state;
  uint8_t                   re_cache_count;
  wdi_ipa_tx_ce_desc_t      re_cache[WDI_IPA_TX_CE_RING_RE_CACHE_MAX_SIZE];
  uint32_t                  copy_engine_doorbell;
  uint32_t                  copy_engine_doorbell_value;
#ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsWDITxInfoData_t *pDebug; //pointer to debug info
#endif //UC_ENABLE_DEBUG_LOGGING
  ring                      copy_engine_ring;
  uint8_t                   suspend_requested;
  uint8_t                   recycle_mode;
  uint32_t                  num_dropped_pkts;
  uint32_t                  num_dropped_desc;
} wdi_ce_ring_sm_type;

/*------------------------------------------------------------------------------
  This global holds information about the CE ring for each Tx channel.
  The CE ring State machine array and the WDI TX state machine array have a one
  to one mapping (meaning, the State maching in an index in this array is bound
  to the state machine in the same index in the WDI TX State machine array)
------------------------------------------------------------------------------*/
//#ifdef UC_FEATURE_POWER_COLLAPSE
//PRAGMA_PLACE_DATA_IN_PCDATA
//#endif
static wdi_ce_ring_sm_type wdi_ce_ring_sm[IPA_HW_MAX_WDI_TX_CHANNELS];
//static uint32 wdi_ce_ring_db_read_value = 0xCAFECAFE;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
uint8_t wdi_ce_ring_sm_init_ch(uint8_t index, uint8_t bam_pipe_num)
{
  const IpaHwWdiTxSetUpCmdData_t *tx_params_ptr = 
                           (IpaHwWdiTxSetUpCmdData_t*)(&gCpuCommDb.lastCmdData);


  //Need these to ensure that an lvalue is passed to the init function
  uint64_t ce_ring_base_pa = tx_params_ptr->ce_ring_base_pa;
  uint64_t ce_ring_size    = tx_params_ptr->ce_ring_size;

  if((ce_ring_base_pa % WDI_IPA_TX_CE_RING_DESC_SZ > 0) ||
     (ce_ring_size    % WDI_IPA_TX_CE_RING_DESC_SZ > 0)    )
  {
    /*--------------------------------------------------------------------------
      Address is not naturally aligned to ring element size or the ring size is
      not an integral multiple of number of elements.
    --------------------------------------------------------------------------*/
    return IPA_HW_2_CPU_WDI_CE_RING_PARAMS_UNALIGNED;
  }

  /*---------------------------------------------------------------------------- 
    Ensure that the num_tx_buffers specified in the set up message is less than
    the Completion Ring size by atleast 1
  ----------------------------------------------------------------------------*/
  if(tx_params_ptr->num_tx_buffers >= 
                            (uint16_t)(ce_ring_size/WDI_IPA_TX_CE_RING_DESC_SZ))
  {
    return (uint8_t)IPA_HW_2_CPU_WDI_CE_RING_OVERRUN_POSSIBILITY;
  }

  /* The parameters about the CE ring are present in the CPU COMM DB */
  
  wdi_ce_ring_sm[index].copy_engine_doorbell = (IPA_WRAPPER_MSK > tx_params_ptr->ce_ring_doorbell_pa) ?
                                               (IPA_WRAPPER_MSK  | tx_params_ptr->ce_ring_doorbell_pa):
                                               (tx_params_ptr->ce_ring_doorbell_pa);


  wdi_ce_ring_sm[index].bam_pipe_num = bam_pipe_num;

  //Initialize the CE ring. The read pointer and the write pointer are set to the 
  //ring base address
  if (wdi_ce_ring_sm[index].copy_engine_ring.init(ce_ring_base_pa,
                                                  ce_ring_size,
                                                  WDI_IPA_TX_CE_RING_DESC_SZ_IN_EXP,
                                                  ce_ring_base_pa,
                                                  FALSE) != TRUE)
  {
    return (uint8_t)IPA_HW_2_CPU_WDI_CE_RING_SET_UP_FAILURE;
  }


  /*----------------------------------------------------------------------------
    Set the CE ring state as Waiting for BAM
  ----------------------------------------------------------------------------*/
  wdi_ce_ring_sm[index].ce_ring_sm_state = WDI_TX_CE_RING_STATE_INITED_DISABLED;

  return (uint8_t)IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

} /* wdi_ce_ring_sm_init */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_ce_ring_sm_enable_ch(uint8_t index)
{
  //Set the state of the CE ring state machine
  wdi_ce_ring_sm[index].ce_ring_sm_state = WDI_TX_CE_RING_STATE_ENABLED_SUSPEND;

} /* wdi_ce_ring_sm_enable_ch */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_ce_ring_sm_disable_ch(uint8_t index)
{
  //Set the state of the CE ring state machine
  wdi_ce_ring_sm[index].ce_ring_sm_state = WDI_TX_CE_RING_STATE_INITED_DISABLED;

} /* wdi_ce_ring_sm_disable_ch */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
boolean wdi_ce_ring_sm_suspend_ch(uint8_t index)
{
  boolean ret_val = FALSE;

  if(WDI_CE_RING_SM_IS_RUNNING_STATE(wdi_ce_ring_sm[index].ce_ring_sm_state))
  {
    if(wdi_ce_ring_sm[index].ce_ring_sm_state == 
                                              WDI_TX_CE_RING_STATE_RUN_WAIT_BAM)
    {
      //Set the CE ring state to suspended
      wdi_ce_ring_sm[index].ce_ring_sm_state = 
                                           WDI_TX_CE_RING_STATE_ENABLED_SUSPEND;

      //Indicate suspend operation is complete.
      wdi_tx_sm_suspend_complete(index,IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS);
    }
    else
    {
      //Mark that suspend has been requested. After all CE ring writes are 
      //complete, transition to suspended state
      wdi_ce_ring_sm[index].suspend_requested = TRUE;
    }

    ret_val = TRUE;
  }
  return ret_val;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_ce_ring_sm_resume_ch(uint8_t index)
{
  //Set the state of the CE ring state machine to RUNNING
  wdi_ce_ring_sm[index].ce_ring_sm_state = WDI_TX_CE_RING_STATE_RUN_WAIT_BAM;

  /*----------------------------------------------------------------------------
    Check if we have unprocessed BAM notifiation - We should not have any
    since Apps driver will ask HWP to suspend only after allowing EOT coal
    timer to expire
   
    NEW_CTL_PLANE:TODO
  ----------------------------------------------------------------------------*/
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_ce_ring_sm_deinit_ch(uint8_t index)
{
  //Restore the fields of the State machine at the index to boot-up values
  wdi_ce_ring_sm[index].bam_pipe_num = GSI_INVALID_VIRT_CH;
  wdi_ce_ring_sm[index].bam_pipe_hdl = GSI_INVALID_VIRT_CH;
  wdi_ce_ring_sm[index].ce_ring_sm_state = WDI_TX_CE_RING_STATE_UNINITIALIZED;
  wdi_ce_ring_sm[index].re_cache_count = 0;
  wdi_ce_ring_sm[index].copy_engine_doorbell = NULL;
  wdi_ce_ring_sm[index].copy_engine_doorbell_value = 0xDEADBEEF;
#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_ce_ring_sm[index].pDebug = &(gIpaStats.wdiStats.tx_ch_stats[index]);

  //Set the doorbell value to a cookie. All other fields of the stats are reset
  //already in wdi_tx_smi_deinit_ch
  wdi_ce_ring_sm[index].pDebug->copy_engine_doorbell_value = 
                               wdi_ce_ring_sm[index].copy_engine_doorbell_value;
#endif //UC_ENABLE_DEBUG_LOGGING
  wdi_ce_ring_sm[index].suspend_requested = 0;
} //wdi_ce_ring_sm_deinit_ch

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_ce_ring_sm_init(void)
{
  uint8_t index;

  //Set the fields of each State machine to boot-up values
  for(index = 0; index < IPA_HW_MAX_WDI_TX_CHANNELS; index++) 
  {
    wdi_ce_ring_sm_deinit_ch(index);
  }
} //wdi_ce_ring_sm_deinit

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_ce_ring_sm_process_bam_desc(uint8_t index)
{
  /*----------------------------------------------------------------------------
    Prepare the CE ring elements in cache
    Get the number of descriptors closed by IPA
   
    Assumption is that each descriptor closed by IPA needs to be written to a
    CE ring element
  ----------------------------------------------------------------------------*/
  uint32_t total_desc = 
         GSI_ChannelGetNumPendingDescriptors(wdi_ce_ring_sm[index].bam_pipe_hdl);

  /*----------------------------------------------------------------------------
    Get number of elements that can be written into the ring.
  ----------------------------------------------------------------------------*/
  uint32_t num_re_to_write = 
         wdi_ce_ring_sm[index].copy_engine_ring.getNumConsecutiveWritableElem();

  /*----------------------------------------------------------------------------
    Compute the number of descriptors that can be processed in one shot. In the
    worst case we will process 16 descriptors assuming size of CE ring as 8 byte
   
    There should be no shortage of CE ring elements since num_ce_ring elements
    is always one greater than num pkt buffers
  ----------------------------------------------------------------------------*/
  uint32_t num_desc = 0;

  uint8_t re_cache_index = 0;

  IPAIF_Desc_t* pBamDesc;

  while ((total_desc >0) && (re_cache_index == 0))
  {
    num_desc = MIN(total_desc, num_re_to_write);

    while(num_desc > 0)
    {
      //Get Bam desc.
      pBamDesc = GSI_ChannelGetNextCompletionInfo(wdi_ce_ring_sm[index].bam_pipe_hdl);
    
      if((pBamDesc->flags != IPAIF_DESC_FLAG_EOT))
      {
        wdi_ce_ring_sm[index].recycle_mode = TRUE;      
      }

      if ( wdi_ce_ring_sm[index].recycle_mode == TRUE) 
      {
        GSI_ChannelQueueTransfer(wdi_ce_ring_sm[index].bam_pipe_hdl,
            (uint16_t)(WDI_IPA_TX_PKT_BUF_MAX_SZ - 
            WDI_IPA_TX_OFFSET_FROM_PKT_START),
            pBamDesc->ptr,
            (uint8_t)IPAIF_DESC_FLAG_EOT);
        GSI_Channel_TriggerDoorbell(wdi_ce_ring_sm[index].bam_pipe_hdl);

        wdi_ce_ring_sm[index].num_dropped_desc++;
      }
      else
      {

        /*--------------------------------------------------------------------------
        Copy the buffer pointer into the CE Ring element. Subtract the offset to
        reach the HTT header
        Also ensure that the copy length is set as 60 bytes for the copy engine
        --------------------------------------------------------------------------*/
        wdi_ce_ring_sm[index].re_cache[re_cache_index].src_ptr = 
                               pBamDesc->ptr - WDI_IPA_TX_OFFSET_FROM_PKT_START;
        wdi_ce_ring_sm[index].re_cache[re_cache_index].src_buf_len = 
                                                           (uint16_t)WDI_CE_LEN;

        //Increment the re_cache_index
        re_cache_index++;
      }

      if((pBamDesc->flags == IPAIF_DESC_FLAG_EOT) && (wdi_ce_ring_sm[index].recycle_mode == TRUE) )
      {
        wdi_ce_ring_sm[index].recycle_mode = FALSE;
        wdi_ce_ring_sm[index].num_dropped_pkts++;
      }

      //Decrement the num_desc to process
      num_desc--;
      total_desc--;
    }
  }

  if(re_cache_index > 0)
  {

#ifdef UC_ENABLE_DEBUG_LOGGING
    //Increment the cumulative number of descriptors processed
    wdi_ce_ring_sm[index].pDebug->num_pkts_processed += re_cache_index;
#endif //UC_ENABLE_DEBUG_LOGGING

    QmbNotifParams_t qmb_param = {WDI_CE_RING_SM, 
                                  index};
    /*--------------------------------------------------------------------------
      We have made CE ring elements in the cache. We should initiate a QMB
      transaction
    --------------------------------------------------------------------------*/
    QMB_SendTransfer(wdi_ce_ring_sm[index].copy_engine_ring.getWp(),
                     (uint32_t)(&(wdi_ce_ring_sm[index].re_cache)),
                     re_cache_index*WDI_IPA_TX_CE_RING_DESC_SZ,
                     QMB_OPERATION_WRITE,
                     qmb_param
                     );

    /*--------------------------------------------------------------------------
      Store the number of elements that were written to external mem
      This is needed when the QMB transaction completes. We use this to advance
      the write pointer
    --------------------------------------------------------------------------*/
    wdi_ce_ring_sm[index].re_cache_count = re_cache_index;

    /*--------------------------------------------------------------------------
      Move the CE ring state machine to WAIT_FOR_QMB
    --------------------------------------------------------------------------*/
    wdi_ce_ring_sm[index].ce_ring_sm_state = WDI_TX_CE_RING_STATE_RUN_WAIT_QMB;

    /*--------------------------------------------------------------------------
      Send a notification to WDI_TX_SM indicating Bam descriptors being available
    --------------------------------------------------------------------------*/
    notif newNotif = {WDI_TX_SM, 
                      WDI_BAM_AVAIL,
                      index,0};

    NOTIF_Push(newNotif, TRUE);
  }
  else
  {
    /*--------------------------------------------------------------------------
      There were no CE Ring elements that were formed in cache. Move back to
      waiting for BAM interrupt state or to suspend state if suspend was
      requested
    --------------------------------------------------------------------------*/
    if(wdi_ce_ring_sm[index].suspend_requested == TRUE)
    {
      //Clear the flag that is used to track the pending suspend request
      wdi_ce_ring_sm[index].suspend_requested = FALSE;

      //Move the state of the CE ring to suspended
      wdi_ce_ring_sm[index].ce_ring_sm_state = 
                                           WDI_TX_CE_RING_STATE_ENABLED_SUSPEND;

      //Indicate suspend operation is complete.
      wdi_tx_sm_suspend_complete(index,IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS);
    }
    else
    {
      wdi_ce_ring_sm[index].ce_ring_sm_state = 
                                              WDI_TX_CE_RING_STATE_RUN_WAIT_BAM;
    }
  }

} //wdi_ce_ring_sm_process_bam_desc
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_ce_ring_sm_handle_bam_int(uint8_t index)
{
  if(!WDI_TX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_ce_ring_sm[index].pDebug->num_bam_int_handled++;
#endif // UC_ENABLE_DEBUG_LOGGING

  /*----------------------------------------------------------------------------
    The BAM interrupt can arrive at any time. Ensure that we are getting this
    interrupt only in valid states  
    However, we should not handle the BAM interupt that comes when we are waiting
    for QMB to finish writing the CE ring elements from cache to the actual ring
   
    Should the BAM interrupt happen while we are in WAITING_FOR_QMB, ignore the
    notification as we will anyway come into this function after receiving QMB
    completion.
  ----------------------------------------------------------------------------*/
  if(wdi_ce_ring_sm[index].ce_ring_sm_state == WDI_TX_CE_RING_STATE_RUN_WAIT_BAM)
  {
#ifdef UC_ENABLE_DEBUG_LOGGING
    wdi_ce_ring_sm[index].pDebug->num_bam_int_handled_while_wait_for_bam++;
#endif // UC_ENABLE_DEBUG_LOGGING

    //Process the BAM descriptors
    wdi_ce_ring_sm_process_bam_desc(index);
  }
#ifdef TURN_ON_IN_ELESSAR
  if(!WDI_CE_RING_SM_IS_RUNNING_STATE(wdi_ce_ring_sm[index].ce_ring_sm_state))
  {

#ifdef UC_ENABLE_DEBUG_LOGGING
    wdi_ce_ring_sm[index].pDebug->num_bam_int_in_non_runnning_state++;
#endif //UC_ENABLE_DEBUG_LOGGING

    //Here is where a wake up indication needs to be posted. Ideally this should
    //not happen since IPA apps driver is expected to wait for EOT coal timer to
    //expire before asking the uC to suspend the TX channel.
  }
#endif //TURN_ON_IN_ELESSAR
} //wdi_ce_ring_sm_handle_bam_int

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_ce_ring_store_bam_handle(uint8_t index, uint8_t bam_pipe_hdl)
{
  wdi_ce_ring_sm[index].bam_pipe_hdl = bam_pipe_hdl;
} //wdi_ce_ring_store_bam_handle

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_ce_ring_sm_handle_qmb_int(uint8_t index)
{
  if(!WDI_TX_VALIDATE_CH_INDEX(index) ||
     wdi_ce_ring_sm[index].ce_ring_sm_state == WDI_TX_CE_RING_STATE_RUN_WAIT_BAM)
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_ce_ring_sm[index].pDebug->num_qmb_int_handled++;
#endif //UC_ENABLE_DEBUG_LOGGING

  /*----------------------------------------------------------------------------
    Hanle this only if we are in WDI_TX_CE_RING_STATE_RUN_WAIT_QMB state.
  ----------------------------------------------------------------------------*/
  if(
     wdi_ce_ring_sm[index].ce_ring_sm_state == WDI_TX_CE_RING_STATE_RUN_WAIT_QMB
    )
  {

    /*--------------------------------------------------------------------------
      Advance WP in ring. We use the re_cache_count to advance the write pointed
      This field was updated when we programmed QMB to write the CE Ring element
      to external memory
    --------------------------------------------------------------------------*/
    wdi_ce_ring_sm[index].copy_engine_ring.advanceWi(
                                          wdi_ce_ring_sm[index].re_cache_count);
    
    //Get the write pointer of the ring
    wdi_ce_ring_sm[index].copy_engine_doorbell_value = 
                                 wdi_ce_ring_sm[index].copy_engine_ring.getWi();
    

    //Ring a Doorbell to the host. Blocking QMB transfer
    QMB_TransferBlocking(wdi_ce_ring_sm[index].copy_engine_doorbell,
                         (uint32_t)
                          &(wdi_ce_ring_sm[index].copy_engine_doorbell_value),
                         sizeof(uint32_t),
                         QMB_OPERATION_WRITE);

#ifdef UC_ENABLE_DEBUG_LOGGING

    wdi_ce_ring_sm[index].pDebug->copy_engine_doorbell_value = 
                               wdi_ce_ring_sm[index].copy_engine_doorbell_value;

    wdi_ce_ring_sm[index].pDebug->num_db_fired++;

#endif //UC_ENABLE_DEBUG_LOGGING

    /*--------------------------------------------------------------------------
      Advance RP - We can do this right away without waiting for the WLAN FW as
      we are guaranteed to have CE ring elements (num packets < CE ring element)
     
      If needed, we can also do this when WLAN FW rings DB to replenish buffers
      through the TX completion ring. In other words, the RP here can move in
      lock-step with the WP of the TX completion ring. 
    --------------------------------------------------------------------------*/
    wdi_ce_ring_sm[index].copy_engine_ring.advanceRi(
                                          wdi_ce_ring_sm[index].re_cache_count);
    
    /*--------------------------------------------------------------------------
      Reset the re_cache_count to 0
    --------------------------------------------------------------------------*/
    wdi_ce_ring_sm[index].re_cache_count = 0;

    /*--------------------------------------------------------------------------
      Call the function to handle BAM desc (in case we were not able to process
      all descriptors
    --------------------------------------------------------------------------*/
    wdi_ce_ring_sm_process_bam_desc(index);
  }

} //wdi_ce_ring_handle_qmb_int

#endif // UC_FEATURE_WDI

