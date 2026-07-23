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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/sdx24/ipa/src/notif_mgr.c#1 $
==============================================================================*/

#include "fifo.h"
#include "notif_mgr.h"
#include "nvic_drv.h"
#include "services.h"
#include "cpu_comm.h"
#include "systick.h"
#include "gsi.h"
#ifdef FEATURE_UT
#include "ipa_hwp_unit_test.h"
#endif
#ifdef UC_FEATURE_ETH
#include "eth.h"
#include "eth_tx_buff_to_ipa_sm.h"
#include "eth_ipa_to_eth_ring_sm.h"
#include "eth_tx_ring_to_buff_sm.h"
#include "eth_rx_ring_to_ipa_sm.h"
#endif 
/**
 * @brief  Storing Date and Time of compilation 
*/
#define DATE_SIZE 12 // 12 Bytes to store date string
#define TIME_SIZE 12 // 9 Bytes to store time string +  3 bytes padding (for alignment)

notif_t notif_q[NOTIF_QUEUE_DEPTH];
sfifo   notif_q_data;

/******************************************************************************
******************************************************************************/

void DEBUG_SW_BREAK(void)
{
  assert_ex(0);
}


/******************************************************************************
******************************************************************************/
void NOTIF_Init(void)
{
  fifo_init(&notif_q_data,
             sizeof(notif_t),
             NOTIF_QUEUE_DEPTH,
            (&notif_q));
}

/******************************************************************************
******************************************************************************/
void NOTIF_Push(const notif_t newNotif, uint32_t blockInterrupts)
{
   uint8 res=0;
   if(blockInterrupts)
   {
	   NVIC_DisableInterrupts();
   }

   //push new notification to fifo
   res = fifo_push_element(&notif_q_data,(uint8_t*)&newNotif);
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

           case GSI_INT_NOTIF:
              GSI_HandleInterruptNotification(pCurNotif);
              break;

           case GSI_INT:
           case GSI_COMP_NOTIF: 
              if(pCurNotif->id < HAL_IPAIF_NUM_OF_PIPES)
              {
                GSI_ProcessCompletionNotification(pCurNotif);
              } //handle notif if pipe number is valid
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
#ifdef UC_FEATURE_ETH
             if(pCurNotif->client == ETH_IPA_TX_INT || 
                pCurNotif->client == ETH_IPA_RX_INT   )
             {
               eth_ipa_to_ring_sm_handle_gsi_int(pCurNotif->id);
             }
#endif //    UC_FEATURE_ETH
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
#ifdef UC_FEATURE_ETH
               if(ETH_TX_BUFF_TO_IPA == pCurNotif->client)
               {
                 eth_tx_buff2Ipa_handle_qmb(pCurNotif->id);
               }
               else if(ETH_TX_RING_TO_BUFF == pCurNotif->client)
               {
                 eth_tx_ring_to_buff_handle_qmb(pCurNotif->id);
               }
               else if( ETH_RX_RING_TO_IPA == pCurNotif->client ||
   	                    ETH_RX_BUFF_POOL   == pCurNotif->client)
               {
                 eth_rx_ring2Ipa_process_qmb_completion(pCurNotif->id);
               }
               else if(ETH_IPA_TO_RING == pCurNotif->client)
               {
                 eth_ipa_to_ring_handle_qmb_completion(pCurNotif->id);
               }
#endif// UC_FEATURE_ETH
             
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
        
         case SYSTICK:
        sysTick_invoke();
        break;
             
#ifdef UC_FEATURE_ETH
           case ETH_INT:
              //Only 1 RX and 1 TX dma channel can be offloaded to IPA. So the indices to the StateMachine will always be 0
              if(pCurNotif->id == ETH_IPA_RX)
              {
                eth_rx_ring2Ipa_process_int(pCurNotif->payload);
              }
              else
              {
                eth_tx_ring_to_buff_sm_process_int(pCurNotif->payload);
              }
              break;
             
	        case  ETH_GSI_AVAIL:
                if(pCurNotif->client == ETH_RX_RING_TO_IPA)
                {
                  /*-------------------------------------------------------------------
 	              Currently this is  given to the ETH RX RING TO IPA SM that manages RX comp
                   ring and Eth tx buff pool to GSI FIFO sm
                  -----------------------------------------------------------------*/
                   eth_rx_ring2Ipa_process_gsi_avail(pCurNotif->id);
                 }
                 else if (pCurNotif->client == ETH_TX_BUFF_TO_IPA) 
                 {
                   eth_tx_buff2Ipa_smhandle_gsi_avail_notif(pCurNotif->id);
                 }
                 break;
#endif  //   UC_FEATURE_ETH
             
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
#warning "Implement Notif_HandleSystemError"

}

