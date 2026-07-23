/*!
  @file
  iu_core.h

  @brief
  IU core/operating system interface.
*/

/*===========================================================================

  Copyright (c) 2017 Qualcomm Technologies Incorporated. 
  All Rights Reserved
  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  Qualcomm Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of Qualcomm Technologies Incorporated.

===========================================================================*/

#ifndef IU_CORE_H
#define IU_CORE_H

#include "iu.h"
#include "iu_core_api.h"


/*===========================================================================

                                ERRORS

===========================================================================*/
#define IU_CSR_MMIE_SHIFT       16

#define assert_ex(expr) ASSERT(expr)

/*! @brief Assert expression is true, fatal error if not. */
#define ASSERT(_expr)        ASSERT_ARGS(_expr, __LINE__)

/*! @brief Assert expression is true, fatal error if not.
    Allows providing arguments to be saved with the fatal error (useful
    for preserving the inputs used for the compare). */
#define ASSERT_ARGS(_expr, ... ) \
  if ( EXPECT( !(_expr), 0 ) ) \
  { \
    ERR_FATAL(IU_ERR_ASSERT, ## __VA_ARGS__); \
  }
/*! @brief Assert expression is true, fatal error if not.
    2nd argument is the error code saved in R0.
    Allows providing arguments to be saved with the fatal error (useful
    for preserving the inputs used for the compare). */

#define ASSERT_ARGS_CODE(_expr,_code, ... ) \
  if ( EXPECT( !(_expr), 0 ) ) \
  { \
    ERR_FATAL(_code, ## __VA_ARGS__); \
  }

/*! @brief Generate a fatal error. 
    err is an IU_ERR_x error code. The remaining (up to 5) arguments are arbitrary. */
#define ERR_FATAL(_err, ...) do { \
  FW_MACRO_CONCAT(ERR_FATAL_,FW_MACRO_COUNT_ARGS(_err, ## __VA_ARGS__))(_err, ## __VA_ARGS__); \
} while (0)

#define ERR_FATAL_1(_err) do { \
  register int32 _r0 __asm__("R0") = (_err); \
  __asm__ volatile ("trap %0" : : "i"(IU_TRAP_FATAL), "r"(_r0)); \
  __builtin_unreachable(); \
} while (0)

#define ERR_FATAL_2(_err, _a) do { \
  register int32 _r0 __asm__("R0") = (_err); \
  register int32 _r1 __asm__("R1") = (_a); \
  __asm__ volatile ("trap %0" : : "i"(IU_TRAP_FATAL), "r"(_r0), "r"(_r1)); \
  __builtin_unreachable(); \
} while (0)

#define ERR_FATAL_3(_err, _a, _b) do { \
  register int32 _r0 __asm__("R0") = (_err); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  __asm__ volatile ("trap %0" : : "i"(IU_TRAP_FATAL), "r"(_r0), "r"(_r1), "r"(_r2)); \
  __builtin_unreachable(); \
} while (0)

#define ERR_FATAL_4(_err, _a, _b, _c) do { \
  register int32 _r0 __asm__("R0") = (_err); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  register int32 _r3 __asm__("R3") = (_c); \
  __asm__ volatile ("trap %0" : : "i"(IU_TRAP_FATAL), "r"(_r0), "r"(_r1), "r"(_r2), "r"(_r3)); \
  __builtin_unreachable(); \
} while (0)

#define ERR_FATAL_5(_err, _a, _b, _c, _d) do { \
  register int32 _r0 __asm__("R0") = (_err); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  register int32 _r3 __asm__("R3") = (_c); \
  register int32 _r4 __asm__("R4") = (_d); \
  __asm__ volatile ("trap %0" : : "i"(IU_TRAP_FATAL), "r"(_r0), "r"(_r1), "r"(_r2), "r"(_r3), "r"(_r4)); \
  __builtin_unreachable(); \
} while (0)

