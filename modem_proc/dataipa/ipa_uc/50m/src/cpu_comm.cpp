/*=========================================================================*//**
    @file  cpu_comm.cpp

    @brief Implements the A7 (master) to uC (slave) communication interface 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "cpu_comm.h"
#include "services.h"
#include "systick.h"
#include "bam.h"
#include "ipa_hw_interface.h"

/**
 * @brief   The maximum number of words that can be copied to 
 *          the bounce buffer in a single QMB transaction
 *  
 * @note    Restricting to 44 bytes to bring in atleast one
 *          context array element
*/
#define MAX_BOUNCE_BUFFER_SIZE_IN_BYTES 44

cpuCommDb_t gCpuCommDb;	/**< The cpu comm global database */
static uint8_t gMemcopyBuffer[MAX_BOUNCE_BUFFER_SIZE_IN_BYTES];

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t gMemCpyStartSysTick;
uint32_t gMemCpyStopSysTick;
uint32_t gMemCpyStartTag;
uint32_t gMemCpyStopTag;
//PRAGMA_PLACE_CODE_IN_DRAM
void ipa0Int_Handler(void) __irq
{
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

   static notif_t newNotif = {IMPLICIT_CTXT,CPU_COMM,0,0};

   //clear interrupt
   HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 0 ,1);

   //clear out the stale response and event irqs from our uC EE. This will help track
   //if uC does send a response IRQ to this cmd that is being pushed in.
   HWIO_OUTI(IPA_IRQ_CLR_EE_n, HAL_EE_UC, 
             (1 << HWIO_SHFT(IPA_IRQ_CLR_EE_n, UC_IRQ_1_CLR))); //Resp Irq
   HWIO_OUTI(IPA_IRQ_CLR_EE_n, HAL_EE_UC, 
             (1 << HWIO_SHFT(IPA_IRQ_CLR_EE_n, UC_IRQ_0_CLR))); //Event Irq
   
   //send notification
   NOTIF_Push(newNotif, FALSE);

   // Profile MEMCPY
   if (IPA_CPU_2_HW_CMD_MEMCPY == gCpuCommDb.pSharedMem->cmdOp) 
   {
      // load timer
      gMemCpyStartSysTick = sysTick_get();
      gMemCpyStartTag = HWIO_IN(IPA_TAG_TIMER);
   }
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
uint32_t* CPU_COMM_GetLastCmdParams(void)
{
   return &gCpuCommDb.lastCmdData[0];
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void CPU_COMM_UpdateUcWarn(IPA_HW_WARNINGS warn)
{
   gCpuCommDb.pSharedMem->warningCounter += (uint8_t)warn;
   NOTIF_HandleSystemError(IPA_HW_ERROR_NONE, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void CPU_COMM_WriteEvent(uint8_t opcode, uint32_t params)
{
   out_dword(&gCpuCommDb.pSharedMem->eventParams, params);

   gCpuCommDb.pSharedMem->eventOp = opcode;
	
   //trigger interrupt
   HWIO_OUT(IPA_SET_UC_IRQ_ALL_EES, 1 << HWIO_SHFT(IPA_SET_UC_IRQ_ALL_EES, SET_UC_IRQ_0));
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void CPU_COMM_WriteResponse(uint8_t opcode, uint32_t params, uint8_t sendIrq)
{
   out_dword(&gCpuCommDb.pSharedMem->responseParams, params);
   gCpuCommDb.pSharedMem->responseOp = opcode;
	
   if (TRUE == sendIrq)
   {
     //trigger interrupt
     HWIO_OUT(IPA_SET_UC_IRQ_ALL_EES, 1 << HWIO_SHFT(IPA_SET_UC_IRQ_ALL_EES, SET_UC_IRQ_1));
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void CPU_COMM_ProcessCommand(notif_t& curNotif)
{
   IpaHwCpuCmdCompletedResponseData_t response={0};

   response.params.status = IPA_HW_ERROR_NONE;
   response.params.originalCmdOp = curNotif.payload;

   //Command params are present in the shared memory (if needed in this function)
   //Function to handle all the common commands

   if (IPA_CPU_2_HW_CMD_UPDATE_FLAGS == curNotif.payload)
   {
      //Copy the immediate parameters into the global variable to hold the flags.
      gUserFlags = gCpuCommDb.pSharedMem->cmdParams_lo;
   }
   else if (IPA_CPU_2_HW_CMD_ERR_FATAL == curNotif.payload)
   {
      NOTIF_HandleSystemError(IPA_HW_ERROR_NONE, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
   }
   else if ((IPA_CPU_2_HW_CMD_CLK_UNGATE == curNotif.payload) || 
            (IPA_CPU_2_HW_CMD_CLK_GATE == curNotif.payload))
   {
      
#ifdef UC_FEATURE_RPM_CLK_GATE 
      //If RPM Clk Gate/Ungate is enabled we ignore this cmd from CPU and send a response immediately
      CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b, FALSE);
      return;
#else
      if (IPA_CPU_2_HW_CMD_CLK_GATE == curNotif.payload)
      {
         /* For now we are only disabling systick and DBs. Assumption is that no other IRQs should
            fire when IPA is about to be clk gated. Revisit if necessary */
         //Disable Systick
         SCS.SysTick.Ctrl = 0;

         //disable DB interrupt
         NVIC_DisableIrq(NVIC_DRV_MBOX_0_IRQ);

         gIpaStats.commonStats.NumClkGateReq++;
      }
      else if (IPA_CPU_2_HW_CMD_CLK_UNGATE == curNotif.payload)
      { 
         //Enable Systick
         SCS.SysTick.Ctrl = CLKSOURCE_SLOW_CLK|SYSTICK_INT_ENABLE|SYSTICK_COUNTER_ENABLE;
      
         //enable DB interrupt
         NVIC_EnableIrq(NVIC_DRV_MBOX_0_IRQ);
      
         gIpaStats.commonStats.NumClkUngateReq++;
      }

      /* Post a self notification to drain out any pending notifications before we send a
         response to CPU. Necessary for Clock gating case since the expectation is uC will
         goto WFI after sending response to CPU
         Not needed for Clock ungate case. However since we need to send a response later 
         without firing resp IRQ, we post notification for both cases */
      notif_t newNotif = {IMPLICIT_CTXT,CLK_STATE_CHG,0,curNotif.payload};
      NOTIF_Push(newNotif, TRUE);

      //Note: We are not sending CPU response right away. 
      return;
#endif /* UC_FEATURE_RPM_CLK_GATE */
   }
   else if (IPA_CPU_2_HW_CMD_MEMCPY == curNotif.payload)
   {
      uint32_t completed_bytes = 0;
      uint32_t bytes_to_copy;
      IpaHwMemCopyData_t memCopyCmdParams;
      uint32_t cmdParams = gCpuCommDb.pSharedMem->cmdParams_lo;

      //Read the memcpy cmd params
      QMB_TransferBlocking((uint32_t)cmdParams,
                           (uint32_t)&memCopyCmdParams,
                           sizeof(IpaHwMemCopyData_t),
                           QMB_OPERATION_READ);

      while (completed_bytes < memCopyCmdParams.source_buffer_size)
      {
         bytes_to_copy = ((memCopyCmdParams.source_buffer_size - completed_bytes) <= MAX_BOUNCE_BUFFER_SIZE_IN_BYTES ) ? 
                         (memCopyCmdParams.source_buffer_size - completed_bytes) : 
                          MAX_BOUNCE_BUFFER_SIZE_IN_BYTES;
         //Get the data from source to local buffer
         QMB_TransferBlocking(memCopyCmdParams.source_addr+completed_bytes, 
                              (uint32_t)&gMemcopyBuffer[0], 
                              bytes_to_copy, 
                              QMB_OPERATION_READ);

         //Write the data to the destination buffer
         QMB_TransferBlocking(memCopyCmdParams.destination_addr+completed_bytes, 
                              (uint32_t)&gMemcopyBuffer[0], 
                              bytes_to_copy, 
                              QMB_OPERATION_WRITE);

         completed_bytes += bytes_to_copy;
      }

      CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b, FALSE);

      //profile 
      gMemCpyStopSysTick = sysTick_get();
      gMemCpyStopTag = HWIO_IN(IPA_TAG_TIMER);

      return;       
   }
#ifdef UC_FEATURE_PIPE_RESET_WA
   else if (IPA_CPU_2_HW_CMD_RESET_PIPE == curNotif.payload)
   {
     IpaHwResetPipeCmdData_t* cmd_params = (IpaHwResetPipeCmdData_t*)
                                            &(gCpuCommDb.pSharedMem->cmdParams_lo);
     //Request to reset pipe. This is a WA for HW issue
     BAM_PipeCoreReset(cmd_params->params.pipeNum, 
                      (IPAIF_DIR)(cmd_params->params.direction << 
                                     HWIO_BAM_P_CTRLn_P_DIRECTION_SHFT));
   }
#endif //UC_FEATURE_PIPE_RESET_WA
#ifdef UC_FEATURE_REG_WRITE_WA
   else if (IPA_CPU_2_HW_CMD_REG_WRITE == curNotif.payload)
   {
      IpaHwRegWriteCmdData_t regWriteCmdParams;

      regWriteCmdParams.RegisterAddress = gCpuCommDb.pSharedMem->cmdParams_lo;
	  regWriteCmdParams.RegisterValue = gCpuCommDb.pSharedMem->cmdParams_hi;

      if ((regWriteCmdParams.RegisterAddress < IPA_RG10_START_ADDR) || 
          (regWriteCmdParams.RegisterAddress > (IPA_RG10_END_ADDR - 4))
         )
      {
         //Invalid opcode
         response.params.status = IPA_HW_INVALID_PARAMS;
      }
      else
      {
         regWriteCmdParams.RegisterAddress = ((IPA_WRAPPER_MSK > regWriteCmdParams.RegisterAddress) ?
                                              (IPA_WRAPPER_MSK | regWriteCmdParams.RegisterAddress) : 
                                              regWriteCmdParams.RegisterAddress);
         out_dword(regWriteCmdParams.RegisterAddress, 
                   regWriteCmdParams.RegisterValue);
      }
   }
#endif //UC_FEATURE_REG_WRITE_WA
   else
   {
     //Invalid opcode
     response.params.status = IPA_HW_INVALID_OPCODE;
   }

   CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b, TRUE);
}
