/*!
  @file
  interrupts.c

  @brief
  Implements the interrupt driver interface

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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/sdx24/ipa/src/interrupts.c#1 $
==============================================================================*/

#include "interrupts.h"

/******************************************************************************
******************************************************************************/
void NVIC_EnableIrq(uint8 irqn)
{
   iu_irq_enable_mask(1UL << irqn);
}

/******************************************************************************
******************************************************************************/
void NVIC_DisableIrq(uint8 irqn)
{
   iu_irq_disable_mask(1UL << irqn);
}

/******************************************************************************
******************************************************************************/
void NVIC_DisableIrqs(void)
{
   iu_irq_disable_mask(0xFFFFFFFFUL);
}

/******************************************************************************
******************************************************************************/
void NVIC_ClearIrq(uint8 irqn)
{
   iu_irq_clear_pending(1UL << irqn);
}

/******************************************************************************
******************************************************************************/
void NVIC_ClearIrqs(void)
{
   iu_irq_clear_pending(0xFFFFFFFFUL);
}

void ucIpaInt_Handler(void)
{
  
}

void ipa3Int_Handler(void)
{

}

