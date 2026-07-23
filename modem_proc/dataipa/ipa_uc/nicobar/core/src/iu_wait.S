/*-*-iu-*-*/
/*!
  @file
  iu_wait.S

  @brief
  IU wait/low power mode.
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

.file  "iu_wait.S"

#include "iu.h"
  
.text

// uint32 iu_core_wait(uint32 *addr, uint32 val)
// See prototype for usage details.
//
// Pseudocode:
// MMIE = 0
// current = *addr
// if (current != val) {
//   MMIE = 1
//   return current
// }
// synca
// wait
// return current
//
.global iu_core_wait
iu_core_wait:
// Inputs:
#define addr     R0
#define val      R1
// Outputs:
#define current  R0  /* Overwrite addr with current, use for return */

  // Disable interrupts when checking *addr == val because an interrupt may set
  // the value, and we would miss it if we unconditionally entered wait.
  di
  ldb current, addr, 0
  brne current, val, .Learly_return

  // Sync all VUIC transactions.
  syncr 0x0

  // Enter wait mode. Enables MMIE.
  wait
  // Interrupts wake up from wait mode and resume here with MMIE=1

  jr LR                         ; R0=current

// *addr != val, so restore interrupts and return.
.Learly_return:
  ei
  jr LR                         ; R0=current
  
.size iu_core_wait, . - iu_core_wait

