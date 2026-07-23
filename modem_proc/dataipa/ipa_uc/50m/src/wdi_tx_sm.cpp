
/*=========================================================================*//**
    @file  wdi_tx_sm.cpp

    @brief This module implements the WDI Tx State machine.
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_WDI

#include "wdi_ce_ring_sm.h"
#include "ring.h"
#include "ipa_hw_interface_i.h"
#include "cpu_comm.h"
#include "qmb.h"
#include "wdi.h"
#include "doorbell.h"
#include "bam.h"
#include "ipa_if.h"
#include "gsi.h"

#define WDI_TX_SM_CHECK_IF_RE_AVAILABLE(num_re) \
         (num_re > 0 && num_re < WDI_IPA_TX_COMP_INVALID_NUM_RE_TO_CACHE)

/*------------------------------------------------------------------------------
   Find the absolute mailbox number and convert it to the mailbox number
   for that group
------------------------------------------------------------------------------*/
#define WDI_TX_CONV_TX_CH_TO_MBOX(ch_index) \
          (uint8_t)( (IPA_HW_WDI_TX_MBOX_START_INDEX + index)% \
                     (MBOX_MAX_REG_PER_GROUP * IPA_HW_WDI_MBOX_GROUP) )

/*------------------------------------------------------------------------------
  Macro to test if we are in a running state
------------------------------------------------------------------------------*/
#define WDI_TX_SM_RUNNING_STATE_MASK 0x10

#define WDI_TX_SM_IS_RUNNING_STATE(state) (state & WDI_TX_SM_RUNNING_STATE_MASK)
/*------------------------------------------------------------------------------
  Enumeration for the different states of WDI_TX_COMP_RING_SM
------------------------------------------------------------------------------*/
typedef enum{
  WDI_TX_COMP_RING_STATE_UNINITIALIZED   = 0x0,
  WDI_TX_COMP_RING_STATE_INITED_DISABLED = 0x1,
  WDI_TX_COMP_RING_STATE_ENABLED_SUSPEND = 0x2,
  WDI_TX_COMP_RING_STATE_ERROR           = 0x3,

  //All running states have bit 5 set to 1
  WDI_TX_COMP_RING_STATE_RUN_WAIT_DB     = 0x11,
  WDI_TX_COMP_RING_STATE_RUN_WAIT_QMB    = 0x12,
  WDI_TX_COMP_RING_STATE_RUN_WAIT_BAM    = 0x13,
  
  WDI_TX_COMP_RING_STATE_INVALID         = 0x20
} wdi_tx_sm_state_type;

/*
  Structure that defines the TX State machine
*/
typedef struct
{
  wdi_tx_comp_re_type  re_cache[WDI_IPA_TX_COMP_RE_CACHE_MAX_SIZE];  
                                        //Cache that holds the ring elements from Tx comp ring    
  uint8_t                   re_cache_count;  //Count of the ring elements present in cache
  uint8_t                   re_cache_rp;     //Read pointer into the RE cache                                        
  uint8_t                   bam_pipe_num;    //given by CPU - Identifies the BAM pipe number
  uint8_t                   bam_pipe_handle; //given by the BAM driver. Used in all subsequent API to BAM driver
  ring                      tx_comp_ring;    //Ring where WLAN FW indicates free buffers available
  wdi_tx_sm_state_type      tx_comp_ring_state;
                                        //state ofWDI TX Completion ring state machine
#ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsWDITxInfoData_t *pDebug; //pointer to debug info
#endif //UC_ENABLE_DEBUG_LOGGING

  wdi_dbg_counters_t        tx_dbg_counters;

} wdi_tx_sm_type;

/*
  Data structure that has the instances of the Tx State machine
*/
//#ifdef UC_FEATURE_POWER_COLLAPSE
//PRAGMA_PLACE_DATA_IN_PCDATA
//#endif
static wdi_tx_sm_type wdi_tx_sm[IPA_HW_MAX_WDI_TX_CHANNELS];

/*============================================================================== 
                             Forward declaration
==============================================================================*/
/**
 * @brief Worker function that gets the Ring elements to cache. This function 
 *        programs QMB to perform the read operation 
 *  
 * @param index - Identifies the instance of the state machine 
 *  
 * @return 0 - if QMB was programmed to bring in elements, 
 *         non-zero  in all other cases which includes the condition where
 *                   RP = WP
 *                   In case RP = WP, this function moves the WDI_TX_SM to the state
                     where we wait for DB
*/
uint8_t wdi_tx_sm_get_ring_elements_to_cache(uint8_t index);

