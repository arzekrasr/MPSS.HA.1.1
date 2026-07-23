/*!
  @file
  iu_target.h

  @brief
  Target-specific definitions.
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

#ifndef IU_H
#error "Don't include iu_target.h directly - include iu.h instead."
#endif

#ifndef IU_TARGET_H
#define IU_TARGET_H


/*! @brief Architecture specific */
#if (__IU_ARCH__ != 600) 
#error "Unsupported IU version"
#endif


/*! @brief GPR registers */
#define IU_NUM_GPR              32


/*! @brief SPR registers */
#define IU_SPR_CCR              0
#define IU_SPR_CSR              1
#define IU_SPR_IRQ_PEND         2
#define IU_SPR_IRQ_EN           3
#define IU_SPR_MI_RETPC         4
#define IU_SPR_EXC_NMI_RETPC    5
#define IU_SPR_VT_BASE          6
#define IU_SPR_WP_START_ADDR    7
#define IU_SPR_WP_END_ADDR      8
#define IU_NUM_SPR              9


/*! @brief CSR fields */
#define IU_CSR_EXID_SHIFT       20
#define IU_CSR_EXID_WIDTH       5

#ifndef __ASSEMBLER__

/*! @brief CSR register fields. */
typedef union
{
  struct {
    uint32 dig_major : 4;
    uint32 dig_minor : 2;
    uint32 : 1;
    uint32 id : 5;
    uint32 : 3;
    uint32 cpinstrext : 1;
    uint32 mmie : 1;
    uint32 nmia : 1;
    uint32 exia : 1;
    uint32 ex_pend : 1;
    uint32 exid : 5;
    uint32 ex_disable : 1;
    uint32 : 4;
    uint32 wp_write : 1;
    uint32 wp_read : 1;
  };

  uint32 all;

} iu_spr_csr_t;

#endif  // __ASSEMBLER__


/*! @brief Number of L1 interrupt inputs. */
#define IU_NUM_L1_IRQ           32


/*! @brief Static interrupt input indices. */
#define IU_IRQ_NMI               0


/*! @brief Trap IDs. */
#define IU_TRAP_FATAL           1   /* User fatal errors */
#define IU_TRAP_FAULT           2   /* Unhandled interrupt or other HW fault */
#define IU_TRAP_BREAKPOINT      3   /* SW debugger breakpoints */
#define IU_TRAP_DIV_ZERO        4   /* Divide by zero */


/*! @brief Syscall IDs for p_syscalli, for use on sim only. */
#define IU_SYSCALL_LIBC         0
#define IU_SYSCALL_COREDUMP     1
#define IU_SYSCALL_TRACE        2


/*! @brief Fatal errors. 0xFFFFxxxx are reserved for core internal,
    the remainder are target-specific. */
#define IU_ERR_ASSERT           0xFFFFFFFF  /* Failed assertion */
#define IU_ERR_COMMAND          0xFFFFFFF0  /* Invalid command */


/*! @brief IU exception IDs. */
#define IU_EXCEPTION_SW_TRAP0                         (0x00)
#define IU_EXCEPTION_SW_TRAP15                        (0x0F)
#define IU_EXCEPTION_ILLEGAL_IU_INSTRUCTION           (0x10)
#define IU_EXCEPTION_ILLEGAL_VU_INSTRUCTION           (0x11)
#define IU_EXCEPTION_PMEM_OUT_OF_RANGE                (0x12)
#define IU_EXCEPTION_DMEM_OUT_OF_RANGE                (0x13)
#define IU_EXCEPTION_VUIC_OUT_OF_RANGE                (0x14)
#define IU_EXCEPTION_CPRIF_OUT_OF_RANGE               (0x15)
#define IU_EXCEPTION_ILLEGAL_VUIC_ACCESS              (0x16)
#define IU_EXCEPTION_MISALIGNED_DMEM_VUIC_ACCESS      (0x17)
#define IU_EXCEPTION_MISALIGNED_CPRIF_ACCESS          (0x18)
#define IU_EXCEPTION_MEMORY_WATCHPOINT                (0x19)


/* Instance-specific definitions. Filename passed on command line. */
//#include TARGET_INCLUDE


#endif /* IU_TARGET_H */
