/*!
  @file
  cpu_comm.c

  @brief
  Implements the A7/AP (master) to uC (slave) communication interface

*/
/*===========================================================================

  Copyright (c) 2017 QUALCOMM Technologies Incorporated. All Rights Reserved

  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  QUALCOMM Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of QUALCOMM Technologies Incorporated.

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/src/cpu_comm.c#1 $
==============================================================================*/

#include "cpu_comm.h"
#include "ipa_hw_interface.h"
#include "string.h"
#include "services.h"
#include "iu_core_api.h"
#include "ipa_hwp_unit_test.h"
#include "ipa.h"

PRAGMA_PLACE_DATA_IN_PCDATA
gSharedAddress_s gSharedAddress_CMD12={0xDEADDEAD,0xDEADDEAD};

cpuCommDb_t gCpuCommDb;	/**< The cpu comm global database */

iu_debug_info_t  iu_debug_info[4] =//__attribute__((at(0x80f0), used)) = 
 	{

   { IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_SCRATCH_ADDR,IU_CORE_DEBUG_WORDS),
    (uint32) _iu_debug_scratch},

   { IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_DEBUG_ADDR,IU_CORE_DEBUG_WORDS),
    (uint32) &iu_core_regs.debug},
  
   { IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_REG_ADDR,0x29), //explain29
     (uint32) &iu_core_regs.GPR},

   { IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_END,IU_CORE_DEBUG_WORDS),
    (uint32) 0},
  };

iu_core_regs_t iu_core_regs  ;//__attribute__((at(0x8720)));

/******************************************************************************
******************************************************************************/
void ipa0Int_Handler(void) __irq
{
  uint32_t irq_clr;
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

    notif_t newNotif = {IMPLICIT_CLNT,CPU_COMM,0,0};

   //clear interrupt
   HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 0 ,1);

   //clear out the stale response and event irqs from our uC EE. This will help track
   //if uC does send a response IRQ to this cmd that is being pushed in.
   irq_clr = ((1 << HWIO_SHFT(IPA_IRQ_CLR_EE_n, UC_IRQ_1_CLR))  //Resp Irq
               | (1 << HWIO_SHFT(IPA_IRQ_CLR_EE_n, UC_IRQ_0_CLR)));//Event Irq

   HWIO_OUTI(IPA_IRQ_CLR_EE_n, HAL_EE_UC, 
             irq_clr); 
   
   //send notification
   NOTIF_Push(&newNotif, FALSE);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}

/******************************************************************************
******************************************************************************/

void CPU_COMM_Init()
{
  uint32_t offsetInBytes = HWIO_INF(IPA_SHARED_MEM_SIZE, SHARED_MEM_BADDR);

  gCpuCommDb.pSharedMem = (IpaHwSharedMemeMapping_t*)(HWIO_ADDRI(IPA_SRAM_DIRECT_ACCESS_n, 0) + offsetInBytes);
   
  //enable interrupt
  HWIO_OUTI(IPA_UC_IPA_INT_EN_n, 0 ,1);
  NVIC_EnableIrq(NVIC_DRV_IPA_0_IRQ);
}

void CPU_COMM_SRAM_Init()
{

  //reset zero fields
  memset((void*)gCpuCommDb.pSharedMem, 0, sizeof(IpaHwSharedMemeMapping_t));

  out_dword((uint32_t)&(gCpuCommDb.pSharedMem->uCFwVersion), (uint8_t)UC_FIRMWARE_VERSION);

  gCpuCommDb.pSharedMem->firstErrorAddress = IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE;
  
  iu_debug_info[0].opcode = 
    	         IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_SCRATCH_ADDR,IU_CORE_DEBUG_WORDS);

  iu_debug_info[0].value =    (uint32) _iu_debug_scratch;

  iu_debug_info[1].opcode = 
  	     IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_DEBUG_ADDR,IU_CORE_DEBUG_WORDS);

  iu_debug_info[1].value = (uint32) &iu_core_regs.debug;
  	
  iu_debug_info[2].opcode = 
  	     IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_REG_ADDR,0x29);

  iu_debug_info[2].value = (uint32) &iu_core_regs.GPR;

  iu_debug_info[3].opcode = 
  	     IU_DEBUGINFO_HEADER(IU_DEBUGINFO_ID_END,IU_CORE_DEBUG_WORDS);

  iu_debug_info[3].value = 0;  
  //out_dword((uint32_t)&(gCpuCommDb.pSharedMem->firstErrorAddress), IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE);
}

