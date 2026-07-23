
/*=========================================================================*//**
    @file  wdi_cpu_comm.cpp

    @brief Implements CPU communication interface with IPA driver. This is
           used to implement the WDI functionality
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_WDI
#include "cpu_comm.h"
#include "wdi_cpu_comm.h"
#include "ipa_hw_interface_i.h"
#include "hal.h"
#include "wdi_tx_sm.h"
#include "wdi_rx_sm.h"
#include "qmb.h"


typedef enum{
  WDI_DIRECTION_INVALID = 0x0,
  WDI_DIRECTION_TX_PATH = 0x1,
  WDI_DIRECTION_RX_PATH = 0x2
}wdi_cpu_comm_dir_type;

//#ifdef UC_FEATURE_POWER_COLLAPSE
//PRAGMA_PLACE_DATA_IN_PCDATA
//#endif
static wdi_cpu_comm_dir_type wdi_cpu_comm_db[HAL_IPAIF_NUM_OF_PIPES];

/*============================================================================== 
                             Forward declaration
==============================================================================*/
/**
 * @brief Writes Channel error event and generates interrupt
 *  
 * @param ipa_pipe_num 
 *                   IPA pipe number if we encounter a Ch error
 * @param ch_error_info 
 *                   Information about the channel error that
 *                   occured
*/
void wdi_generate_channel_error(uint8_t ipa_pipe_num, 
                                IPA_HW_WDI_CH_ERRORS ch_error_info);


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void WDI_CPU_COMM_Init(void)
{
  for(uint8_t index = 0; index < HAL_IPAIF_NUM_OF_PIPES; index++)
  {
    wdi_cpu_comm_db[index] = WDI_DIRECTION_INVALID;
  }

}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void WDI_CPU_COMM_ProcessNotification(notif_t& curNotif)
{
    uint8_t cmdOp = curNotif.payload;

	//Command params are present in the shared memory (if needed in more than
	//once place in this function)

	//Fetch the command paramters
    if((IPA_CPU_2_HW_CMD_WDI_TX_SET_UP  == cmdOp) || 
       (IPA_CPU_2_HW_CMD_WDI_RX_SET_UP  == cmdOp) )
    {
	   /* 
		 Note that the command params in the shared memory is intact and is pointing
	     to the system address where the parameters are stored.
	   
	     read init parameters at once by blocking QMB read
	   */

	   QMB_TransferBlocking(gCpuCommDb.pSharedMem->cmdParams_lo,
				            (uint32_t)&gCpuCommDb.lastCmdData[0],
				            IPA_HW_MAX_CMD_SIZE,
			                QMB_OPERATION_READ);
	}
    else
    {
	  //Copy the immediate parameters into the first index of command data array.
	  gCpuCommDb.lastCmdData[0] = gCpuCommDb.pSharedMem->cmdParams_lo;
	}

	/* 
	  Handle the command based on command Opcode
	*/
    switch(cmdOp)
    {
       case IPA_CPU_2_HW_CMD_WDI_TX_SET_UP:
         {
           uint8_t pipe_num = wdi_tx_sm_init_ch();

           if(pipe_num < HAL_IPAIF_NUM_OF_PIPES)
           {
             wdi_cpu_comm_db[pipe_num] = WDI_DIRECTION_TX_PATH;
           }
         }
         break;


       case IPA_CPU_2_HW_CMD_WDI_RX_SET_UP:
         {
           uint8_t pipe_num = wdi_rx_sm_init_ch();

           if(pipe_num < HAL_IPAIF_NUM_OF_PIPES)
           {
             wdi_cpu_comm_db[pipe_num] = WDI_DIRECTION_RX_PATH;
           }
         }
         break;

       case IPA_CPU_2_HW_CMD_WDI_RX_EXT_CFG:
         {
           wdi_rx_sm_process_ext_cfg_req();
         }
         break;

       /*-----------------------------------------------------------------------
         Consider having an array of function pointers and dispatch based on
         cmd_op and Direction.
        
         This can be considered for all the commands that are common to Tx and
         Rx path
       -----------------------------------------------------------------------*/
       case IPA_CPU_2_HW_CMD_WDI_CH_ENABLE:
         {
           uint8_t pipe_num = (uint8_t)(gCpuCommDb.lastCmdData[0]);
           if(wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_TX_PATH)
           {
             wdi_tx_sm_enable_ch(pipe_num);
           }
           else if (wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_RX_PATH)
           {
             wdi_rx_sm_enable_ch(pipe_num);
           }
           else
           {
             DEBUG_SW_BREAK();
           }
         }
         break;

       case IPA_CPU_2_HW_CMD_WDI_CH_DISABLE:
         {
           uint8_t pipe_num = (uint8_t)(gCpuCommDb.lastCmdData[0]);
           if(wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_TX_PATH)
           {
             wdi_tx_sm_disable_ch(pipe_num);
           }
           else if (wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_RX_PATH)
           {
             wdi_rx_sm_disable_ch(pipe_num);
           }
           else
           {
             DEBUG_SW_BREAK();
           }
         }
         break;

       case IPA_CPU_2_HW_CMD_WDI_CH_SUSPEND:
         {
           uint8_t pipe_num = (uint8_t)(gCpuCommDb.lastCmdData[0]);
           if(wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_TX_PATH)
           {
             wdi_tx_sm_suspend_ch(pipe_num);
           }
           else if (wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_RX_PATH)
           {
             wdi_rx_sm_suspend_ch(pipe_num);
           }
           else
           {
             DEBUG_SW_BREAK();
           }
         }
         break;

       case IPA_CPU_2_HW_CMD_WDI_CH_RESUME:
         {
           uint8_t pipe_num = (uint8_t)(gCpuCommDb.lastCmdData[0]);
           if(wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_TX_PATH)
           {
             wdi_tx_sm_resume_ch(pipe_num);
           }
           else if (wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_RX_PATH)
           {
             wdi_rx_sm_resume_ch(pipe_num);
           }
           else
           {
             DEBUG_SW_BREAK();
           }
         }
         break;

       case IPA_CPU_2_HW_CMD_WDI_TEAR_DOWN:
         {
           uint8_t pipe_num = (uint8_t)(gCpuCommDb.lastCmdData[0]);
           if(wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_TX_PATH)
           {
             wdi_tx_sm_deinit_ch(pipe_num);
           }
           else if (wdi_cpu_comm_db[pipe_num] == WDI_DIRECTION_RX_PATH)
           {
             wdi_rx_sm_deinit_ch(pipe_num);
           }
           else
           {
             DEBUG_SW_BREAK();
           }
           //reset the direction for this pipe number
           wdi_cpu_comm_db[pipe_num] = WDI_DIRECTION_INVALID;

         }
         break;
       default:
         {
           IpaHwCpuCmdCompletedResponseData_t response = {0};
           response.params.originalCmdOp = cmdOp;
           response.params.status = IPA_HW_INVALID_OPCODE;

           //Write the response back to CPU
           CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                               response.raw32b);
         }

         break;
    } //switch cmdOp

} //WDI_CPU_COMM_ProcessNotification

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void WDI_CPU_COMM_SetWDIChannelState
(
  uint8_t                   channelDir,
  uint8_t                   channelNum, 
  IPA_HW_WDI_CHANNEL_STATES state,
  uint8_t                   ipa_pipe_num,
  IPA_HW_WDI_CH_ERRORS      ch_error_info
)
{
  /*
    We can get the offset into the shared memory for a channel using the logic
    below:
   
    offset = (channel_num < 1) | channel_dir
   
    Example table:
   
    Ch Num    Ch Dir     Offset
    0 (0b0)   Tx (0)     0
    0 (0b0)   Rx (1)     1
    1 (0b1)   Tx (0)     2
    1 (0b1)   Rx (1)     3
    2 (0b10)  Tx (0)     4
    2 (0b10)  Rx (1)     5
    3 (0b11)  Tx (0)     6
    3 (0b11)  Rx (1)     7
  */
  
   uint8_t* pState = (uint8_t*)((uint32_t)(&(gCpuCommDb.pSharedMem->wdi_tx_ch_0_state)) + 
                                ((channelNum << 1)| channelDir));

   *pState = (uint8_t)state;

   if(state == IPA_HW_WDI_CHANNEL_STATE_ERROR)
   {
     wdi_generate_channel_error(ipa_pipe_num, ch_error_info);
   }

} //WDI_CPU_COMM_SetWDIChannelState

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void wdi_generate_channel_error(uint8_t ipa_pipe_num, IPA_HW_WDI_CH_ERRORS ch_error_info)
{
  IpaHwWdiErrorEventData_t event_data = {0};

  event_data.params.wdi_error_type  = IPA_HW_WDI_CHANNEL_ERROR;
  event_data.params.ipa_pipe_number = ipa_pipe_num;
  event_data.params.wdi_ch_err_type = (uint8_t)ch_error_info;

  CPU_COMM_WriteEvent((uint8_t)IPA_HW_2_CPU_EVENT_WDI_ERROR, event_data.raw32b);

} //wdi_generate_channel_error

#endif // UC_FEATURE_WDI