#define ERR_FATAL_6(_err, _a, _b, _c, _d, _e) do { \
  register int32 _r0 __asm__("R0") = (_err); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  register int32 _r3 __asm__("R3") = (_c); \
  register int32 _r4 __asm__("R4") = (_d); \
  register int32 _r5 __asm__("R5") = (_e); \
  __asm__ volatile ("trap %0" : : "i"(IU_TRAP_FATAL), "r"(_r0), "r"(_r1), "r"(_r2), "r"(_r3), "r"(_r4), "r"(_r5)); \
  __builtin_unreachable(); \
} while (0)


/*===========================================================================

                                TRACE

===========================================================================*/

/*! @brief Output a trace message in "printf" format.
    Usage: IU_SIM_TRACE("Values are: %d 0x%08x", x, y);
    This is useable only on simulator. It is a no-op on target (but still costs
    memory and cycles).
    Up to 5 arguments (in addition to the format string) are supported.
    Only 32-bit arguments are supported, and only data types - no %s or %p
    pointers. */
#define IU_SIM_TRACE(_fmt, ...) do { \
 FW_MACRO_CONCAT(IU_SIM_TRACE_,FW_MACRO_COUNT_ARGS(_fmt, ## __VA_ARGS__))(_fmt, ## __VA_ARGS__); \
} while (0)

#define IU_SIM_TRACE_1(_fmt) do { \
  register int32 _r0 __asm__("R0") = (uint32) (_fmt); \
  __asm__ volatile ("p_syscalli %0" : : "i"(IU_SYSCALL_TRACE), "r"(_r0)); \
} while (0)

#define IU_SIM_TRACE_2(_fmt, _a) do { \
  register int32 _r0 __asm__("R0") = (uint32) (_fmt); \
  register int32 _r1 __asm__("R1") = (_a); \
  __asm__ volatile ("p_syscalli %0" : : "i"(IU_SYSCALL_TRACE), "r"(_r0), "r"(_r1)); \
} while (0)

#define IU_SIM_TRACE_3(_fmt, _a, _b) do { \
  register int32 _r0 __asm__("R0") = (uint32) (_fmt); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  __asm__ volatile ("p_syscalli %0" : : "i"(IU_SYSCALL_TRACE), "r"(_r0), "r"(_r1), "r"(_r2)); \
} while (0)

#define IU_SIM_TRACE_4(_fmt, _a, _b, _c) do { \
  register int32 _r0 __asm__("R0") = (uint32) (_fmt); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  register int32 _r3 __asm__("R3") = (_c); \
  __asm__ volatile ("p_syscalli %0" : : "i"(IU_SYSCALL_TRACE), "r"(_r0), "r"(_r1), "r"(_r2), "r"(_r3)); \
} while (0)

#define IU_SIM_TRACE_5(_fmt, _a, _b, _c, _d) do { \
  register int32 _r0 __asm__("R0") = (uint32) (_fmt); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  register int32 _r3 __asm__("R3") = (_c); \
  register int32 _r4 __asm__("R4") = (_d); \
  __asm__ volatile ("p_syscalli %0" : : "i"(IU_SYSCALL_TRACE), "r"(_r0), "r"(_r1), "r"(_r2), "r"(_r3), "r"(_r4)); \
} while (0)

#define IU_SIM_TRACE_6(_fmt, _a, _b, _c, _d, _e) do { \
  register int32 _r0 __asm__("R0") = (uint32) (_fmt); \
  register int32 _r1 __asm__("R1") = (_a); \
  register int32 _r2 __asm__("R2") = (_b); \
  register int32 _r3 __asm__("R3") = (_c); \
  register int32 _r4 __asm__("R4") = (_d); \
  register int32 _r5 __asm__("R5") = (_e); \
  __asm__ volatile ("p_syscalli %0" : : "i"(IU_SYSCALL_TRACE), "r"(_r0), "r"(_r1), "r"(_r2), "r"(_r3), "r"(_r4), "r"(_r5)); \
} while (0)



/*===========================================================================

                             SHARED MEMORY

===========================================================================*/

#ifndef __ASSEMBLER__

/*! @brief Initialization of interface entry. */
#define IU_INTF_ENTRY(_var)         { (uint32) &(_var), sizeof(_var) }

#endif  // __ASSEMBLER__


/*===========================================================================

                                ATOMIC

===========================================================================*/

