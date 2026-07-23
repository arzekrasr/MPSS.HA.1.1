/*=========================================================================*//**
    @file  notif_mgr.cpp

    @brief Implements the notif manager module
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "notif_mgr.h"
#include "fifo.h"
#include "nvic_drv.h"
#include "cpu_comm.h"
#include "channelSM.h"
#include "eventSM.h"
#include "qmb.h"
#include "systick.h"
#include "mmio.h"
#include "doorbell.h"
#include "cortex-m3.h"
#include "bam.h"
#include "ipa_if.h"
#include "gsi.h"
#include "ipa_power_collapse_uc.h"

#ifdef UC_FEATURE_MHI
#include "memcpy_mgr.h"
#endif // UC_FEATURE_MHI

#ifdef UC_FEATURE_WDI
#include "wdi.h"
#include "wdi_tx_sm.h"
#include "ipa_hw_interface_wdi.h"
#include "wdi_ce_ring_sm.h"
#include "wdi_rx_sm.h"
#endif //UC_FEATURE_WDI

#ifdef UC_FEATURE_ZIP
#include "zip_proc.h"
#endif /* UC_FEATURE_ZIP */

#include "gsi.h"

/**
 * @brief  Storing Date and Time of compilation 
*/
#define DATE_SIZE 12 // 12 Bytes to store date string
#define TIME_SIZE 12 // 9 Bytes to store time string +  3 bytes padding (for alignment)

uint8_t gCompileDate[DATE_SIZE] = __DATE__;
uint8_t gCompileTime[TIME_SIZE] = __TIME__;
uint8_t gIPAuCErrorCode;

/**
 * @brief  Registers saved during crash
*/
typedef struct CrashRegs_t
{
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
    uint32_t TimeOfCrash;  
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
    /* Core Registers */
    uint32_t stacked_r0;    
    uint32_t stacked_r1;
    uint32_t stacked_r2;
    uint32_t stacked_r3;
    uint32_t stacked_r12;   // Intra-Procedure-call scratch register

    /* Store the Program Status Register */
    /*-------------------------------------------------------------------------- 
     XPSR register contains 3 information:
     |31....................27|26................10|8......................0 |
     |APSR                    | EPSR               |ISPR(IRQ number)         |
    --------------------------------------------------------------------------*/                            
    uint32_t stacked_psr;   // The PSR at the time the fault occured. 
                            // Not neccessarily containing fault information.

    uint32_t sp;            // R13 Stack Pointer
    uint32_t lr;            // R14 Link Register
    uint32_t pc;            // R15 Program Counter

    /* Store the Program Status Register */
    /*-------------------------------------------------------------------------- 
     XPSR register contains 3 information:
     |31....................27|26................10|8......................0 |
     |APSR                    | EPSR               |IPR(IRQ number)          |
    --------------------------------------------------------------------------*/
    uint32_t xpsr;          // PSR at the time of exception. 
                            // Will contain fault information. 

    /* Configurable Fault Status register */
    /*-------------------------------------------------------------------------- 
     CFSR register contains 3 information:
     | 31....................16|15.................8|7......................0 |
     | Usage Fault Status      |Bus Fault Status    |MemManage Fault Status   |
    --------------------------------------------------------------------------*/
    //TODO: Use LDM/STM
    uint32_t ConfigurableFaultStatus;       // 0xE000ED28 Configurable Fault Status Register

    uint32_t HardFaultStatus;               // 0xE000ED2C Hard Fault Status Register
    uint32_t DebugFaultStatus;              // 0xE000ED30 Debug Fault Status Register
    uint32_t MemManageAddress;              // 0xE000ED34 MemManage Fault Address Register
    uint32_t BusFaultAddress;               // 0xE000ED38 Bus Fault Address Register                                           
    uint32_t AuxFaultStatus;                // 0xE000ED3C Auxiliary Fault Status Register


    /* CM3 Registers */
    uint32_t NVICIRQsEnabled;
    uint32_t NVICIRQsPending;
    uint32_t SysTickCtrlStat;               // 0xE000E010 SYSTICK Control and Status Register

    /* BAM Registers */
    uint32_t BamPipeEventReg_17;  
    uint32_t BamPipeEventReg_18;  
    uint32_t BamPipeSWOffset_17;  
    uint32_t BamPipeSWOffset_18;  

    /* DCMP Registers */
    uint32_t IPA_FEC_DCMP_ATTR_EE_n;
    uint32_t IPA_FEC_DCMP_ADDR_EE_n; 
    uint32_t IPA_DPS_TX_CMDQ_CFG_RD;
    uint32_t IPA_DPS_TX_CMDQ_CMD;
    uint32_t IPA_DPS_TX_CMDQ_COUNT;
    uint32_t IPA_DPS_TX_CMDQ_DATA_RD_0;
    uint32_t IPA_RSRC_MNGR_DB_CFG;
    uint32_t IPA_RSRC_MNGR_DB_LIST_READ;

    uint32_t IPA_SPARE_REG_1;

    /* Store Compile info */
    uint8_t *pDate;                // Date of compilation
    uint8_t *pTime;                // Time of compilation

    /* Flag to keep track if context save was completed */
    uint8_t ctxtSaveCompleted;
}crash_regs_t;


