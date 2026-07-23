/*-*-iu-*-*/
/*!
  @file
  iu_vectors.S

  @brief
  IU reset/exception/IRQ vector table.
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

.file  "iu_vectors.S"

#include "iu.h"

// Define an interrupt vector.
// IRQ X jumps to _irq_X.
// All those labels resolve to _unhandled_irq by default,
// to install an interrupt define its label (as global) at your handler.
.macro irq i
  w_j _irq_\i
  .weak _irq_\i
  .set _irq_\i, _unhandled_irq
.endm


// Vector table, including reset.
// This must start at address 0.
.section .vectors, "ax"

// Reset entry, at address 0.
.global _reset
_reset:
  w_j _boot
.size _reset, . - _reset

// VT_BASE
// This is its reset address (4). If we choose to move the vector table
// elsewhere, then need to still keep a copy of exception/NMI here,
// in case we get an error immediately at boot (which could happen if FW
// triggers a halt during download/run process).
.global _vector_table
_vector_table:
  w_j iu_exception              ; Exception/trap
  w_j iu_exception              ; NMI NVIC_DRV_NMI_IRQ//#define NVIC_DRV_NMI_IRQ         0                 //IU Priority:  0


  // Maskable interrupts 1..31
  irq 1
  irq 2
  irq 3
  irq 4
  irq 5
  irq 6
  irq 7

  irq 8
  irq 9
  irq 10
  irq 11
  irq 12
  irq 13
  irq 14
  irq 15

  irq 16
  irq 17
  irq 18
  irq 19
  irq 20
  irq 21
  irq 22
  irq 23

  irq 24
  irq 25
  irq 26
  irq 27
  irq 28
  irq 29
  irq 30
  irq 31

#if (IU_NUM_L1_IRQ != 32)
#error "Update number of IRQs"
#endif


// Unhandled interrupt. Unused interrupts should be masked off, so
// trap this as a fault.
_unhandled_irq:
  trap IU_TRAP_FAULT

.size _vector_table, . - _vector_table