#ifndef __ASSEMBLER__

/*! @brief Save old value of MMIE and then clear.
    This is used to globally disable interrupts, and must be limited to
    short periods. 
    Proper usage:
      uint32 mmie = iu_mmie_save_disable();
      ... critical code
      iu_mmie_restore(mmie);

    NEVER discard the result of disable, or unconditionally enable - it is unsafe
    for nested code.
 */
INLINE uint32 __attribute__((warn_unused_result)) iu_mmie_save_disable(void) {
  return IU_R_dir();
}

/*! @brief Restore original value of MMIE. The input should be from
    a prior call to iu_mmie_save_disable() - see that description for usage. 
    NEVER pass a constant value to this function (unconditionally enabling) - it
    is unsafe for nested code. 
 */
INLINE void iu_mmie_restore(uint32 mmie) {
  IU_eir_R(mmie);
}


/*! @brief Basic atomic ops support. Atomicity is provided by disabling 
    interrupts, so use these sparingly to limit impact on interrupt latency */

typedef uint32 atomic_plain_word_t;

typedef struct {
  volatile atomic_plain_word_t value;
} atomic_word_t;

/*! @brief Read an atomic value.  */
INLINE atomic_plain_word_t atomic_read(atomic_word_t *target)
{
  return target->value;
}

/*! @brief Overwrite an atomic value. */
INLINE void atomic_set(atomic_word_t *target,
                       atomic_plain_word_t value)
{
  /* Don't need to disable interrupts - 32 bit write is already atomic on 
     a single-core IU */
  target->value = value;
}

/*! @brief OR the given mask into the atomic value. */
INLINE void atomic_or(atomic_word_t *target,
                      atomic_plain_word_t mask)
{
  uint32 mmie = iu_mmie_save_disable();
  target->value |= mask;
  iu_mmie_restore(mmie);
}

/*! @brief AND the given mask into the atomic value. */
INLINE void atomic_and(atomic_word_t *target,
                       atomic_plain_word_t mask)
{
  uint32 mmie = iu_mmie_save_disable();
  target->value &= mask;
  iu_mmie_restore(mmie);
}

/*! @brief If atomic value == old_val, replace with new_val and return true.
    Otherwise, atomic value is unchanged and returns 0. */
INLINE int atomic_compare_and_set(atomic_word_t *target,
                                  atomic_plain_word_t old_val,
                                  atomic_plain_word_t new_val)
{
  uint32 mmie = iu_mmie_save_disable();
  
  atomic_plain_word_t cur_val = target->value;
  if (cur_val == old_val)
  {
    target->value = new_val;
  }
  
  iu_mmie_restore(mmie);
  return old_val == cur_val;
}

#endif  // __ASSEMBLER__


/*===========================================================================

                                INTERRUPTS

===========================================================================*/

#ifndef __ASSEMBLER__

#ifdef MODEM_FW_NOT_HERCULES
// XXX IU_TODO: Interrupt mask updates probably will need to update a global
//     variable also, for use in nesting.
#endif

/*! @brief Unmask/enable interrupts in IRQ_EN. */
INLINE void iu_irq_enable_mask(uint32 mask) {
  uint32 mmie = iu_mmie_save_disable();
  uint32 irq_en = IU_R_movfs_S(IU_SPR_IRQ_EN);
  irq_en |= mask;
  IU_movts_SR(IU_SPR_IRQ_EN, irq_en);
  iu_mmie_restore(mmie);
}

/*! @brief Mask/disable interrupts in IRQ_EN. */
INLINE void iu_irq_disable_mask(uint32 mask) {
  uint32 mmie = iu_mmie_save_disable();
  uint32 irq_en = IU_R_movfs_S(IU_SPR_IRQ_EN);
  irq_en &= ~mask;
  IU_movts_SR(IU_SPR_IRQ_EN, irq_en);
  iu_mmie_restore(mmie);
}

/*! @brief Get pending interrupt mask from IRQ_PEND. */
INLINE uint32 iu_irq_get_pending(void) {
  return IU_R_movfs_S(IU_SPR_IRQ_PEND);
}

