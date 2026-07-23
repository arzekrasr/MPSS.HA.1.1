/*-*-iu-*-*/
/*!
  @file
  iu_error.S

  @brief
  IU fatal error handling.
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

.file  "iu_error.S"

#include "iu.h"
#include "iu_hw.h"
#include "iu_core.h"
#include "msmhwioreg.h"
#include "msmhwiobase.h"
//#include "ipa_hw_interface_i.h"

#ifndef MODEM_FW_NOT_HERCULES
// XXX Temporary until we synchronize the IU APIs.
#undef IU_IRQ_CORE_RSP
#define IU_IRQ_CORE_RSP    0
#endif
  
.text

// Exception/NMI handler.
// R0-R5 are possibly arguments if this was triggered by a fatal error trap.
// Save entire state in dedicated storage, since we can't rely on stack.
.global iu_exception
iu_exception:

  // Generate a syscall so sim can coredump here. On HW, this is a no-op
  p_syscalli IU_SYSCALL_COREDUMP

  // A convenient place to add a breakpoint after coredump trigger.
_iu_exception_breakpoint:
  
// Locals:
#define core_intf_ptr        R16  /* Must be R16 for offsets */
#define saved_state          R12
// R0, R17-R24 also modified
#define GPR(n)             ((n)*4)

  // Save GPRs and CCR before we modify flags
  // Due to limited range of stwm offset, set ptr to middle of GPR.
  stw core_intf_ptr, iu_core_regs + IU_CORE_INTF_GPR_OFS + GPR(16)
  movzi core_intf_ptr, iu_core_regs + IU_CORE_INTF_GPR_OFS + GPR(16)
  stwm R17, 15, core_intf_ptr, GPR(17-16),  1, 0  ; R17-31, CCR
  stwm R0, 15, core_intf_ptr, GPR(0-16), 0, 1     ; R0-14, R15

  /* Not required - check with remi
  // Load additional state for error summary
  // R6 = EXC_NMI_RETPC
  // R7 = STMR
  //movfs R6, EXC_NMI_RETPC
  // XXX Use mfcpai when available
 // movzi R7, HWCPRIF_ADDR(IU_SCP_UNIV_STMR_CNT)
  //mfcp R7, R7
  
  // Store error summary R0-R7 in shared memory
  //addi core_intf_ptr, IU_CORE_INTF_ERR_OFS - IU_CORE_INTF_GPR_OFS - GPR(16)
  //stwm R0, 8, core_intf_ptr, 0, 0, 0 */

  // Save SPR
  // S0 (CCR) already saved
  movfs R17, S1                 ; CSR, note R17 used below for state also
  movfs R18, S2                 ; IRQ_PEND
  movfs R19, S3                 ; IRQ_EN
  movfs R20, S4                 ; MI_RETPC
  movfs R21, S5                 ; EXC_NMI_RETPC
  movfs R22, S6                 ; VT_BASE
  movfs R23, S7                 ; WP_START_ADDR
  movfs R24, S8                 ; WP_END_ADDR
  e_ldwa R24,HWIO_ADDR(IPA_UC_VUIC_INT_ADDRESS_LSB)
  addi core_intf_ptr, IU_CORE_INTF_SPR_OFS - IU_CORE_INTF_GPR_OFS - GPR(16)  
  stwm R17, 8, core_intf_ptr, 1*4, 0, 0    ; Store R17-R24 which hold S1-S8

  // Set state to error, and include exception ID in LSB.
  //extu R0, R17, IU_CSR_EXID_WIDTH, IU_CSR_EXID_SHIFT
  //ldw saved_state, core_intf_ptr, IU_CORE_INTF_STATE_OFS - IU_CORE_INTF_SPR_OFS
  //or R0, saved_state
  //bseti R0, R0, IU_INTF_STATE_ERROR_BIT
  //stw R0, core_intf_ptr, IU_CORE_INTF_STATE_OFS - IU_CORE_INTF_SPR_OFS

  // Send error interrupt
  // movsi R0, (1 << FW_IU_IRQ_CORE_RSP)
  // mtcpai R0, HWCPRIF_ADDR(IU_SCP_EXT_EVT_TRIGGER)

  //Interrupt to A7 here
  //update the response
  //gCpuCommDb.pSharedMem->eventOp = IPA_HW_2_CPU_EVENT_ERROR
    movsi R0, 1
    w_ldwa R1,gIpaSramEventOpcode_Addr
    w_stw R0,R1,0
  //stw   R0, 0x21E47014
  // out_dword(&gCpuCommDb.pSharedMem->eventParams, params);

  movsi R0, (1 << HWIO_SHFT(IPA_SET_UC_IRQ_ALL_EES, SET_UC_IRQ_0))
  stw R0,   HWIO_ADDR(IPA_SET_UC_IRQ_ALL_EES)

  
  // Clear NMI before entering debug monitor, so it doesn't re-fire if we return
  clrintli (1 << IU_IRQ_NMI)

  // Enter the debug monitor. Normally this never returns, unless a debugger
  // is attached.
  // Needs to follow normal C ABI for preserving callee-save registers.
  jal iu_debug

  // Debug monitor has returned (after a breakpoint).
  // Restore state and resume.
  // We would be returning to the same PC as the trap, it is the debugger's
  // responsibility to change that before returning.

  // Restore state back to original value
  //stw saved_state, core_intf_ptr, IU_CORE_INTF_STATE_OFS - IU_CORE_INTF_SPR_OFS
  
  // Restore SPR. Some of these have read-only fields.
  ldwm R17, 8, core_intf_ptr, 1*4, 0, 0   ; Load R17-R24 which hold S1-S8
  movts S8, R24                 ; WP_END_ADDR
  movts S7, R23                 ; WP_START_ADDR
  movts S6, R22                 ; VT_BASE
  movts S5, R21                 ; EXC_NMI_RETPC
  movts S4, R20                 ; MI_RETPC
  movts S3, R19                 ; IRQ_EN
  // S2 (IRQ_PEND) is read-only
  movts S1, R17                 ; CSR
  // S1 (CSR) MMIE field may be modified by debugger, but is not directly
  // writable. Use ei/di to control it.
  extu R0, R17, 1, IU_CSR_MMIE_SHIFT
  di
  r_eir R0
  // S0 (CCR) restored later

  // Restore GPR
  addi core_intf_ptr, IU_CORE_INTF_GPR_OFS - IU_CORE_INTF_SPR_OFS + GPR(16)
  ldwm R0, 15, core_intf_ptr, GPR(0-16), 0, 1     ; R0-14, R15
  ldwm R17, 15, core_intf_ptr, GPR(17-16), 1, 0   ; R17-31, CCR
  ldw R16, core_intf_ptr, 0

#undef GPR
#undef core_intf_ptr

  // Clear nmia and jump to EXC_NMI_RETPC
  iret

.size iu_exception, . - iu_exception

