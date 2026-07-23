
/*=========================================================================*//**
    @file  wdi_rx_sm.cpp

    @brief This module implements the WDI Rx State machine.
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_WDI

#include "ring.h"
#include "ipa_hw_interface_i.h"
#include "cpu_comm.h"
#include "qmb.h"
#include "wdi.h"
#include "doorbell.h"
#include "ipa_if.h"
#include "bam.h"
#include "gsi.h"

#define WDI_RX_SM_CHECK_IF_RE_AVAILABLE(num_re) \
         (num_re > 0 && num_re < WDI_IPA_RX_RING_INVALID_NUM_RE_TO_CACHE)

/*------------------------------------------------------------------------------
   Find the absolute mailbox number and convert it to the mailbox number
   for that group
------------------------------------------------------------------------------*/
#define WDI_RX_CONV_RX_CH_TO_MBOX(ch_index) \
          (uint8_t)( (IPA_HW_WDI_RX_MBOX_START_INDEX + index)% \
                     (MBOX_MAX_REG_PER_GROUP * IPA_HW_WDI_MBOX_GROUP) )

#define WDI_RX_INVALID_VDEV 0xFF
#define WDI_RX_INVALID_FW_DESC 0xFF
#define WDI_RX_MAX_VDEV     5

#define IPA_UC_IRAM_START_PHYS (HWIO_IPA_UC_IRAM_START_ADDR & (~IPA_WRAPPER_MSK))

/*------------------------------------------------------------------------------
  Macro to test if we are in a running state
------------------------------------------------------------------------------*/
#define WDI_RX_SM_RUNNING_STATE_MASK 0x10

#define WDI_RX_SM_IS_RUNNING_STATE(state) (state & WDI_RX_SM_RUNNING_STATE_MASK)

/*------------------------------------------------------------------------------
  Enumeration for the different states of WDI_RX_RING_SM
------------------------------------------------------------------------------*/
typedef enum{
  WDI_RX_RING_STATE_UNINITIALIZED   = 0x0,
  WDI_RX_RING_STATE_INITED_DISABLED = 0x1,
  WDI_RX_RING_STATE_ENABLED_SUSPEND = 0x2,
  WDI_RX_RING_STATE_ERROR           = 0x3,

  //All Running states have bit 5 set to 1
  WDI_RX_RING_STATE_RUN_WAIT_DB     = 0x11,
  WDI_RX_RING_STATE_RUN_WAIT_QMB    = 0x12,
  WDI_RX_RING_STATE_RUN_WAIT_BAM    = 0x13,
  
  WDI_RX_RING_STATE_INVALID         = 0x20
} wdi_rx_sm_state_type;

/*
  Register Write Immediate command structure.
*/
typedef struct 
{
  uint32 reserved            : 15;
  uint32 skip_pipeline_clear :  1;
  uint32 offset              : 16;
  uint32 value               : 32;
  uint32 mask                : 32;
} ipa_hw_imm_cmd_reg_write_type;

#define IPA_IMM_CMD_REG_WRITE_OPCODE        12
#define IPA_ENDP_INIT_HDR_METADATA_06_OFFST (HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(6)-IPA_REG_BASE) //
#define WDI_IPA_IMM_CMD_BUFFER_SIZE         ((GSI_NUM_OF_CONSUMER_TR_ELEMENTS/2)+1)
#define WDI_IPA_METADATA_REG_QMAP_ID_MASK   0xFF0000
#define WDI_IPA_METADATA_REG_QMAP_ID_SHIFT  16

typedef struct 
  {
   ipa_hw_imm_cmd_reg_write_type wdi_ipa_reg_write_ic_buf_array[WDI_IPA_IMM_CMD_BUFFER_SIZE];
   uint8_t rp;
   uint8_t wp;
} ipa_hw_imm_cmd_fifo_type;

//#ifdef UC_FEATURE_POWER_COLLAPSE
//PRAGMA_PLACE_DATA_IN_PCDATA
//#endif
ipa_hw_imm_cmd_fifo_type ic_fifo;

/*
  Structure that defines the RX State machine
*/
typedef struct
{
  wdi_rx_re_type            re_cache[WDI_IPA_RX_RING_RE_CACHE_MAX_SIZE];  
                                        //Cache that holds the ring elements from Rx ring    
  uint8_t                   re_cache_count;  //Count of the ring elements present in cache
  uint8_t                   re_cache_rp;     //Read pointer into the RE cache                                        
  uint8_t                   bam_pipe_num;    //given by CPU - Identifies the BAM pipe number
  uint8_t                   bam_pipe_handle; //given by the BAM driver. Used in all subsequent API to BAM driver
  ring                      rx_ring;         //Ring where WLAN FW indicates buffers to be consumed by IPA
  wdi_rx_sm_state_type      rx_ring_sm_state;
                                        //state ofWDI RX Completion ring state machine
  uint32_t                  rx_ring_rp_pa;   //Phy addr of the read pointer of the Rx ring
  uint32_t                  rx_ring_rp_value;//Read pointer last advertized to the WLAN FW

#ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsWDIRxInfoData_t *pDebug;
#endif //UC_ENABLE_DEBUG_LOGGING

  uint32_t                  max_outstanding_pkts;
  uint8_t                   current_vdev_id;
  uint8_t                   current_fw_desc;
  wdi_dbg_counters_t        rx_dbg_counters;
  
} wdi_rx_sm_type;

/*
  Data structure that has the instances of the Rx State machine
*/
//#ifdef UC_FEATURE_POWER_COLLAPSE
//PRAGMA_PLACE_DATA_IN_PCDATA
//#endif
static wdi_rx_sm_type wdi_rx_sm[IPA_HW_MAX_WDI_RX_CHANNELS];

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
 *                   In case RP = WP, this function moves the WDI_RX_SM to the state
                     where we wait for DB
*/
uint8_t wdi_rx_sm_get_ring_elements_to_cache(uint8_t index);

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
void wdi_rx_sm_process_re_cache(uint8_t index);

/**
 * @brief Utility function to query the number of ring elements 
 *        that can be fetched from the ring.
 *  
 * @param index - Identifies the instance of the state machine 
 *  
 * @returm Returns the number of Ring elements that can be read 
 *         On error, returns
 *         WDI_IPA_RX_COMP_INVALID_NUM_RE_TO_CACHE
 *  
*/
uint8_t wdi_rx_get_num_re_to_read(uint8_t index);