/*! @brief Set pending interrupts in IRQ_PEND. */
INLINE void iu_irq_set_pending(uint32 mask) {
  IU_setint_R(mask);
}

/*! @brief Clear pending interrupts in IRQ_PEND. */
INLINE void iu_irq_clear_pending(uint32 mask) {
  IU_clrint_R(mask);
}


/*! @brief Equivalent for L2 interrupts. 
    Defined as macros so avoid dependency on iu_hw.h, and because
    not all IUs may have the SCP registers. */
#define IU_L2_IRQ_ENABLE_MASK(_mask) do { \
  uint32 _mmie = iu_mmie_save_disable(); \
  uint32 _l2_irq_en = HWCPRIF_IN(IU_SCP_IRQ2L_EN); \
  _l2_irq_en |= _mask; \
  HWCPRIF_OUT(IU_SCP_IRQ2L_EN, _l2_irq_en); \
  iu_mmie_restore(_mmie); \
} while (0)

#define IU_L2_IRQ_DISABLE_MASK(_mask) do { \
  uint32 _mmie = iu_mmie_save_disable(); \
  uint32 _l2_irq_en = HWCPRIF_IN(IU_SCP_IRQ2L_EN); \
  _l2_irq_en &= ~_mask; \
  HWCPRIF_OUT(IU_SCP_IRQ2L_EN, _l2_irq_en); \
  iu_mmie_restore(_mmie); \
} while (0)

#define IU_L2_IRQ_GET_PENDING()         HWCPRIF_IN(IU_SCP_IRQ2L_PEND)
#define IU_L2_IRQ_CLEAR_PENDING(_mask)  HWCPRIF_OUT(IU_SCP_IRQ2L_PEND_CLR, _mask);
#define IU_L2_IRQ_GET_ENABLE()          HWCPRIF_IN(IU_SCP_IRQ2L_EN)
#define IU_L2_IRQ_RESTORE_ENABLE(_en)   HWCPRIF_OUT(IU_SCP_IRQ2L_EN, _en)
// There is no SCP register to set L2 pending. Can be done through CSR for the specific IUSS.

#endif  // __ASSEMBLER__



/*! @brief Install/declare an L1 interrupt handler.
    This registers an entry in the vector table, and creates a stub to
    save register context for a C-callable handler function.
    The pending interrupt is cleared before the function is called.
    This macro can be used in either C or assembly.

    _irq : IRQ index (must be a constant or #define)
    _handler : C handler function, returning void.
    ... args : Optional arguments to pass to the handler function (see below).
               Can be 32-bit constants or global variable names.

    IU_ISR_INSTALL_POSTCLR() is for level-triggered interrupts, which need to
    clear pending L1 at the end of the interrupt. Never use it for edge-triggered
    interrupts, or some interrupts may be lost.
    IU_ISR_INSTALL() can also be used for level-triggered interrupts, if
    the user handler clears L1 pending after the interrupt level source.

    Examples:
    IU_ISR_INSTALL(MY_IRQ,myhandler);
    // The handler declaration does not need to immediately follow, or even
    // be in the same file.
    void myhandler(void) {  
      ... interrupt handler code
      return;  // No need to clear pending or re-enable interrupt }

    IU_ISR_INSTALL(IRQ_A,myhandler,IRQ_A,global_a);
    IU_ISR_INSTALL(IRQ_B,myhandler,IRQ_B,global_b);
    mytype global_a, global_b;
    // Common interrupt handler for both IRQ_A and IRQ_B.
    // Arguments passed to macro are passed to function. Note globals are passed
    // by address.
    void myhandler(uint32 irq, mytype *p) { ... }

    // In assembly
    IU_ISR_INSTALL(MY_IRQ,myhandler)  // Note no semicolon
    .global myhandler
    myhandler: // Arguments in R0, R1, ...
*/
#ifdef __ASSEMBLER__

