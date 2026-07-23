/*=========================================================================*//**
    @file  nvic_drv.h

    @brief Declares the nvic (interrupt) driver interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
#ifndef NVIC_DRV_H
#define NVIC_DRV_H

/**

 * @brief   IRQs in system. 
*/
typedef enum
{
    NVIC_DRV_MBOX_0_IRQ      =   0,
    NVIC_DRV_MBOX_1_IRQ      =   1,
    NVIC_DRV_MBOX_2_IRQ      =   2,
    NVIC_DRV_MBOX_3_IRQ      =   3,
    NVIC_DRV_IPA_0_IRQ       =   4,
    NVIC_DRV_IPA_1_IRQ       =   5,
    NVIC_DRV_IPA_2_IRQ       =   6,
    NVIC_DRV_IPA_3_IRQ       =   7,
    NVIC_DRV_HW_EVENT_IRQ    =   8,
    NVIC_DRV_SW_EVENT_IRQ    =   9,
    NVIC_DRV_QMB_READ_IRQ    =   10,
    NVIC_DRV_QMB_WRITE_IRQ   =   11,
    NVIC_DRV_BAM_IRQ         =   12,
    NVIC_DRV_TIMER_0_IRQ     =   13,
    NVIC_DRV_TIMER_1_IRQ     =   14,
    NVIC_DRV_TIMER_2_IRQ     =   15,
    NVIC_DRV_TIMER_3_IRQ     =   16,
    NVIC_DRV_IRQ_COUNT
} NVIC_DRV_IRQS;

/**
 * @brief   Restore interrupts state. 
*/
#define NVIC_EnableInterrupts()     __enable_irq()

/**
 * @brief   Disable all interrupts. 
*/
#define NVIC_DisableInterrupts()    __disable_irq()

/**
 * @brief   Enable specific irq. 
 *
 * @param   irq   The irq id. 
*/
void NVIC_EnableIrq(uint8_t irqn);

/**
 * @brief   Disable specific irq. 
 *
 * @param   irq   The irq id. 
*/
void NVIC_DisableIrq(uint8_t irqn);

/**
 * @brief   Clear pending interrupt for specific irq. 
 *
 * @param   irq   The irq id. 
*/
void NVIC_ClearIrq(uint8_t irqn);


#endif /* NVIC_DRV_H */





