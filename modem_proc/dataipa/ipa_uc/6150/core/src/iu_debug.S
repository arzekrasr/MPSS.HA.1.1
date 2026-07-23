/*-*-iu-*-*/
/*!
  @file
  iu_debug.S

  @brief
  IU debug monitor.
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

.file  "iu_debug.S"

#include "iu.h"
#include "iu_core.h"
#include "iu_debug.h"

.text

// Debug monitor.
// Normally this never returns.
// If a debugger is attached, it may stuff instructions and trigger a return to
// perform breakpoint and single-step operation.
//
// ** Stack ptr is potentially invalid here!
// Follow normal C ABI conventions on callee-save registers.
.global iu_debug
.type iu_debug, @function
iu_debug:
#define debug_ptr   R2
  
  movzi debug_ptr, iu_core_regs + IU_CORE_INTF_DEBUG_OFS 
  
  // Set debug.status = 0x80000000 | exid
  movfs R0, CSR
  extu R0, R0, IU_CSR_EXID_WIDTH, IU_CSR_EXID_SHIFT
  bseti R0, R0, 31
  stw R0, debug_ptr, IU_CORE_DEBUG_STATUS_OFS

  // Poll until debug.status == 0, which will never happen unless a
  // debugger is attached and continues.
.Ldebug_cmd:
  ldw R0, debug_ptr, IU_CORE_DEBUG_STATUS_OFS
  bne R0, .Ldebug_cmd

  // Load R0,R1 from debug mailbox locations and execute scratch code area
  ldw R0, debug_ptr, IU_CORE_DEBUG_MBOX0_OFS
  ldw R1, debug_ptr, IU_CORE_DEBUG_MBOX1_OFS

  // Scratch code area. Debug server will populate this with stuffed
  // instructions.
  // 128-bit alignment for PMEM width, 16 bytes long.
.align 16
.global _iu_debug_scratch
_iu_debug_scratch:
  .rept 8
  r_nop
  .endr

  // Store R0,R1 to mailbox, which may be populated by stuffed instructions.
  // Branch back to start, refresh debug flag.
  // To exit debug monitor, debug server will populate a "jr LR" in scratch.
  stw R0, debug_ptr, IU_CORE_DEBUG_MBOX0_OFS
  stw R1, debug_ptr, IU_CORE_DEBUG_MBOX1_OFS
  b iu_debug

#undef debug_cmd
  
.size iu_debug, . - iu_debug
