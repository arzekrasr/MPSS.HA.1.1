/*=========================================================================*//**
    @file  cpu_comm.h

    @brief Declares the A7 (master) to uC (slave) communication interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef CPU_COMM_H_
#define CPU_COMM_H_

#include "global_defs.h"
#include "ipa_hw_interface_i.h"
#include "notif_mgr.h"
#include "nvic_drv.h"
#include "qmb.h"
#include <string.h>

#ifdef UC_FEATURE_MHI
#include "mhi_cpu_comm.h"
#endif

#ifdef UC_FEATURE_WDI
#include "wdi_cpu_comm.h"
#endif


#ifdef UC_FEATURE_REG_WRITE_WA

#define CPU_COMM_MBOX_IDX     (IPA_CPU_2_HW_CMD_MBOX_n  % 16)
#define CPU_COMM_MAILBOX_MASK (1 << CPU_COMM_MBOX_IDX)

#endif //UC_FEATURE_REG_WRITE_WA

#define IPA_UC_FEATURE_DETECT(cmd_opcode) (cmd_opcode >> 5)


/**
 * @brief   database for module. 
*/
typedef struct cpuCommDb_t
{
   uint32_t lastCmdData[IPA_HW_MAX_CMD_SIZE/sizeof(uint32_t)];
   IpaHwSharedMemeMapping_t* pSharedMem;
   uint16_t uCFwVersion;
}cpuCommDb_t;


extern cpuCommDb_t gCpuCommDb;	/**< The cpu comm database */

/**
 * @brief   Process CPU commands that are not protocol specific
 *
 * @param   Notification containing the command details.
*/
void CPU_COMM_ProcessCommand(notif_t& curNotif);


/**
 * @brief   Initialize uC/CPU communication module .
 *
 * @param   ucFwVersion The uC firmware version to be written to shared memory.
*/
//PRAGMA_PLACE_CODE_IN_DRAM
inline void CPU_COMM_Init(uint16_t ucFwVersion)
{
   uint32_t offsetInBytes = HWIO_INF(IPA_SHARED_MEM_SIZE, SHARED_MEM_BADDR);

   gCpuCommDb.pSharedMem = (IpaHwSharedMemeMapping_t*)(HWIO_ADDRI(IPA_SRAM_DIRECT_ACCESS_n, 0) + offsetInBytes);
   gCpuCommDb.uCFwVersion = ucFwVersion;

   //enable interrupt
   HWIO_OUTI(IPA_UC_IPA_INT_EN_n, 0 ,1);
   NVIC_EnableIrq(NVIC_DRV_IPA_0_IRQ);

   //reset zero fields
   memset((void*)gCpuCommDb.pSharedMem, 0, sizeof(IpaHwSharedMemeMapping_t));

   //non zero fields
#ifdef UC_FEATURE_MHI
   gCpuCommDb.pSharedMem->interfaceVersionMhi 		  = IPA_HW_INTERFACE_MHI_VERSION;
#endif //UC_FEATURE_MHI
   gCpuCommDb.pSharedMem->interfaceVersionCommon      = IPA_HW_INTERFACE_VERSION;
   gCpuCommDb.pSharedMem->firstErrorAddress = IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE;
}

/**
 * @brief   Process single notification from notification manager
 *
 * @param [in,out]   curNotif pointer to notification to processes. 
*/
inline void CPU_COMM_ProcessNotification(notif_t& curNotif)
{
   uint8_t cmdOp = gCpuCommDb.pSharedMem->cmdOp;

   //Update the notification with the command opcode
   curNotif.payload = (uint8_t)cmdOp;

   switch (IPA_UC_FEATURE_DETECT(cmdOp))
   {
      case IPA_HW_FEATURE_COMMON:
         //Handle the common commands.
         CPU_COMM_ProcessCommand(curNotif);
         break;

      case IPA_HW_FEATURE_MHI:
#ifdef UC_FEATURE_MHI
         MHI_CPU_COMM_ProcessNotification(curNotif);
#endif // UC_FEATURE_MHI
         break;

      case IPA_HW_FEATURE_WDI:
#ifdef UC_FEATURE_WDI
         WDI_CPU_COMM_ProcessNotification(curNotif);
#endif // UC_FEATURE_WDI
         break;

      default:
         DEBUG_SW_BREAK();
   }

}

/**
 * @brief  Get parameters of last command sent from CPU.
 *
 * @return  pointer to buffer holding the parameters of last command.
*/
uint32_t* 	CPU_COMM_GetLastCmdParams(void);

/**
 * @brief   Set the state of uC and indication of error due to memory access in shared memory .
 *
 * @param   state    The new state to set.
 * @param   address  The address containing the error.
 * @param   isRead   1 - error was due to read operation, 0 - error was due to write operation
*/
inline void CPU_COMM_SetUcState(uint8_t state, uint32_t address, uint8_t isRead)
{
    if (IPA_HW_FEATURE_COMMON == (state & 0xE0))
       gCpuCommDb.pSharedMem->hwState = state;
    else
       gCpuCommDb.pSharedMem->mhiState = state;

	if(IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE == gCpuCommDb.pSharedMem->firstErrorAddress)
    {
       gCpuCommDb.pSharedMem->firstErrorAddress = (address & 0x7FFFFFFF) | (isRead << 31);
    }
}

/**
 * @brief   Increase uC warning counter in shared memory.
 *
 * @param   warn    The new warning.
*/
void   		CPU_COMM_UpdateUcWarn(IPA_HW_WARNINGS warn);

/**
 * @brief   Send an event to CPU. 
 *
 * @param   opcode   The opcode of the event. 
 * @param   params   The parameters of the event
*/
void   		CPU_COMM_WriteEvent(uint8_t opcode, uint32_t params);

/**
 * @brief   Send an response (for previous command) to CPU. 
 *
 * @param   opcode   The opcode of the response. 
 * @param   params   The parameters of the response 
 * @param   sendIrq  Caller indicates if irq needs to be 
 *                   triggered to CPU
*/
void   		CPU_COMM_WriteResponse(uint8_t opcode, uint32_t params, uint8_t sendIrq = TRUE);

/**
 * @brief   IRQ Handler for IPA0 Interrupt 
*/
void ipa0Int_Handler(void) __irq;

#endif /*CPU_COMM_H_*/
