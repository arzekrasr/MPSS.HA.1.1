
/*=========================================================================*//**
    @file  offload_cpu_comm.cpp

    @brief Implements CPU communication interface with IPA driver. This is
           used to implement the OFFLOAD functionality
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2017 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_OFFLOAD
#include "cpu_comm.h"
#include "offload_cpu_comm.h"
#include "ipa_hw_interface_i.h"
#include "ipa_hw_interface_offload.h"
#include "hal.h"
#include "qmb.h"

#ifdef UC_FEATURE_ETH
  #include "eth_ipa_to_eth_ring_sm.h"
#endif


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void OFFLOAD_CPU_COMM_ProcessNotification(notif_t *curNotif)
{
  uint8_t cmdOp = curNotif->payload;

  //Command params are present in the shared memory (if needed in more than
  //once place in this function)

  //Fetch the command paramters
  if((IPA_CPU_2_HW_CMD_OFFLOAD_CHANNEL_SET_UP  == cmdOp)  || 
     (IPA_CPU_2_HW_CMD_OFFLOAD_TEAR_DOWN == cmdOp))
  {
   /* 
     Note that the command params in the shared memory is intact and is pointing
     to the system address where the parameters are stored.

     read init parameters at once by blocking QMB read
   */

    QMB_TransferBlocking(gCpuCommDb.pSharedMem->cmdParams_lo,
                       (uint32_t)(&gCpuCommDb.lastCmdData[0]),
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
   case IPA_CPU_2_HW_CMD_OFFLOAD_CHANNEL_SET_UP:
   {
     IpaHwOffloadSetUpCmdData_t *cmd_params =  
                           (IpaHwOffloadSetUpCmdData_t *)(&gCpuCommDb.lastCmdData);
     switch( cmd_params->protocol) 
     {
       case  IPA_HW_FEATURE_ETH:
       {
         (void)eth_ipa_to_ring_sm_init_ch( );
         break;
       }
       default :  
	   	 assert_ex(0);
         break;
     }
   }
   break;


   case IPA_CPU_2_HW_CMD_OFFLOAD_TEAR_DOWN:
   {
     IpaHwOffloadCommonChCmdData_t *cmd_params =  
                           (IpaHwOffloadCommonChCmdData_t *)(&gCpuCommDb.lastCmdData);
     switch( cmd_params->protocol) 
     {
       case  IPA_HW_FEATURE_ETH:
       {
         uint8_t pipe_num = (uint8_t)cmd_params->CommonCh_params.EthCommonCh_params.params.ipa_pipe_number;
         eth_ipa_to_ring_sm_deinit_ch(pipe_num);
         break;
       }
       default :
          break;
     }
     break;
   }
  
   default:
   {
     IpaHwCpuCmdCompletedResponseData_t response = {{0}};
     response.params.originalCmdOp = cmdOp;
     response.params.status = IPA_HW_INVALID_OPCODE;

     //Write the response back to CPU
     CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
                               response.raw32b, TRUE);
   }

   break;
  } //switch cmdOp

} //OFFLOAD_CPU_COMM_ProcessNotification


#endif // UC_FEATURE_OFFLOAD
