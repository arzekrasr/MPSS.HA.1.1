/*=========================================================================*//**
    @file  systick.h

    @brief Declares the system clock services interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include "global_defs.h"



// IPA Clock Freq: 150 MHz
#define SYSTEM_FREQUENCY 150000000

// CM3 Slow Clock Freq: 32 KHz
#define SLOW_CLK_FREQUENCY 32000
#define SLOW_CLK_TICKS_PER_MSEC   (SLOW_CLK_FREQUENCY/1000)
#define CLKSOURCE_SLOW_CLK      (0 << 2)
#define CLKSOURCE_IPA_CLK       (1 << 2)
#define SYSTICK_INT_ENABLE      (1 << 1)
#define SYSTICK_COUNTER_ENABLE  (1 << 0)

typedef void (sysTickCallback)(uint32_t param);
typedef uint32_t sysTickTimeValue;

struct scheduleType 
{
	typedef enum 
   {
		ONCE,  //Perform job one time and remove it from scheduler
		REPEAT //Repeat job until canceled
	} e;
};

/**
 * @brief   Timer States. 
*/
typedef enum
{
   TIMER_UNINITIALIZED = 0,
   TIMER_RUNNING,
   TIMER_EXPIRED
}TIMER_STATES;

extern sysTickTimeValue sysTick;

/**
 * @brief   IRQ Handler for Systick Interrupt 
*/
void SysTick_Handler() __irq;

/**
 * @brief   IRQ Handler for Systick_Absolute Interrupt 
*/
void SysTickAbs_Handler() __irq;

/**
 * @brief   Get system clock. 
 *
 * @return  System time in ms. 
*/
inline const sysTickTimeValue& sysTick_get(void) {
	return sysTick;
}
/**
 * @brief   Schedule job to be executed in future. 
 *
 * @param   when              Time till job scheduling in ms. 
 * @param   [in] callback     Callback to be invoked when job is scheduled. 
 * @param   type              Type of scheduling. 
 * @param   param             User parameter. Parameter is used to identify the job thus it is recommended to use unique parameter.
*/
void sysTick_schedule(sysTickTimeValue when, sysTickCallback *callback, scheduleType::e type, uint32_t param);

/**
 * @brief   Schedule job to be executed in future using absolute
 *          time.
 *
 * @param   [in] callback     Callback to be invoked when job is scheduled. 
 * @param   param             User parameter. Parameter is used to identify the job thus it is recommended to use unique parameter.
*/
void sysTick_schedule_abs(uint32_t when, sysTickCallback *callback, uint32_t param);

/**
 * @brief   Cancel systick abs timer. 
 *
*/
void sysTick_cancel_abs();

/**
 * @brief   Init systick absolute timer. 
 *
*/
void SYSTICK_Init();

/**
 * @brief   Cancel scheduled job. 
 *
 * @param   param             User parameter. Parameter is used to identify the job.
*/
void sysTick_cancel(uint32_t param);

/**
 * @brief   Invoke jobs from scheduler.  This function shall be called each clock tick
*/
void sysTick_invoke(void);

/**
 * @brief   Invoke jobs from scheduler.  This function shall be 
 *          called each clock tick of absolute timer
*/
void sysTick_invoke_abs(void);

#endif /* SYSTICK_H_ */
