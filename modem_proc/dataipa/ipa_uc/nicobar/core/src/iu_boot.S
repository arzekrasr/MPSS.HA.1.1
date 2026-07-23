/*-*-iu-*-*/
/*!
  @file
  iu_boot.S

  @brief
  IU boot entry.
  On cold boot, initializes .bss and jumps to main.
  On warm boot, resumes from sleep state.
*/

/*===========================================================================

  Copyright (c) 2017 Qualcomm Technologies Incorporated.
  All rights reserved.
  Qualcomm Confidential and Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  Qualcomm Technologies Incorporated and all rights therein are expressly
  reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of Qualcomm Technologies Incorporated.

===========================================================================*/

.file  "iu_boot.S"

#include "iu.h"


// Boot sequence.
.section .boot, "ax"
.global _boot
_boot:

  // TODO: Add warm boot support
  
  // Set initial stack ptr, symbol provided by linker script
  movzi SP, _reset_stack_ptr
 
  // Set vector table. Likely to be the same as the reset value, but
  // set it explicitly.
  movzi R0, _vector_table
  movts VT_BASE, R0
  
  // Paint stack to estimate max stack usage.
  // This is "trap 0xF" in case we accidentally execute it.
  movzi R0, _stack
  sub R2, SP, R0
  srli R2, 2
  movzi R1, 0xFEF0FEF0
  jal __iu_memset_words
  
  // Clear .bss
  movzi R0, __bss_start
  movzi R2, __bss_end
  sub R2, R2, R0
  srli R2, 2
  movsi R1, 0
  jal __iu_memset_words

  // Jump to main()
  jal main

  // main() shouldn't return, but if we get here then fault.
  trap IU_TRAP_FAULT

.size _boot, . - _boot