/**
 * @brief Worker function that process the Ring elements in 
 *        cache. This function translates the ring elements into
 *        BAM descriptors. It may also request more ring
 *        elements be brought in if the BAM can hold more
 *        descriptors
 *  
 * @param index - Identifies the instance of the state machine 
 *  
*/
void wdi_tx_sm_process_re_cache(uint8_t index);

/**
 * @brief Utility function to query the number of ring elements 
 *        that can be fetched from the ring.
 *  
 * @param index - Identifies the instance of the state machine 
 *  
 * @returm Returns the number of Ring elements that can be read 
 *         On error, returns
 *         WDI_IPA_TX_COMP_INVALID_NUM_RE_TO_CACHE
 *  
*/
uint8_t wdi_tx_get_num_re_to_read(uint8_t index);

/**
 * @brief Utility function to clean up an instance of the Tx 
 *        state machine
 *  
 * @param index - Identifies the instance of the state machine 
 *  
 *  
*/
void wdi_tx_smi_deinit_ch(uint8_t index);
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
uint8_t wdi_tx_sm_init_ch(void)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};
  uint8_t                            index;
  uint8_t                            status;
  uint8_t                            ret_val = GSI_INVALID_VIRT_CH;
  /*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

  for(index = 0; index < IPA_HW_MAX_WDI_TX_CHANNELS; index++) 
  {
    if(wdi_tx_sm[index].bam_pipe_num == GSI_INVALID_VIRT_CH) 
    {
      break;
    }
  }

  /*
    Prepare the common part of the response
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_TX_SET_UP;

  wdi_tx_sm[index].tx_dbg_counters.num_WDI_TX_SET_UP++;

  do 
  {
    if(index >= IPA_HW_MAX_WDI_TX_CHANNELS) 
    {
      /*------------------------------------------------------------------------
        Return an error indicating channel cannot be set up
      ------------------------------------------------------------------------*/
      response.params.status = IPA_HW_2_CPU_MAX_WDI_TX_CHANNELS;
      break;
    }

    const IpaHwWdiTxSetUpCmdData_t *tx_params_ptr = 
                             (IpaHwWdiTxSetUpCmdData_t*)(&gCpuCommDb.lastCmdData);

    //Need these to ensure that an lvalue is passed to the init function
    uint64_t comp_ring_base_pa = tx_params_ptr->comp_ring_base_pa;
    uint64_t comp_ring_size    = tx_params_ptr->comp_ring_size;

    if((comp_ring_base_pa % WDI_IPA_TX_COMP_DESC_SZ > 0) || 
       (comp_ring_size    % WDI_IPA_TX_COMP_DESC_SZ > 0)   )
    {
      /*------------------------------------------------------------------------
        Address is not naturally aligned to ring element size or ring size is
        not an integral multiple of number of elements.
      ------------------------------------------------------------------------*/
      response.params.status = IPA_HW_2_CPU_WDI_COMP_RING_PARAMS_UNALIGNED;
      break;
    }

    /*--------------------------------------------------------------------------
      Ensure that the Tx completion ring size is atleast 1 element bigger than
      the number of Tx buffers available
    --------------------------------------------------------------------------*/
    if(tx_params_ptr->num_tx_buffers >= 
                             (uint16_t)(comp_ring_size/WDI_IPA_TX_COMP_DESC_SZ))
    {
      response.params.status = IPA_HW_2_CPU_WDI_COMP_RING_OVERRUN_POSSIBILITY;
      break;
    }

    /*--------------------------------------------------------------------------
      Initialize the WDI CE ring state machine
    --------------------------------------------------------------------------*/
    if((status = wdi_ce_ring_sm_init_ch(index, tx_params_ptr->ipa_pipe_number)) 
                                         != IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS)
    {
      //Handle the error and send CPU response
      response.params.status = status;
      break;
    }

    /*--------------------------------------------------------------------------
      Initialize the Tx completion ring
    --------------------------------------------------------------------------*/
    if (wdi_tx_sm[index].tx_comp_ring.init(comp_ring_base_pa,
                                           comp_ring_size,
                                           WDI_IPA_TX_COMP_DESC_SZ_IN_EXP,
                                           comp_ring_base_pa,
                                           FALSE) != TRUE)
    {
       response.params.status = IPA_HW_2_CPU_WDI_COMP_RING_SET_UP_FAILURE;
       //Reclaim the CE ring since we have failed Tx path set up
       wdi_ce_ring_sm_deinit_ch(index);
       break;
    }

    /*--------------------------------------------------------------------------
      Mark this index as being used
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].bam_pipe_num = tx_params_ptr->ipa_pipe_number;

    /*--------------------------------------------------------------------------
      Initialize the Bam pipe and store the handle
      The second parameter to the init indicates the handler of BAM notification
      The third parameter indicates the Tx channel that the notification is
      associated with
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].bam_pipe_handle = 
                                GSI_Channel_Init(wdi_tx_sm[index].bam_pipe_num, 
                                             (uint8_t)WDI_TX_SM,
                                             index, 
                                           (IPAIF_DIR_PRODUCER));

    /*--------------------------------------------------------------------------
      Update the CE ring state machine with the BAM handle
    --------------------------------------------------------------------------*/
    wdi_ce_ring_store_bam_handle(index, wdi_tx_sm[index].bam_pipe_handle);

    /*-------------------------------------------------------------------------- 
      Set the state of the TX completion ring to
      WDI_TX_COMP_RING_STATE_RUN_WAIT_DB.
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].tx_comp_ring_state = 
                                         WDI_TX_COMP_RING_STATE_INITED_DISABLED;

    /*--------------------------------------------------------------------------
      Disable the doorbell interrupt. This will be enabled only on ch resume.
      The FW needs to explicitly ring a doorbell indicating the number of
      buffers available in the TX completion ring.
    --------------------------------------------------------------------------*/
    DOORBELL_DisableInt(IPA_HW_WDI_MBOX_GROUP, 
                        WDI_TX_CONV_TX_CH_TO_MBOX(index));


    /*--------------------------------------------------------------------------
      Set the doorbell with the value as 0. This is to wipe out any garbage
      vallue
     
      The mailbox number is identified by adding the index (representing an
      instance of the Tx channel) to the TX Mailbox start index
     
      Note that this will not raise an interrupt.
    --------------------------------------------------------------------------*/
    DOORBELL_SetValue(IPA_HW_WDI_MBOX_GROUP, 
                      WDI_TX_CONV_TX_CH_TO_MBOX(index),
                      0);

    response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

    /*--------------------------------------------------------------------------
      Update the channel state in the shared memory
    --------------------------------------------------------------------------*/
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_INITED_DISABLED);

    ret_val = wdi_tx_sm[index].bam_pipe_num;
  }
  while(0); 

  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                             response.raw32b);

  return ret_val;
} /* wdi_tx_sm_init_ch() */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
uint8_t wdi_tx_sm_find_sm_intance(uint8_t pipe_num)
{
  uint8_t ret_val = IPA_HW_MAX_WDI_TX_CHANNELS;

  for(uint8_t index = 0; index < IPA_HW_MAX_WDI_TX_CHANNELS; index++)
  {
    if(wdi_tx_sm[index].bam_pipe_num == pipe_num)
    {
      ret_val = index;
      break;
    }
  }

  return ret_val;
} /* wdi_tx_sm_find_sm_intance */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_smi_deinit_ch(uint8_t index)
{
  wdi_tx_sm[index].bam_pipe_handle    = GSI_INVALID_VIRT_CH;
  wdi_tx_sm[index].bam_pipe_num       = GSI_INVALID_VIRT_CH;
  wdi_tx_sm[index].re_cache_count     = 0;
  wdi_tx_sm[index].re_cache_rp        = 0;
  wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_UNINITIALIZED;
#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_tx_sm[index].pDebug             = &(gIpaStats.wdiStats.tx_ch_stats[index]);
  MemClear((uint32_t)wdi_tx_sm[index].pDebug, sizeof(IpaHwStatsWDITxInfoData_t));
#endif //UC_ENABLE_DEBUG_LOGGING

}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_suspend_ch(uint8_t bam_pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  /*----------------------------------------------------------------------------
    Initialize the response params
  ----------------------------------------------------------------------------*/
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_SUSPEND;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_TX_CHANNEL;

  uint8_t index = wdi_tx_sm_find_sm_intance(bam_pipe_num);

  wdi_tx_sm[index].tx_dbg_counters.num_WDI_CH_SUSPEND++;

  if(index < IPA_HW_MAX_WDI_TX_CHANNELS)
  {
    //Suspend can only be called while in a running state
    if(WDI_TX_SM_IS_RUNNING_STATE(wdi_tx_sm[index].tx_comp_ring_state))
    {
      /*------------------------------------------------------------------------
        Disable the doorbell interrupt. This will be enabled only on ch resume.
        The FW needs to explicitly ring a doorbell indicating the number of
        buffers available in the TX completion ring.
      ------------------------------------------------------------------------*/
      DOORBELL_DisableInt(IPA_HW_WDI_MBOX_GROUP, 
                          WDI_TX_CONV_TX_CH_TO_MBOX(index));

      /*------------------------------------------------------------------------
        We can transition to Suspended state as we can ignore BAM, QMB interrupt
        in suspended state.
      ------------------------------------------------------------------------*/
      wdi_tx_sm[index].tx_comp_ring_state = 
                                         WDI_TX_COMP_RING_STATE_ENABLED_SUSPEND;

      /*------------------------------------------------------------------------
        Call the function to CE Ring to enter suspend. CE ring may be moving
        CE ring elements. We need to wait until this completes.
       
        We can disable IPA EOT COAL interrupts if we do not want to process
        further BAM interrupts.
      ------------------------------------------------------------------------*/
      if(wdi_ce_ring_sm_suspend_ch(index) != TRUE)
      {
        response.params.status = IPA_HW_2_CPU_WDI_TX_FSM_TRANSITION_ERROR;
      }
      else
      {
        //Exit from the function without posting a response
        return;
      }
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_TX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_tx_sm_suspend_ch */
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_suspend_complete(uint8_t index, uint8_t status)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  if(!WDI_TX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

  /*----------------------------------------------------------------------------
    Initialize the response params
  ----------------------------------------------------------------------------*/
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_SUSPEND;

  response.params.status = status;

  if(status == IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS)
  {
    /*------------------------------------------------------------------------
      Update the channel state in the shared memory
    ------------------------------------------------------------------------*/
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_ENABLED_SUSPEND);
  }

  //Write response
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_resume_ch(uint8_t bam_pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  notif_t                            newNotif = {WDI_TX_SM,
                                                 WDI_DOORBELL,
                                                 0,0};

  /*----------------------------------------------------------------------------
    Initialize the response params
  ----------------------------------------------------------------------------*/
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_RESUME;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_TX_CHANNEL;

  uint8_t index = wdi_tx_sm_find_sm_intance(bam_pipe_num);

  wdi_tx_sm[index].tx_dbg_counters.num_WDI_CH_RESUME++;

  if(index < IPA_HW_MAX_WDI_TX_CHANNELS)
  {
    if(wdi_tx_sm[index].tx_comp_ring_state == 
                                        WDI_TX_COMP_RING_STATE_ENABLED_SUSPEND)
    {
      wdi_ce_ring_sm_resume_ch(index);

      /*------------------------------------------------------------------------
        Set the state of the WDI_TX_SM to enabled
      ------------------------------------------------------------------------*/
      wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_RUN_WAIT_DB;

      /*------------------------------------------------------------------------
        Enable the doorbell interrupt.
      ------------------------------------------------------------------------*/
      DOORBELL_EnableInt(IPA_HW_WDI_MBOX_GROUP, 
                         WDI_TX_CONV_TX_CH_TO_MBOX(index));

      /*------------------------------------------------------------------------
        Invalidate the cache of Ring Elements
      ------------------------------------------------------------------------*/ 
      wdi_tx_sm[index].re_cache_count     = 0;
      wdi_tx_sm[index].re_cache_rp        = 0;

      /*------------------------------------------------------------------------
        Push a notification to fake a doorbell. If there are items in the ring
        that can be moved to BAM, this fake doorbell will take care of it
        without the need for a new DB from FW. This is an optimization and can
        be removed if there is guarantee from the FW that it will ring DB even
        if the write pointer has not moved since the last DB (applicable for
        suspend -> resume transition)
      ------------------------------------------------------------------------*/
      newNotif.id =  WDI_TX_CONV_TX_CH_TO_MBOX(index);

      /*------------------------------------------------------------------------
        Push the notification into the queue. Ensure that Interrupts are locked
        when doing so.
      ------------------------------------------------------------------------*/
      NOTIF_Push(newNotif, TRUE);

      response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

      /*------------------------------------------------------------------------
        Update the channel state in the shared memory
      ------------------------------------------------------------------------*/
      WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                      index, 
                                      IPA_HW_WDI_CHANNEL_STATE_RUNNING);
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_TX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_tx_sm_resume_ch */
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_enable_ch(uint8_t pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  /*
    Initialize the response params
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_ENABLE;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_TX_CHANNEL;

  uint8_t index = wdi_tx_sm_find_sm_intance(pipe_num);

  wdi_tx_sm[index].tx_dbg_counters.num_WDI_CH_ENABLE++;

  if(index < IPA_HW_MAX_WDI_TX_CHANNELS)
  {
    if(wdi_tx_sm[index].tx_comp_ring_state == 
                                        WDI_TX_COMP_RING_STATE_INITED_DISABLED)
    {
      GSI_Channel_Start(wdi_tx_sm[index].bam_pipe_handle, IPAIF_DIR_PRODUCER);

      wdi_ce_ring_sm_enable_ch(index);

      /*------------------------------------------------------------------------
        Set the state of the WDI_TX_SM to enabled
      ------------------------------------------------------------------------*/
      wdi_tx_sm[index].tx_comp_ring_state = 
                                         WDI_TX_COMP_RING_STATE_ENABLED_SUSPEND;

      response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

      /*------------------------------------------------------------------------
        Update the channel state in the shared memory
      ------------------------------------------------------------------------*/
      WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                      index, 
                                      IPA_HW_WDI_CHANNEL_STATE_ENABLED_SUSPEND);
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_TX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_tx_sm_enable_ch */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_disable_ch(uint8_t pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};
  IPAIF_RET_CODE_t stopCmdRetVal;

  /*
    Initialize the response params
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_DISABLE;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_TX_CHANNEL;

  uint8_t index = wdi_tx_sm_find_sm_intance(pipe_num);

  wdi_tx_sm[index].tx_dbg_counters.num_WDI_CH_DISABLE++;

  if(index < IPA_HW_MAX_WDI_TX_CHANNELS)
  {
    if(wdi_tx_sm[index].tx_comp_ring_state == 
                                        WDI_TX_COMP_RING_STATE_ENABLED_SUSPEND)
    {

      if (GSI_Channel_Stop != NULL) 
      {
         stopCmdRetVal = GSI_Channel_Stop(wdi_tx_sm[index].bam_pipe_handle);
         if (IPAIF_RET_CODE_FAILURE == stopCmdRetVal)
         {
            response.params.status = IPA_HW_PROD_DISABLE_CMD_GSI_STOP_FAILURE;
            //Write response 
            CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                                   response.raw32b);
            wdi_tx_sm[index].tx_dbg_counters.num_DISABLE_RET_CODE_FAILURES++;
            return;
         }
      }

      wdi_ce_ring_sm_disable_ch(index);

      /*------------------------------------------------------------------------
        Set the state of the WDI_TX_SM to enabled
      ------------------------------------------------------------------------*/
      wdi_tx_sm[index].tx_comp_ring_state = 
                                         WDI_TX_COMP_RING_STATE_INITED_DISABLED;

      response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

      /*------------------------------------------------------------------------
        Update the channel state in the shared memory
      ------------------------------------------------------------------------*/
      WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                      index, 
                                      IPA_HW_WDI_CHANNEL_STATE_INITED_DISABLED);
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_TX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_tx_sm_disable_ch */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_deinit_ch(uint8_t bam_pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};
  uint32_t channelState;

  /*
    Initialize the response params
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_TEAR_DOWN;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_TX_CHANNEL;

  uint8_t index = wdi_tx_sm_find_sm_intance(bam_pipe_num);

  wdi_tx_sm[index].tx_dbg_counters.num_WDI_TEAR_DOWN++;

  if(index < IPA_HW_MAX_WDI_TX_CHANNELS)
  {

    channelState = GSI_GetChState(wdi_tx_sm[index].bam_pipe_handle);
    switch (channelState)
    {
      case IPAIF_STATE_STOPED:
         GSI_Channel_Reset(wdi_tx_sm[index].bam_pipe_handle);

        // Fall through case
      case IPAIF_STATE_ALLOCATED:
         GSI_Channel_Deinit(wdi_tx_sm[index].bam_pipe_handle);
         break;

      default:
        assert_ex(FALSE);
    }

    wdi_tx_smi_deinit_ch(index);
    wdi_ce_ring_sm_deinit_ch(index);  

    response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                             response.raw32b);
} /* wdi_tx_sm_init_ch() */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_init(void)
{
  //Do power up init for the CE ring state machine
  wdi_ce_ring_sm_init();

  /*----------------------------------------------------------------------------
    Initialize the global data structure containing the TX State machine
  ----------------------------------------------------------------------------*/
  for(uint8_t index = 0; index < IPA_HW_MAX_WDI_TX_CHANNELS; index++) 
  {
    wdi_tx_smi_deinit_ch(index);
  }
} /* wdi_tx_sm_init_ch() */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint8_t wdi_tx_get_num_re_to_read(uint8_t index)
{
  uint8_t ret_val = 0;
  do 
  {

    /*--------------------------------------------------------------------------
      Set the Write pointer on the ring. The doorbell should contain the current
      Write pointer for the ring
    ---------------------------------------------------------------------------*/
    if(0 > wdi_tx_sm[index].tx_comp_ring.setWi(
                                        DOORBELL_GetValue(IPA_HW_WDI_MBOX_GROUP,
                                             WDI_TX_CONV_TX_CH_TO_MBOX(index))))
    {

      ret_val = WDI_IPA_TX_COMP_INVALID_NUM_RE_TO_CACHE;

      //TODO Add code to allow reset
      break;
    }

    /*----------------------------------------------------------------------------
      Get the number of ring elements that can be brought in.
    ----------------------------------------------------------------------------*/
    ret_val = (uint8_t)wdi_tx_sm[index].tx_comp_ring.getNumConsecutivePendElem();
  }
  while(0); 

  return ret_val;
} //wdi_tx_get_num_re_to_read

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_tx_sm_enable_doorbell(uint8_t index)
{

  /*------------------------------------------------------------------------
    Enable the doorbell interrupt
  ------------------------------------------------------------------------*/
  DOORBELL_EnableInt(IPA_HW_WDI_MBOX_GROUP, 
                     WDI_TX_CONV_TX_CH_TO_MBOX(index));

  /*----------------------------------------------------------------------------
    It is possible that the doorbell was rung just after we checked the
    doorbell value. Check again now that we have enabled doorbell
  ----------------------------------------------------------------------------*/
  uint8_t num_re = wdi_tx_get_num_re_to_read(index);

  if(WDI_TX_SM_CHECK_IF_RE_AVAILABLE(num_re)) 
  {
    notif_t newNotif = {WDI_TX_SM,
                        WDI_DOORBELL,
                        WDI_TX_CONV_TX_CH_TO_MBOX(index),
                        0};

    //Disable the doorbell
    DOORBELL_DisableInt(IPA_HW_WDI_MBOX_GROUP, 
                        WDI_TX_CONV_TX_CH_TO_MBOX(index));

    //Push the notification
    NOTIF_Push(newNotif, TRUE);
  }
  else if(num_re == WDI_IPA_TX_COMP_INVALID_NUM_RE_TO_CACHE) 
  {
    /*--------------------------------------------------------------------------
      Set the channel to be in error state
    --------------------------------------------------------------------------*/
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_ERROR,
                                    wdi_tx_sm[index].bam_pipe_num,
                                    IPA_HW_WDI_TX_COMP_RING_WP_UPDATE_FAIL);

    /*------------------------------------------------------------------------
      Set the TX SM to Error
    ------------------------------------------------------------------------*/
    wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_ERROR;

    //TODO remove this when there is a reset mechanism. Add code to allow reset
    DEBUG_SW_BREAK();
  }

} //wdi_tx_sm_enable_doorbell

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint8_t wdi_tx_sm_get_ring_elements_to_cache(uint8_t index)
{
  /*----------------------------------------------------------------------------
    @return 0 - if QMB was programmed to bring in elements, 
                non-zero  in all other cases which includes the condition where
                RP = WP
                In case RP = WP, this function moves the WDI_TX_SM to the state
                where we wait for DB
  ----------------------------------------------------------------------------*/
  uint8_t ret_val = 0;
  do 
  {
    /*--------------------------------------------------------------------------
      Get the number of ring elements that can be brought in. Update it in the
      State machine
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].re_cache_count = wdi_tx_get_num_re_to_read(index);               

    if(wdi_tx_sm[index].re_cache_count > WDI_IPA_TX_COMP_RE_CACHE_MAX_SIZE) 
    {
      //Bail out and put channel to error
      ret_val = IPA_HW_WDI_TX_COMP_RING_WP_UPDATE_FAIL;
      break;
    }

    if(wdi_tx_sm[index].re_cache_count != 0) 
    {
      /*------------------------------------------------------------------------
        Program QMB to bring in the Ring elements
      ------------------------------------------------------------------------*/
      QmbNotifParams_t qmb_param = {WDI_TX_SM, index};

      QMB_SendTransfer(wdi_tx_sm[index].tx_comp_ring.getRp(),
                       (uint32_t)(&wdi_tx_sm[index].re_cache),
                       wdi_tx_sm[index].re_cache_count*WDI_IPA_TX_COMP_DESC_SZ,
                       QMB_OPERATION_READ,
                       qmb_param);

    }
    else
    {
      /*------------------------------------------------------------------------
        There are no more items in the Ring to be moved to BAM. Move the channel
        to state Waiting for DB
      ------------------------------------------------------------------------*/
      wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_RUN_WAIT_DB;

      wdi_tx_sm_enable_doorbell(index);
      /*------------------------------------------------------------------------
        Set the ret_val to indicate that we should not set the channel state to
        error
      ------------------------------------------------------------------------*/
      ret_val = IPA_HW_WDI_CH_ERR_RESERVED;
      
    }

  }
  while(0);

  if(ret_val != 0 && ret_val != IPA_HW_WDI_CH_ERR_RESERVED) 
  {
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_ERROR,
                                    wdi_tx_sm[index].bam_pipe_num,
                                    (IPA_HW_WDI_CH_ERRORS)ret_val);

    /*--------------------------------------------------------------------------
      Set the TX SM to Error
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_ERROR;

    //TODO remove this when there is a reset mechanism. Add code to allow reset
    DEBUG_SW_BREAK();
  }
  
  return ret_val; 
} //wdi_tx_sm_get_ring_elements_to_cache

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_tx_sm_process_doorbell(uint8_t index)
{
  if(!WDI_TX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_tx_sm[index].pDebug->num_db++;
#endif //UC_ENABLE_DEBUG_LOGGING

  if(wdi_tx_sm[index].tx_comp_ring_state != WDI_TX_COMP_RING_STATE_RUN_WAIT_DB) 
  {
    /*------------------------------------------------------------------------
      Ignore DB and record the number of times this happened.
      We can get this if a DB notification was pushed in just after we
      processed suspend and moved to Suspended state
    ------------------------------------------------------------------------*/
#ifdef UC_ENABLE_DEBUG_LOGGING
    wdi_tx_sm[index].pDebug->num_unexpected_db++;
#endif //UC_ENABLE_DEBUG_LOGGING
  }
  else if(wdi_tx_sm_get_ring_elements_to_cache(index) == 0)
  {
    /*--------------------------------------------------------------------------
      Successfully programmed QMB to bring in elements
      Update the state to indicate that we're waiting for QMB transfer to
      complete
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_RUN_WAIT_QMB;
  }
  //else the channel would have been put to the correct state in the function
  //"wdi_tx_sm_get_ring_elements_to_cache"

} /* wdi_tx_process_doorbell */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_tx_sm_process_re_cache(uint8_t index)
{
  /*----------------------------------------------------------------------------
    Check the number of BAM descriptors available
  ----------------------------------------------------------------------------*/

  uint8_t num_bam_desc_avail = 
       GSI_ChannelGetNumAvailableDescriptors(wdi_tx_sm[index].bam_pipe_handle);

  /*--------------------------------------------------------------------------
    Compute the number of REs that can be translated to BAM descriptors. This
    is the minimum of the two values.
  --------------------------------------------------------------------------*/
  uint8_t num_re_to_translate = 
                     ((num_bam_desc_avail < wdi_tx_sm[index].re_cache_count) ? 
                                                           num_bam_desc_avail:
                                             wdi_tx_sm[index].re_cache_count);


  //Initialize the local read pointer into the RE cache
  uint8_t cache_rp = wdi_tx_sm[index].re_cache_rp;
  

  for(int loop_index = 0; loop_index < num_re_to_translate; loop_index++) 
  {
    /*------------------------------------------------------------------------
      Translate the Ring element into BAM descriptor.
      Since this is a producer pipe, no descriptor flags are set.             
      The buffer length passed subtracts 20 bytes from the max_buffer_size to                                                        .
      account for the HTT and initial portion of frag descriptor which are not                                                                                                                                              .
      supposed to be overwritten by IPA                                                                                                                                                                                                   .
    ------------------------------------------------------------------------*/
    GSI_ChannelQueueTransfer(wdi_tx_sm[index].bam_pipe_handle,
                            (uint16_t)(WDI_IPA_TX_PKT_BUF_MAX_SZ - 
                                            WDI_IPA_TX_OFFSET_FROM_PKT_START),
                            (wdi_tx_sm[index].re_cache[cache_rp].pkt_buf_addr +
                                            WDI_IPA_TX_OFFSET_FROM_PKT_START),
                            (uint8_t)IPAIF_DESC_FLAG_NONE);


    //Increment the read pointer to the RE cache
    cache_rp++;

    /*--------------------------------------------------------------------------
     Subtract the num_re_to_translate from the re_cache_count
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].re_cache_count--;
  } //loop to queue descriptors

  //Write the new WP into BAM_P_EVENT_REG
  if(num_re_to_translate > 0) 
  {
    GSI_Channel_TriggerDoorbell(wdi_tx_sm[index].bam_pipe_handle);

    /*--------------------------------------------------------------------------
      Advance the read pointer in the ring as we have successfully programmed
      these ring elements to BAM
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].tx_comp_ring.advanceRi(num_re_to_translate);  
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  //Log the Bam pipe state
  GSI_LogFifoState(wdi_tx_sm[index].bam_pipe_handle, 
                      &(wdi_tx_sm[index].pDebug->bam_stats));

  //Log the Tx Completion ring state
  wdi_tx_sm[index].tx_comp_ring.logRingState(
                                          wdi_tx_sm[index].tx_comp_ring.getRi(),
                                &(wdi_tx_sm[index].pDebug->tx_comp_ring_stats));

#endif //UC_ENABLE_DEBUG_LOGGING

  /*--------------------------------------------------------------------------
    Check if we still have more RE in cache. If yes, then we should move to
    a state where we wait for BAM to become available
  --------------------------------------------------------------------------*/
  if(wdi_tx_sm[index].re_cache_count > 0)
  {
    /*------------------------------------------------------------------------
      Store the read pointer in the WDI_TX_SM. When bam becomes available,
      we have to start processing RE from this index in the RE cache
    ------------------------------------------------------------------------*/
    wdi_tx_sm[index].re_cache_rp = cache_rp;

    /*------------------------------------------------------------------------
      We have ring elements in cache but are unable to move them to BAM pipe.
      Move the WDI TX SM to a state where it is waiting for space to become
      available in the descriptor FIFO.
    ------------------------------------------------------------------------*/
    wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_RUN_WAIT_BAM;
  } //re_cache_count > 0
  else
  {
    /*------------------------------------------------------------------------
      Reset the re_cache_rp in the state machine as it will be used as the
      read pointer when new REs are brought into cache
    ------------------------------------------------------------------------*/
    wdi_tx_sm[index].re_cache_rp = 0;

    /*------------------------------------------------------------------------
      Bring in more RE into cache
     
      if the return valud of the function is non-zero, we cannot bring in more
      ring elements. Either the channel is in error or we have no more Ring
      elements to bring in. If the former happens, channel is moved to error
      state and a CPU error event indicating WDI error is raised. In the latter,
      the WDI_TX_SM is moved to a state waiting for doorbell.
    ------------------------------------------------------------------------*/
    if(wdi_tx_sm_get_ring_elements_to_cache(index) == 0)
    {
      /*------------------------------------------------------------------------
        Successfully programmed QMB to bring in elements
        Update the state to indicate that we're waiting for QMB transfer to
        complete
      ------------------------------------------------------------------------*/
      wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_RUN_WAIT_QMB;
    }

  } // re_cache_count = 0

} //wdi_tx_sm_process_re_cache

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_tx_sm_process_qmb_completion(uint8_t index)
{
  if(!WDI_TX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

  if(wdi_tx_sm[index].tx_comp_ring_state == WDI_TX_COMP_RING_STATE_RUN_WAIT_QMB)
  {
    /*--------------------------------------------------------------------------
      Process the ring elements in cache. This function bring in more RE if
      needed.
      It also transitions the State machine to the appropriate state after
      processing the RE in the ring / cache
    --------------------------------------------------------------------------*/
    wdi_tx_sm_process_re_cache(index);
  }

} //wdi_tx_process_qmb_completion

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_tx_sm_handle_bam_avail_notif(uint8_t index)
{
  if(!WDI_TX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  //Log the Bam pipe state
  GSI_LogFifoState(wdi_tx_sm[index].bam_pipe_handle, 
                      &(wdi_tx_sm[index].pDebug->bam_stats));

  //Log the Tx Completion ring state
  wdi_tx_sm[index].tx_comp_ring.logRingState(
                                          wdi_tx_sm[index].tx_comp_ring.getRi(),
                                &(wdi_tx_sm[index].pDebug->tx_comp_ring_stats));

#endif //UC_ENABLE_DEBUG_LOGGING

  /*----------------------------------------------------------------------------
    We can get this notification in any state other than uninitialized
  ----------------------------------------------------------------------------*/
#ifdef TURN_ON_IN_ELESSAR
  if(wdi_tx_sm[index].tx_comp_ring_state == WDI_TX_COMP_RING_STATE_UNINITIALIZED
     ||
     wdi_tx_sm[index].tx_comp_ring_state == WDI_TX_COMP_RING_STATE_INVALID) 
  {
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_TX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_ERROR,
                                    wdi_tx_sm[index].bam_pipe_num,
                                    IPA_HW_WDI_TX_FSM_ERROR);

    /*--------------------------------------------------------------------------
      Set the TX SM to Error
    --------------------------------------------------------------------------*/
    wdi_tx_sm[index].tx_comp_ring_state = WDI_TX_COMP_RING_STATE_ERROR;

    //TODO remove this when there is a reset mechanism. Add code to allow reset
    DEBUG_SW_BREAK();
  }

  else
#endif
    if(wdi_tx_sm[index].tx_comp_ring_state == 
                                            WDI_TX_COMP_RING_STATE_RUN_WAIT_BAM)
  {
    /*--------------------------------------------------------------------------
      If we are in WAIT_FOR_BAM state, it indicates that we have some REs in
      cache already
    --------------------------------------------------------------------------*/
    wdi_tx_sm_process_re_cache(index);
  }
  //For any other state, this is a no-op.

} /* wdi_tx_sm_handle_bam_avail_notif */
#endif //UC_FEATURE_WDI
