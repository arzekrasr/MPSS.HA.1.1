/*=========================================================================*//**
    @file  systick.cpp

    @brief Implements the Implements the system clock services
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "systick.h"
#include "notif_mgr.h"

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
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void SysTick_Handler() __irq
{
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */
   
#ifndef UC_DEBUG_WITH_JTAG
	static notif_t systickNotif={IMPLICIT_CTXT,SYSTICK,0,0};

   NOTIF_Push(systickNotif, FALSE);
#endif

	sysTick++;

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}

//////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
void SysTickAbs_Handler() __irq
{
  notif_t systick_absNotif={IMPLICIT_CTXT,SYSTICK_ABS,0,0};
  NOTIF_Push(systick_absNotif, FALSE);
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void SYSTICK_Init()
{
   NVIC_EnableIrq(NVIC_DRV_TIMER_0_IRQ); 
}
//////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void sysTick_schedule_abs(uint32_t when, sysTickCallback *callback, uint32_t param)
{

   if (scheduledTasks_abs.callback == NULL) 
   {
      num_systick_abs_sched++;
      scheduledTasks_abs.param = param;
      scheduledTasks_abs.callback = callback;
      HWIO_OUTFI(IPA_UC_TIMER_CTRL_n, 0,COUNT,(when *  SLOW_CLK_TICKS_PER_MSEC));
   }
else
    assert_ex(FALSE);
}

//////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void sysTick_cancel_abs()
{
   if (scheduledTasks_abs.callback != NULL) 
   {
      num_systick_abs_cancel++;
      HWIO_OUTFI(IPA_UC_TIMER_CTRL_n, 0,COUNT, 0);
      scheduledTasks_abs.callback = NULL;
   }
}

//////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void sysTick_schedule(sysTickTimeValue when, sysTickCallback *callback, scheduleType::e type, uint32_t param) 
{
	for (int i=0; i<MAX_SCHEDULED_TASKS; i++) 
   {
		struct scheduledTask& task=scheduledTasks[i];

		if (!task.valid) 
      {
			task.valid=1;
         task.param = param;
			task.time = sysTick+when;
         task.repeatTime = (type == scheduleType::REPEAT) ? when : 0;
			task.callback = callback;
			break;
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void sysTick_cancel(uint32_t param) 
{
	for (int i=0; i<MAX_SCHEDULED_TASKS; i++) 
   {
		struct scheduledTask& task=scheduledTasks[i];

		if (task.valid && task.param==param)
			task.valid=0;
	}
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void sysTick_invoke_abs(void)
{
   if (scheduledTasks_abs.callback != NULL) 
   {
      num_systick_abs_invoke++;
      (*scheduledTasks_abs.callback)(scheduledTasks_abs.param);
       scheduledTasks_abs.callback = NULL;
   }
}

//////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void sysTick_invoke(void) 
{
	sysTickTimeValue currrentSystick=sysTick;
	for (int i=0; i<MAX_SCHEDULED_TASKS; i++) 
    {
		struct scheduledTask& task=scheduledTasks[i];
		if (task.valid && task.time<=currrentSystick) 
        {
			if (task.repeatTime == 0) 
            {
				task.valid=0;
			} 
            else
            {
				task.time += task.repeatTime;
			}

            (*task.callback)(task.param);
		}
	}
}