/**
 * @brief Utility function to clean up an instance of the Rx 
 *        state machine
 *  
 * @param index - Identifies the instance of the state machine 
 *  
 *  
*/
void wdi_rx_smi_deinit_ch(uint8_t index);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
uint8_t wdi_rx_sm_find_sm_intance(uint8_t pipe_num)
{
  uint8_t ret_val = IPA_HW_MAX_WDI_RX_CHANNELS;

  for(uint8_t index = 0; index < IPA_HW_MAX_WDI_RX_CHANNELS; index++)
  {
    if(wdi_rx_sm[index].bam_pipe_num == pipe_num)
    {
      ret_val = index;
      break;
    }
  }

  return ret_val;
} /* wdi_rx_sm_find_sm_intance */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_process_ext_cfg_req(void)
{

  IpaHwCpuCmdCompletedResponseData_t response = {0};

  /*----------------------------------------------------------------------------
    Initialize the response params
  ----------------------------------------------------------------------------*/
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_RX_EXT_CFG;

  response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

  IpaHwWdiRxExtCfgCmdData_t* params_ptr = (IpaHwWdiRxExtCfgCmdData_t*)
                                                  &(gCpuCommDb.lastCmdData[0]);

  //Get the QMAP id from the immediate params
  uint8_t qmap_id = params_ptr->params.qmap_id;

  //Apply the QMAP id to the array of IC buffers.
  for(uint32_t index = 0; index < WDI_IPA_IMM_CMD_BUFFER_SIZE; index++)
  {
    ic_fifo.wdi_ipa_reg_write_ic_buf_array[index].value = 
                       ((ic_fifo.wdi_ipa_reg_write_ic_buf_array[index].value & 
                         ~(WDI_IPA_METADATA_REG_QMAP_ID_MASK))         |
                        (qmap_id << WDI_IPA_METADATA_REG_QMAP_ID_SHIFT)   );
  }

  //Set the current_vdev_id as 0xFF so that when we program the next packet
  //we will write the metadata register
  for(uint32_t index = 0; index < IPA_HW_MAX_WDI_RX_CHANNELS;index++)
  {
    wdi_rx_sm[index].current_vdev_id = WDI_RX_INVALID_VDEV;
    wdi_rx_sm[index].current_fw_desc = WDI_RX_INVALID_FW_DESC; 

    wdi_rx_sm[index].rx_dbg_counters.num_WDI_RX_EXT_CFG++;
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);

} /* wdi_rx_sm_process_ext_cfg_req */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_suspend_ch(uint8_t bam_pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  /*----------------------------------------------------------------------------
    Initialize the response params
  ----------------------------------------------------------------------------*/
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_SUSPEND;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_RX_CHANNEL;

  uint8_t index = wdi_rx_sm_find_sm_intance(bam_pipe_num);

  wdi_rx_sm[index].rx_dbg_counters.num_WDI_CH_SUSPEND++;

  if(index < IPA_HW_MAX_WDI_RX_CHANNELS)
  {
    //Suspend can only be called while in a running state
    if(WDI_RX_SM_IS_RUNNING_STATE(wdi_rx_sm[index].rx_ring_sm_state))
    {
      /*------------------------------------------------------------------------
        Disable the doorbell interrupt. This will be enabled only on ch resume.
        The FW needs to explicitly ring a doorbell indicating the number of
        buffers available in the RX ring.
      ------------------------------------------------------------------------*/
      DOORBELL_DisableInt(IPA_HW_WDI_MBOX_GROUP, 
                          WDI_RX_CONV_RX_CH_TO_MBOX(index));

      /*------------------------------------------------------------------------
        We can transition to Suspended state as we can ignore QMB interrupt
        in suspended state.
       
        If BAM interrupts happen when we are in suspended state, we should
        update the rx_ring_rp_value but not update DDR.
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_ENABLED_SUSPEND;

      //Set the response as success
      response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

      /*------------------------------------------------------------------------
        Update the channel state in the shared memory
      ------------------------------------------------------------------------*/
      WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                      index, 
                                      IPA_HW_WDI_CHANNEL_STATE_ENABLED_SUSPEND);
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_RX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_rx_sm_suspend_ch */
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_resume_ch(uint8_t bam_pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  notif_t                            newNotif = {WDI_RX_SM,
                                                 WDI_DOORBELL,
                                                 0,0};

  /*----------------------------------------------------------------------------
    Initialize the response params
  ----------------------------------------------------------------------------*/
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_RESUME;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_RX_CHANNEL;

  uint8_t index = wdi_rx_sm_find_sm_intance(bam_pipe_num);

  wdi_rx_sm[index].rx_dbg_counters.num_WDI_CH_RESUME++;

  if(index < IPA_HW_MAX_WDI_RX_CHANNELS)
  {
    if(wdi_rx_sm[index].rx_ring_sm_state == 
                                        WDI_RX_RING_STATE_ENABLED_SUSPEND)
    {
      /*------------------------------------------------------------------------
        Set the state of the WDI_RX_SM to enabled
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_RUN_WAIT_DB;

      /*------------------------------------------------------------------------
        Update the Ring RP value in DDR. BAM interrupts may have happened after
        the channel was suspended
      ------------------------------------------------------------------------*/
      QMB_TransferBlocking(wdi_rx_sm[index].rx_ring_rp_pa, 
                           (uint32_t)&wdi_rx_sm[index].rx_ring_rp_value,
                           sizeof(wdi_rx_sm[index].rx_ring_rp_value),
                           QMB_OPERATION_WRITE);

      /*------------------------------------------------------------------------
        Enable the doorbell interrupt.
      ------------------------------------------------------------------------*/
      DOORBELL_EnableInt(IPA_HW_WDI_MBOX_GROUP, 
                         WDI_RX_CONV_RX_CH_TO_MBOX(index));

      /*------------------------------------------------------------------------
        Invalidate the cache of Ring Elements
      ------------------------------------------------------------------------*/          
      wdi_rx_sm[index].re_cache_count     = 0;
      wdi_rx_sm[index].re_cache_rp        = 0;

      /*------------------------------------------------------------------------
        Push a notification to fake a doorbell. If there are items in the ring
        that can be moved to BAM, this fake doorbell will take care of it
        without the need for a new DB from FW. This is an optimization and can
        be removed if there is guarantee from the FW that it will ring DB even
        if the write pointer has not moved since the last DB (applicable for
        suspend -> resume transition)
      ------------------------------------------------------------------------*/
      newNotif.id =  WDI_RX_CONV_RX_CH_TO_MBOX(index);

      /*------------------------------------------------------------------------
        Push the notification into the queue. Ensure that Interrupts are locked
        when doing so.
      ------------------------------------------------------------------------*/
      NOTIF_Push(newNotif, TRUE);

      response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

      /*------------------------------------------------------------------------
        Update the channel state in the shared memory
      ------------------------------------------------------------------------*/
      WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                      index, 
                                      IPA_HW_WDI_CHANNEL_STATE_RUNNING);
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_RX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_rx_sm_resume_ch */
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_enable_ch(uint8_t pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  /*
    Initialize the response params
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_ENABLE;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_RX_CHANNEL;

  uint8_t index = wdi_rx_sm_find_sm_intance(pipe_num);

  wdi_rx_sm[index].rx_dbg_counters.num_WDI_CH_ENABLE++;

  if(index < IPA_HW_MAX_WDI_RX_CHANNELS)
  {
    if(wdi_rx_sm[index].rx_ring_sm_state == WDI_RX_RING_STATE_INITED_DISABLED)
    {
      /*------------------------------------------------------------------------
        Reset and Enable the Bam pipe. This is done here instead of channel
        init since this is the reverse operation of SAP Deinit. On SAP deinit
        we are allowed to drop all data in the BAM pipe.
      ------------------------------------------------------------------------*/
      GSI_Channel_Start(wdi_rx_sm[index].bam_pipe_handle, IPAIF_DIR_CONSUMER);

      /*------------------------------------------------------------------------
        Set the state of the WDI_RX_SM to enabled
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_ENABLED_SUSPEND;

      response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

      /*------------------------------------------------------------------------
        Update the channel state in the shared memory
      ------------------------------------------------------------------------*/
      WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                      index, 
                                      IPA_HW_WDI_CHANNEL_STATE_ENABLED_SUSPEND);
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_RX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_rx_sm_enable_ch */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_disable_ch(uint8_t pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};
  IPAIF_RET_CODE_t stopCmdRetVal;

  /*
    Initialize the response params
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_CH_DISABLE;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_RX_CHANNEL;

  uint8_t index = wdi_rx_sm_find_sm_intance(pipe_num);

  wdi_rx_sm[index].rx_dbg_counters.num_WDI_CH_DISABLE++;

  if(index < IPA_HW_MAX_WDI_RX_CHANNELS)
  {
    if(wdi_rx_sm[index].rx_ring_sm_state == WDI_RX_RING_STATE_ENABLED_SUSPEND)
    {
      
      stopCmdRetVal = GSI_Channel_Stop(wdi_rx_sm[index].bam_pipe_handle);
         if (IPAIF_RET_CODE_FAILURE == stopCmdRetVal)
         {
            response.params.status = IPA_HW_CONS_DISABLE_CMD_GSI_STOP_FAILURE;
            //Write response 
            CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                                   response.raw32b);
            return;
         }


      /*------------------------------------------------------------------------
        Set the state of the WDI_RX_SM to disabled. This is the case where SAP
        deinit has happened. We need to fake as though we have consumed all the
        data in the pipe. We do this by setting the Ring Read Pointer in DDR
        with the value that is the same as the Write Pointer in the Rx ring.
       
        We also advance the read pointer in our ring.
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_INITED_DISABLED;
      
      //get WI value from doorbell and set the RP value to be the same as WI     
      wdi_rx_sm[index].rx_ring_rp_value = 
                                        DOORBELL_GetValue(IPA_HW_WDI_MBOX_GROUP,
                                              WDI_RX_CONV_RX_CH_TO_MBOX(index));

      //set WI value and RI value in local ring. 
      wdi_rx_sm[index].rx_ring.setWi(wdi_rx_sm[index].rx_ring_rp_value);
      wdi_rx_sm[index].rx_ring.setRi(wdi_rx_sm[index].rx_ring_rp_value);
      
      //Disable BAM pipe here - is it needed?
            
      //Update DDR with the new RP      
      QMB_TransferBlocking(wdi_rx_sm[index].rx_ring_rp_pa, 
                           (uint32_t)&wdi_rx_sm[index].rx_ring_rp_value,
                           sizeof(wdi_rx_sm[index].rx_ring_rp_value),
                           QMB_OPERATION_WRITE);

      response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

      /*------------------------------------------------------------------------
        Update the channel state in the shared memory
      ------------------------------------------------------------------------*/
      WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                      index, 
                                      IPA_HW_WDI_CHANNEL_STATE_INITED_DISABLED);
    }
    else
    {
      response.params.status = IPA_HW_2_CPU_WDI_RX_INVALID_FSM_TRANSITION;
    }
  }

  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                         response.raw32b);
} /* wdi_rx_sm_disable_ch */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
uint8_t wdi_rx_sm_init_ch(void)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};
  uint8_t                            index;
  
  uint8_t                            ret_val = GSI_INVALID_VIRT_CH;
  /*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

  for(index = 0; index < IPA_HW_MAX_WDI_RX_CHANNELS; index++) 
  {
    if(wdi_rx_sm[index].bam_pipe_num == GSI_INVALID_VIRT_CH) 
    {
      break;
    }
  }

  /*
    Prepare the common part of the response
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_RX_SET_UP;

  wdi_rx_sm[index].rx_dbg_counters.num_WDI_RX_SET_UP++;

  do 
  {
    if(index >= IPA_HW_MAX_WDI_RX_CHANNELS) 
    {
      /*------------------------------------------------------------------------
        Return an error indicating channel cannot be set up
      ------------------------------------------------------------------------*/
      response.params.status = IPA_HW_2_CPU_MAX_WDI_RX_CHANNELS;
      break;
    }

    const IpaHwWdiRxSetUpCmdData_t *rx_params_ptr = 
                             (IpaHwWdiRxSetUpCmdData_t*)(&gCpuCommDb.lastCmdData);

    //Need these to ensure that an lvalue is passed to the init function
    uint64_t rx_ring_base_pa = rx_params_ptr->rx_ring_base_pa;
    uint64_t rx_ring_size    = rx_params_ptr->rx_ring_size;

    if((rx_ring_base_pa % WDI_IPA_RX_RING_DESC_SZ > 0) || 
       (rx_ring_size    % WDI_IPA_RX_RING_DESC_SZ > 0)   )
    {
      /*------------------------------------------------------------------------
        Address is not naturally aligned to ring element size or ring size is
        not an integral multiple of number of elements.
      ------------------------------------------------------------------------*/
      response.params.status = IPA_HW_2_CPU_WDI_RX_RING_PARAMS_UNALIGNED;
      break;
    }

    /*--------------------------------------------------------------------------
      Initialize the Rx completion ring
    --------------------------------------------------------------------------*/
    if (wdi_rx_sm[index].rx_ring.init(rx_ring_base_pa,
                                      rx_ring_size,
                                      WDI_IPA_RX_RING_DESC_SZ_IN_EXP,
                                      rx_ring_base_pa,
                                      FALSE) != TRUE)
    {
       response.params.status = IPA_HW_2_CPU_WDI_CE_RING_SET_UP_FAILURE;
       break;
    }

    /*--------------------------------------------------------------------------
      Mark this index as being used
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].bam_pipe_num = rx_params_ptr->ipa_pipe_number;

    /*--------------------------------------------------------------------------
      Initialize the Bam pipe and store the handle
      The second parameter to the init indicates the handler of BAM notification
      The third parameter indicates the Rx channel that the notification is
      associated with
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].bam_pipe_handle = 
                                GSI_Channel_Init(wdi_rx_sm[index].bam_pipe_num, 
                                             (uint8_t)WDI_RX_SM,
                                             index,IPAIF_DIR_CONSUMER);
    
    /*--------------------------------------------------------------------------
      Store the Rx Ring Read Pointer location from the Rx set up params
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_rp_pa = rx_params_ptr->rx_ring_rp_pa;

    /*--------------------------------------------------------------------------
      Set the doorbell with the value as 0. This is to wipe out any garbage
      vallue
     
      The mailbox number is identified by adding the index (representing an
      instance of the Rx channel) to the RX Mailbox start index
     
      Note that this will not raise an interrupt.
    --------------------------------------------------------------------------*/
    DOORBELL_SetValue(IPA_HW_WDI_MBOX_GROUP, 
                      WDI_RX_CONV_RX_CH_TO_MBOX(index),
                      0);

    /*-------------------------------------------------------------------------- 
      Set the state of the Rx ring to WDI_RX_RING_STATE_INITED_DISABLED      
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_INITED_DISABLED;

    response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;

    /*--------------------------------------------------------------------------
      Update the channel state in the shared memory
    --------------------------------------------------------------------------*/
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_INITED_DISABLED);

    ret_val = wdi_rx_sm[index].bam_pipe_num;
  }
  while(0); 

  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                             response.raw32b);

  return ret_val;
} /* wdi_rx_sm_init_ch() */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_smi_deinit_ch(uint8_t index)
{
  wdi_rx_sm[index].bam_pipe_handle    = GSI_INVALID_VIRT_CH;
  wdi_rx_sm[index].bam_pipe_num       = GSI_INVALID_VIRT_CH;
  wdi_rx_sm[index].re_cache_count     = 0;
  wdi_rx_sm[index].re_cache_rp        = 0;
  wdi_rx_sm[index].rx_ring_sm_state   = WDI_RX_RING_STATE_UNINITIALIZED;

  wdi_rx_sm[index].rx_ring_rp_pa      = 0;
  wdi_rx_sm[index].rx_ring_rp_value   = 0;
  wdi_rx_sm[index].max_outstanding_pkts   = 0;  

#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_rx_sm[index].pDebug             = &(gIpaStats.wdiStats.rx_ch_stats[index]);
  MemClear((uint32_t)wdi_rx_sm[index].pDebug, (sizeof(IpaHwStatsWDIRxInfoData_t)));
#endif //UC_ENABLE_DEBUG_LOGGING

  wdi_rx_sm[index].current_vdev_id    = WDI_RX_INVALID_VDEV;
  wdi_rx_sm[index].current_fw_desc    = WDI_RX_INVALID_FW_DESC;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_deinit_ch(uint8_t bam_pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {0};

  /*
    Initialize the response params
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_WDI_TEAR_DOWN;

  response.params.status = IPA_HW_2_CPU_WDI_UNKNOWN_RX_CHANNEL;

  uint8_t index = wdi_rx_sm_find_sm_intance(bam_pipe_num);

  wdi_rx_sm[index].rx_dbg_counters.num_WDI_TEAR_DOWN++;

  if(index < IPA_HW_MAX_WDI_RX_CHANNELS)
  { 
    switch (GSI_GetChState(wdi_rx_sm[index].bam_pipe_handle))
    {
      case IPAIF_STATE_STOPED:
         GSI_Channel_Reset(wdi_rx_sm[index].bam_pipe_handle);

        // Fall through case
      case IPAIF_STATE_ALLOCATED:
         GSI_Channel_Deinit(wdi_rx_sm[index].bam_pipe_handle);
         break;

      default:
        assert_ex(FALSE);
    }

    wdi_rx_smi_deinit_ch(index);

    response.params.status = IPA_HW_2_CPU_WDI_CMD_STATUS_SUCCESS;
  }
  
  //Write response
  
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                             response.raw32b);
} /* wdi_rx_sm_deinit_ch() */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_init(void)
{
  /*----------------------------------------------------------------------------
    Initialize the global data structure containing the RX State machine
  ----------------------------------------------------------------------------*/
  for(uint8_t index = 0; index < IPA_HW_MAX_WDI_RX_CHANNELS; index++) 
  {
    wdi_rx_smi_deinit_ch(index);
  }

  ic_fifo.rp = 0;
  ic_fifo.wp = ((WDI_IPA_IMM_CMD_BUFFER_SIZE) - 1);
  for (uint8_t i = 0; i < WDI_IPA_IMM_CMD_BUFFER_SIZE; i++) 
  {
    ic_fifo.wdi_ipa_reg_write_ic_buf_array[i].reserved = 0;
    ic_fifo.wdi_ipa_reg_write_ic_buf_array[i].skip_pipeline_clear = 0;
    ic_fifo.wdi_ipa_reg_write_ic_buf_array[i].offset = IPA_ENDP_INIT_HDR_METADATA_06_OFFST;
    ic_fifo.wdi_ipa_reg_write_ic_buf_array[i].value = 0x010000;
    ic_fifo.wdi_ipa_reg_write_ic_buf_array[i].mask = 0xFFFFFF;
  }
} /* wdi_rx_sm_init_ch() */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint8_t wdi_rx_get_num_re_to_read(uint8_t index)
{
  uint8_t ret_val = 0;

  do 
  {
    /*--------------------------------------------------------------------------
      Set the Write pointer on the ring. The doorbell should contain the current
      Write pointer for the ring
    --------------------------------------------------------------------------*/
    if(0 > wdi_rx_sm[index].rx_ring.setWi(
                                        DOORBELL_GetValue(IPA_HW_WDI_MBOX_GROUP,
                                             WDI_RX_CONV_RX_CH_TO_MBOX(index))))
    {

      ret_val = WDI_IPA_RX_RING_INVALID_NUM_RE_TO_CACHE;

      //TODO Add code to allow reset
      break;
    }

    /*--------------------------------------------------------------------------
      Get the number of ring elements that can be brought in.
    --------------------------------------------------------------------------*/
    ret_val = (uint8_t)wdi_rx_sm[index].rx_ring.getNumConsecutivePendElem();
  }
  while(0); 

  return ret_val;
} //wdi_rx_get_num_re_to_read

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_rx_sm_enable_doorbell(uint8_t index)
{

  /*------------------------------------------------------------------------
    Enable the doorbell interrupt
  ------------------------------------------------------------------------*/
  DOORBELL_EnableInt(IPA_HW_WDI_MBOX_GROUP, 
                     WDI_RX_CONV_RX_CH_TO_MBOX(index));

  /*----------------------------------------------------------------------------
    It is possible that the doorbell was rung just after we checked the
    doorbell value. Check again now that we have enabled doorbell
  ----------------------------------------------------------------------------*/
  uint8_t num_re = wdi_rx_get_num_re_to_read(index);

  if(WDI_RX_SM_CHECK_IF_RE_AVAILABLE(num_re)) 
  {
    notif_t newNotif = {WDI_RX_SM,
                        WDI_DOORBELL,
                        WDI_RX_CONV_RX_CH_TO_MBOX(index),
                        0};

    //Disable the doorbell
    DOORBELL_DisableInt(IPA_HW_WDI_MBOX_GROUP, 
                        WDI_RX_CONV_RX_CH_TO_MBOX(index));

    //Push the notification
    NOTIF_Push(newNotif, TRUE);
  }
  else if(num_re == WDI_IPA_RX_RING_INVALID_NUM_RE_TO_CACHE) 
  {
    /*--------------------------------------------------------------------------
      Set the channel to be in error state
    --------------------------------------------------------------------------*/
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_ERROR,
                                    wdi_rx_sm[index].bam_pipe_num,
                                    IPA_HW_WDI_RX_RING_WP_UPDATE_FAIL);

    /*------------------------------------------------------------------------
      Set the RX SM to Error
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_ERROR;

    //TODO remove this when there is a reset mechanism. Add code to allow reset
    DEBUG_SW_BREAK();
  }

} //wdi_rx_sm_enable_doorbell

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint8_t wdi_rx_sm_get_ring_elements_to_cache(uint8_t index)
{
  /*----------------------------------------------------------------------------
    @return 0 - if QMB was programmed to bring in elements, 
                non-zero  in all other cases which includes the condition where
                RP = WP
                In case RP = WP, this function moves the WDI_RX_SM to the state
                where we wait for DB
  ----------------------------------------------------------------------------*/
  uint8_t ret_val = 0;
  do 
  {
    /*--------------------------------------------------------------------------
      Get the number of ring elements that can be brought in. Update it in the
      State machine
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].re_cache_count = wdi_rx_get_num_re_to_read(index);               

    if(wdi_rx_sm[index].re_cache_count > WDI_IPA_RX_RING_RE_CACHE_MAX_SIZE) 
    {
      //Bail out and put channel to error
      ret_val = IPA_HW_WDI_RX_RING_WP_UPDATE_FAIL;
      break;
    }

    if(wdi_rx_sm[index].re_cache_count != 0) 
    {
      /*------------------------------------------------------------------------
        Program QMB to bring in the Ring elements
      ------------------------------------------------------------------------*/
      QmbNotifParams_t qmb_param = {WDI_RX_SM, index};

      QMB_SendTransfer(wdi_rx_sm[index].rx_ring.getRp(),
                       (uint32_t)(&wdi_rx_sm[index].re_cache),
                       wdi_rx_sm[index].re_cache_count*WDI_IPA_RX_RING_DESC_SZ,
                       QMB_OPERATION_READ,
                       qmb_param);

    }
    else
    {
      /*------------------------------------------------------------------------
        There are no more items in the Ring to be moved to BAM. Move the channel
        to state Waiting for DB
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_RUN_WAIT_DB;

      wdi_rx_sm_enable_doorbell(index);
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
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_ERROR,
                                    wdi_rx_sm[index].bam_pipe_num,
                                    (IPA_HW_WDI_CH_ERRORS)ret_val);

    /*--------------------------------------------------------------------------
      Set the RX SM to Error
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_ERROR;

    //TODO remove this when there is a reset mechanism. Add code to allow reset
    DEBUG_SW_BREAK();
  }
  
  return ret_val; 
} //wdi_rx_sm_get_ring_elements_to_cache

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_rx_sm_process_doorbell(uint8_t index)
{
  if(!WDI_RX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_rx_sm[index].pDebug->num_db++;
#endif //UC_ENABLE_DEBUG_LOGGING

  if(wdi_rx_sm[index].rx_ring_sm_state != WDI_RX_RING_STATE_RUN_WAIT_DB) 
  {
#ifdef UC_ENABLE_DEBUG_LOGGING
    /*------------------------------------------------------------------------
      Ignore DB and record the number of times this happened
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].pDebug->num_unexpected_db++;
#endif //UC_ENABLE_DEBUG_LOGGING
  }
  else if(wdi_rx_sm_get_ring_elements_to_cache(index) == 0)
  {
    /*--------------------------------------------------------------------------
      Successfully programmed QMB to bring in elements
      Update the state to indicate that we're waiting for QMB transfer to
      complete
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_RUN_WAIT_QMB;
  }
  //else the channel would have been put to the correct state in the function
  //"wdi_rx_sm_get_ring_elements_to_cache"

} /* wdi_rx_process_doorbell */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_rx_sm_process_qmb_completion(uint8_t index)
{
  if(!WDI_RX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

  if(wdi_rx_sm[index].rx_ring_sm_state == WDI_RX_RING_STATE_RUN_WAIT_QMB)
  {
    /*--------------------------------------------------------------------------
      Process the ring elements in cache. This function bring in more RE if
      needed.
      It also transitions the State machine to the appropriate state after
      processing the RE in the ring / cache
    --------------------------------------------------------------------------*/
    wdi_rx_sm_process_re_cache(index);
  }

} //wdi_rx_process_qmb_completion

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_rx_sm_handle_bam_int(uint8_t index)
{
  IPAIF_Desc_t* desc_ptr = NULL;
  uint16_t curr_wi = 0;
  uint32_t curr_outstanding = 0;

  if(!WDI_RX_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    DEBUG_SW_BREAK();
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  //Update the counter tracking num bam interrupts handled
  wdi_rx_sm[index].pDebug->num_bam_int_handled++;
#endif //UC_ENABLE_DEBUG_LOGGING

#ifdef TURN_ON_IN_ELESSAR
  /*----------------------------------------------------------------------------
    We can get this notification in any state other than uninitialized
  ----------------------------------------------------------------------------*/
  if(wdi_rx_sm[index].rx_ring_sm_state == WDI_RX_RING_STATE_UNINITIALIZED
     ||
     wdi_rx_sm[index].rx_ring_sm_state == WDI_RX_RING_STATE_INVALID) 
  {
    WDI_CPU_COMM_SetWDIChannelState(WDI_DIRECTION_RX,
                                    index, 
                                    IPA_HW_WDI_CHANNEL_STATE_ERROR,
                                    wdi_rx_sm[index].bam_pipe_num,
                                    IPA_HW_WDI_RX_FSM_ERROR);

    /*--------------------------------------------------------------------------
      Set the RX SM to Error
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_ERROR;

    //TODO remove this when there is a reset mechanism. Add code to allow reset
    DEBUG_SW_BREAK();
  }
#endif

#ifdef UC_ENABLE_DEBUG_LOGGING
  //Update the counter tracking num bam interrupts handled
  wdi_rx_sm[index].pDebug->num_bam_int_handled++;

#endif //UC_ENABLE_DEBUG_LOGGING

  //Get the most recent DB that WLAN FW has written
  curr_wi = DOORBELL_GetValue(IPA_HW_WDI_MBOX_GROUP,
                              WDI_RX_CONV_RX_CH_TO_MBOX(index));

  //Get the num pkts outstanding
  if(curr_wi >= wdi_rx_sm[index].rx_ring_rp_value)
  {
    curr_outstanding =  (curr_wi - wdi_rx_sm[index].rx_ring_rp_value);
  }
  else
  {
    curr_outstanding = 
                   (wdi_rx_sm[index].rx_ring.getRingSize() - 
                    wdi_rx_sm[index].rx_ring_rp_value + curr_wi);
  }

  if(curr_outstanding > wdi_rx_sm[index].max_outstanding_pkts)
  {
    wdi_rx_sm[index].max_outstanding_pkts = curr_outstanding;
#ifdef UC_ENABLE_DEBUG_LOGGING
    wdi_rx_sm[index].pDebug->max_outstanding_pkts = curr_outstanding;
#endif //UC_ENABLE_DEBUG_LOGGING
  }

  /*----------------------------------------------------------------------------
    Get the number of descriptors that were processed by IPA. Some of these desc
    could be immediate commands. We have to count the number of packets moved by
    IPA and report to the WLAN FW as completed.
   
    Updating DDR with read point is not always allowed. We should account for
    the state we are in before updating the read pointer.
  ----------------------------------------------------------------------------*/
  uint32_t num_desc = 
         GSI_ChannelGetNumPendingDescriptors(wdi_rx_sm[index].bam_pipe_handle);

  uint32_t num_pkts = 0;

  while(num_desc > 0)
  {
    desc_ptr = GSI_ChannelGetNextCompletionInfo(wdi_rx_sm[index].bam_pipe_handle);

    #ifdef TURN_ON_IN_ELESSAR
    if(desc_ptr == NULL)
    {
      DEBUG_SW_BREAK();
    }
    else
    #endif
    {
      if(!(desc_ptr->flags & IPAIF_DESC_FLAG_IMM_CMD))
      {
        //Not an immediate command
        num_pkts++;
      }
      else
      {
         //Immediate cmd descriptor processed
         ic_fifo.wp = (ic_fifo.wp + 1) % WDI_IPA_IMM_CMD_BUFFER_SIZE;
      }
    }
    num_desc--;
  }

  if(
     (WDI_RX_SM_IS_RUNNING_STATE(wdi_rx_sm[index].rx_ring_sm_state)) ||
     (wdi_rx_sm[index].rx_ring_sm_state == WDI_RX_RING_STATE_ENABLED_SUSPEND)
    )
  {
    /*----------------------------------------------------------------------------
      Advance the read pointer by the number of descriptors processed
    ----------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_rp_value = ((wdi_rx_sm[index].rx_ring_rp_value + 
                                                                      num_pkts) %
                                          wdi_rx_sm[index].rx_ring.getRingSize());

    /*----------------------------------------------------------------------------
      Update the statistics about the number of packets processed
    ----------------------------------------------------------------------------*/
#ifdef UC_ENABLE_DEBUG_LOGGING
  wdi_rx_sm[index].pDebug->num_pkts_processed += num_pkts;

  //Log the BAM FIFO state
  GSI_LogFifoState(wdi_rx_sm[index].bam_pipe_handle, 
                   &(wdi_rx_sm[index].pDebug->bam_stats));

  //Log the Rx Indication ring state
  wdi_rx_sm[index].rx_ring.logRingState(wdi_rx_sm[index].rx_ring_rp_value, 
                                        &(wdi_rx_sm[index].pDebug->rx_ind_ring_stats));
#endif ///UC_ENABLE_DEBUG_LOGGING

  }
  else
  {
    /*----------------------------------------------------------------------------
      Update the stats about the number of completions we received in disabled or
      uninitialized state
    ----------------------------------------------------------------------------*/
#ifdef UC_ENABLE_DEBUG_LOGGING
    wdi_rx_sm[index].pDebug->num_pkts_in_dis_uninit_state += num_pkts;
#endif ///UC_ENABLE_DEBUG_LOGGING
  }

  /*----------------------------------------------------------------------------
    Update the Read pointer in DDR using a blocking write
    Do this only if we are in running state
  ----------------------------------------------------------------------------*/
  if(WDI_RX_SM_IS_RUNNING_STATE(wdi_rx_sm[index].rx_ring_sm_state))
  {
    
    QMB_TransferBlocking(wdi_rx_sm[index].rx_ring_rp_pa, 
                         (uint32_t)&wdi_rx_sm[index].rx_ring_rp_value,
                         sizeof(wdi_rx_sm[index].rx_ring_rp_value),
                         QMB_OPERATION_WRITE);
  }

  if(wdi_rx_sm[index].rx_ring_sm_state == WDI_RX_RING_STATE_RUN_WAIT_BAM)
  {
    /*--------------------------------------------------------------------------
      If we are in WAIT_FOR_BAM state, it indicates that we have some REs in
      cache already
    --------------------------------------------------------------------------*/
    wdi_rx_sm_process_re_cache(index);
  }

  //For any other state, this is a no-op.

} /* wdi_rx_sm_handle_bam_int */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void wdi_rx_sm_process_re_cache(uint8_t index)
{
  uint8_t data_posted = FALSE;
  uint32_t num_re_translated = 0;

  /*----------------------------------------------------------------------------
    Get the number of BAM descriptors available  
  ----------------------------------------------------------------------------*/
  uint8_t num_bam_desc_avail = 
       GSI_ChannelGetNumAvailableDescriptors(wdi_rx_sm[index].bam_pipe_handle);


  //Initialize the local read pointer into the RE cache
  uint8_t cache_rp = wdi_rx_sm[index].re_cache_rp;
  
  while((num_bam_desc_avail > 0) && (wdi_rx_sm[index].re_cache_count > 0))  
  {
    if( (wdi_rx_sm[index].current_vdev_id != 
                                    wdi_rx_sm[index].re_cache[cache_rp].vdev_id ) || (wdi_rx_sm[index].current_fw_desc != 
                                    wdi_rx_sm[index].re_cache[cache_rp].fw_desc ))
    {
       assert_ex(ic_fifo.rp != ic_fifo.wp);
      
       ic_fifo.wdi_ipa_reg_write_ic_buf_array[ic_fifo.rp].value = (((ic_fifo.wdi_ipa_reg_write_ic_buf_array[ic_fifo.rp].value) & (~(0xFFFF))) | 
                                                                   ((wdi_rx_sm[index].re_cache[cache_rp].vdev_id) << 8 )| (wdi_rx_sm[index].re_cache[cache_rp].fw_desc));
      /*----------------------------------------------------------------------
        Current Vdev id/Fw_Desc in meta data reg is different from the
        next one in the cache. Need to write the immediate command
        into the BAM pipe
       
        Should we OR the EOT here?
      ----------------------------------------------------------------------*/
      GSI_ChannelQueueTransfer(wdi_rx_sm[index].bam_pipe_handle,
                              (uint16_t)IPA_IMM_CMD_REG_WRITE_OPCODE,
                              ((uint32_t)(&(ic_fifo.wdi_ipa_reg_write_ic_buf_array[ic_fifo.rp])) + IPA_UC_IRAM_START_PHYS),
                              (uint8_t)IPAIF_DESC_FLAG_IMM_CMD|IPAIF_DESC_FLAG_EOT);

      ic_fifo.rp = (ic_fifo.rp + 1) % WDI_IPA_IMM_CMD_BUFFER_SIZE;

#ifdef UC_ENABLE_DEBUG_LOGGING
      if (wdi_rx_sm[index].current_vdev_id != 
                                    wdi_rx_sm[index].re_cache[cache_rp].vdev_id)  
      {
      /*----------------------------------------------------------------------
        Store the vdev id in the state machine
      ----------------------------------------------------------------------*/
        wdi_rx_sm[index].current_vdev_id = wdi_rx_sm[index].re_cache[cache_rp].vdev_id; //vdev_id change detected
        wdi_rx_sm[index].pDebug->num_ic_inj_vdev_change++; 
      }
      if (wdi_rx_sm[index].current_fw_desc != 
                                    wdi_rx_sm[index].re_cache[cache_rp].fw_desc) 
      {
        /*----------------------------------------------------------------------
          Store the fw desc in the state machine
        ----------------------------------------------------------------------*/
        wdi_rx_sm[index].current_fw_desc = wdi_rx_sm[index].re_cache[cache_rp].fw_desc; //fw_desc change detected
        wdi_rx_sm[index].pDebug->num_ic_inj_fw_desc_change++;
      }
#endif //UC_ENABLE_DEBUG_LOGGING
    }
    else
    {
      /*------------------------------------------------------------------------
        Translate the Ring element into BAM descriptor.
      ------------------------------------------------------------------------*/
      GSI_ChannelQueueTransfer(wdi_rx_sm[index].bam_pipe_handle,
                              wdi_rx_sm[index].re_cache[cache_rp].pkt_len,
                              wdi_rx_sm[index].re_cache[cache_rp].pkt_ptr,
                              (uint8_t)IPAIF_DESC_FLAG_EOT);


      //Increment the read pointer to the RE cache
      cache_rp++;

      /*------------------------------------------------------------------------
       Decrement the re_cache_count
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].re_cache_count--;

      /*------------------------------------------------------------------------
        Increment the number of RE translated in this call to this function
      ------------------------------------------------------------------------*/
      num_re_translated++;
    }
    data_posted = TRUE;
    num_bam_desc_avail--;
  } //loop to queue descriptors

  /*----------------------------------------------------------------------------
    Write the new WP into BAM_P_EVENT_REG if applicable.
  ----------------------------------------------------------------------------*/
  if(data_posted)
  {
    GSI_Channel_TriggerDoorbell(wdi_rx_sm[index].bam_pipe_handle);

    /*--------------------------------------------------------------------------
      Advance the read pointer in the ring as we have pushed the RE to BAM.
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring.advanceRi(num_re_translated);
  }

#ifdef UC_ENABLE_DEBUG_LOGGING
  //Log the BAM FIFO state
  GSI_LogFifoState(wdi_rx_sm[index].bam_pipe_handle, 
                      &(wdi_rx_sm[index].pDebug->bam_stats));

  //Log the Rx Indication ring state
  wdi_rx_sm[index].rx_ring.logRingState(wdi_rx_sm[index].rx_ring_rp_value, 
                                        &(wdi_rx_sm[index].pDebug->rx_ind_ring_stats));
#endif ///UC_ENABLE_DEBUG_LOGGING


  /*--------------------------------------------------------------------------
    Check if we still have more RE in cache. If yes, then we should move to
    a state where we wait for BAM to become available
  --------------------------------------------------------------------------*/
  if(wdi_rx_sm[index].re_cache_count > 0)
  {
    /*------------------------------------------------------------------------
      Store the read pointer in the WDI_RX_SM. When bam becomes available,
      we have to start processing RE from this index in the RE cache
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].re_cache_rp = cache_rp;
    /*------------------------------------------------------------------------
      We have ring elements in cache but are unable to move them to BAM pipe.
      Move the WDI RX SM to a state where it is waiting for space to become
      available in the descriptor FIFO.
     
      Break from the loop
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_RUN_WAIT_BAM;
  } //re_cache_count > 0
  else
  {
    /*------------------------------------------------------------------------
      Reset the re_cache_rp in the state machine as it will be used as the
      read pointer when new REs are brought into cache
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].re_cache_rp = 0;

    /*------------------------------------------------------------------------
      Bring in more RE into cache
     
      if the return valud of the function is non-zero, we cannot bring in more
      ring elements. Either the channel is in error or we have no more Ring
      elements to bring in. If the former happens, channel is moved to error
      state and a CPU error event indicating WDI error is raised. In the latter,
      the WDI_RX_SM is moved to a state waiting for doorbell.
    ------------------------------------------------------------------------*/
    if(wdi_rx_sm_get_ring_elements_to_cache(index) == 0)
    {
      /*------------------------------------------------------------------------
        Successfully programmed QMB to bring in elements
        Update the state to indicate that we're waiting for QMB transfer to
        complete
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_RUN_WAIT_QMB;
    }

  } // re_cache_count = 0

} //wdi_rx_sm_process_re_cache

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#if 0
void wdi_rx_sm_process_re_cache_old(uint8_t index)
{
  uint8_t data_posted = FALSE;
  /*----------------------------------------------------------------------------
    Get the number of BAM descriptors available  
  ----------------------------------------------------------------------------*/

  uint8_t num_bam_desc_avail = 
       BAM_PipeGetNumOfAvailableDescriptors(wdi_rx_sm[index].bam_pipe_handle);

  /*--------------------------------------------------------------------------
    Compute the number of REs that can be translated to BAM descriptors. This
    is the minimum of the two values.
   
    Note that the actual number of RE that can be translated to BAM desc is
    lesser than this since we may have to introduce descriptors for the Reg
    Write IC
  --------------------------------------------------------------------------*/
  uint8_t num_re_to_translate = 
                     ((num_bam_desc_avail < wdi_rx_sm[index].re_cache_count) ? 
                                                           num_bam_desc_avail:
                                             wdi_rx_sm[index].re_cache_count);


  //Initialize the local read pointer into the RE cache
  uint8_t cache_rp = wdi_rx_sm[index].re_cache_rp;
  

  for(int loop_index = 0; loop_index < num_re_to_translate; loop_index++) 
  {
    if(wdi_rx_sm[index].current_vdev_id != 
                                    wdi_rx_sm[index].re_cache[cache_rp].vdev_id)
    {
      if((num_re_to_translate - loop_index) < 2)
      {
        //Cannot accommodate the Immediate command and the pkt following it
        break;
      }
      else
      {
        /*----------------------------------------------------------------------
          Current Vdev id in meta data reg is different from the next one in the
          cache. Need to write the immediate command into the BAM pipe
         
          Should we OR the EOT here?
        ----------------------------------------------------------------------*/
        BAM_PipeQueueDescriptor(wdi_rx_sm[index].bam_pipe_handle,
                                (uint16_t)IPA_IMM_CMD_REG_WRITE_OPCODE,
                                (uint32_t)&(wdi_ipa_reg_write_ic_buf_array[(wdi_rx_sm[index].re_cache[cache_rp].vdev_id % WDI_RX_MAX_VDEV)]),
                                (uint8_t)BAM_DESC_FLAG_IMM_CMD);
        /*----------------------------------------------------------------------
          Decrement the num_re_to_translate by one since we have consumed one 
          desc for the immediate command
        ----------------------------------------------------------------------*/
        num_re_to_translate--;

        /*----------------------------------------------------------------------
          Store the vdev id in the state machine
        ----------------------------------------------------------------------*/
        wdi_rx_sm[index].current_vdev_id = 
                                    wdi_rx_sm[index].re_cache[cache_rp].vdev_id;

      }
    } //vdev_id change detected

    /*--------------------------------------------------------------------------
      Translate the Ring element into BAM descriptor.
    --------------------------------------------------------------------------*/
    BAM_PipeQueueDescriptor(wdi_rx_sm[index].bam_pipe_handle,
                            wdi_rx_sm[index].re_cache[cache_rp].pkt_len,
                            wdi_rx_sm[index].re_cache[cache_rp].pkt_ptr,
                            (uint8_t)BAM_DESC_FLAG_EOT);


    /*--------------------------------------------------------------------------
      Note the fact that we posted an immediate command
    --------------------------------------------------------------------------*/
    data_posted = TRUE;

    //Increment the read pointer to the RE cache
    cache_rp++;

    /*--------------------------------------------------------------------------
     Decrement the re_cache_count
    --------------------------------------------------------------------------*/
    wdi_rx_sm[index].re_cache_count--;
  } //loop to queue descriptors

  /*----------------------------------------------------------------------------
    Write the new WP into BAM_P_EVENT_REG if applicable.
  ----------------------------------------------------------------------------*/
  if(data_posted)
  {
    BAM_PipeStart(wdi_rx_sm[index].bam_pipe_handle);
  }

  /*--------------------------------------------------------------------------
    Check if we still have more RE in cache. If yes, then we should move to
    a state where we wait for BAM to become available
  --------------------------------------------------------------------------*/
  if(wdi_rx_sm[index].re_cache_count > 0)
  {
    /*------------------------------------------------------------------------
      Store the read pointer in the WDI_RX_SM. When bam becomes available,
      we have to start processing RE from this index in the RE cache
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].re_cache_rp = cache_rp;
    /*------------------------------------------------------------------------
      We have ring elements in cache but are unable to move them to BAM pipe.
      Move the WDI RX SM to a state where it is waiting for space to become
      available in the descriptor FIFO.
     
      Break from the loop
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_RUN_WAIT_BAM;
  } //re_cache_count > 0
  else
  {
    /*------------------------------------------------------------------------
      Reset the re_cache_rp in the state machine as it will be used as the
      read pointer when new REs are brought into cache
    ------------------------------------------------------------------------*/
    wdi_rx_sm[index].re_cache_rp = 0;

    /*------------------------------------------------------------------------
      Bring in more RE into cache
     
      if the return valud of the function is non-zero, we cannot bring in more
      ring elements. Either the channel is in error or we have no more Ring
      elements to bring in. If the former happens, channel is moved to error
      state and a CPU error event indicating WDI error is raised. In the latter,
      the WDI_RX_SM is moved to a state waiting for doorbell.
    ------------------------------------------------------------------------*/
    if(wdi_rx_sm_get_ring_elements_to_cache(index) == 0)
    {
      /*------------------------------------------------------------------------
        Successfully programmed QMB to bring in elements
        Update the state to indicate that we're waiting for QMB transfer to
        complete
      ------------------------------------------------------------------------*/
      wdi_rx_sm[index].rx_ring_sm_state = WDI_RX_RING_STATE_RUN_WAIT_QMB;
    }

  } // re_cache_count = 0

} //wdi_rx_sm_process_re_cache_old
#endif
#endif //UC_FEATURE_WDI
