/*!
  @file
  notif_mgr.c

  @brief
  Implements the notif manager module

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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/src/notif_mgr.c#1 $
==============================================================================*/

#include "fifo.h"
#include "notif_mgr.h"
#include "nvic_drv.h"
#include "services.h"
#include "cpu_comm.h"
#include "iu_core_api.h"

#ifdef FEATURE_UT
#include "ipa_hwp_unit_test.h"
#endif

/**
 * @brief  Storing Date and Time of compilation 
 */
#define DATE_SIZE 12 // 12 Bytes to store date string
#define TIME_SIZE 12 // 9 Bytes to store time string +  3 bytes padding (for alignment)

uint8_t gCompileDate[DATE_SIZE] = __DATE__;
uint8_t gCompileTime[TIME_SIZE] = __TIME__;
uint8_t gIPAuCErrorCode;

uint8_t *pDate;
uint8_t *pTime;

notif_t notif_q[NOTIF_QUEUE_DEPTH];
sfifo   notif_q_data;
iu_core_regs_t iu_core_regs ;

/******************************************************************************
******************************************************************************/
void assert_ex(uint8_t expr)
{
  if(expr == 0)
  {
    NOTIF_HandleSystemError(IPA_HW_FATAL_SYSTEM_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
  }
}

/******************************************************************************
******************************************************************************/
void DEBUG_SW_BREAK(void)
{
  assert_ex(FALSE);
}

/******************************************************************************
******************************************************************************/
void NOTIF_Init(void)
{
  fifo_init(&notif_q_data,
             sizeof(notif_t),
             NOTIF_QUEUE_DEPTH,
            (&notif_q));
  pDate = gCompileDate;
  pTime = gCompileTime;
}

/******************************************************************************
******************************************************************************/
void NOTIF_Push(const notif_t *newNotif, uint32_t blockInterrupts)
{
   uint8 res=0;
   if(blockInterrupts)
   {
	   NVIC_DisableInterrupts();
   }

   if( (newNotif->type == UNDEFINED) ||
       (newNotif->id >= 50))
   {
     iu_core_regs.client = (uint32_t)newNotif->client;
     iu_core_regs.type = (uint32_t)newNotif->type;
     iu_core_regs.payload = newNotif->payload;
     iu_core_regs.id = newNotif->id;
     assert_ex(0);
   }

   //push new notification to fifo
   res = fifo_push_element(&notif_q_data,(void*)newNotif);
   if(FALSE == res)
   {
	   //CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_QUEUE_OVERFLOW_WARN);
	   DEBUG_SW_BREAK();
   }

   if(blockInterrupts)
   {
	   NVIC_EnableInterrupts();
   }
}

/******************************************************************************
******************************************************************************/
void NOTIF_Wait()
{
  iu_core_wait(&notif_q_data.count, 0);//works on a byte - ldb
}


/******************************************************************************
******************************************************************************/
void NOTIF_Process()
{
   uint16_t remaining_count;
   notif_t* pCurNotif;

   while(1)
   {
	  //pop next notification from queue
	  NVIC_DisableInterrupts();
	  pCurNotif =(notif_t* ) fifo_pop_element(&notif_q_data, FALSE);
	  NVIC_EnableInterrupts();
   
	  if(pCurNotif) //switch/case is ordered according to frequentness
	  {
             
            if( (pCurNotif->type == UNDEFINED) ||
                (pCurNotif->id >= 50))
            {
              iu_core_regs.client = pCurNotif->client;
              iu_core_regs.type = pCurNotif->type;
              iu_core_regs.payload = pCurNotif->payload;
              iu_core_regs.id = pCurNotif->id;          
              assert_ex(0);
           }
#ifndef UC_FEATURE_CPU_PROFILING_DISABLED
         /*
    	   Start the countdown timer to measure the CPU utilization.
           This timer should not expire within processing 1 notif. If it does,
    	   the interrupt handler will spin in a while loop.
    	 */
    	 HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_START_VAL);
#endif /* UC_FEATURE_CPU_PROFILING_DISABLED */

         //process notification
    	 switch(pCurNotif->type)
         {
           case CPU_COMM: 
             CPU_COMM_ProcessNotification(pCurNotif);
             break;

#ifdef FEATURE_UT
              if(pCurNotif->client== UT_TX_SM)
              {
                ut_tx_handle_gsi_int(pCurNotif->id);
              }
              else if(pCurNotif->client == UT_RX_SM)
              {
                ut_rx_handle_gsi_int(pCurNotif->id);
              }
#endif 
             break;
          case QMB_DONE:
            //first notify qmb module transfer is completed
            QMB_ProcessNotification(pCurNotif);
#ifdef FEATURE_UT
            if(UT_QMB_OP == pCurNotif->client)
            {
               ipa_hwp_handle_qmb_op(pCurNotif->id);
            }
#endif      //FEATURE_UT   
               break;

#ifdef FEATURE_UT
           case MBOX_0_DB:         
               ipa_hwp_run_db_test_1();
                break;

            case MBOX_1_DB:
               ipa_hwp_run_db_test_2();
               //assert_ex(0);
               break;

             case MBOX_2_DB:
                 ipa_hwp_run_db_test_3();
                 break;

             case MBOX_3_DB:
                 ipa_hwp_run_db_test_4();
                 break;
#endif
        default:
  		     assert_ex(0);
		         break;
      }

#ifndef UC_FEATURE_CPU_PROFILING_DISABLED
      //Read the current count from the count down timer
      remaining_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,2);
          
      //Stop the countdown timer
      HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_RESET_VAL);

      //CPU usage time is in clock ticks
      //TBD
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

/******************************************************************************
******************************************************************************/
void NOTIF_HandleSystemError(uint8_t errorType, uint32_t errorAddress, uint32_t isReadError)
 {
    IpaHwErrorEventData_t eventParams;
 
    //Update ErrorType to the global gIPAuCErrorCode variable
    gIPAuCErrorCode = errorType;

    //write error indication to CPU and write error address data
    CPU_COMM_SetUcState(errorType, errorAddress, (uint8_t)isReadError);
 
    //trigger error event to CPU
    eventParams.params.errorType = errorType;
   
    if(gCpuCommDb.pSharedMem != 0)
    {
      out_dword(&gCpuCommDb.pSharedMem->eventParams, eventParams.raw32b);
      CPU_COMM_WriteEvent((uint8_t)IPA_HW_2_CPU_EVENT_ERROR, eventParams.raw32b);
    }

    ASSERT(0); 
 }
