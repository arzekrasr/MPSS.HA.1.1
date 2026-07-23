/*!
  @file
  systick.h

  @brief
  Implements the system clock services interface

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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/sdx24/ipa/src/systick.c#1 $
==============================================================================*/

#include "systick.h"
#include "notif_mgr.h"
#include "nvic_drv.h"

#define MAX_SCHEDULED_TASKS 4

sysTickTimeValue sysTick = 0;


uint32_t num_systick_abs_sched;
uint32_t num_systick_abs_cancel;
uint32_t num_systick_abs_invoke;

static struct scheduledTask
{
	sysTickTimeValue time;
	sysTickTimeValue repeatTime;
	sysTickCallback *callback;
   uint32_t param;
	uint8_t valid;
} scheduledTasks[MAX_SCHEDULED_TASKS];

static struct scheduledTask_abs
{
   uint32_t param;
   sysTickCallback *callback;
} scheduledTasks_abs;

/******************************************************************************
******************************************************************************/
void SysTick_Handler()
{
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */
   
#ifndef UC_DEBUG_WITH_JTAG
	static notif_t systickNotif={IMPLICIT_CLNT,SYSTICK,0,0};

   NOTIF_Push(systickNotif, FALSE);
#endif

	sysTick++;

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}

/******************************************************************************
******************************************************************************/
void SysTickAbs_Handler()
{
  notif_t systick_absNotif={IMPLICIT_CLNT,SYSTICK_ABS,0,0};
  NOTIF_Push(systick_absNotif, FALSE);
}

/******************************************************************************
******************************************************************************/

void SYSTICK_Init()
{
   
   NVIC_EnableIrq(NVIC_DRV_TIMER_0_IRQ); 
   NVIC_EnableIrq(NVIC_DRV_TIMER_1_IRQ);

   //Timer 0 will be used for periodic systick
   HWIO_OUTFI(IPA_UC_TIMER_CTRL_n, 0, RETRIG, 0x1);
   HWIO_OUTFI(IPA_UC_TIMER_CTRL_n, 0, COUNT, SLOW_CLK_TICKS_PER_MSEC);
}

/******************************************************************************
******************************************************************************/
void sysTick_schedule_abs(uint32_t when, sysTickCallback *callback, uint32_t param)
{
  if (scheduledTasks_abs.callback == NULL) 
  {
    num_systick_abs_sched++;
    scheduledTasks_abs.param = param;
    scheduledTasks_abs.callback = callback;
    HWIO_OUTFI(IPA_UC_TIMER_CTRL_n, 1,COUNT,(when *  SLOW_CLK_TICKS_PER_MSEC));
  }
  else
  {
//#warning "implement assert_ex" 
    assert_ex(FALSE);
  }
}

/******************************************************************************
******************************************************************************/
void sysTick_cancel_abs()
{
   if (scheduledTasks_abs.callback != NULL) 
   {
      num_systick_abs_cancel++;
      HWIO_OUTFI(IPA_UC_TIMER_CTRL_n, 0,COUNT, 0);
      scheduledTasks_abs.callback = NULL;
   }
}

/******************************************************************************
******************************************************************************/

void sysTick_schedule(sysTickTimeValue when, sysTickCallback *callback, job_type type, uint32_t param) 
{
	struct scheduledTask *task=NULL;
 uint8_t i=0;
	for ( i=0; i<MAX_SCHEDULED_TASKS; i++) 
   {
	task=&scheduledTasks[i];

		if (!task->valid) 
      {
			task->valid=1;
         task->param = param;
			task->time = sysTick+when;
         task->repeatTime = (type == REPEAT) ? when : 0;
			task->callback = callback;
			break;
		}
	}
}

/******************************************************************************
******************************************************************************/

void sysTick_cancel(uint32_t param) 
{
  uint8_t i=0;
  struct scheduledTask *task=NULL; 
  for ( i=0; i<MAX_SCHEDULED_TASKS; i++) 
  {
		  task=&scheduledTasks[i];
  	 if (task->valid && task->param==param)
  	 {
  			task->valid=0;
  	 }
	 }
}

/******************************************************************************
******************************************************************************/

void sysTick_invoke_abs(void)
{
   if (scheduledTasks_abs.callback != NULL) 
   {
      num_systick_abs_invoke++;
      (*scheduledTasks_abs.callback)(scheduledTasks_abs.param);
       scheduledTasks_abs.callback = NULL;
   }
}

/******************************************************************************
******************************************************************************/

void sysTick_invoke(void) 
{
 	struct scheduledTask *task;
 	uint8 i=0;
 	sysTickTimeValue currrentSystick=sysTick;
 	for ( i=0; i<MAX_SCHEDULED_TASKS; i++) 
  {
	   task=&scheduledTasks[i];
  		if (task->valid && task->time<=currrentSystick) 
    {
		   	if (task->repeatTime == 0) 
      {
    				task->valid=0;
   			} 
      else
      {
    				task->time += task->repeatTime;
   			}
      (task->callback)(task->param);
  		}
  }
}