#define IU_ISR_INSTALL(_irq,_handler,...) _IU_ISR_INSTALL(_irq,_handler,##__VA_ARGS__)
#define _IU_ISR_INSTALL(_irq,_handler,...) \
  _IU_ISR_INSTALL_COMMON(_irq,_handler,clrintli(1<<(_irq)),,FW_MACRO_COUNT_ARGS(__VA_ARGS__),##__VA_ARGS__,0,0,0)

#define IU_ISR_INSTALL_POSTCLR(_irq,_handler,...) _IU_ISR_INSTALL_POSTCLR(_irq,_handler,##__VA_ARGS__)
#define _IU_ISR_INSTALL_POSTCLR(_irq,_handler,...) \
  _IU_ISR_INSTALL_COMMON(_irq,_handler,,clrintli(1<<(_irq)),FW_MACRO_COUNT_ARGS(__VA_ARGS__),##__VA_ARGS__,0,0,0)

#define _IU_ISR_INSTALL_COMMON(_irq,_handler,_pre,_post,_argc,_arg0,_arg1,_arg2,...) \
  _iu_isr_install _irq,_handler,_pre,_post,_argc,_arg0,_arg1,_arg2

.macro _iu_isr_install _irq _handler _pre _post _argc _arg0 _arg1 _arg2

  _iu_isr_vector \_irq

  .global _irq_\_irq
_irq_\_irq :      /* Resolves vector table to this label */

  /* Save caller-save registers R0-R7, CCR and LR. Callee-save registers
     are the responsibility of the ISR, and will be saved automatically
     if calling a C function for the handler.
     We are accessing below the stack ptr so we can save CCR before modifying
     it with ALU, this is safe since interrupts are disabled. */
  stwm R0, 8, SP, -10*4, 1, 1    // R0-R7,CCR,LR
  addi SP, SP, -10*4

  /* Clear pending interrupt for edge-sensitive interrupts */
  \_pre

  /* Load optional arguments */
  .if \_argc > 0
  movzi R0, \_arg0
  .endif
  .if \_argc > 1
  movzi R1, \_arg1
  .endif
  .if \_argc > 2
  movzi R2, \_arg2
  .endif
  .if \_argc > 3
  too_many_arguments_for_IU_ISR_INSTALL
  .endif

  /* C ABI compliant interrupt handler */
  jal \_handler

  /* Clear pending interrupt for level-sensitive interrupts */
  \_post

  /* Interrupts must still be disabled here, or stack may be corrupted when 
     we access below it. */
  addi SP, SP, 10*4
  ldwm R0, 8, SP, -10*4, 1, 1    // R0-R7,CCR,LR
  iret
  .size _irq_\_irq, . - _irq_\_irq

.endm

#ifdef COMPONENT
/* Component images have to define their own vector.
   Non-component images have a predefined vector table that resolves to the 
   _irq_X label. */

/*! @brief Declare the IRQ in the vector table. */
.macro _iu_isr_vector _irq

  .section .irq\_irq, "ax"
  w_j _irq_\_irq
  .text

.endm

#else  // COMPONENT

.macro _iu_isr_vector _irq
.endm

#endif  // COMPONENT

#else  // __ASSEMBLER__

#define IU_ISR_INSTALL(_irq,_handler,...) _IU_ISR_INSTALL(_irq,_handler,##__VA_ARGS__)
#define _IU_ISR_INSTALL(_irq,_handler,...) _IU_ISR_INSTALL_COMMON(_irq,_handler,"clrintli (1 << (" #_irq ")) \n","",##__VA_ARGS__)

#define IU_ISR_INSTALL_POSTCLR(_irq,_handler,...) _IU_ISR_INSTALL_POSTCLR(_irq,_handler,##__VA_ARGS__)
#define _IU_ISR_INSTALL_POSTCLR(_irq,_handler,...) _IU_ISR_INSTALL_COMMON(_irq,_handler,"","clrintli (1 << (" #_irq ")) \n",##__VA_ARGS__)

#define _IU_ISR_INSTALL_COMMON(_irq,_handler,_pre,_post,...) \
  extern void _handler FW_MACRO_CONCAT(_IU_ISR_ARG_PROTO_,FW_MACRO_COUNT_ARGS(__VA_ARGS__)); \
  asm ( \
        _IU_ISR_VECTOR(_irq) \
        ".global _irq_" #_irq "\n" \
        "_irq_" #_irq ": \n" \
        "stwm R0, 8, SP, -10*4, 1, 1 \n" \
        "addi SP, SP, -10*4 \n" \
        _pre \
        FW_MACRO_CONCAT(_IU_ISR_SET_ARGS_,FW_MACRO_COUNT_ARGS(__VA_ARGS__))(__VA_ARGS__) \
        "jal " #_handler "\n" \
        _post \
        "addi SP, SP, 10*4 \n" \
        "ldwm R0, 8, SP, -10*4, 1, 1 \n" \
        "iret \n" \
        ".size _irq_" #_irq ", . - _irq_" #_irq "\n" \
     )

#define _IU_ISR_SET_ARGS_0()
#define _IU_ISR_SET_ARGS_1(_arg0) \
  "movzi R0, " #_arg0 "\n"
#define _IU_ISR_SET_ARGS_2(_arg0,_arg1) \
  "movzi R0, " #_arg0 "\n" \
  "movzi R1, " #_arg1 "\n"
#define _IU_ISR_SET_ARGS_3(_arg0,_arg1,_arg2) \
  "movzi R0, " #_arg0 "\n" \
  "movzi R1, " #_arg1 "\n" \
  "movzi R2, " #_arg2 "\n"

#define _IU_ISR_ARG_PROTO_0   (void)
#define _IU_ISR_ARG_PROTO_1   (uint32)
#define _IU_ISR_ARG_PROTO_2   (uint32,uint32)
#define _IU_ISR_ARG_PROTO_3   (uint32,uint32,uint32)


#ifdef COMPONENT

#define _IU_ISR_VECTOR(_irq) \
  ".section .irq" #_irq ", \"ax\" \n" \
  "w_j _irq_" #_irq "\n" \
  ".text \n" 

#else  // COMPONENT

#define _IU_ISR_VECTOR(_irq) 

#endif  // COMPONENT


#endif  // __ASSEMBLER__



/*===========================================================================

                                SLEEP / WAIT

===========================================================================*/

#ifndef __ASSEMBLER__

/*! @brief Go to low-power WAIT mode.
    Interrupts wake up from WAIT mode, and this function returns after 
    any interrupt(s) are serviced.
    MMIE=1 on return. 

    This function first disables interrupts, then checks *addr.
    If *addr != val, returns immediately (re-enabling MMIE=1) without entering wait.
    This is to reliably handle wakeup flags which may be missed if WAIT is
    entered unconditionally (similar to a "futex" implementation).

    Returns the value of *addr read for the check (before the wait).
    Returned value will be == val if the wait was entered, != val if skipped.

    Example usage:

    extern uint32 process_flag;  // ISR sets process_flag=1
    while (1) {
      iu_core_wait(&process_flag,0);
      // Function returns after processing any ISR, or if process_flag is 
      // already set.
      // Note that in this case we don't use the return value from iu_core_wait,
      // because it's the initial read, not the final value.
      // We could use it - in that case, we would likely loop back and call
      // iu_core_wait again, which would skip the wait, and finally return
      // the new value, so there's a small extra delay.
      if (process_flag) {
         process_flag = 0;
         // do background processing
      }
    }
*/
extern uint32 iu_core_wait(volatile uint32 *addr, uint32 val);


/*! @brief Suspend IU before clock shutdown.
    Saves IU register state on stack and updates iu_core_intf state to SUSPENDED,
    then waits in preparation for clock shutdown.
    Next reboot will restore state and return - that is, this function will
    return after the HW reset is toggled.

    Caller must have MMIE disabled before the call, and this function returns
    with MMIE disabled.
    The iu_core_intf state is still RESUME on return - caller needs to restore
    it to ACTIVE, and send the boot done interrupt.
    This is done to allow callers to add their own save/restore state within
    the MMIE disabled period. 

    State saved by this function:
      GPR8-31 (R0-7 modified like any other function call)
      SPR other than CCR (callee-modified) and IRQ_PEND
    Note that any other state, such as IRQ2L_EN, must be done by caller.
*/
extern void iu_suspend(void);

#endif  // __ASSEMBLER__


#endif /* IU_CORE_H */