/******************************************************************************
******************************************************************************/
uint32_t* CPU_COMM_GetLastCmdParams(void)
{
  return &gCpuCommDb.lastCmdData[0];
}

/******************************************************************************
******************************************************************************/
void CPU_COMM_WriteEvent(uint8_t opcode, uint32_t params)
{
  out_dword(&gCpuCommDb.pSharedMem->eventParams, params);

  //IU cannot do byte access to SRAM
   out_dword((uint32_t)&(gCpuCommDb.pSharedMem->eventOp), (uint8_t)opcode);
    
  //trigger interrupt
  HWIO_OUT(IPA_SET_UC_IRQ_ALL_EES, 1 << HWIO_SHFT(IPA_SET_UC_IRQ_ALL_EES, SET_UC_IRQ_0));
}

/******************************************************************************
******************************************************************************/
void CPU_COMM_WriteResponse(uint8_t opcode, uint32_t params, uint8_t sendIrq)
{
   out_dword(&gCpuCommDb.pSharedMem->responseParams, params);

   //IU cannot do byte access to SRAM
   out_dword((uint32_t)&(gCpuCommDb.pSharedMem->responseOp), (uint8_t)opcode);
	
   if (TRUE == sendIrq)
   {
     //trigger interrupt
     HWIO_OUT(IPA_SET_UC_IRQ_ALL_EES, 1 << HWIO_SHFT(IPA_SET_UC_IRQ_ALL_EES, SET_UC_IRQ_1));
   }
}

/******************************************************************************
******************************************************************************/
void CPU_COMM_ProcessNotification(notif_t *curNotif)
{
//  uint8_t cmdOp = gCpuCommDb.pSharedMem->cmdOp;
   uint8_t cmdOp= in_dword(&gCpuCommDb.pSharedMem->cmdOp);

  //Update the notification with the command opcode
  curNotif->payload = (uint8_t)cmdOp;

  switch (IPA_UC_FEATURE_DETECT(cmdOp))
  {
    case IPA_HW_FEATURE_COMMON:
      //Handle the common commands.
      CPU_COMM_ProcessCommand(curNotif);
      break;
	  
#ifdef FEATURE_UT
   case IPA_HW_FEATURE_UNIT_TEST:
        ipa_hwp_ut_ProcessNotification(curNotif);
        break;
#endif 

    default:
      DEBUG_SW_BREAK();
  }
}

/******************************************************************************
******************************************************************************/
void CPU_COMM_ProcessCommand(notif_t *curNotif)
{
   IpaHwCpuCmdCompletedResponseData_t response={{0}};

   response.params.status = IPA_HW_ERROR_NONE;
   response.params.originalCmdOp = curNotif->payload;

   //Command params are present in the shared memory (if needed in this function)
   //Function to handle all the common commands

   if (IPA_CPU_2_HW_CMD_UPDATE_FLAGS == curNotif->payload)
   {
      //Copy the immediate parameters into the global variable to hold the flags.
      gUserFlags = gCpuCommDb.pSharedMem->cmdParams_lo;
   }
   else if (IPA_CPU_2_HW_CMD_ERR_FATAL == curNotif->payload)
   {
      NOTIF_HandleSystemError(IPA_HW_ERROR_NONE, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
   }
   else if ((IPA_CPU_2_HW_CMD_CLK_UNGATE == curNotif->payload) || 
             (IPA_CPU_2_HW_CMD_CLK_GATE == curNotif->payload))
   {
     //If RPM Clk Gate/Ungate is enabled we ignore this cmd from CPU and send a response immediately
     CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b, FALSE);
     return;
   }
   else if (IPA_CPU_2_HW_CMD_STORE_ADD == curNotif->payload)
   {
     gSharedAddress_CMD12.cmdParams_hi =  gCpuCommDb.pSharedMem->cmdParams_hi;
     gSharedAddress_CMD12.cmdParams_lo = gCpuCommDb.pSharedMem->cmdParams_lo;

   }
   else
   {
     //Invalid opcode
     response.params.status = IPA_HW_INVALID_OPCODE;
   }

   CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b, TRUE);
}

/******************************************************************************
******************************************************************************/
void CPU_COMM_SetUcState(uint8_t state, uint32_t address, uint8_t isRead)
{
    //IU cannot do byte access to SRAM
    out_dword((uint32_t)&(gCpuCommDb.pSharedMem->hwState), (uint8_t)state);

    if(IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE == gCpuCommDb.pSharedMem->firstErrorAddress)
    {
       gCpuCommDb.pSharedMem->firstErrorAddress = (address & 0x7FFFFFFF) | (isRead << 31);
    }
}