sfifo<notif_t,NOTIF_QUEUE_DEPTH> gNotifFifo;    /**< The notification fifo */
static uint32_t gIsHardFault;
static crash_regs_t gCrashRegs;

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void HardFault_Handler_ex(uint32_t *hardfault_args)
{
    gIsHardFault = TRUE;

    /* Store registers from the stack pointer (passed as arg) */
    gCrashRegs.stacked_r0   = hardfault_args[0];
    gCrashRegs.stacked_r1   = hardfault_args[1];
    gCrashRegs.stacked_r2   = hardfault_args[2];
    gCrashRegs.stacked_r3   = hardfault_args[3];
    gCrashRegs.stacked_r12  = hardfault_args[4];
    gCrashRegs.lr           = hardfault_args[5];
    gCrashRegs.pc           = hardfault_args[6];
    gCrashRegs.stacked_psr  = hardfault_args[7];
    gCrashRegs.sp           = (uint32_t)__current_sp();

    NOTIF_HandleSystemError((uint8_t)IPA_HW_FATAL_SYSTEM_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
__asm void HardFault_Handler(void) __irq 
{
    MRS r0, MSP                         // Move Special Register (Main Stack Pointer) to General Purpose Register (R0)
    BL  __cpp(HardFault_Handler_ex)     // Branch and Link to func HardFault_Handler_ex
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void NOTIF_Push(const notif_t &newNotif, uint32_t blockInterrupts)
{
   if(blockInterrupts)
   {
	   NVIC_DisableInterrupts();
   }

   //push new notification to fifo
   if(gNotifFifo.push(newNotif))
   {
	   CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_QUEUE_OVERFLOW_WARN);
	   DEBUG_SW_BREAK();
   }

   if(blockInterrupts)
   {
	   NVIC_EnableInterrupts();
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void NOTIF_Process()
{
   notif_t* pCurNotif;
   uint16_t remaining_count;
   #ifndef UC_FEATURE_RPM_CLK_GATE
   IpaHwCpuCmdCompletedResponseData_t response={0};
   #endif
   uint8_t mbox_num = 0;

   while(1)
   {
	  //pop next notification from queue
	  NVIC_DisableInterrupts();
	  pCurNotif = gNotifFifo.pop();
	  NVIC_EnableInterrupts();

	  if(pCurNotif) //switch/case is ordered according to frequentness
	  {
#ifndef UC_FEATURE_CPU_PROFILING_DISABLED
    	  /*
    	     Start the countdown timer to measure the CPU utilization.
    	     Note that this timer is for 0.4 ms assuming 150MHz for IPA_CLK.
    	     This timer should not expire within processing 1 notif. If it does,
    	     the interrupt handler will spin in a while loop.
    	  */
    	  HWIO_OUTI(IPA_UC_TIMER_CTRL_n,2,IPA_UC_CPU_PROFILING_TIMER_START_VAL);
#endif /* UC_FEATURE_CPU_PROFILING_DISABLED */

    	  //process notification
    	  switch(pCurNotif->type)
    	  {
          case QMB_DONE:

          //first notify qmb module transfer is completed
            QMB_ProcessNotification(*pCurNotif);

#ifdef UC_FEATURE_MHI
            //then let channel/"event ring" process the notification
            if(MHI_CHANNEL == pCurNotif->context)
            {
                CHANNEL_ProcessNotification(*pCurNotif);
            }
            else if(MHI_EVENT_RING == pCurNotif->context)
            {
                EVENT_ProcessNotification(*pCurNotif);
            }
            else if (MEMCPY_BUFF_MGR == pCurNotif->context)
            {
               mcm_process_notification(*pCurNotif);
            }
#endif //UC_FEATURE_MHI

            /*--------------------------------------------------------------------
              Since the notification is passed as a const reference, the notif
              cannot be modified by the Channel or Event SM should feature
              MHI be defined.
  		   
              As a result, it is not possible for the notification to match any
              condition below if the notification was already processed by
              Channel or event SM
            --------------------------------------------------------------------*/
#ifdef UC_FEATURE_WDI
            //allow WDI TX or WDI Rx to process the notification
            if(WDI_TX_SM == pCurNotif->context)
            {
              wdi_tx_sm_process_qmb_completion(pCurNotif->id);
            }
            else if(WDI_CE_RING_SM == pCurNotif->context)
            {
              wdi_ce_ring_sm_handle_qmb_int(pCurNotif->id);
            }
            else if(WDI_RX_SM == pCurNotif->context)
            {
              wdi_rx_sm_process_qmb_completion(pCurNotif->id);
            }

#endif
            break;

          case BAM_INT:
          case IPA_IF_COMP_NOTIF:
		    if(pCurNotif->id < HAL_IPAIF_NUM_OF_PIPES)
		    {
		      GSI_ProcessCompletionNotification(*pCurNotif);

#ifdef UC_FEATURE_MHI
		      if(pCurNotif->context == MHI_EVENT_RING)
    		  {
                        EVENT_ProcessNotification(*pCurNotif);
    		  }
#endif //UC_FEATURE_MHI

#ifdef UC_FEATURE_WDI
    		  if(pCurNotif->context == WDI_TX_SM)
    		  {
                        wdi_ce_ring_sm_handle_bam_int(pCurNotif->id);
    		  }
    		  else if(pCurNotif->context == WDI_RX_SM)
    		  {
    		    wdi_rx_sm_handle_bam_int(pCurNotif->id);
    		  }
#endif // UC_FEATURE_WDI
			} //handle notif if pipe number is valid
            break;

		  case SYSTICK:
			sysTick_invoke();
			break;

           case SYSTICK_ABS:
                sysTick_invoke_abs();
           break;

#ifdef UC_FEATURE_MHI
		  case MHI_BAM_AVAIL:
		  case MHI_BAM_ACTIVE:

			 CHANNEL_ProcessNotification(*pCurNotif);
			 break;

		  case MHI_DOORBELL:
			//let channel process the notification
			CHANNEL_ProcessNotification(*pCurNotif);
			break;

		  case OOO:
		  case STOP_EVENT_UPDATE:
			//let event ring process the notification
			EVENT_ProcessNotification(*pCurNotif);
			break;

          case ASYNC_MEMCPY_DOORBELL:
            mcm_process_notification(*pCurNotif);
            break;

#endif //UC_FEATURE_MHI

#ifdef UC_FEATURE_WDI
		  case WDI_DOORBELL:

		    //Get the absolute mbox number
		    mbox_num = pCurNotif->id + IPA_HW_WDI_RX_MBOX_START_INDEX;

		    if(IPA_HW_WDI_TX_MBOX_START_INDEX > mbox_num)
		    {
			  wdi_rx_sm_process_doorbell(mbox_num - 
										        IPA_HW_WDI_RX_MBOX_START_INDEX);
		    }
		    else
		    {
			  wdi_tx_sm_process_doorbell(mbox_num - 
			                                    IPA_HW_WDI_TX_MBOX_START_INDEX);
		    }
		    break;

		  case WDI_BAM_AVAIL:
            /*-------------------------------------------------------------------
		      Currently this is only given to the WDI TX SM that manages TX comp
			  ring
		-----------------------------------------------------------------*/
		    wdi_tx_sm_handle_bam_avail_notif(pCurNotif->id);
            break;
#endif // UC_FEATURE_WDI

		  case CPU_COMM: 
		    CPU_COMM_ProcessNotification(*pCurNotif);
            break;

          case CLK_STATE_CHG: 

#ifdef UC_FEATURE_RPM_CLK_GATE
            //Write response to RPM via DB register. Expectation is after writing this value, uC will
            //goto WFI since there should not be any more notifications to process
            DOORBELL_SetValue(RPM_CLK_GATE_MBOX_GRP, 
                              RPM_CLK_GATE_RESP_MBOX_IDX,
                              RPM_CLK_GATE_RESP_SUCCESS);

#else
		    //Send response to CPU
		    response.params.status = IPA_HW_ERROR_NONE;
		    response.params.originalCmdOp = pCurNotif->payload;

    	    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b, FALSE);
#endif /* UC_FEATURE_RPM_CLK_GATE */
 		    break;

#ifdef UC_FEATURE_POWER_COLLAPSE
	      case POWER_COLLAPSE:
			ipa_pc_process_notif(pCurNotif->id);
			break;
#endif /* UC_FEATURE_POWER_COLLAPSE */

#ifdef UC_FEATURE_RPM_CLK_GATE
            case RPM_CLK_REQ:
              ipa_process_rpm_notif(pCurNotif->id);
              break;

#endif /* UC_FEATURE_RPM_CLK_GATE */

            case GSI_INT_NOTIF:
               GSI_HandleInterruptNotification(*pCurNotif);
               break;

#ifdef GSI_MSI_WA
          case GSI_MSI_NOTIF:
            GSI_HandleMSINotification(*pCurNotif);
            break;
#endif /* GSI_MSI_WA */
            

#ifdef UC_FEATURE_ZIP
          case ZIP_DOORBELL:
          case ZIP_ACKQ_NON_EMPTY:
          case ZIP_ENGINE_ERROR:
          case ZIP_IRQ_COAL_TIMER_EXPIRED:
			zip_process_notification(*pCurNotif);
			break;
#endif /* UC_FEATURE_ZIP */

		  default:
		    assert_ex(FALSE && "Invalid notification"); //that should never happen
		    break;
	      }//switch(pCurNotif->type)

#ifndef UC_FEATURE_CPU_PROFILING_DISABLED
               //Read the current count from the count down timer
               remaining_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,2);
          
               //Stop the countdown timer
               HWIO_OUTI(IPA_UC_TIMER_CTRL_n,2,IPA_UC_CPU_PROFILING_TIMER_RESET_VAL);

               //CPU usage time is in clock ticks
               gIpaStats.commonStats.hw_usage_time += (IPA_UC_CPU_PROFILING_TIMER_START_VAL - remaining_count);
#endif

      }
      else
	  {
		  //break the processing loop since no notifications in queue
		  break;
	  }
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM 
void NOTIF_HandleSystemError(uint8_t errorType, uint32_t errorAddress, uint32_t isReadError)
{
   IpaHwErrorEventData_t eventParams;
    register unsigned int xpsr __asm("xpsr");

   if (IPA_HW_ERROR_NONE != errorType)
   {
      HWIO_OUT(IPA_STEP_MODE_BREAKPOINTS, 0x1FFFF); //enable all step mode breakpoints
   }

   //Update ErrorType to the global gIPAuCErrorCode variable
   gIPAuCErrorCode = errorType;

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
    gCrashRegs.TimeOfCrash = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */

    /* Store Fault Status Registers */
    gCrashRegs.ConfigurableFaultStatus = SCS.ConfigurableFaultStatus; 
    gCrashRegs.HardFaultStatus  = SCS.HardFaultStatus;
    gCrashRegs.DebugFaultStatus = SCS.DebugFaultStatus;
    gCrashRegs.MemManageAddress = SCS.MemManageAddress;
    gCrashRegs.BusFaultAddress  = SCS.BusFaultAddress;
    gCrashRegs.AuxFaultStatus   = SCS.AuxFaultStatus;

    /* Store Enabled NVIC IRQs Register */
    gCrashRegs.NVICIRQsEnabled = SCS.NVIC.Enable[0];

    /* Store Pending NVIC IRQs Register */
    gCrashRegs.NVICIRQsPending = SCS.NVIC.Set[0];

    /* Store the Program Status Register */
    gCrashRegs.xpsr = xpsr;

    /* Store SysTick Control and Status Register */
    gCrashRegs.SysTickCtrlStat = SCS.SysTick.Ctrl;

    /* Save these registers if we did not experience a hard fault */
    if (errorType != IPA_HW_FATAL_SYSTEM_ERROR) 
    {
        gCrashRegs.lr = (uint32_t)__return_address();
        gCrashRegs.pc = (uint32_t)__current_pc();
        gCrashRegs.sp = (uint32_t)__current_sp();
    }

#ifdef UC_FEATURE_ZIP
    /* DCMP FEC register values */
    gCrashRegs.IPA_FEC_DCMP_ATTR_EE_n = HWIO_INI(IPA_FEC_DCMP_ATTR_EE_n, HAL_EE_UC);
    gCrashRegs.IPA_FEC_DCMP_ADDR_EE_n = HWIO_INI(IPA_FEC_DCMP_ADDR_EE_n, HAL_EE_UC);

    gCrashRegs.IPA_DPS_TX_CMDQ_CFG_RD      = HWIO_IN(IPA_DPS_TX_CMDQ_CFG_RD);
    gCrashRegs.IPA_DPS_TX_CMDQ_CMD         = HWIO_IN(IPA_DPS_TX_CMDQ_CMD);        
    gCrashRegs.IPA_DPS_TX_CMDQ_COUNT       = HWIO_IN(IPA_DPS_TX_CMDQ_COUNT);      
    
    gCrashRegs.IPA_DPS_TX_CMDQ_DATA_RD_0   = HWIO_IN(IPA_DPS_TX_CMDQ_DATA_RD_0);  
    gCrashRegs.IPA_RSRC_MNGR_DB_CFG        = HWIO_IN(IPA_RSRC_MNGR_DB_CFG);       
    gCrashRegs.IPA_RSRC_MNGR_DB_LIST_READ  = HWIO_IN(IPA_RSRC_MNGR_DB_LIST_READ); 

    gCrashRegs.IPA_SPARE_REG_1             = HWIO_IN(IPA_SPARE_REG_1);            

#endif /* UC_FEATURE_ZIP */ 

    /* Store Compile Time Info */
    gCrashRegs.pDate = gCompileDate;
    gCrashRegs.pTime = gCompileTime;

    /* Indicate we completed the context save procedure */
    gCrashRegs.ctxtSaveCompleted = TRUE;

#ifdef UC_FEATURE_MHI
    if (IPA_HW_ERROR_NONE != errorType)
    {
      //move all channel to error state
      CHANNEL_SetErrorToAllChannels();
    }
#endif

   //write error indication to CPU and write error address data
   CPU_COMM_SetUcState(errorType, errorAddress, (uint8_t)isReadError);

   //trigger error event to CPU
   eventParams.params.errorType = errorType;
   CPU_COMM_WriteEvent((uint8_t)IPA_HW_2_CPU_EVENT_ERROR, eventParams.raw32b);

   // Have uC disable interrupts and loop forever
   NVIC_DisableInterrupts();
   while(1) {} ;  

}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM 
void assert_ex(uint8_t expr)
{
   if (0 == expr)
   {
      //store LR
      gCrashRegs.lr = (uint32_t)__return_address();
      gCrashRegs.pc = (uint32_t)__current_pc();
      gCrashRegs.sp = (uint32_t)__current_sp();
      NOTIF_HandleSystemError(IPA_HW_FATAL_SYSTEM_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
   }
}
