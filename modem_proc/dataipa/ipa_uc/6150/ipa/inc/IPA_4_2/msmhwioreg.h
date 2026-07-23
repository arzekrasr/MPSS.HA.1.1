#ifndef __IPA_HWIO_H__
#define __IPA_HWIO_H__
/*
===========================================================================
*/
/**
  @file msmhwioreg.h
  @brief Auto-generated HWIO interface include file.

  This file contains HWIO register definitions for the following modules:
    IPA.*

  'Include' filters applied: <none>
  'Exclude' filters applied: RESERVED DUMMY 

  Attribute definitions for the HWIO_*_ATTR macros are as follows:
    0x0: Command register
    0x1: Read-Only
    0x2: Write-Only
    0x3: Read/Write
*/
/*
  ===========================================================================

  Copyright (c) 2018 Qualcomm Technologies Incorporated.
  All Rights Reserved.
  Qualcomm Confidential and Proprietary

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

*/

/*----------------------------------------------------------------------------
 * MODULE: IPA_UC_IPA_UC
 *--------------------------------------------------------------------------*/

#define IPA_UC_IPA_UC_REG_BASE (IPA_IPA_WRAPPER_BASE      + 0x00060000)
#define IPA_UC_IPA_UC_REG_BASE_PHYS (IPA_IPA_WRAPPER_BASE_PHYS + 0x00060000)
#define IPA_UC_IPA_UC_REG_BASE_OFFS 0x00060000

/*----------------------------------------------------------------------------
 * MODULE: IPA_UC_IPA_UC_RAM
 *--------------------------------------------------------------------------*/

#define IPA_UC_IPA_UC_RAM_REG_BASE                      (IPA_IPA_WRAPPER_BASE      + 0x00060000)
#define IPA_UC_IPA_UC_RAM_REG_BASE_PHYS                 (IPA_IPA_WRAPPER_BASE_PHYS + 0x00060000)
#define IPA_UC_IPA_UC_RAM_REG_BASE_OFFS                 0x00060000

#define HWIO_IPA_UC_IRAM_START_ADDR                     (IPA_UC_IPA_UC_RAM_REG_BASE      + 0x00000000)
#define HWIO_IPA_UC_IRAM_START_PHYS                     (IPA_UC_IPA_UC_RAM_REG_BASE_PHYS + 0x00000000)
#define HWIO_IPA_UC_IRAM_START_OFFS                     (IPA_UC_IPA_UC_RAM_REG_BASE_OFFS + 0x00000000)
#define HWIO_IPA_UC_IRAM_START_RMSK                     0xffffffff
#define HWIO_IPA_UC_IRAM_START_ATTR                            0x3
#define HWIO_IPA_UC_IRAM_START_IN          \
        in_dword_masked(HWIO_IPA_UC_IRAM_START_ADDR, HWIO_IPA_UC_IRAM_START_RMSK)
#define HWIO_IPA_UC_IRAM_START_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_IRAM_START_ADDR, m)
#define HWIO_IPA_UC_IRAM_START_OUT(v)      \
        out_dword(HWIO_IPA_UC_IRAM_START_ADDR,v)
#define HWIO_IPA_UC_IRAM_START_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_IRAM_START_ADDR,m,v,HWIO_IPA_UC_IRAM_START_IN)
#define HWIO_IPA_UC_IRAM_START_DATA_BMSK                0xffffffff
#define HWIO_IPA_UC_IRAM_START_DATA_SHFT                       0x0

#define HWIO_IPA_UC_DRAM_START_ADDR                     (IPA_UC_IPA_UC_RAM_REG_BASE      + 0x00001000)
#define HWIO_IPA_UC_DRAM_START_PHYS                     (IPA_UC_IPA_UC_RAM_REG_BASE_PHYS + 0x00001000)
#define HWIO_IPA_UC_DRAM_START_OFFS                     (IPA_UC_IPA_UC_RAM_REG_BASE_OFFS + 0x00001000)
#define HWIO_IPA_UC_DRAM_START_RMSK                     0xffffffff
#define HWIO_IPA_UC_DRAM_START_ATTR                            0x3
#define HWIO_IPA_UC_DRAM_START_IN          \
        in_dword_masked(HWIO_IPA_UC_DRAM_START_ADDR, HWIO_IPA_UC_DRAM_START_RMSK)
#define HWIO_IPA_UC_DRAM_START_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_DRAM_START_ADDR, m)
#define HWIO_IPA_UC_DRAM_START_OUT(v)      \
        out_dword(HWIO_IPA_UC_DRAM_START_ADDR,v)
#define HWIO_IPA_UC_DRAM_START_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_DRAM_START_ADDR,m,v,HWIO_IPA_UC_DRAM_START_IN)
#define HWIO_IPA_UC_DRAM_START_DATA_BMSK                0xffffffff
#define HWIO_IPA_UC_DRAM_START_DATA_SHFT                       0x0

/*----------------------------------------------------------------------------
 * MODULE: IPA_UC_IPA_UC_PER
 *--------------------------------------------------------------------------*/

#define IPA_UC_IPA_UC_PER_REG_BASE                                                       (IPA_IPA_WRAPPER_BASE      + 0x00070000)
#define IPA_UC_IPA_UC_PER_REG_BASE_PHYS                                                  (IPA_IPA_WRAPPER_BASE_PHYS + 0x00070000)
#define IPA_UC_IPA_UC_PER_REG_BASE_OFFS                                                  0x00070000

#define HWIO_IPA_UC_STATUS_ADDR                                                          (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000000)
#define HWIO_IPA_UC_STATUS_PHYS                                                          (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000000)
#define HWIO_IPA_UC_STATUS_OFFS                                                          (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000000)
#define HWIO_IPA_UC_STATUS_RMSK                                                                 0xf
#define HWIO_IPA_UC_STATUS_ATTR                                                                 0x1
#define HWIO_IPA_UC_STATUS_IN          \
        in_dword_masked(HWIO_IPA_UC_STATUS_ADDR, HWIO_IPA_UC_STATUS_RMSK)
#define HWIO_IPA_UC_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_STATUS_ADDR, m)
#define HWIO_IPA_UC_STATUS_UC_ENABLE_BMSK                                                       0x8
#define HWIO_IPA_UC_STATUS_UC_ENABLE_SHFT                                                       0x3
#define HWIO_IPA_UC_STATUS_LOCKUP_BMSK                                                          0x4
#define HWIO_IPA_UC_STATUS_LOCKUP_SHFT                                                          0x2
#define HWIO_IPA_UC_STATUS_SLEEP_BMSK                                                           0x2
#define HWIO_IPA_UC_STATUS_SLEEP_SHFT                                                           0x1
#define HWIO_IPA_UC_STATUS_SLEEPDEEP_BMSK                                                       0x1
#define HWIO_IPA_UC_STATUS_SLEEPDEEP_SHFT                                                       0x0

#define HWIO_IPA_UC_CONTROL_ADDR                                                         (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000004)
#define HWIO_IPA_UC_CONTROL_PHYS                                                         (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000004)
#define HWIO_IPA_UC_CONTROL_OFFS                                                         (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000004)
#define HWIO_IPA_UC_CONTROL_RMSK                                                          0x9000ffe
#define HWIO_IPA_UC_CONTROL_ATTR                                                                0x3
#define HWIO_IPA_UC_CONTROL_IN          \
        in_dword_masked(HWIO_IPA_UC_CONTROL_ADDR, HWIO_IPA_UC_CONTROL_RMSK)
#define HWIO_IPA_UC_CONTROL_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_CONTROL_ADDR, m)
#define HWIO_IPA_UC_CONTROL_OUT(v)      \
        out_dword(HWIO_IPA_UC_CONTROL_ADDR,v)
#define HWIO_IPA_UC_CONTROL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_CONTROL_ADDR,m,v,HWIO_IPA_UC_CONTROL_IN)
#define HWIO_IPA_UC_CONTROL_UC_RAM_RD_CLI_CACHE_DIS_BMSK                                  0x8000000
#define HWIO_IPA_UC_CONTROL_UC_RAM_RD_CLI_CACHE_DIS_SHFT                                       0x1b
#define HWIO_IPA_UC_CONTROL_WARMBOOT_DIS_BMSK                                             0x1000000
#define HWIO_IPA_UC_CONTROL_WARMBOOT_DIS_SHFT                                                  0x18
#define HWIO_IPA_UC_CONTROL_MBOX_DIS_BMSK                                                     0xff0
#define HWIO_IPA_UC_CONTROL_MBOX_DIS_SHFT                                                       0x4
#define HWIO_IPA_UC_CONTROL_UC_CLOCK_GATING_DIS_BMSK                                            0x8
#define HWIO_IPA_UC_CONTROL_UC_CLOCK_GATING_DIS_SHFT                                            0x3
#define HWIO_IPA_UC_CONTROL_QMB_SNOC_BYPASS_DIS_BMSK                                            0x4
#define HWIO_IPA_UC_CONTROL_QMB_SNOC_BYPASS_DIS_SHFT                                            0x2
#define HWIO_IPA_UC_CONTROL_UC_DSMODE_BMSK                                                      0x2
#define HWIO_IPA_UC_CONTROL_UC_DSMODE_SHFT                                                      0x1

#define HWIO_IPA_UC_BASE_ADDR_ADDR                                                       (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000008)
#define HWIO_IPA_UC_BASE_ADDR_PHYS                                                       (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000008)
#define HWIO_IPA_UC_BASE_ADDR_OFFS                                                       (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000008)
#define HWIO_IPA_UC_BASE_ADDR_RMSK                                                       0xffffffff
#define HWIO_IPA_UC_BASE_ADDR_ATTR                                                              0x3
#define HWIO_IPA_UC_BASE_ADDR_IN          \
        in_dword_masked(HWIO_IPA_UC_BASE_ADDR_ADDR, HWIO_IPA_UC_BASE_ADDR_RMSK)
#define HWIO_IPA_UC_BASE_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_BASE_ADDR_ADDR, m)
#define HWIO_IPA_UC_BASE_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_UC_BASE_ADDR_ADDR,v)
#define HWIO_IPA_UC_BASE_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_BASE_ADDR_ADDR,m,v,HWIO_IPA_UC_BASE_ADDR_IN)
#define HWIO_IPA_UC_BASE_ADDR_BASE_BMSK                                                  0xfff00000
#define HWIO_IPA_UC_BASE_ADDR_BASE_SHFT                                                        0x14
#define HWIO_IPA_UC_BASE_ADDR_ZERO_BMSK                                                     0xfffff
#define HWIO_IPA_UC_BASE_ADDR_ZERO_SHFT                                                         0x0

#define HWIO_IPA_UC_BASE_ADDR_MSB_ADDR                                                   (IPA_UC_IPA_UC_PER_REG_BASE      + 0x0000000c)
#define HWIO_IPA_UC_BASE_ADDR_MSB_PHYS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x0000000c)
#define HWIO_IPA_UC_BASE_ADDR_MSB_OFFS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x0000000c)
#define HWIO_IPA_UC_BASE_ADDR_MSB_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_BASE_ADDR_MSB_ATTR                                                          0x3
#define HWIO_IPA_UC_BASE_ADDR_MSB_IN          \
        in_dword_masked(HWIO_IPA_UC_BASE_ADDR_MSB_ADDR, HWIO_IPA_UC_BASE_ADDR_MSB_RMSK)
#define HWIO_IPA_UC_BASE_ADDR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_BASE_ADDR_MSB_ADDR, m)
#define HWIO_IPA_UC_BASE_ADDR_MSB_OUT(v)      \
        out_dword(HWIO_IPA_UC_BASE_ADDR_MSB_ADDR,v)
#define HWIO_IPA_UC_BASE_ADDR_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_BASE_ADDR_MSB_ADDR,m,v,HWIO_IPA_UC_BASE_ADDR_MSB_IN)
#define HWIO_IPA_UC_BASE_ADDR_MSB_BASE_MSB_BMSK                                          0xffffffff
#define HWIO_IPA_UC_BASE_ADDR_MSB_BASE_MSB_SHFT                                                 0x0

#define HWIO_IPA_UC_SYS_BUS_ATTRIB_ADDR                                                  (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000010)
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_PHYS                                                  (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000010)
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_OFFS                                                  (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000010)
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_RMSK                                                      0x1117
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_ATTR                                                         0x3
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_IN          \
        in_dword_masked(HWIO_IPA_UC_SYS_BUS_ATTRIB_ADDR, HWIO_IPA_UC_SYS_BUS_ATTRIB_RMSK)
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_SYS_BUS_ATTRIB_ADDR, m)
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_OUT(v)      \
        out_dword(HWIO_IPA_UC_SYS_BUS_ATTRIB_ADDR,v)
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_SYS_BUS_ATTRIB_ADDR,m,v,HWIO_IPA_UC_SYS_BUS_ATTRIB_IN)
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_SHARED_BMSK                                               0x1000
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_SHARED_SHFT                                                  0xc
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_INNERSHARED_BMSK                                           0x100
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_INNERSHARED_SHFT                                             0x8
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_NOALLOCATE_BMSK                                             0x10
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_NOALLOCATE_SHFT                                              0x4
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_BMSK                                                 0x7
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_SHFT                                                 0x0
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_STRONGLY_ORDERED_FVAL                                0x0
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_DEVICE_FVAL                                          0x1
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_NON_CACHEABLE_FVAL                                   0x2
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_COPYBACK_WRITEALLOCATE_FVAL                          0x3
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_WRITETHROUGH_NOALLOCATE_FVAL                         0x6
#define HWIO_IPA_UC_SYS_BUS_ATTRIB_MEMTYPE_COPYBACK_NOALLOCATE_FVAL                             0x7

#define HWIO_IPA_UC_PEND_IRQ_ADDR                                                        (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000014)
#define HWIO_IPA_UC_PEND_IRQ_PHYS                                                        (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000014)
#define HWIO_IPA_UC_PEND_IRQ_OFFS                                                        (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000014)
#define HWIO_IPA_UC_PEND_IRQ_RMSK                                                        0xffffffff
#define HWIO_IPA_UC_PEND_IRQ_ATTR                                                               0x1
#define HWIO_IPA_UC_PEND_IRQ_IN          \
        in_dword_masked(HWIO_IPA_UC_PEND_IRQ_ADDR, HWIO_IPA_UC_PEND_IRQ_RMSK)
#define HWIO_IPA_UC_PEND_IRQ_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_PEND_IRQ_ADDR, m)
#define HWIO_IPA_UC_PEND_IRQ_PEND_IRQ_BMSK                                               0xffffffff
#define HWIO_IPA_UC_PEND_IRQ_PEND_IRQ_SHFT                                                      0x0

#define HWIO_IPA_UC_TRACE_BUFFER_ADDR                                                    (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000018)
#define HWIO_IPA_UC_TRACE_BUFFER_PHYS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000018)
#define HWIO_IPA_UC_TRACE_BUFFER_OFFS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000018)
#define HWIO_IPA_UC_TRACE_BUFFER_RMSK                                                    0xffffffff
#define HWIO_IPA_UC_TRACE_BUFFER_ATTR                                                           0x1
#define HWIO_IPA_UC_TRACE_BUFFER_IN          \
        in_dword_masked(HWIO_IPA_UC_TRACE_BUFFER_ADDR, HWIO_IPA_UC_TRACE_BUFFER_RMSK)
#define HWIO_IPA_UC_TRACE_BUFFER_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_TRACE_BUFFER_ADDR, m)
#define HWIO_IPA_UC_TRACE_BUFFER_TRACE_BUFFER_BMSK                                       0xffffffff
#define HWIO_IPA_UC_TRACE_BUFFER_TRACE_BUFFER_SHFT                                              0x0

#define HWIO_IPA_UC_PC_ADDR                                                              (IPA_UC_IPA_UC_PER_REG_BASE      + 0x0000001c)
#define HWIO_IPA_UC_PC_PHYS                                                              (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x0000001c)
#define HWIO_IPA_UC_PC_OFFS                                                              (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x0000001c)
#define HWIO_IPA_UC_PC_RMSK                                                              0xffffffff
#define HWIO_IPA_UC_PC_ATTR                                                                     0x1
#define HWIO_IPA_UC_PC_IN          \
        in_dword_masked(HWIO_IPA_UC_PC_ADDR, HWIO_IPA_UC_PC_RMSK)
#define HWIO_IPA_UC_PC_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_PC_ADDR, m)
#define HWIO_IPA_UC_PC_PC_BMSK                                                           0xffffffff
#define HWIO_IPA_UC_PC_PC_SHFT                                                                  0x0

#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_ADDR                                            (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000024)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_PHYS                                            (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000024)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_OFFS                                            (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000024)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_RMSK                                            0xffffffff
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_ATTR                                                   0x1
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_IN          \
        in_dword_masked(HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_ADDR, HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_RMSK)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_ADDR, m)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_ADDRRESS_BMSK                                   0xffffffff
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_LSB_ADDRRESS_SHFT                                          0x0

#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_ADDR                                            (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000028)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_PHYS                                            (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000028)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_OFFS                                            (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000028)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_RMSK                                                 0x1ff
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_ATTR                                                   0x1
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_IN          \
        in_dword_masked(HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_ADDR, HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_RMSK)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_ADDR, m)
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_ADDRRESS_BMSK                                        0x1ff
#define HWIO_IPA_UC_VUIC_INT_ADDRESS_MSB_ADDRRESS_SHFT                                          0x0

#define HWIO_IPA_UC_QMB_SYS_ADDR_ADDR                                                    (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000100)
#define HWIO_IPA_UC_QMB_SYS_ADDR_PHYS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000100)
#define HWIO_IPA_UC_QMB_SYS_ADDR_OFFS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000100)
#define HWIO_IPA_UC_QMB_SYS_ADDR_RMSK                                                    0xffffffff
#define HWIO_IPA_UC_QMB_SYS_ADDR_ATTR                                                           0x3
#define HWIO_IPA_UC_QMB_SYS_ADDR_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_SYS_ADDR_ADDR, HWIO_IPA_UC_QMB_SYS_ADDR_RMSK)
#define HWIO_IPA_UC_QMB_SYS_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_SYS_ADDR_ADDR, m)
#define HWIO_IPA_UC_QMB_SYS_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_UC_QMB_SYS_ADDR_ADDR,v)
#define HWIO_IPA_UC_QMB_SYS_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_QMB_SYS_ADDR_ADDR,m,v,HWIO_IPA_UC_QMB_SYS_ADDR_IN)
#define HWIO_IPA_UC_QMB_SYS_ADDR_ADDR_BMSK                                               0xffffffff
#define HWIO_IPA_UC_QMB_SYS_ADDR_ADDR_SHFT                                                      0x0

#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ADDR                                                (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000104)
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_PHYS                                                (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000104)
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_OFFS                                                (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000104)
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_RMSK                                                0xffffffff
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ATTR                                                       0x3
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ADDR, HWIO_IPA_UC_QMB_SYS_ADDR_MSB_RMSK)
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ADDR, m)
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_OUT(v)      \
        out_dword(HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ADDR,v)
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ADDR,m,v,HWIO_IPA_UC_QMB_SYS_ADDR_MSB_IN)
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ADDR_MSB_BMSK                                       0xffffffff
#define HWIO_IPA_UC_QMB_SYS_ADDR_MSB_ADDR_MSB_SHFT                                              0x0

#define HWIO_IPA_UC_QMB_LOCAL_ADDR_ADDR                                                  (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000108)
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_PHYS                                                  (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000108)
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_OFFS                                                  (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000108)
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_RMSK                                                     0x1ffff
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_ATTR                                                         0x3
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_LOCAL_ADDR_ADDR, HWIO_IPA_UC_QMB_LOCAL_ADDR_RMSK)
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_LOCAL_ADDR_ADDR, m)
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_UC_QMB_LOCAL_ADDR_ADDR,v)
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_QMB_LOCAL_ADDR_ADDR,m,v,HWIO_IPA_UC_QMB_LOCAL_ADDR_IN)
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_ADDR_BMSK                                                0x1ffff
#define HWIO_IPA_UC_QMB_LOCAL_ADDR_ADDR_SHFT                                                    0x0

#define HWIO_IPA_UC_QMB_LENGTH_ADDR                                                      (IPA_UC_IPA_UC_PER_REG_BASE      + 0x0000010c)
#define HWIO_IPA_UC_QMB_LENGTH_PHYS                                                      (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x0000010c)
#define HWIO_IPA_UC_QMB_LENGTH_OFFS                                                      (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x0000010c)
#define HWIO_IPA_UC_QMB_LENGTH_RMSK                                                            0x7f
#define HWIO_IPA_UC_QMB_LENGTH_ATTR                                                             0x3
#define HWIO_IPA_UC_QMB_LENGTH_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_LENGTH_ADDR, HWIO_IPA_UC_QMB_LENGTH_RMSK)
#define HWIO_IPA_UC_QMB_LENGTH_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_LENGTH_ADDR, m)
#define HWIO_IPA_UC_QMB_LENGTH_OUT(v)      \
        out_dword(HWIO_IPA_UC_QMB_LENGTH_ADDR,v)
#define HWIO_IPA_UC_QMB_LENGTH_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_QMB_LENGTH_ADDR,m,v,HWIO_IPA_UC_QMB_LENGTH_IN)
#define HWIO_IPA_UC_QMB_LENGTH_LENGTH_BMSK                                                     0x7f
#define HWIO_IPA_UC_QMB_LENGTH_LENGTH_SHFT                                                      0x0

#define HWIO_IPA_UC_QMB_TRIGGER_ADDR                                                     (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000110)
#define HWIO_IPA_UC_QMB_TRIGGER_PHYS                                                     (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000110)
#define HWIO_IPA_UC_QMB_TRIGGER_OFFS                                                     (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000110)
#define HWIO_IPA_UC_QMB_TRIGGER_RMSK                                                           0x31
#define HWIO_IPA_UC_QMB_TRIGGER_ATTR                                                            0x3
#define HWIO_IPA_UC_QMB_TRIGGER_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_TRIGGER_ADDR, HWIO_IPA_UC_QMB_TRIGGER_RMSK)
#define HWIO_IPA_UC_QMB_TRIGGER_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_TRIGGER_ADDR, m)
#define HWIO_IPA_UC_QMB_TRIGGER_OUT(v)      \
        out_dword(HWIO_IPA_UC_QMB_TRIGGER_ADDR,v)
#define HWIO_IPA_UC_QMB_TRIGGER_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_QMB_TRIGGER_ADDR,m,v,HWIO_IPA_UC_QMB_TRIGGER_IN)
#define HWIO_IPA_UC_QMB_TRIGGER_POSTING_BMSK                                                   0x30
#define HWIO_IPA_UC_QMB_TRIGGER_POSTING_SHFT                                                    0x4
#define HWIO_IPA_UC_QMB_TRIGGER_POSTING_DATA_POSTED_FVAL                                        0x0
#define HWIO_IPA_UC_QMB_TRIGGER_POSTING_RESP_POSTED_FVAL                                        0x1
#define HWIO_IPA_UC_QMB_TRIGGER_POSTING_DATA_COMPLETE_FVAL                                      0x2
#define HWIO_IPA_UC_QMB_TRIGGER_POSTING_RESP_COMPLETE_FVAL                                      0x3
#define HWIO_IPA_UC_QMB_TRIGGER_DIRECTION_BMSK                                                  0x1
#define HWIO_IPA_UC_QMB_TRIGGER_DIRECTION_SHFT                                                  0x0
#define HWIO_IPA_UC_QMB_TRIGGER_DIRECTION_READ_FVAL                                             0x0
#define HWIO_IPA_UC_QMB_TRIGGER_DIRECTION_WRITE_FVAL                                            0x1

#define HWIO_IPA_UC_QMB_PENDING_TID_ADDR                                                 (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000114)
#define HWIO_IPA_UC_QMB_PENDING_TID_PHYS                                                 (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000114)
#define HWIO_IPA_UC_QMB_PENDING_TID_OFFS                                                 (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000114)
#define HWIO_IPA_UC_QMB_PENDING_TID_RMSK                                                   0x11113f
#define HWIO_IPA_UC_QMB_PENDING_TID_ATTR                                                        0x1
#define HWIO_IPA_UC_QMB_PENDING_TID_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_PENDING_TID_ADDR, HWIO_IPA_UC_QMB_PENDING_TID_RMSK)
#define HWIO_IPA_UC_QMB_PENDING_TID_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_PENDING_TID_ADDR, m)
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_SECURITY_BMSK                                    0x100000
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_SECURITY_SHFT                                        0x14
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_MAX_COMP_BMSK                                     0x10000
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_MAX_COMP_SHFT                                        0x10
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_MAX_OS_BMSK                                        0x1000
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_MAX_OS_SHFT                                           0xc
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_BUS_BMSK                                            0x100
#define HWIO_IPA_UC_QMB_PENDING_TID_ERROR_BUS_SHFT                                              0x8
#define HWIO_IPA_UC_QMB_PENDING_TID_TID_BMSK                                                   0x3f
#define HWIO_IPA_UC_QMB_PENDING_TID_TID_SHFT                                                    0x0

#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_ADDR                                           (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000118)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PHYS                                           (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000118)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_OFFS                                           (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000118)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_RMSK                                               0x113f
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_ATTR                                                  0x1
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_ADDR, HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_RMSK)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_ADDR, m)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_VALID_BMSK                                         0x1000
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_VALID_SHFT                                            0xc
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_ERROR_BMSK                                          0x100
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_ERROR_SHFT                                            0x8
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_TID_BMSK                                             0x3f
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_TID_SHFT                                              0x0

#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_ADDR                                      (IPA_UC_IPA_UC_PER_REG_BASE      + 0x0000011c)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_PHYS                                      (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x0000011c)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_OFFS                                      (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x0000011c)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_RMSK                                          0x113f
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_ATTR                                             0x1
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_ADDR, HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_RMSK)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_ADDR, m)
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_VALID_BMSK                                    0x1000
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_VALID_SHFT                                       0xc
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_ERROR_BMSK                                     0x100
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_ERROR_SHFT                                       0x8
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_TID_BMSK                                        0x3f
#define HWIO_IPA_UC_QMB_COMPLETED_RD_FIFO_PEEK_TID_SHFT                                         0x0

#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_ADDR                                           (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000120)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PHYS                                           (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000120)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_OFFS                                           (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000120)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_RMSK                                               0x113f
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_ATTR                                                  0x1
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_ADDR, HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_RMSK)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_ADDR, m)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_VALID_BMSK                                         0x1000
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_VALID_SHFT                                            0xc
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_ERROR_BMSK                                          0x100
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_ERROR_SHFT                                            0x8
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_TID_BMSK                                             0x3f
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_TID_SHFT                                              0x0

#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_ADDR                                      (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000124)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_PHYS                                      (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000124)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_OFFS                                      (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000124)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_RMSK                                          0x113f
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_ATTR                                             0x1
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_ADDR, HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_RMSK)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_ADDR, m)
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_VALID_BMSK                                    0x1000
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_VALID_SHFT                                       0xc
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_ERROR_BMSK                                     0x100
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_ERROR_SHFT                                       0x8
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_TID_BMSK                                        0x3f
#define HWIO_IPA_UC_QMB_COMPLETED_WR_FIFO_PEEK_TID_SHFT                                         0x0

#define HWIO_IPA_UC_QMB_MISC_ADDR                                                        (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000128)
#define HWIO_IPA_UC_QMB_MISC_PHYS                                                        (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000128)
#define HWIO_IPA_UC_QMB_MISC_OFFS                                                        (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000128)
#define HWIO_IPA_UC_QMB_MISC_RMSK                                                        0xf11333ff
#define HWIO_IPA_UC_QMB_MISC_ATTR                                                               0x3
#define HWIO_IPA_UC_QMB_MISC_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_MISC_ADDR, HWIO_IPA_UC_QMB_MISC_RMSK)
#define HWIO_IPA_UC_QMB_MISC_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_MISC_ADDR, m)
#define HWIO_IPA_UC_QMB_MISC_OUT(v)      \
        out_dword(HWIO_IPA_UC_QMB_MISC_ADDR,v)
#define HWIO_IPA_UC_QMB_MISC_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_QMB_MISC_ADDR,m,v,HWIO_IPA_UC_QMB_MISC_IN)
#define HWIO_IPA_UC_QMB_MISC_QMB_HREADY_BCR_BMSK                                         0x80000000
#define HWIO_IPA_UC_QMB_MISC_QMB_HREADY_BCR_SHFT                                               0x1f
#define HWIO_IPA_UC_QMB_MISC_POSTED_STALL_BMSK                                           0x40000000
#define HWIO_IPA_UC_QMB_MISC_POSTED_STALL_SHFT                                                 0x1e
#define HWIO_IPA_UC_QMB_MISC_IRQ_COAL_BMSK                                               0x20000000
#define HWIO_IPA_UC_QMB_MISC_IRQ_COAL_SHFT                                                     0x1d
#define HWIO_IPA_UC_QMB_MISC_SWAP_BMSK                                                   0x10000000
#define HWIO_IPA_UC_QMB_MISC_SWAP_SHFT                                                         0x1c
#define HWIO_IPA_UC_QMB_MISC_OOOWR_BMSK                                                   0x1000000
#define HWIO_IPA_UC_QMB_MISC_OOOWR_SHFT                                                        0x18
#define HWIO_IPA_UC_QMB_MISC_OOORD_BMSK                                                    0x100000
#define HWIO_IPA_UC_QMB_MISC_OOORD_SHFT                                                        0x14
#define HWIO_IPA_UC_QMB_MISC_WR_PRIORITY_BMSK                                               0x30000
#define HWIO_IPA_UC_QMB_MISC_WR_PRIORITY_SHFT                                                  0x10
#define HWIO_IPA_UC_QMB_MISC_RD_PRIORITY_BMSK                                                0x3000
#define HWIO_IPA_UC_QMB_MISC_RD_PRIORITY_SHFT                                                   0xc
#define HWIO_IPA_UC_QMB_MISC_USER_BMSK                                                        0x3ff
#define HWIO_IPA_UC_QMB_MISC_USER_SHFT                                                          0x0

#define HWIO_IPA_UC_QMB_STATUS_ADDR                                                      (IPA_UC_IPA_UC_PER_REG_BASE      + 0x0000012c)
#define HWIO_IPA_UC_QMB_STATUS_PHYS                                                      (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x0000012c)
#define HWIO_IPA_UC_QMB_STATUS_OFFS                                                      (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x0000012c)
#define HWIO_IPA_UC_QMB_STATUS_RMSK                                                      0x1fff1fff
#define HWIO_IPA_UC_QMB_STATUS_ATTR                                                             0x1
#define HWIO_IPA_UC_QMB_STATUS_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_STATUS_ADDR, HWIO_IPA_UC_QMB_STATUS_RMSK)
#define HWIO_IPA_UC_QMB_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_STATUS_ADDR, m)
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_WR_FIFO_FULL_BMSK                               0x10000000
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_WR_FIFO_FULL_SHFT                                     0x1c
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_WR_CNT_BMSK                                      0xf000000
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_WR_CNT_SHFT                                           0x18
#define HWIO_IPA_UC_QMB_STATUS_OUTSTANDING_WR_CNT_BMSK                                     0xf00000
#define HWIO_IPA_UC_QMB_STATUS_OUTSTANDING_WR_CNT_SHFT                                         0x14
#define HWIO_IPA_UC_QMB_STATUS_MAX_OUTSTANDING_WR_BMSK                                      0xf0000
#define HWIO_IPA_UC_QMB_STATUS_MAX_OUTSTANDING_WR_SHFT                                         0x10
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_RD_FIFO_FULL_BMSK                                   0x1000
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_RD_FIFO_FULL_SHFT                                      0xc
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_RD_CNT_BMSK                                          0xf00
#define HWIO_IPA_UC_QMB_STATUS_COMPLETED_RD_CNT_SHFT                                            0x8
#define HWIO_IPA_UC_QMB_STATUS_OUTSTANDING_RD_CNT_BMSK                                         0xf0
#define HWIO_IPA_UC_QMB_STATUS_OUTSTANDING_RD_CNT_SHFT                                          0x4
#define HWIO_IPA_UC_QMB_STATUS_MAX_OUTSTANDING_RD_BMSK                                          0xf
#define HWIO_IPA_UC_QMB_STATUS_MAX_OUTSTANDING_RD_SHFT                                          0x0

#define HWIO_IPA_UC_QMB_BUS_ATTRIB_ADDR                                                  (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000130)
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_PHYS                                                  (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000130)
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_OFFS                                                  (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000130)
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_RMSK                                                      0x1117
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_ATTR                                                         0x3
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_IN          \
        in_dword_masked(HWIO_IPA_UC_QMB_BUS_ATTRIB_ADDR, HWIO_IPA_UC_QMB_BUS_ATTRIB_RMSK)
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_QMB_BUS_ATTRIB_ADDR, m)
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_OUT(v)      \
        out_dword(HWIO_IPA_UC_QMB_BUS_ATTRIB_ADDR,v)
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_QMB_BUS_ATTRIB_ADDR,m,v,HWIO_IPA_UC_QMB_BUS_ATTRIB_IN)
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_SHARED_BMSK                                               0x1000
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_SHARED_SHFT                                                  0xc
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_INNERSHARED_BMSK                                           0x100
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_INNERSHARED_SHFT                                             0x8
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_NOALLOCATE_BMSK                                             0x10
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_NOALLOCATE_SHFT                                              0x4
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_BMSK                                                 0x7
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_SHFT                                                 0x0
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_STRONGLY_ORDERED_FVAL                                0x0
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_DEVICE_FVAL                                          0x1
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_NON_CACHEABLE_FVAL                                   0x2
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_COPYBACK_WRITEALLOCATE_FVAL                          0x3
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_WRITETHROUGH_NOALLOCATE_FVAL                         0x6
#define HWIO_IPA_UC_QMB_BUS_ATTRIB_MEMTYPE_COPYBACK_NOALLOCATE_FVAL                             0x7

#define HWIO_IPA_UC_MBOX_INT_STTS_n_ADDR(n)                                              (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000200 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_STTS_n_PHYS(n)                                              (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000200 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_STTS_n_OFFS(n)                                              (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000200 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_STTS_n_RMSK                                                     0xffff
#define HWIO_IPA_UC_MBOX_INT_STTS_n_MAXn                                                          7
#define HWIO_IPA_UC_MBOX_INT_STTS_n_ATTR                                                        0x1
#define HWIO_IPA_UC_MBOX_INT_STTS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_UC_MBOX_INT_STTS_n_ADDR(n), HWIO_IPA_UC_MBOX_INT_STTS_n_RMSK)
#define HWIO_IPA_UC_MBOX_INT_STTS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_UC_MBOX_INT_STTS_n_ADDR(n), mask)
#define HWIO_IPA_UC_MBOX_INT_STTS_n_IRQ_STATUS_BMSK                                          0xffff
#define HWIO_IPA_UC_MBOX_INT_STTS_n_IRQ_STATUS_SHFT                                             0x0

#define HWIO_IPA_UC_MBOX_INT_EN_n_ADDR(n)                                                (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000204 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_EN_n_PHYS(n)                                                (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000204 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_EN_n_OFFS(n)                                                (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000204 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_EN_n_RMSK                                                       0xffff
#define HWIO_IPA_UC_MBOX_INT_EN_n_MAXn                                                            7
#define HWIO_IPA_UC_MBOX_INT_EN_n_ATTR                                                          0x3
#define HWIO_IPA_UC_MBOX_INT_EN_n_INI(n)        \
        in_dword_masked(HWIO_IPA_UC_MBOX_INT_EN_n_ADDR(n), HWIO_IPA_UC_MBOX_INT_EN_n_RMSK)
#define HWIO_IPA_UC_MBOX_INT_EN_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_UC_MBOX_INT_EN_n_ADDR(n), mask)
#define HWIO_IPA_UC_MBOX_INT_EN_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_UC_MBOX_INT_EN_n_ADDR(n),val)
#define HWIO_IPA_UC_MBOX_INT_EN_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_UC_MBOX_INT_EN_n_ADDR(n),mask,val,HWIO_IPA_UC_MBOX_INT_EN_n_INI(n))
#define HWIO_IPA_UC_MBOX_INT_EN_n_IRQ_EN_BMSK                                                0xffff
#define HWIO_IPA_UC_MBOX_INT_EN_n_IRQ_EN_SHFT                                                   0x0

#define HWIO_IPA_UC_MBOX_INT_CLR_n_ADDR(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000208 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_CLR_n_PHYS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000208 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_CLR_n_OFFS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000208 + 0x10 * (n))
#define HWIO_IPA_UC_MBOX_INT_CLR_n_RMSK                                                      0xffff
#define HWIO_IPA_UC_MBOX_INT_CLR_n_MAXn                                                           7
#define HWIO_IPA_UC_MBOX_INT_CLR_n_ATTR                                                         0x0
#define HWIO_IPA_UC_MBOX_INT_CLR_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_UC_MBOX_INT_CLR_n_ADDR(n),val)
#define HWIO_IPA_UC_MBOX_INT_CLR_n_IRQ_CLR_BMSK                                              0xffff
#define HWIO_IPA_UC_MBOX_INT_CLR_n_IRQ_CLR_SHFT                                                 0x0

#define HWIO_IPA_UC_IPA_INT_STTS_n_ADDR(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000300 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_STTS_n_PHYS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000300 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_STTS_n_OFFS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000300 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_STTS_n_RMSK                                                         0xf
#define HWIO_IPA_UC_IPA_INT_STTS_n_MAXn                                                           3
#define HWIO_IPA_UC_IPA_INT_STTS_n_ATTR                                                         0x1
#define HWIO_IPA_UC_IPA_INT_STTS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_UC_IPA_INT_STTS_n_ADDR(n), HWIO_IPA_UC_IPA_INT_STTS_n_RMSK)
#define HWIO_IPA_UC_IPA_INT_STTS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_UC_IPA_INT_STTS_n_ADDR(n), mask)
#define HWIO_IPA_UC_IPA_INT_STTS_n_IRQ_STATUS_BMSK                                              0xf
#define HWIO_IPA_UC_IPA_INT_STTS_n_IRQ_STATUS_SHFT                                              0x0

#define HWIO_IPA_UC_IPA_INT_EN_n_ADDR(n)                                                 (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000304 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_EN_n_PHYS(n)                                                 (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000304 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_EN_n_OFFS(n)                                                 (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000304 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_EN_n_RMSK                                                           0xf
#define HWIO_IPA_UC_IPA_INT_EN_n_MAXn                                                             3
#define HWIO_IPA_UC_IPA_INT_EN_n_ATTR                                                           0x3
#define HWIO_IPA_UC_IPA_INT_EN_n_INI(n)        \
        in_dword_masked(HWIO_IPA_UC_IPA_INT_EN_n_ADDR(n), HWIO_IPA_UC_IPA_INT_EN_n_RMSK)
#define HWIO_IPA_UC_IPA_INT_EN_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_UC_IPA_INT_EN_n_ADDR(n), mask)
#define HWIO_IPA_UC_IPA_INT_EN_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_UC_IPA_INT_EN_n_ADDR(n),val)
#define HWIO_IPA_UC_IPA_INT_EN_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_UC_IPA_INT_EN_n_ADDR(n),mask,val,HWIO_IPA_UC_IPA_INT_EN_n_INI(n))
#define HWIO_IPA_UC_IPA_INT_EN_n_IRQ_EN_BMSK                                                    0xf
#define HWIO_IPA_UC_IPA_INT_EN_n_IRQ_EN_SHFT                                                    0x0

#define HWIO_IPA_UC_IPA_INT_CLR_n_ADDR(n)                                                (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000308 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_CLR_n_PHYS(n)                                                (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000308 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_CLR_n_OFFS(n)                                                (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000308 + 0x10 * (n))
#define HWIO_IPA_UC_IPA_INT_CLR_n_RMSK                                                          0xf
#define HWIO_IPA_UC_IPA_INT_CLR_n_MAXn                                                            3
#define HWIO_IPA_UC_IPA_INT_CLR_n_ATTR                                                          0x0
#define HWIO_IPA_UC_IPA_INT_CLR_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_UC_IPA_INT_CLR_n_ADDR(n),val)
#define HWIO_IPA_UC_IPA_INT_CLR_n_IRQ_CLR_BMSK                                                  0xf
#define HWIO_IPA_UC_IPA_INT_CLR_n_IRQ_CLR_SHFT                                                  0x0

#define HWIO_IPA_UC_HWEV_INT_STTS_ADDR                                                   (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000400)
#define HWIO_IPA_UC_HWEV_INT_STTS_PHYS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000400)
#define HWIO_IPA_UC_HWEV_INT_STTS_OFFS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000400)
#define HWIO_IPA_UC_HWEV_INT_STTS_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_HWEV_INT_STTS_ATTR                                                          0x1
#define HWIO_IPA_UC_HWEV_INT_STTS_IN          \
        in_dword_masked(HWIO_IPA_UC_HWEV_INT_STTS_ADDR, HWIO_IPA_UC_HWEV_INT_STTS_RMSK)
#define HWIO_IPA_UC_HWEV_INT_STTS_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_HWEV_INT_STTS_ADDR, m)
#define HWIO_IPA_UC_HWEV_INT_STTS_IRQ_STATUS_BMSK                                        0xffffffff
#define HWIO_IPA_UC_HWEV_INT_STTS_IRQ_STATUS_SHFT                                               0x0

#define HWIO_IPA_UC_HWEV_INT_EN_ADDR                                                     (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000404)
#define HWIO_IPA_UC_HWEV_INT_EN_PHYS                                                     (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000404)
#define HWIO_IPA_UC_HWEV_INT_EN_OFFS                                                     (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000404)
#define HWIO_IPA_UC_HWEV_INT_EN_RMSK                                                     0xffffffff
#define HWIO_IPA_UC_HWEV_INT_EN_ATTR                                                            0x3
#define HWIO_IPA_UC_HWEV_INT_EN_IN          \
        in_dword_masked(HWIO_IPA_UC_HWEV_INT_EN_ADDR, HWIO_IPA_UC_HWEV_INT_EN_RMSK)
#define HWIO_IPA_UC_HWEV_INT_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_HWEV_INT_EN_ADDR, m)
#define HWIO_IPA_UC_HWEV_INT_EN_OUT(v)      \
        out_dword(HWIO_IPA_UC_HWEV_INT_EN_ADDR,v)
#define HWIO_IPA_UC_HWEV_INT_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_HWEV_INT_EN_ADDR,m,v,HWIO_IPA_UC_HWEV_INT_EN_IN)
#define HWIO_IPA_UC_HWEV_INT_EN_IRQ_EN_BMSK                                              0xffffffff
#define HWIO_IPA_UC_HWEV_INT_EN_IRQ_EN_SHFT                                                     0x0

#define HWIO_IPA_UC_HWEV_INT_CLR_ADDR                                                    (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000408)
#define HWIO_IPA_UC_HWEV_INT_CLR_PHYS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000408)
#define HWIO_IPA_UC_HWEV_INT_CLR_OFFS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000408)
#define HWIO_IPA_UC_HWEV_INT_CLR_RMSK                                                    0xffffffff
#define HWIO_IPA_UC_HWEV_INT_CLR_ATTR                                                           0x0
#define HWIO_IPA_UC_HWEV_INT_CLR_OUT(v)      \
        out_dword(HWIO_IPA_UC_HWEV_INT_CLR_ADDR,v)
#define HWIO_IPA_UC_HWEV_INT_CLR_IRQ_CLR_BMSK                                            0xffffffff
#define HWIO_IPA_UC_HWEV_INT_CLR_IRQ_CLR_SHFT                                                   0x0

#define HWIO_IPA_UC_SWEV_INT_STTS_ADDR                                                   (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000410)
#define HWIO_IPA_UC_SWEV_INT_STTS_PHYS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000410)
#define HWIO_IPA_UC_SWEV_INT_STTS_OFFS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000410)
#define HWIO_IPA_UC_SWEV_INT_STTS_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_SWEV_INT_STTS_ATTR                                                          0x1
#define HWIO_IPA_UC_SWEV_INT_STTS_IN          \
        in_dword_masked(HWIO_IPA_UC_SWEV_INT_STTS_ADDR, HWIO_IPA_UC_SWEV_INT_STTS_RMSK)
#define HWIO_IPA_UC_SWEV_INT_STTS_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_SWEV_INT_STTS_ADDR, m)
#define HWIO_IPA_UC_SWEV_INT_STTS_IRQ_STATUS_BMSK                                        0xffffffff
#define HWIO_IPA_UC_SWEV_INT_STTS_IRQ_STATUS_SHFT                                               0x0

#define HWIO_IPA_UC_SWEV_INT_EN_ADDR                                                     (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000414)
#define HWIO_IPA_UC_SWEV_INT_EN_PHYS                                                     (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000414)
#define HWIO_IPA_UC_SWEV_INT_EN_OFFS                                                     (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000414)
#define HWIO_IPA_UC_SWEV_INT_EN_RMSK                                                     0xffffffff
#define HWIO_IPA_UC_SWEV_INT_EN_ATTR                                                            0x3
#define HWIO_IPA_UC_SWEV_INT_EN_IN          \
        in_dword_masked(HWIO_IPA_UC_SWEV_INT_EN_ADDR, HWIO_IPA_UC_SWEV_INT_EN_RMSK)
#define HWIO_IPA_UC_SWEV_INT_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_SWEV_INT_EN_ADDR, m)
#define HWIO_IPA_UC_SWEV_INT_EN_OUT(v)      \
        out_dword(HWIO_IPA_UC_SWEV_INT_EN_ADDR,v)
#define HWIO_IPA_UC_SWEV_INT_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_SWEV_INT_EN_ADDR,m,v,HWIO_IPA_UC_SWEV_INT_EN_IN)
#define HWIO_IPA_UC_SWEV_INT_EN_IRQ_EN_BMSK                                              0xffffffff
#define HWIO_IPA_UC_SWEV_INT_EN_IRQ_EN_SHFT                                                     0x0

#define HWIO_IPA_UC_SWEV_INT_CLR_ADDR                                                    (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000418)
#define HWIO_IPA_UC_SWEV_INT_CLR_PHYS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000418)
#define HWIO_IPA_UC_SWEV_INT_CLR_OFFS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000418)
#define HWIO_IPA_UC_SWEV_INT_CLR_RMSK                                                    0xffffffff
#define HWIO_IPA_UC_SWEV_INT_CLR_ATTR                                                           0x0
#define HWIO_IPA_UC_SWEV_INT_CLR_OUT(v)      \
        out_dword(HWIO_IPA_UC_SWEV_INT_CLR_ADDR,v)
#define HWIO_IPA_UC_SWEV_INT_CLR_IRQ_CLR_BMSK                                            0xffffffff
#define HWIO_IPA_UC_SWEV_INT_CLR_IRQ_CLR_SHFT                                                   0x0

#define HWIO_IPA_UC_VUIC_INT_STTS_ADDR                                                   (IPA_UC_IPA_UC_PER_REG_BASE      + 0x0000041c)
#define HWIO_IPA_UC_VUIC_INT_STTS_PHYS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x0000041c)
#define HWIO_IPA_UC_VUIC_INT_STTS_OFFS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x0000041c)
#define HWIO_IPA_UC_VUIC_INT_STTS_RMSK                                                          0x1
#define HWIO_IPA_UC_VUIC_INT_STTS_ATTR                                                          0x1
#define HWIO_IPA_UC_VUIC_INT_STTS_IN          \
        in_dword_masked(HWIO_IPA_UC_VUIC_INT_STTS_ADDR, HWIO_IPA_UC_VUIC_INT_STTS_RMSK)
#define HWIO_IPA_UC_VUIC_INT_STTS_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_VUIC_INT_STTS_ADDR, m)
#define HWIO_IPA_UC_VUIC_INT_STTS_IRQ_STATUS_BMSK                                               0x1
#define HWIO_IPA_UC_VUIC_INT_STTS_IRQ_STATUS_SHFT                                               0x0

#define HWIO_IPA_UC_VUIC_INT_CLR_ADDR                                                    (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000420)
#define HWIO_IPA_UC_VUIC_INT_CLR_PHYS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000420)
#define HWIO_IPA_UC_VUIC_INT_CLR_OFFS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000420)
#define HWIO_IPA_UC_VUIC_INT_CLR_RMSK                                                           0x1
#define HWIO_IPA_UC_VUIC_INT_CLR_ATTR                                                           0x0
#define HWIO_IPA_UC_VUIC_INT_CLR_OUT(v)      \
        out_dword(HWIO_IPA_UC_VUIC_INT_CLR_ADDR,v)
#define HWIO_IPA_UC_VUIC_INT_CLR_IRQ_CLR_BMSK                                                   0x1
#define HWIO_IPA_UC_VUIC_INT_CLR_IRQ_CLR_SHFT                                                   0x0

#define HWIO_IPA_UC_TIMER_CTRL_n_ADDR(n)                                                 (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000500 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_CTRL_n_PHYS(n)                                                 (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000500 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_CTRL_n_OFFS(n)                                                 (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000500 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_CTRL_n_RMSK                                                     0x17fffff
#define HWIO_IPA_UC_TIMER_CTRL_n_MAXn                                                             4
#define HWIO_IPA_UC_TIMER_CTRL_n_ATTR                                                           0x3
#define HWIO_IPA_UC_TIMER_CTRL_n_INI(n)        \
        in_dword_masked(HWIO_IPA_UC_TIMER_CTRL_n_ADDR(n), HWIO_IPA_UC_TIMER_CTRL_n_RMSK)
#define HWIO_IPA_UC_TIMER_CTRL_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_UC_TIMER_CTRL_n_ADDR(n), mask)
#define HWIO_IPA_UC_TIMER_CTRL_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_UC_TIMER_CTRL_n_ADDR(n),val)
#define HWIO_IPA_UC_TIMER_CTRL_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_UC_TIMER_CTRL_n_ADDR(n),mask,val,HWIO_IPA_UC_TIMER_CTRL_n_INI(n))
#define HWIO_IPA_UC_TIMER_CTRL_n_RETRIG_BMSK                                              0x1000000
#define HWIO_IPA_UC_TIMER_CTRL_n_RETRIG_SHFT                                                   0x18
#define HWIO_IPA_UC_TIMER_CTRL_n_RETRIG_ONE_SHOT_FVAL                                           0x0
#define HWIO_IPA_UC_TIMER_CTRL_n_RETRIG_RETRIG_FVAL                                             0x1
#define HWIO_IPA_UC_TIMER_CTRL_n_EVENT_SEL_BMSK                                            0x7f0000
#define HWIO_IPA_UC_TIMER_CTRL_n_EVENT_SEL_SHFT                                                0x10
#define HWIO_IPA_UC_TIMER_CTRL_n_COUNT_BMSK                                                  0xffff
#define HWIO_IPA_UC_TIMER_CTRL_n_COUNT_SHFT                                                     0x0

#define HWIO_IPA_UC_TIMER_CTRL_R_n_ADDR(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000504 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_CTRL_R_n_PHYS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000504 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_CTRL_R_n_OFFS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000504 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_CTRL_R_n_RMSK                                                  0x317fffff
#define HWIO_IPA_UC_TIMER_CTRL_R_n_MAXn                                                           4
#define HWIO_IPA_UC_TIMER_CTRL_R_n_ATTR                                                         0x1
#define HWIO_IPA_UC_TIMER_CTRL_R_n_INI(n)        \
        in_dword_masked(HWIO_IPA_UC_TIMER_CTRL_R_n_ADDR(n), HWIO_IPA_UC_TIMER_CTRL_R_n_RMSK)
#define HWIO_IPA_UC_TIMER_CTRL_R_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_UC_TIMER_CTRL_R_n_ADDR(n), mask)
#define HWIO_IPA_UC_TIMER_CTRL_R_n_EVENT_UNSTABLE_BMSK                                   0x20000000
#define HWIO_IPA_UC_TIMER_CTRL_R_n_EVENT_UNSTABLE_SHFT                                         0x1d
#define HWIO_IPA_UC_TIMER_CTRL_R_n_COUNT_UNSTABLE_BMSK                                   0x10000000
#define HWIO_IPA_UC_TIMER_CTRL_R_n_COUNT_UNSTABLE_SHFT                                         0x1c
#define HWIO_IPA_UC_TIMER_CTRL_R_n_RETRIG_BMSK                                            0x1000000
#define HWIO_IPA_UC_TIMER_CTRL_R_n_RETRIG_SHFT                                                 0x18
#define HWIO_IPA_UC_TIMER_CTRL_R_n_RETRIG_ONE_SHOT_FVAL                                         0x0
#define HWIO_IPA_UC_TIMER_CTRL_R_n_RETRIG_RETRIG_FVAL                                           0x1
#define HWIO_IPA_UC_TIMER_CTRL_R_n_EVENT_SEL_BMSK                                          0x7f0000
#define HWIO_IPA_UC_TIMER_CTRL_R_n_EVENT_SEL_SHFT                                              0x10
#define HWIO_IPA_UC_TIMER_CTRL_R_n_COUNT_BMSK                                                0xffff
#define HWIO_IPA_UC_TIMER_CTRL_R_n_COUNT_SHFT                                                   0x0

#define HWIO_IPA_UC_TIMER_STATUS_n_ADDR(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000508 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_STATUS_n_PHYS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000508 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_STATUS_n_OFFS(n)                                               (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000508 + 0x10 * (n))
#define HWIO_IPA_UC_TIMER_STATUS_n_RMSK                                                   0x100ffff
#define HWIO_IPA_UC_TIMER_STATUS_n_MAXn                                                           4
#define HWIO_IPA_UC_TIMER_STATUS_n_ATTR                                                         0x1
#define HWIO_IPA_UC_TIMER_STATUS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_UC_TIMER_STATUS_n_ADDR(n), HWIO_IPA_UC_TIMER_STATUS_n_RMSK)
#define HWIO_IPA_UC_TIMER_STATUS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_UC_TIMER_STATUS_n_ADDR(n), mask)
#define HWIO_IPA_UC_TIMER_STATUS_n_ACTIVE_BMSK                                            0x1000000
#define HWIO_IPA_UC_TIMER_STATUS_n_ACTIVE_SHFT                                                 0x18
#define HWIO_IPA_UC_TIMER_STATUS_n_COUNT_BMSK                                                0xffff
#define HWIO_IPA_UC_TIMER_STATUS_n_COUNT_SHFT                                                   0x0

#define HWIO_IPA_UC_EVENTS_ADDR                                                          (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000600)
#define HWIO_IPA_UC_EVENTS_PHYS                                                          (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000600)
#define HWIO_IPA_UC_EVENTS_OFFS                                                          (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000600)
#define HWIO_IPA_UC_EVENTS_RMSK                                                          0xffffffff
#define HWIO_IPA_UC_EVENTS_ATTR                                                                 0x2
#define HWIO_IPA_UC_EVENTS_OUT(v)      \
        out_dword(HWIO_IPA_UC_EVENTS_ADDR,v)
#define HWIO_IPA_UC_EVENTS_EVENTS_BMSK                                                   0xffffffff
#define HWIO_IPA_UC_EVENTS_EVENTS_SHFT                                                          0x0

#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_ADDR                                      (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000710)
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_PHYS                                      (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000710)
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_OFFS                                      (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000710)
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_RMSK                                             0x3
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_ATTR                                             0x3
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_IN          \
        in_dword_masked(HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_ADDR, HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_RMSK)
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_ADDR, m)
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_OUT(v)      \
        out_dword(HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_ADDR,v)
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_ADDR,m,v,HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_IN)
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_DIRECT_ADDR_TRANSLATE_BMSK                       0x2
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_DIRECT_ADDR_TRANSLATE_SHFT                       0x1
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_QMB_ADDR_TRANSLATE_BMSK                          0x1
#define HWIO_IPA_UC_VUIC_BUS_ADDR_TRANSLATE_EN_QMB_ADDR_TRANSLATE_SHFT                          0x0

#define HWIO_IPA_UC_SYS_ADDR_MSB_ADDR                                                    (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000714)
#define HWIO_IPA_UC_SYS_ADDR_MSB_PHYS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000714)
#define HWIO_IPA_UC_SYS_ADDR_MSB_OFFS                                                    (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000714)
#define HWIO_IPA_UC_SYS_ADDR_MSB_RMSK                                                    0xffffffff
#define HWIO_IPA_UC_SYS_ADDR_MSB_ATTR                                                           0x3
#define HWIO_IPA_UC_SYS_ADDR_MSB_IN          \
        in_dword_masked(HWIO_IPA_UC_SYS_ADDR_MSB_ADDR, HWIO_IPA_UC_SYS_ADDR_MSB_RMSK)
#define HWIO_IPA_UC_SYS_ADDR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_SYS_ADDR_MSB_ADDR, m)
#define HWIO_IPA_UC_SYS_ADDR_MSB_OUT(v)      \
        out_dword(HWIO_IPA_UC_SYS_ADDR_MSB_ADDR,v)
#define HWIO_IPA_UC_SYS_ADDR_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_SYS_ADDR_MSB_ADDR,m,v,HWIO_IPA_UC_SYS_ADDR_MSB_IN)
#define HWIO_IPA_UC_SYS_ADDR_MSB_SYS_ADDR_MSB_BMSK                                       0xffffffff
#define HWIO_IPA_UC_SYS_ADDR_MSB_SYS_ADDR_MSB_SHFT                                              0x0

#define HWIO_IPA_UC_PC_RESTORE_WR_ADDR                                                   (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00000718)
#define HWIO_IPA_UC_PC_RESTORE_WR_PHYS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00000718)
#define HWIO_IPA_UC_PC_RESTORE_WR_OFFS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00000718)
#define HWIO_IPA_UC_PC_RESTORE_WR_RMSK                                                          0xf
#define HWIO_IPA_UC_PC_RESTORE_WR_ATTR                                                          0x2
#define HWIO_IPA_UC_PC_RESTORE_WR_OUT(v)      \
        out_dword(HWIO_IPA_UC_PC_RESTORE_WR_ADDR,v)
#define HWIO_IPA_UC_PC_RESTORE_WR_CLEAR_IPA_RESTORE_ACK_BMSK                                    0x8
#define HWIO_IPA_UC_PC_RESTORE_WR_CLEAR_IPA_RESTORE_ACK_SHFT                                    0x3
#define HWIO_IPA_UC_PC_RESTORE_WR_SET_IPA_RESTORE_ACK_BMSK                                      0x4
#define HWIO_IPA_UC_PC_RESTORE_WR_SET_IPA_RESTORE_ACK_SHFT                                      0x2
#define HWIO_IPA_UC_PC_RESTORE_WR_CLEAR_IPA_PC_ACK_BMSK                                         0x2
#define HWIO_IPA_UC_PC_RESTORE_WR_CLEAR_IPA_PC_ACK_SHFT                                         0x1
#define HWIO_IPA_UC_PC_RESTORE_WR_SET_IPA_PC_ACK_BMSK                                           0x1
#define HWIO_IPA_UC_PC_RESTORE_WR_SET_IPA_PC_ACK_SHFT                                           0x0

#define HWIO_IPA_UC_PC_RESTORE_RD_ADDR                                                   (IPA_UC_IPA_UC_PER_REG_BASE      + 0x0000071c)
#define HWIO_IPA_UC_PC_RESTORE_RD_PHYS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x0000071c)
#define HWIO_IPA_UC_PC_RESTORE_RD_OFFS                                                   (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x0000071c)
#define HWIO_IPA_UC_PC_RESTORE_RD_RMSK                                                          0xf
#define HWIO_IPA_UC_PC_RESTORE_RD_ATTR                                                          0x1
#define HWIO_IPA_UC_PC_RESTORE_RD_IN          \
        in_dword_masked(HWIO_IPA_UC_PC_RESTORE_RD_ADDR, HWIO_IPA_UC_PC_RESTORE_RD_RMSK)
#define HWIO_IPA_UC_PC_RESTORE_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_PC_RESTORE_RD_ADDR, m)
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_RESTORE_ACK_BMSK                                          0x8
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_RESTORE_ACK_SHFT                                          0x3
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_RESTORE_REQ_BMSK                                          0x4
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_RESTORE_REQ_SHFT                                          0x2
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_PC_ACK_BMSK                                               0x2
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_PC_ACK_SHFT                                               0x1
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_PC_REQ_BMSK                                               0x1
#define HWIO_IPA_UC_PC_RESTORE_RD_IPA_PC_REQ_SHFT                                               0x0

#define HWIO_IPA_UC_SPARE_ADDR                                                           (IPA_UC_IPA_UC_PER_REG_BASE      + 0x00001ffc)
#define HWIO_IPA_UC_SPARE_PHYS                                                           (IPA_UC_IPA_UC_PER_REG_BASE_PHYS + 0x00001ffc)
#define HWIO_IPA_UC_SPARE_OFFS                                                           (IPA_UC_IPA_UC_PER_REG_BASE_OFFS + 0x00001ffc)
#define HWIO_IPA_UC_SPARE_RMSK                                                           0xffffffff
#define HWIO_IPA_UC_SPARE_ATTR                                                                  0x3
#define HWIO_IPA_UC_SPARE_IN          \
        in_dword_masked(HWIO_IPA_UC_SPARE_ADDR, HWIO_IPA_UC_SPARE_RMSK)
#define HWIO_IPA_UC_SPARE_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_SPARE_ADDR, m)
#define HWIO_IPA_UC_SPARE_OUT(v)      \
        out_dword(HWIO_IPA_UC_SPARE_ADDR,v)
#define HWIO_IPA_UC_SPARE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_SPARE_ADDR,m,v,HWIO_IPA_UC_SPARE_IN)
#define HWIO_IPA_UC_SPARE_SPARE_BMSK                                                     0xffffffff
#define HWIO_IPA_UC_SPARE_SPARE_SHFT                                                            0x0

/*----------------------------------------------------------------------------
 * MODULE: IPA_UC_IPA_UC_MBOX
 *--------------------------------------------------------------------------*/

#define IPA_UC_IPA_UC_MBOX_REG_BASE                      (IPA_IPA_WRAPPER_BASE      + 0x00072000)
#define IPA_UC_IPA_UC_MBOX_REG_BASE_PHYS                 (IPA_IPA_WRAPPER_BASE_PHYS + 0x00072000)
#define IPA_UC_IPA_UC_MBOX_REG_BASE_OFFS                 0x00072000

#define HWIO_IPA_UC_MAILBOX_m_n_ADDR(m,n)                (IPA_UC_IPA_UC_MBOX_REG_BASE      + 0x00000000 + 0x80 * (m) + 0x4 * (n))
#define HWIO_IPA_UC_MAILBOX_m_n_PHYS(m,n)                (IPA_UC_IPA_UC_MBOX_REG_BASE_PHYS + 0x00000000 + 0x80 * (m) + 0x4 * (n))
#define HWIO_IPA_UC_MAILBOX_m_n_OFFS(m,n)                (IPA_UC_IPA_UC_MBOX_REG_BASE_OFFS + 0x00000000 + 0x80 * (m) + 0x4 * (n))
#define HWIO_IPA_UC_MAILBOX_m_n_RMSK                     0xffffffff
#define HWIO_IPA_UC_MAILBOX_m_n_MAXm                              3
#define HWIO_IPA_UC_MAILBOX_m_n_MAXn                             31
#define HWIO_IPA_UC_MAILBOX_m_n_ATTR                            0x3
#define HWIO_IPA_UC_MAILBOX_m_n_INI2(m,n)        \
        in_dword_masked(HWIO_IPA_UC_MAILBOX_m_n_ADDR(m,n), HWIO_IPA_UC_MAILBOX_m_n_RMSK)
#define HWIO_IPA_UC_MAILBOX_m_n_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_IPA_UC_MAILBOX_m_n_ADDR(m,n), mask)
#define HWIO_IPA_UC_MAILBOX_m_n_OUTI2(m,n,val)    \
        out_dword(HWIO_IPA_UC_MAILBOX_m_n_ADDR(m,n),val)
#define HWIO_IPA_UC_MAILBOX_m_n_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_UC_MAILBOX_m_n_ADDR(m,n),mask,val,HWIO_IPA_UC_MAILBOX_m_n_INI2(m,n))
#define HWIO_IPA_UC_MAILBOX_m_n_DATA_BMSK                0xffffffff
#define HWIO_IPA_UC_MAILBOX_m_n_DATA_SHFT                       0x0

/*----------------------------------------------------------------------------
 * MODULE: IPA_RAM
 *--------------------------------------------------------------------------*/

#define IPA_RAM_REG_BASE                                               (IPA_IPA_WRAPPER_BASE      + 0x00047000)
#define IPA_RAM_REG_BASE_PHYS                                          (IPA_IPA_WRAPPER_BASE_PHYS + 0x00047000)
#define IPA_RAM_REG_BASE_OFFS                                          0x00047000

#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_ADDR(n)                          (IPA_RAM_REG_BASE      + 0x00000000 + 0x4 * (n))
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_PHYS(n)                          (IPA_RAM_REG_BASE_PHYS + 0x00000000 + 0x4 * (n))
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_OFFS(n)                          (IPA_RAM_REG_BASE_OFFS + 0x00000000 + 0x4 * (n))
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_RMSK                             0xffffffff
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_MAXn                                   8191
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_ATTR                                    0x3
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SRAM_DIRECT_ACCESS_n_ADDR(n), HWIO_IPA_SRAM_DIRECT_ACCESS_n_RMSK)
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SRAM_DIRECT_ACCESS_n_ADDR(n), mask)
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_SRAM_DIRECT_ACCESS_n_ADDR(n),val)
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_SRAM_DIRECT_ACCESS_n_ADDR(n),mask,val,HWIO_IPA_SRAM_DIRECT_ACCESS_n_INI(n))
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_DATA_WORD_BMSK                   0xffffffff
#define HWIO_IPA_SRAM_DIRECT_ACCESS_n_DATA_WORD_SHFT                          0x0

#define HWIO_IPA_RAM_HW_FIRST_ADDR                                     (IPA_RAM_REG_BASE      + 0x00003000)
#define HWIO_IPA_RAM_HW_FIRST_PHYS                                     (IPA_RAM_REG_BASE_PHYS + 0x00003000)
#define HWIO_IPA_RAM_HW_FIRST_OFFS                                     (IPA_RAM_REG_BASE_OFFS + 0x00003000)
#define HWIO_IPA_RAM_HW_FIRST_RMSK                                     0xffffffff
#define HWIO_IPA_RAM_HW_FIRST_ATTR                                            0x3
#define HWIO_IPA_RAM_HW_FIRST_IN          \
        in_dword_masked(HWIO_IPA_RAM_HW_FIRST_ADDR, HWIO_IPA_RAM_HW_FIRST_RMSK)
#define HWIO_IPA_RAM_HW_FIRST_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_HW_FIRST_ADDR, m)
#define HWIO_IPA_RAM_HW_FIRST_OUT(v)      \
        out_dword(HWIO_IPA_RAM_HW_FIRST_ADDR,v)
#define HWIO_IPA_RAM_HW_FIRST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_HW_FIRST_ADDR,m,v,HWIO_IPA_RAM_HW_FIRST_IN)
#define HWIO_IPA_RAM_HW_FIRST_DATA_WORD_BMSK                           0xffffffff
#define HWIO_IPA_RAM_HW_FIRST_DATA_WORD_SHFT                                  0x0

#define HWIO_IPA_RAM_HW_LAST_ADDR                                      (IPA_RAM_REG_BASE      + 0x00004c54)
#define HWIO_IPA_RAM_HW_LAST_PHYS                                      (IPA_RAM_REG_BASE_PHYS + 0x00004c54)
#define HWIO_IPA_RAM_HW_LAST_OFFS                                      (IPA_RAM_REG_BASE_OFFS + 0x00004c54)
#define HWIO_IPA_RAM_HW_LAST_RMSK                                      0xffffffff
#define HWIO_IPA_RAM_HW_LAST_ATTR                                             0x3
#define HWIO_IPA_RAM_HW_LAST_IN          \
        in_dword_masked(HWIO_IPA_RAM_HW_LAST_ADDR, HWIO_IPA_RAM_HW_LAST_RMSK)
#define HWIO_IPA_RAM_HW_LAST_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_HW_LAST_ADDR, m)
#define HWIO_IPA_RAM_HW_LAST_OUT(v)      \
        out_dword(HWIO_IPA_RAM_HW_LAST_ADDR,v)
#define HWIO_IPA_RAM_HW_LAST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_HW_LAST_ADDR,m,v,HWIO_IPA_RAM_HW_LAST_IN)
#define HWIO_IPA_RAM_HW_LAST_DATA_WORD_BMSK                            0xffffffff
#define HWIO_IPA_RAM_HW_LAST_DATA_WORD_SHFT                                   0x0

#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_ADDR                          (IPA_RAM_REG_BASE      + 0x00003c38)
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_PHYS                          (IPA_RAM_REG_BASE_PHYS + 0x00003c38)
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_OFFS                          (IPA_RAM_REG_BASE_OFFS + 0x00003c38)
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_RMSK                          0xffffffff
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_ATTR                                 0x3
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_IN          \
        in_dword_masked(HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_ADDR, HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_RMSK)
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_ADDR, m)
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_OUT(v)      \
        out_dword(HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_ADDR,v)
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_ADDR,m,v,HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_IN)
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_DATA_WORD_BMSK                0xffffffff
#define HWIO_IPA_RAM_SNIFFER_BASE_OFFSET_DATA_WORD_SHFT                       0x0

#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_ADDR                          (IPA_RAM_REG_BASE      + 0x00003e38)
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_PHYS                          (IPA_RAM_REG_BASE_PHYS + 0x00003e38)
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_OFFS                          (IPA_RAM_REG_BASE_OFFS + 0x00003e38)
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_RMSK                          0xffffffff
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_ATTR                                 0x3
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_IN          \
        in_dword_masked(HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_ADDR, HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_RMSK)
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_ADDR, m)
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_ADDR,v)
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_ADDR,m,v,HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_IN)
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_DATA_WORD_BMSK                0xffffffff
#define HWIO_IPA_RAM_FRAG_FRST_BASE_ADDR_DATA_WORD_SHFT                       0x0

#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_ADDR                          (IPA_RAM_REG_BASE      + 0x00003fb8)
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_PHYS                          (IPA_RAM_REG_BASE_PHYS + 0x00003fb8)
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_OFFS                          (IPA_RAM_REG_BASE_OFFS + 0x00003fb8)
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_RMSK                          0xffffffff
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_ATTR                                 0x3
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_IN          \
        in_dword_masked(HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_ADDR, HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_RMSK)
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_ADDR, m)
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_ADDR,v)
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_ADDR,m,v,HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_IN)
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_DATA_WORD_BMSK                0xffffffff
#define HWIO_IPA_RAM_FRAG_SCND_BASE_ADDR_DATA_WORD_SHFT                       0x0

#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_ADDR                            (IPA_RAM_REG_BASE      + 0x00003fb8)
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_PHYS                            (IPA_RAM_REG_BASE_PHYS + 0x00003fb8)
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_OFFS                            (IPA_RAM_REG_BASE_OFFS + 0x00003fb8)
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_RMSK                            0xffffffff
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_ATTR                                   0x3
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_IN          \
        in_dword_masked(HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_ADDR, HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_RMSK)
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_ADDR, m)
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_ADDR,v)
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_ADDR,m,v,HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_IN)
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_DATA_WORD_BMSK                  0xffffffff
#define HWIO_IPA_RAM_GSI_TLV_BASE_ADDR_DATA_WORD_SHFT                         0x0

#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_ADDR                              (IPA_RAM_REG_BASE      + 0x00013000)
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_PHYS                              (IPA_RAM_REG_BASE_PHYS + 0x00013000)
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_OFFS                              (IPA_RAM_REG_BASE_OFFS + 0x00013000)
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_RMSK                              0xffffffff
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_ATTR                                     0x3
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_IN          \
        in_dword_masked(HWIO_IPA_RAM_DCPH_KEYS_FIRST_ADDR, HWIO_IPA_RAM_DCPH_KEYS_FIRST_RMSK)
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_DCPH_KEYS_FIRST_ADDR, m)
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_OUT(v)      \
        out_dword(HWIO_IPA_RAM_DCPH_KEYS_FIRST_ADDR,v)
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_DCPH_KEYS_FIRST_ADDR,m,v,HWIO_IPA_RAM_DCPH_KEYS_FIRST_IN)
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_DATA_WORD_BMSK                    0xffffffff
#define HWIO_IPA_RAM_DCPH_KEYS_FIRST_DATA_WORD_SHFT                           0x0

#define HWIO_IPA_RAM_DCPH_KEYS_LAST_ADDR                               (IPA_RAM_REG_BASE      + 0x000130fc)
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_PHYS                               (IPA_RAM_REG_BASE_PHYS + 0x000130fc)
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_OFFS                               (IPA_RAM_REG_BASE_OFFS + 0x000130fc)
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_RMSK                               0xffffffff
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_ATTR                                      0x3
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_IN          \
        in_dword_masked(HWIO_IPA_RAM_DCPH_KEYS_LAST_ADDR, HWIO_IPA_RAM_DCPH_KEYS_LAST_RMSK)
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_DCPH_KEYS_LAST_ADDR, m)
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_OUT(v)      \
        out_dword(HWIO_IPA_RAM_DCPH_KEYS_LAST_ADDR,v)
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_DCPH_KEYS_LAST_ADDR,m,v,HWIO_IPA_RAM_DCPH_KEYS_LAST_IN)
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_DATA_WORD_BMSK                     0xffffffff
#define HWIO_IPA_RAM_DCPH_KEYS_LAST_DATA_WORD_SHFT                            0x0

#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_ADDR                            (IPA_RAM_REG_BASE      + 0x00004c58)
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_PHYS                            (IPA_RAM_REG_BASE_PHYS + 0x00004c58)
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_OFFS                            (IPA_RAM_REG_BASE_OFFS + 0x00004c58)
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_RMSK                            0xffffffff
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_ATTR                                   0x3
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_IN          \
        in_dword_masked(HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_ADDR, HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_RMSK)
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_ADDR, m)
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_OUT(v)      \
        out_dword(HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_ADDR,v)
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_ADDR,m,v,HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_IN)
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_DATA_WORD_BMSK                  0xffffffff
#define HWIO_IPA_RAM_UC_MEM_ADDR_FIRST_DATA_WORD_SHFT                         0x0

#define HWIO_IPA_DPS_SEQUENCER_FIRST_ADDR                              (IPA_RAM_REG_BASE      + 0x00017000)
#define HWIO_IPA_DPS_SEQUENCER_FIRST_PHYS                              (IPA_RAM_REG_BASE_PHYS + 0x00017000)
#define HWIO_IPA_DPS_SEQUENCER_FIRST_OFFS                              (IPA_RAM_REG_BASE_OFFS + 0x00017000)
#define HWIO_IPA_DPS_SEQUENCER_FIRST_RMSK                              0xffffffff
#define HWIO_IPA_DPS_SEQUENCER_FIRST_ATTR                                     0x3
#define HWIO_IPA_DPS_SEQUENCER_FIRST_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQUENCER_FIRST_ADDR, HWIO_IPA_DPS_SEQUENCER_FIRST_RMSK)
#define HWIO_IPA_DPS_SEQUENCER_FIRST_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQUENCER_FIRST_ADDR, m)
#define HWIO_IPA_DPS_SEQUENCER_FIRST_OUT(v)      \
        out_dword(HWIO_IPA_DPS_SEQUENCER_FIRST_ADDR,v)
#define HWIO_IPA_DPS_SEQUENCER_FIRST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_SEQUENCER_FIRST_ADDR,m,v,HWIO_IPA_DPS_SEQUENCER_FIRST_IN)
#define HWIO_IPA_DPS_SEQUENCER_FIRST_DATA_WORD_BMSK                    0xffffffff
#define HWIO_IPA_DPS_SEQUENCER_FIRST_DATA_WORD_SHFT                           0x0

#define HWIO_IPA_DPS_SEQUENCER_LAST_ADDR                               (IPA_RAM_REG_BASE      + 0x0001707c)
#define HWIO_IPA_DPS_SEQUENCER_LAST_PHYS                               (IPA_RAM_REG_BASE_PHYS + 0x0001707c)
#define HWIO_IPA_DPS_SEQUENCER_LAST_OFFS                               (IPA_RAM_REG_BASE_OFFS + 0x0001707c)
#define HWIO_IPA_DPS_SEQUENCER_LAST_RMSK                               0xffffffff
#define HWIO_IPA_DPS_SEQUENCER_LAST_ATTR                                      0x3
#define HWIO_IPA_DPS_SEQUENCER_LAST_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQUENCER_LAST_ADDR, HWIO_IPA_DPS_SEQUENCER_LAST_RMSK)
#define HWIO_IPA_DPS_SEQUENCER_LAST_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQUENCER_LAST_ADDR, m)
#define HWIO_IPA_DPS_SEQUENCER_LAST_OUT(v)      \
        out_dword(HWIO_IPA_DPS_SEQUENCER_LAST_ADDR,v)
#define HWIO_IPA_DPS_SEQUENCER_LAST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_SEQUENCER_LAST_ADDR,m,v,HWIO_IPA_DPS_SEQUENCER_LAST_IN)
#define HWIO_IPA_DPS_SEQUENCER_LAST_DATA_WORD_BMSK                     0xffffffff
#define HWIO_IPA_DPS_SEQUENCER_LAST_DATA_WORD_SHFT                            0x0

#define HWIO_IPA_HPS_SEQUENCER_FIRST_ADDR                              (IPA_RAM_REG_BASE      + 0x00017080)
#define HWIO_IPA_HPS_SEQUENCER_FIRST_PHYS                              (IPA_RAM_REG_BASE_PHYS + 0x00017080)
#define HWIO_IPA_HPS_SEQUENCER_FIRST_OFFS                              (IPA_RAM_REG_BASE_OFFS + 0x00017080)
#define HWIO_IPA_HPS_SEQUENCER_FIRST_RMSK                              0xffffffff
#define HWIO_IPA_HPS_SEQUENCER_FIRST_ATTR                                     0x3
#define HWIO_IPA_HPS_SEQUENCER_FIRST_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQUENCER_FIRST_ADDR, HWIO_IPA_HPS_SEQUENCER_FIRST_RMSK)
#define HWIO_IPA_HPS_SEQUENCER_FIRST_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQUENCER_FIRST_ADDR, m)
#define HWIO_IPA_HPS_SEQUENCER_FIRST_OUT(v)      \
        out_dword(HWIO_IPA_HPS_SEQUENCER_FIRST_ADDR,v)
#define HWIO_IPA_HPS_SEQUENCER_FIRST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_SEQUENCER_FIRST_ADDR,m,v,HWIO_IPA_HPS_SEQUENCER_FIRST_IN)
#define HWIO_IPA_HPS_SEQUENCER_FIRST_DATA_WORD_BMSK                    0xffffffff
#define HWIO_IPA_HPS_SEQUENCER_FIRST_DATA_WORD_SHFT                           0x0

#define HWIO_IPA_HPS_SEQUENCER_LAST_ADDR                               (IPA_RAM_REG_BASE      + 0x000171fc)
#define HWIO_IPA_HPS_SEQUENCER_LAST_PHYS                               (IPA_RAM_REG_BASE_PHYS + 0x000171fc)
#define HWIO_IPA_HPS_SEQUENCER_LAST_OFFS                               (IPA_RAM_REG_BASE_OFFS + 0x000171fc)
#define HWIO_IPA_HPS_SEQUENCER_LAST_RMSK                               0xffffffff
#define HWIO_IPA_HPS_SEQUENCER_LAST_ATTR                                      0x3
#define HWIO_IPA_HPS_SEQUENCER_LAST_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQUENCER_LAST_ADDR, HWIO_IPA_HPS_SEQUENCER_LAST_RMSK)
#define HWIO_IPA_HPS_SEQUENCER_LAST_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQUENCER_LAST_ADDR, m)
#define HWIO_IPA_HPS_SEQUENCER_LAST_OUT(v)      \
        out_dword(HWIO_IPA_HPS_SEQUENCER_LAST_ADDR,v)
#define HWIO_IPA_HPS_SEQUENCER_LAST_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_SEQUENCER_LAST_ADDR,m,v,HWIO_IPA_HPS_SEQUENCER_LAST_IN)
#define HWIO_IPA_HPS_SEQUENCER_LAST_DATA_WORD_BMSK                     0xffffffff
#define HWIO_IPA_HPS_SEQUENCER_LAST_DATA_WORD_SHFT                            0x0

/*----------------------------------------------------------------------------
 * MODULE: IPA_EE
 *--------------------------------------------------------------------------*/

#define IPA_EE_REG_BASE                                                                         (IPA_IPA_WRAPPER_BASE      + 0x00043000)
#define IPA_EE_REG_BASE_PHYS                                                                    (IPA_IPA_WRAPPER_BASE_PHYS + 0x00043000)
#define IPA_EE_REG_BASE_OFFS                                                                    0x00043000

#define HWIO_IPA_IRQ_STTS_EE_n_ADDR(n)                                                          (IPA_EE_REG_BASE      + 0x00000008 + 0x1000 * (n))
#define HWIO_IPA_IRQ_STTS_EE_n_PHYS(n)                                                          (IPA_EE_REG_BASE_PHYS + 0x00000008 + 0x1000 * (n))
#define HWIO_IPA_IRQ_STTS_EE_n_OFFS(n)                                                          (IPA_EE_REG_BASE_OFFS + 0x00000008 + 0x1000 * (n))
#define HWIO_IPA_IRQ_STTS_EE_n_RMSK                                                              0x3fffffd
#define HWIO_IPA_IRQ_STTS_EE_n_MAXn                                                                      3
#define HWIO_IPA_IRQ_STTS_EE_n_ATTR                                                                    0x1
#define HWIO_IPA_IRQ_STTS_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_IRQ_STTS_EE_n_ADDR(n), HWIO_IPA_IRQ_STTS_EE_n_RMSK)
#define HWIO_IPA_IRQ_STTS_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_IRQ_STTS_EE_n_ADDR(n), mask)
#define HWIO_IPA_IRQ_STTS_EE_n_GSI_UC_IRQ_BMSK                                                   0x2000000
#define HWIO_IPA_IRQ_STTS_EE_n_GSI_UC_IRQ_SHFT                                                        0x19
#define HWIO_IPA_IRQ_STTS_EE_n_GSI_IPA_IF_TLV_RCVD_IRQ_BMSK                                      0x1000000
#define HWIO_IPA_IRQ_STTS_EE_n_GSI_IPA_IF_TLV_RCVD_IRQ_SHFT                                           0x18
#define HWIO_IPA_IRQ_STTS_EE_n_GSI_EE_IRQ_BMSK                                                    0x800000
#define HWIO_IPA_IRQ_STTS_EE_n_GSI_EE_IRQ_SHFT                                                        0x17
#define HWIO_IPA_IRQ_STTS_EE_n_DCMP_IRQ_BMSK                                                      0x400000
#define HWIO_IPA_IRQ_STTS_EE_n_DCMP_IRQ_SHFT                                                          0x16
#define HWIO_IPA_IRQ_STTS_EE_n_UCP_IRQ_BMSK                                                       0x200000
#define HWIO_IPA_IRQ_STTS_EE_n_UCP_IRQ_SHFT                                                           0x15
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_RED_MARKER_ABOVE_IRQ_BMSK                                     0x100000
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_RED_MARKER_ABOVE_IRQ_SHFT                                         0x14
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_YELLOW_MARKER_ABOVE_IRQ_BMSK                                   0x80000
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_YELLOW_MARKER_ABOVE_IRQ_SHFT                                      0x13
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_RED_MARKER_BELOW_IRQ_BMSK                                      0x40000
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_RED_MARKER_BELOW_IRQ_SHFT                                         0x12
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_YELLOW_MARKER_BELOW_IRQ_BMSK                                   0x20000
#define HWIO_IPA_IRQ_STTS_EE_n_PIPE_YELLOW_MARKER_BELOW_IRQ_SHFT                                      0x11
#define HWIO_IPA_IRQ_STTS_EE_n_BAM_GSI_IDLE_IRQ_BMSK                                               0x10000
#define HWIO_IPA_IRQ_STTS_EE_n_BAM_GSI_IDLE_IRQ_SHFT                                                  0x10
#define HWIO_IPA_IRQ_STTS_EE_n_TX_HOLB_DROP_IRQ_BMSK                                                0x8000
#define HWIO_IPA_IRQ_STTS_EE_n_TX_HOLB_DROP_IRQ_SHFT                                                   0xf
#define HWIO_IPA_IRQ_STTS_EE_n_TX_SUSPEND_IRQ_BMSK                                                  0x4000
#define HWIO_IPA_IRQ_STTS_EE_n_TX_SUSPEND_IRQ_SHFT                                                     0xe
#define HWIO_IPA_IRQ_STTS_EE_n_PROC_ERR_IRQ_BMSK                                                    0x2000
#define HWIO_IPA_IRQ_STTS_EE_n_PROC_ERR_IRQ_SHFT                                                       0xd
#define HWIO_IPA_IRQ_STTS_EE_n_STEP_MODE_IRQ_BMSK                                                   0x1000
#define HWIO_IPA_IRQ_STTS_EE_n_STEP_MODE_IRQ_SHFT                                                      0xc
#define HWIO_IPA_IRQ_STTS_EE_n_TX_ERR_IRQ_BMSK                                                       0x800
#define HWIO_IPA_IRQ_STTS_EE_n_TX_ERR_IRQ_SHFT                                                         0xb
#define HWIO_IPA_IRQ_STTS_EE_n_DEAGGR_ERR_IRQ_BMSK                                                   0x400
#define HWIO_IPA_IRQ_STTS_EE_n_DEAGGR_ERR_IRQ_SHFT                                                     0xa
#define HWIO_IPA_IRQ_STTS_EE_n_RX_ERR_IRQ_BMSK                                                       0x200
#define HWIO_IPA_IRQ_STTS_EE_n_RX_ERR_IRQ_SHFT                                                         0x9
#define HWIO_IPA_IRQ_STTS_EE_n_PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_BMSK                                   0x100
#define HWIO_IPA_IRQ_STTS_EE_n_PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_SHFT                                     0x8
#define HWIO_IPA_IRQ_STTS_EE_n_UC_RX_CMD_Q_NOT_FULL_IRQ_BMSK                                          0x80
#define HWIO_IPA_IRQ_STTS_EE_n_UC_RX_CMD_Q_NOT_FULL_IRQ_SHFT                                           0x7
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IN_Q_NOT_EMPTY_IRQ_BMSK                                             0x40
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IN_Q_NOT_EMPTY_IRQ_SHFT                                              0x6
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_3_BMSK                                                          0x20
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_3_SHFT                                                           0x5
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_2_BMSK                                                          0x10
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_2_SHFT                                                           0x4
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_1_BMSK                                                           0x8
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_1_SHFT                                                           0x3
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_0_BMSK                                                           0x4
#define HWIO_IPA_IRQ_STTS_EE_n_UC_IRQ_0_SHFT                                                           0x2
#define HWIO_IPA_IRQ_STTS_EE_n_BAD_SNOC_ACCESS_IRQ_BMSK                                                0x1
#define HWIO_IPA_IRQ_STTS_EE_n_BAD_SNOC_ACCESS_IRQ_SHFT                                                0x0

#define HWIO_IPA_IRQ_EN_EE_n_ADDR(n)                                                            (IPA_EE_REG_BASE      + 0x0000000c + 0x1000 * (n))
#define HWIO_IPA_IRQ_EN_EE_n_PHYS(n)                                                            (IPA_EE_REG_BASE_PHYS + 0x0000000c + 0x1000 * (n))
#define HWIO_IPA_IRQ_EN_EE_n_OFFS(n)                                                            (IPA_EE_REG_BASE_OFFS + 0x0000000c + 0x1000 * (n))
#define HWIO_IPA_IRQ_EN_EE_n_RMSK                                                                0x3fffffd
#define HWIO_IPA_IRQ_EN_EE_n_MAXn                                                                        3
#define HWIO_IPA_IRQ_EN_EE_n_ATTR                                                                      0x3
#define HWIO_IPA_IRQ_EN_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_IRQ_EN_EE_n_ADDR(n), HWIO_IPA_IRQ_EN_EE_n_RMSK)
#define HWIO_IPA_IRQ_EN_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_IRQ_EN_EE_n_ADDR(n), mask)
#define HWIO_IPA_IRQ_EN_EE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_IRQ_EN_EE_n_ADDR(n),val)
#define HWIO_IPA_IRQ_EN_EE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_IRQ_EN_EE_n_ADDR(n),mask,val,HWIO_IPA_IRQ_EN_EE_n_INI(n))
#define HWIO_IPA_IRQ_EN_EE_n_GSI_UC_IRQ_EN_BMSK                                                  0x2000000
#define HWIO_IPA_IRQ_EN_EE_n_GSI_UC_IRQ_EN_SHFT                                                       0x19
#define HWIO_IPA_IRQ_EN_EE_n_GSI_IPA_IF_TLV_RCVD_IRQ_EN_BMSK                                     0x1000000
#define HWIO_IPA_IRQ_EN_EE_n_GSI_IPA_IF_TLV_RCVD_IRQ_EN_SHFT                                          0x18
#define HWIO_IPA_IRQ_EN_EE_n_GSI_EE_IRQ_EN_BMSK                                                   0x800000
#define HWIO_IPA_IRQ_EN_EE_n_GSI_EE_IRQ_EN_SHFT                                                       0x17
#define HWIO_IPA_IRQ_EN_EE_n_DCMP_IRQ_EN_BMSK                                                     0x400000
#define HWIO_IPA_IRQ_EN_EE_n_DCMP_IRQ_EN_SHFT                                                         0x16
#define HWIO_IPA_IRQ_EN_EE_n_UCP_IRQ_EN_BMSK                                                      0x200000
#define HWIO_IPA_IRQ_EN_EE_n_UCP_IRQ_EN_SHFT                                                          0x15
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_RED_MARKER_ABOVE_IRQ_EN_BMSK                                    0x100000
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_RED_MARKER_ABOVE_IRQ_EN_SHFT                                        0x14
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_YELLOW_MARKER_ABOVE_IRQ_EN_BMSK                                  0x80000
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_YELLOW_MARKER_ABOVE_IRQ_EN_SHFT                                     0x13
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_RED_MARKER_BELOW_IRQ_EN_BMSK                                     0x40000
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_RED_MARKER_BELOW_IRQ_EN_SHFT                                        0x12
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_YELLOW_MARKER_BELOW_IRQ_EN_BMSK                                  0x20000
#define HWIO_IPA_IRQ_EN_EE_n_PIPE_YELLOW_MARKER_BELOW_IRQ_EN_SHFT                                     0x11
#define HWIO_IPA_IRQ_EN_EE_n_BAM_GSI_IDLE_IRQ_EN_BMSK                                              0x10000
#define HWIO_IPA_IRQ_EN_EE_n_BAM_GSI_IDLE_IRQ_EN_SHFT                                                 0x10
#define HWIO_IPA_IRQ_EN_EE_n_TX_HOLB_DROP_IRQ_EN_BMSK                                               0x8000
#define HWIO_IPA_IRQ_EN_EE_n_TX_HOLB_DROP_IRQ_EN_SHFT                                                  0xf
#define HWIO_IPA_IRQ_EN_EE_n_TX_SUSPEND_IRQ_EN_BMSK                                                 0x4000
#define HWIO_IPA_IRQ_EN_EE_n_TX_SUSPEND_IRQ_EN_SHFT                                                    0xe
#define HWIO_IPA_IRQ_EN_EE_n_PROC_ERR_IRQ_EN_BMSK                                                   0x2000
#define HWIO_IPA_IRQ_EN_EE_n_PROC_ERR_IRQ_EN_SHFT                                                      0xd
#define HWIO_IPA_IRQ_EN_EE_n_STEP_MODE_IRQ_EN_BMSK                                                  0x1000
#define HWIO_IPA_IRQ_EN_EE_n_STEP_MODE_IRQ_EN_SHFT                                                     0xc
#define HWIO_IPA_IRQ_EN_EE_n_TX_ERR_IRQ_EN_BMSK                                                      0x800
#define HWIO_IPA_IRQ_EN_EE_n_TX_ERR_IRQ_EN_SHFT                                                        0xb
#define HWIO_IPA_IRQ_EN_EE_n_DEAGGR_ERR_IRQ_EN_BMSK                                                  0x400
#define HWIO_IPA_IRQ_EN_EE_n_DEAGGR_ERR_IRQ_EN_SHFT                                                    0xa
#define HWIO_IPA_IRQ_EN_EE_n_RX_ERR_IRQ_EN_BMSK                                                      0x200
#define HWIO_IPA_IRQ_EN_EE_n_RX_ERR_IRQ_EN_SHFT                                                        0x9
#define HWIO_IPA_IRQ_EN_EE_n_PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_EN_BMSK                                  0x100
#define HWIO_IPA_IRQ_EN_EE_n_PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_EN_SHFT                                    0x8
#define HWIO_IPA_IRQ_EN_EE_n_UC_RX_CMD_Q_NOT_FULL_IRQ_EN_BMSK                                         0x80
#define HWIO_IPA_IRQ_EN_EE_n_UC_RX_CMD_Q_NOT_FULL_IRQ_EN_SHFT                                          0x7
#define HWIO_IPA_IRQ_EN_EE_n_UC_IN_Q_NOT_EMPTY_IRQ_EN_BMSK                                            0x40
#define HWIO_IPA_IRQ_EN_EE_n_UC_IN_Q_NOT_EMPTY_IRQ_EN_SHFT                                             0x6
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_3_IRQ_EN_BMSK                                                     0x20
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_3_IRQ_EN_SHFT                                                      0x5
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_2_IRQ_EN_BMSK                                                     0x10
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_2_IRQ_EN_SHFT                                                      0x4
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_1_IRQ_EN_BMSK                                                      0x8
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_1_IRQ_EN_SHFT                                                      0x3
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_0_IRQ_EN_BMSK                                                      0x4
#define HWIO_IPA_IRQ_EN_EE_n_UC_IRQ_0_IRQ_EN_SHFT                                                      0x2
#define HWIO_IPA_IRQ_EN_EE_n_BAD_SNOC_ACCESS_IRQ_EN_BMSK                                               0x1
#define HWIO_IPA_IRQ_EN_EE_n_BAD_SNOC_ACCESS_IRQ_EN_SHFT                                               0x0

#define HWIO_IPA_IRQ_CLR_EE_n_ADDR(n)                                                           (IPA_EE_REG_BASE      + 0x00000010 + 0x1000 * (n))
#define HWIO_IPA_IRQ_CLR_EE_n_PHYS(n)                                                           (IPA_EE_REG_BASE_PHYS + 0x00000010 + 0x1000 * (n))
#define HWIO_IPA_IRQ_CLR_EE_n_OFFS(n)                                                           (IPA_EE_REG_BASE_OFFS + 0x00000010 + 0x1000 * (n))
#define HWIO_IPA_IRQ_CLR_EE_n_RMSK                                                               0x3fffffd
#define HWIO_IPA_IRQ_CLR_EE_n_MAXn                                                                       3
#define HWIO_IPA_IRQ_CLR_EE_n_ATTR                                                                     0x3
#define HWIO_IPA_IRQ_CLR_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_IRQ_CLR_EE_n_ADDR(n), HWIO_IPA_IRQ_CLR_EE_n_RMSK)
#define HWIO_IPA_IRQ_CLR_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_IRQ_CLR_EE_n_ADDR(n), mask)
#define HWIO_IPA_IRQ_CLR_EE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_IRQ_CLR_EE_n_ADDR(n),val)
#define HWIO_IPA_IRQ_CLR_EE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_IRQ_CLR_EE_n_ADDR(n),mask,val,HWIO_IPA_IRQ_CLR_EE_n_INI(n))
#define HWIO_IPA_IRQ_CLR_EE_n_GSI_UC_IRQ_CLR_BMSK                                                0x2000000
#define HWIO_IPA_IRQ_CLR_EE_n_GSI_UC_IRQ_CLR_SHFT                                                     0x19
#define HWIO_IPA_IRQ_CLR_EE_n_GSI_IPA_IF_TLV_RCVD_IRQ_CLR_BMSK                                   0x1000000
#define HWIO_IPA_IRQ_CLR_EE_n_GSI_IPA_IF_TLV_RCVD_IRQ_CLR_SHFT                                        0x18
#define HWIO_IPA_IRQ_CLR_EE_n_GSI_EE_IRQ_CLR_BMSK                                                 0x800000
#define HWIO_IPA_IRQ_CLR_EE_n_GSI_EE_IRQ_CLR_SHFT                                                     0x17
#define HWIO_IPA_IRQ_CLR_EE_n_DCMP_IRQ_CLR_BMSK                                                   0x400000
#define HWIO_IPA_IRQ_CLR_EE_n_DCMP_IRQ_CLR_SHFT                                                       0x16
#define HWIO_IPA_IRQ_CLR_EE_n_UCP_IRQ_CLR_BMSK                                                    0x200000
#define HWIO_IPA_IRQ_CLR_EE_n_UCP_IRQ_CLR_SHFT                                                        0x15
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_RED_MARKER_ABOVE_IRQ_CLR_BMSK                                  0x100000
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_RED_MARKER_ABOVE_IRQ_CLR_SHFT                                      0x14
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_YELLOW_MARKER_ABOVE_IRQ_CLR_BMSK                                0x80000
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_YELLOW_MARKER_ABOVE_IRQ_CLR_SHFT                                   0x13
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_RED_MARKER_BELOW_IRQ_CLR_BMSK                                   0x40000
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_RED_MARKER_BELOW_IRQ_CLR_SHFT                                      0x12
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_YELLOW_MARKER_BELOW_IRQ_CLR_BMSK                                0x20000
#define HWIO_IPA_IRQ_CLR_EE_n_PIPE_YELLOW_MARKER_BELOW_IRQ_CLR_SHFT                                   0x11
#define HWIO_IPA_IRQ_CLR_EE_n_BAM_GSI_IDLE_IRQ_CLR_BMSK                                            0x10000
#define HWIO_IPA_IRQ_CLR_EE_n_BAM_GSI_IDLE_IRQ_CLR_SHFT                                               0x10
#define HWIO_IPA_IRQ_CLR_EE_n_TX_HOLB_DROP_IRQ_CLR_BMSK                                             0x8000
#define HWIO_IPA_IRQ_CLR_EE_n_TX_HOLB_DROP_IRQ_CLR_SHFT                                                0xf
#define HWIO_IPA_IRQ_CLR_EE_n_TX_SUSPEND_IRQ_CLR_BMSK                                               0x4000
#define HWIO_IPA_IRQ_CLR_EE_n_TX_SUSPEND_IRQ_CLR_SHFT                                                  0xe
#define HWIO_IPA_IRQ_CLR_EE_n_PROC_ERR_IRQ_CLR_BMSK                                                 0x2000
#define HWIO_IPA_IRQ_CLR_EE_n_PROC_ERR_IRQ_CLR_SHFT                                                    0xd
#define HWIO_IPA_IRQ_CLR_EE_n_STEP_MODE_IRQ_CLR_BMSK                                                0x1000
#define HWIO_IPA_IRQ_CLR_EE_n_STEP_MODE_IRQ_CLR_SHFT                                                   0xc
#define HWIO_IPA_IRQ_CLR_EE_n_TX_ERR_IRQ_CLR_BMSK                                                    0x800
#define HWIO_IPA_IRQ_CLR_EE_n_TX_ERR_IRQ_CLR_SHFT                                                      0xb
#define HWIO_IPA_IRQ_CLR_EE_n_DEAGGR_ERR_IRQ_CLR_BMSK                                                0x400
#define HWIO_IPA_IRQ_CLR_EE_n_DEAGGR_ERR_IRQ_CLR_SHFT                                                  0xa
#define HWIO_IPA_IRQ_CLR_EE_n_RX_ERR_IRQ_CLR_BMSK                                                    0x200
#define HWIO_IPA_IRQ_CLR_EE_n_RX_ERR_IRQ_CLR_SHFT                                                      0x9
#define HWIO_IPA_IRQ_CLR_EE_n_PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_CLR_BMSK                                0x100
#define HWIO_IPA_IRQ_CLR_EE_n_PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_CLR_SHFT                                  0x8
#define HWIO_IPA_IRQ_CLR_EE_n_UC_RX_CMD_Q_NOT_FULL_IRQ_CLR_BMSK                                       0x80
#define HWIO_IPA_IRQ_CLR_EE_n_UC_RX_CMD_Q_NOT_FULL_IRQ_CLR_SHFT                                        0x7
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IN_Q_NOT_EMPTY_IRQ_CLR_BMSK                                          0x40
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IN_Q_NOT_EMPTY_IRQ_CLR_SHFT                                           0x6
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_3_CLR_BMSK                                                       0x20
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_3_CLR_SHFT                                                        0x5
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_2_CLR_BMSK                                                       0x10
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_2_CLR_SHFT                                                        0x4
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_1_CLR_BMSK                                                        0x8
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_1_CLR_SHFT                                                        0x3
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_0_CLR_BMSK                                                        0x4
#define HWIO_IPA_IRQ_CLR_EE_n_UC_IRQ_0_CLR_SHFT                                                        0x2
#define HWIO_IPA_IRQ_CLR_EE_n_BAD_SNOC_ACCESS_IRQ_CLR_BMSK                                             0x1
#define HWIO_IPA_IRQ_CLR_EE_n_BAD_SNOC_ACCESS_IRQ_CLR_SHFT                                             0x0

#define HWIO_IPA_SNOC_FEC_EE_n_ADDR(n)                                                          (IPA_EE_REG_BASE      + 0x00000018 + 0x1000 * (n))
#define HWIO_IPA_SNOC_FEC_EE_n_PHYS(n)                                                          (IPA_EE_REG_BASE_PHYS + 0x00000018 + 0x1000 * (n))
#define HWIO_IPA_SNOC_FEC_EE_n_OFFS(n)                                                          (IPA_EE_REG_BASE_OFFS + 0x00000018 + 0x1000 * (n))
#define HWIO_IPA_SNOC_FEC_EE_n_RMSK                                                             0x8000f1ff
#define HWIO_IPA_SNOC_FEC_EE_n_MAXn                                                                      3
#define HWIO_IPA_SNOC_FEC_EE_n_ATTR                                                                    0x1
#define HWIO_IPA_SNOC_FEC_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SNOC_FEC_EE_n_ADDR(n), HWIO_IPA_SNOC_FEC_EE_n_RMSK)
#define HWIO_IPA_SNOC_FEC_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SNOC_FEC_EE_n_ADDR(n), mask)
#define HWIO_IPA_SNOC_FEC_EE_n_READ_NOT_WRITE_BMSK                                              0x80000000
#define HWIO_IPA_SNOC_FEC_EE_n_READ_NOT_WRITE_SHFT                                                    0x1f
#define HWIO_IPA_SNOC_FEC_EE_n_TID_BMSK                                                             0xf000
#define HWIO_IPA_SNOC_FEC_EE_n_TID_SHFT                                                                0xc
#define HWIO_IPA_SNOC_FEC_EE_n_QMB_INDEX_BMSK                                                        0x100
#define HWIO_IPA_SNOC_FEC_EE_n_QMB_INDEX_SHFT                                                          0x8
#define HWIO_IPA_SNOC_FEC_EE_n_CLIENT_BMSK                                                            0xff
#define HWIO_IPA_SNOC_FEC_EE_n_CLIENT_SHFT                                                             0x0

#define HWIO_IPA_IRQ_EE_UC_n_ADDR(n)                                                            (IPA_EE_REG_BASE      + 0x0000001c + 0x1000 * (n))
#define HWIO_IPA_IRQ_EE_UC_n_PHYS(n)                                                            (IPA_EE_REG_BASE_PHYS + 0x0000001c + 0x1000 * (n))
#define HWIO_IPA_IRQ_EE_UC_n_OFFS(n)                                                            (IPA_EE_REG_BASE_OFFS + 0x0000001c + 0x1000 * (n))
#define HWIO_IPA_IRQ_EE_UC_n_RMSK                                                                      0x1
#define HWIO_IPA_IRQ_EE_UC_n_MAXn                                                                        3
#define HWIO_IPA_IRQ_EE_UC_n_ATTR                                                                      0x2
#define HWIO_IPA_IRQ_EE_UC_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_IRQ_EE_UC_n_ADDR(n),val)
#define HWIO_IPA_IRQ_EE_UC_n_INT_BMSK                                                                  0x1
#define HWIO_IPA_IRQ_EE_UC_n_INT_SHFT                                                                  0x0

#define HWIO_IPA_FEC_ADDR_EE_n_ADDR(n)                                                          (IPA_EE_REG_BASE      + 0x00000020 + 0x1000 * (n))
#define HWIO_IPA_FEC_ADDR_EE_n_PHYS(n)                                                          (IPA_EE_REG_BASE_PHYS + 0x00000020 + 0x1000 * (n))
#define HWIO_IPA_FEC_ADDR_EE_n_OFFS(n)                                                          (IPA_EE_REG_BASE_OFFS + 0x00000020 + 0x1000 * (n))
#define HWIO_IPA_FEC_ADDR_EE_n_RMSK                                                             0xffffffff
#define HWIO_IPA_FEC_ADDR_EE_n_MAXn                                                                      3
#define HWIO_IPA_FEC_ADDR_EE_n_ATTR                                                                    0x1
#define HWIO_IPA_FEC_ADDR_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_FEC_ADDR_EE_n_ADDR(n), HWIO_IPA_FEC_ADDR_EE_n_RMSK)
#define HWIO_IPA_FEC_ADDR_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_FEC_ADDR_EE_n_ADDR(n), mask)
#define HWIO_IPA_FEC_ADDR_EE_n_ADDR_BMSK                                                        0xffffffff
#define HWIO_IPA_FEC_ADDR_EE_n_ADDR_SHFT                                                               0x0

#define HWIO_IPA_FEC_ADDR_MSB_EE_n_ADDR(n)                                                      (IPA_EE_REG_BASE      + 0x00000024 + 0x1000 * (n))
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_PHYS(n)                                                      (IPA_EE_REG_BASE_PHYS + 0x00000024 + 0x1000 * (n))
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_OFFS(n)                                                      (IPA_EE_REG_BASE_OFFS + 0x00000024 + 0x1000 * (n))
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_RMSK                                                         0xffffffff
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_MAXn                                                                  3
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_ATTR                                                                0x1
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_FEC_ADDR_MSB_EE_n_ADDR(n), HWIO_IPA_FEC_ADDR_MSB_EE_n_RMSK)
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_FEC_ADDR_MSB_EE_n_ADDR(n), mask)
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_ADDR_BMSK                                                    0xffffffff
#define HWIO_IPA_FEC_ADDR_MSB_EE_n_ADDR_SHFT                                                           0x0

#define HWIO_IPA_FEC_ATTR_EE_n_ADDR(n)                                                          (IPA_EE_REG_BASE      + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_FEC_ATTR_EE_n_PHYS(n)                                                          (IPA_EE_REG_BASE_PHYS + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_FEC_ATTR_EE_n_OFFS(n)                                                          (IPA_EE_REG_BASE_OFFS + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_FEC_ATTR_EE_n_RMSK                                                             0xffffffff
#define HWIO_IPA_FEC_ATTR_EE_n_MAXn                                                                      3
#define HWIO_IPA_FEC_ATTR_EE_n_ATTR                                                                    0x1
#define HWIO_IPA_FEC_ATTR_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_FEC_ATTR_EE_n_ADDR(n), HWIO_IPA_FEC_ATTR_EE_n_RMSK)
#define HWIO_IPA_FEC_ATTR_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_FEC_ATTR_EE_n_ADDR(n), mask)
#define HWIO_IPA_FEC_ATTR_EE_n_MISC2_BMSK                                                       0xffffe000
#define HWIO_IPA_FEC_ATTR_EE_n_MISC2_SHFT                                                              0xd
#define HWIO_IPA_FEC_ATTR_EE_n_PIPE_NUM_BMSK                                                        0x1f00
#define HWIO_IPA_FEC_ATTR_EE_n_PIPE_NUM_SHFT                                                           0x8
#define HWIO_IPA_FEC_ATTR_EE_n_MISC1_BMSK                                                             0xc0
#define HWIO_IPA_FEC_ATTR_EE_n_MISC1_SHFT                                                              0x6
#define HWIO_IPA_FEC_ATTR_EE_n_OPCODE_BMSK                                                            0x3f
#define HWIO_IPA_FEC_ATTR_EE_n_OPCODE_SHFT                                                             0x0

#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_ADDR(n)                                              (IPA_EE_REG_BASE      + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_PHYS(n)                                              (IPA_EE_REG_BASE_PHYS + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_OFFS(n)                                              (IPA_EE_REG_BASE_OFFS + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_RMSK                                                 0xff7f003f
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MAXn                                                          3
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_ATTR                                                        0x1
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_ADDR(n), HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_RMSK)
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_ADDR(n), mask)
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_PIPE_NUM_BMSK                                        0xff000000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_PIPE_NUM_SHFT                                              0x18
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NDP_LENGTH_OUT_OF_RANGE_BMSK                      0x400000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NDP_LENGTH_OUT_OF_RANGE_SHFT                          0x16
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_LT_MIN_FRAME_BMSK                                 0x200000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_LT_MIN_FRAME_SHFT                                     0x15
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NTH_SIG_ERR_BMSK                                  0x100000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NTH_SIG_ERR_SHFT                                      0x14
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_DATAGRAM_OUT_OF_RANGE_BMSK                         0x80000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_DATAGRAM_OUT_OF_RANGE_SHFT                            0x13
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NDP_INDEX_OUT_OF_RANGE_BMSK                        0x40000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NDP_INDEX_OUT_OF_RANGE_SHFT                           0x12
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NDP_SIG_ERR_BMSK                                   0x20000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NDP_SIG_ERR_SHFT                                      0x11
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NTH_LENGTH_MISMATCH_BMSK                           0x10000
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_MBIM_NTH_LENGTH_MISMATCH_SHFT                              0x10
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_OPCODE_BMSK                                                0x3f
#define HWIO_IPA_MBIM_DEAGGR_FEC_ATTR_EE_n_OPCODE_SHFT                                                 0x0

#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_ADDR(n)                                               (IPA_EE_REG_BASE      + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_PHYS(n)                                               (IPA_EE_REG_BASE_PHYS + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_OFFS(n)                                               (IPA_EE_REG_BASE_OFFS + 0x00000028 + 0x1000 * (n))
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_RMSK                                                  0xff1f003f
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_MAXn                                                           3
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_ATTR                                                         0x1
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_ADDR(n), HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_RMSK)
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_ADDR(n), mask)
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_PIPE_NUM_BMSK                                         0xff000000
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_PIPE_NUM_SHFT                                               0x18
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_PAD_GT_MSG_BMSK                                  0x100000
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_PAD_GT_MSG_SHFT                                      0x14
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_OFFSET_PLUS_LEN_GT_MSG_BMSK                       0x80000
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_OFFSET_PLUS_LEN_GT_MSG_SHFT                          0x13
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_LEN_LT_MIN_FRAME_BMSK                             0x40000
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_LEN_LT_MIN_FRAME_SHFT                                0x12
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_LEN_GT_MAX_FRAME_BMSK                             0x20000
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_LEN_GT_MAX_FRAME_SHFT                                0x11
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_LEN_GT_EOT_LEN_BMSK                               0x10000
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_DEAGGR_LEN_GT_EOT_LEN_SHFT                                  0x10
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_OPCODE_BMSK                                                 0x3f
#define HWIO_IPA_GEN_DEAGGR_FEC_ATTR_EE_n_OPCODE_SHFT                                                  0x0

#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_ADDR(n)                                                  (IPA_EE_REG_BASE      + 0x00000030 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_PHYS(n)                                                  (IPA_EE_REG_BASE_PHYS + 0x00000030 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_OFFS(n)                                                  (IPA_EE_REG_BASE_OFFS + 0x00000030 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_RMSK                                                        0x1ffff
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_MAXn                                                              3
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_ATTR                                                            0x1
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_ADDR(n), HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_RMSK)
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_ADDR(n), mask)
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_ENDPOINTS_BMSK                                              0x1ffff
#define HWIO_IPA_SUSPEND_IRQ_INFO_EE_n_ENDPOINTS_SHFT                                                  0x0

#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ADDR(n)                                                    (IPA_EE_REG_BASE      + 0x00000034 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_PHYS(n)                                                    (IPA_EE_REG_BASE_PHYS + 0x00000034 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_OFFS(n)                                                    (IPA_EE_REG_BASE_OFFS + 0x00000034 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_RMSK                                                          0x1ffff
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_MAXn                                                                3
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ATTR                                                              0x3
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ADDR(n), HWIO_IPA_SUSPEND_IRQ_EN_EE_n_RMSK)
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ADDR(n), mask)
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ADDR(n),val)
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ADDR(n),mask,val,HWIO_IPA_SUSPEND_IRQ_EN_EE_n_INI(n))
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ENDPOINTS_BMSK                                                0x1ffff
#define HWIO_IPA_SUSPEND_IRQ_EN_EE_n_ENDPOINTS_SHFT                                                    0x0

#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_ADDR(n)                                                   (IPA_EE_REG_BASE      + 0x00000038 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_PHYS(n)                                                   (IPA_EE_REG_BASE_PHYS + 0x00000038 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_OFFS(n)                                                   (IPA_EE_REG_BASE_OFFS + 0x00000038 + 0x1000 * (n))
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_RMSK                                                         0x1ffff
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_MAXn                                                               3
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_ATTR                                                             0x2
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_ADDR(n),val)
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_ENDPOINTS_BMSK                                               0x1ffff
#define HWIO_IPA_SUSPEND_IRQ_CLR_EE_n_ENDPOINTS_SHFT                                                   0x0

#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_ADDR(n)                                                (IPA_EE_REG_BASE      + 0x0000003c + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_PHYS(n)                                                (IPA_EE_REG_BASE_PHYS + 0x0000003c + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_OFFS(n)                                                (IPA_EE_REG_BASE_OFFS + 0x0000003c + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_RMSK                                                      0x1ffff
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_MAXn                                                            3
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_ATTR                                                          0x1
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_ADDR(n), HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_RMSK)
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_ADDR(n), mask)
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_ENDPOINTS_BMSK                                            0x1ffff
#define HWIO_IPA_HOLB_DROP_IRQ_INFO_EE_n_ENDPOINTS_SHFT                                                0x0

#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ADDR(n)                                                  (IPA_EE_REG_BASE      + 0x00000040 + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_PHYS(n)                                                  (IPA_EE_REG_BASE_PHYS + 0x00000040 + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_OFFS(n)                                                  (IPA_EE_REG_BASE_OFFS + 0x00000040 + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_RMSK                                                        0x1ffff
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_MAXn                                                              3
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ATTR                                                            0x3
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ADDR(n), HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_RMSK)
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ADDR(n), mask)
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ADDR(n),val)
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ADDR(n),mask,val,HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_INI(n))
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ENDPOINTS_BMSK                                              0x1ffff
#define HWIO_IPA_HOLB_DROP_IRQ_EN_EE_n_ENDPOINTS_SHFT                                                  0x0

#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_ADDR(n)                                                 (IPA_EE_REG_BASE      + 0x00000044 + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_PHYS(n)                                                 (IPA_EE_REG_BASE_PHYS + 0x00000044 + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_OFFS(n)                                                 (IPA_EE_REG_BASE_OFFS + 0x00000044 + 0x1000 * (n))
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_RMSK                                                       0x1ffff
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_MAXn                                                             3
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_ATTR                                                           0x2
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_ADDR(n),val)
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_ENDPOINTS_BMSK                                             0x1ffff
#define HWIO_IPA_HOLB_DROP_IRQ_CLR_EE_n_ENDPOINTS_SHFT                                                 0x0

#define HWIO_IPA_LOG_BUF_STATUS_ADDR_ADDR                                                       (IPA_EE_REG_BASE      + 0x000010a0)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_PHYS                                                       (IPA_EE_REG_BASE_PHYS + 0x000010a0)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_OFFS                                                       (IPA_EE_REG_BASE_OFFS + 0x000010a0)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_RMSK                                                       0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_ATTR                                                              0x3
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_ADDR_ADDR, HWIO_IPA_LOG_BUF_STATUS_ADDR_RMSK)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_ADDR_ADDR, m)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_STATUS_ADDR_ADDR,v)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_STATUS_ADDR_ADDR,m,v,HWIO_IPA_LOG_BUF_STATUS_ADDR_IN)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_START_ADDR_BMSK                                            0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_START_ADDR_SHFT                                                   0x0

#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_ADDR                                                   (IPA_EE_REG_BASE      + 0x000010a4)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_PHYS                                                   (IPA_EE_REG_BASE_PHYS + 0x000010a4)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_OFFS                                                   (IPA_EE_REG_BASE_OFFS + 0x000010a4)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_RMSK                                                   0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_ATTR                                                          0x3
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_ADDR, HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_RMSK)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_ADDR, m)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_ADDR,v)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_ADDR,m,v,HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_IN)
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_START_ADDR_BMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_ADDR_MSB_START_ADDR_SHFT                                               0x0

#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_ADDR                                                  (IPA_EE_REG_BASE      + 0x000010a8)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_PHYS                                                  (IPA_EE_REG_BASE_PHYS + 0x000010a8)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_OFFS                                                  (IPA_EE_REG_BASE_OFFS + 0x000010a8)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_RMSK                                                  0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_ATTR                                                         0x1
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_ADDR, HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_RMSK)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_ADDR, m)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_WRITE_ADDR_BMSK                                       0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_WRITE_ADDR_SHFT                                              0x0

#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_ADDR                                              (IPA_EE_REG_BASE      + 0x000010ac)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_PHYS                                              (IPA_EE_REG_BASE_PHYS + 0x000010ac)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_OFFS                                              (IPA_EE_REG_BASE_OFFS + 0x000010ac)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_RMSK                                              0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_ATTR                                                     0x1
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_ADDR, HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_RMSK)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_ADDR, m)
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_WRITE_ADDR_BMSK                                   0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_WRITE_PTR_MSB_WRITE_ADDR_SHFT                                          0x0

#define HWIO_IPA_LOG_BUF_STATUS_CFG_ADDR                                                        (IPA_EE_REG_BASE      + 0x000010b0)
#define HWIO_IPA_LOG_BUF_STATUS_CFG_PHYS                                                        (IPA_EE_REG_BASE_PHYS + 0x000010b0)
#define HWIO_IPA_LOG_BUF_STATUS_CFG_OFFS                                                        (IPA_EE_REG_BASE_OFFS + 0x000010b0)
#define HWIO_IPA_LOG_BUF_STATUS_CFG_RMSK                                                           0x1ffff
#define HWIO_IPA_LOG_BUF_STATUS_CFG_ATTR                                                               0x3
#define HWIO_IPA_LOG_BUF_STATUS_CFG_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_CFG_ADDR, HWIO_IPA_LOG_BUF_STATUS_CFG_RMSK)
#define HWIO_IPA_LOG_BUF_STATUS_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_CFG_ADDR, m)
#define HWIO_IPA_LOG_BUF_STATUS_CFG_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_STATUS_CFG_ADDR,v)
#define HWIO_IPA_LOG_BUF_STATUS_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_STATUS_CFG_ADDR,m,v,HWIO_IPA_LOG_BUF_STATUS_CFG_IN)
#define HWIO_IPA_LOG_BUF_STATUS_CFG_ENABLE_BMSK                                                    0x10000
#define HWIO_IPA_LOG_BUF_STATUS_CFG_ENABLE_SHFT                                                       0x10
#define HWIO_IPA_LOG_BUF_STATUS_CFG_SIZE_BMSK                                                       0xffff
#define HWIO_IPA_LOG_BUF_STATUS_CFG_SIZE_SHFT                                                          0x0

#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_ADDR                                                    (IPA_EE_REG_BASE      + 0x000010b4)
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_PHYS                                                    (IPA_EE_REG_BASE_PHYS + 0x000010b4)
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_OFFS                                                    (IPA_EE_REG_BASE_OFFS + 0x000010b4)
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_RMSK                                                    0xffffffff
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_ATTR                                                           0x1
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_ADDR, HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_RMSK)
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_ADDR, m)
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_WRITE_PTR_BMSK                                          0xffff0000
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_WRITE_PTR_SHFT                                                0x10
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_READ_PTR_BMSK                                               0xffff
#define HWIO_IPA_LOG_BUF_STATUS_RAM_PTR_READ_PTR_SHFT                                                  0x0

#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_ADDR                                                  (IPA_EE_REG_BASE      + 0x000010c0)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_PHYS                                                  (IPA_EE_REG_BASE_PHYS + 0x000010c0)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_OFFS                                                  (IPA_EE_REG_BASE_OFFS + 0x000010c0)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_RMSK                                                  0xffff0000
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_ATTR                                                         0x1
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_IN          \
        in_dword_masked(HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_ADDR, HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_RMSK)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_INM(m)      \
        in_dword_masked(HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_ADDR, m)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_LTE_DECIPH_INIT_BEARER_BMSK                           0xff000000
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_LTE_DECIPH_INIT_BEARER_SHFT                                 0x18
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_LTE_DECIPH_INIT_KEY_INDX_BMSK                           0xf80000
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_LTE_DECIPH_INIT_KEY_INDX_SHFT                               0x13
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_LTE_DECIPH_INIT_ALGORITHM_BMSK                           0x70000
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_0_LTE_DECIPH_INIT_ALGORITHM_SHFT                              0x10

#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_ADDR                                                  (IPA_EE_REG_BASE      + 0x000010c4)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_PHYS                                                  (IPA_EE_REG_BASE_PHYS + 0x000010c4)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_OFFS                                                  (IPA_EE_REG_BASE_OFFS + 0x000010c4)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_RMSK                                                  0xffffffff
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_ATTR                                                         0x1
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_IN          \
        in_dword_masked(HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_ADDR, HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_RMSK)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_INM(m)      \
        in_dword_masked(HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_ADDR, m)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_BEARER_SEL_F_BMSK                     0x80000000
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_BEARER_SEL_F_SHFT                           0x1f
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_DIRECTION_F_BMSK                      0x40000000
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_DIRECTION_F_SHFT                            0x1e
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_OFST_START_F_BMSK                     0x3fff0000
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_OFST_START_F_SHFT                           0x10
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_OFST_KEYSTRM_F_BMSK                       0xffff
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_1_LTE_DECIPH_INIT_OFST_KEYSTRM_F_SHFT                          0x0

#define HWIO_IPA_SECURED_PIPES_ADDR                                                             (IPA_EE_REG_BASE      + 0x000010d0)
#define HWIO_IPA_SECURED_PIPES_PHYS                                                             (IPA_EE_REG_BASE_PHYS + 0x000010d0)
#define HWIO_IPA_SECURED_PIPES_OFFS                                                             (IPA_EE_REG_BASE_OFFS + 0x000010d0)
#define HWIO_IPA_SECURED_PIPES_RMSK                                                                0x1ffff
#define HWIO_IPA_SECURED_PIPES_ATTR                                                                    0x3
#define HWIO_IPA_SECURED_PIPES_IN          \
        in_dword_masked(HWIO_IPA_SECURED_PIPES_ADDR, HWIO_IPA_SECURED_PIPES_RMSK)
#define HWIO_IPA_SECURED_PIPES_INM(m)      \
        in_dword_masked(HWIO_IPA_SECURED_PIPES_ADDR, m)
#define HWIO_IPA_SECURED_PIPES_OUT(v)      \
        out_dword(HWIO_IPA_SECURED_PIPES_ADDR,v)
#define HWIO_IPA_SECURED_PIPES_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SECURED_PIPES_ADDR,m,v,HWIO_IPA_SECURED_PIPES_IN)
#define HWIO_IPA_SECURED_PIPES_ENDPOINTS_BMSK                                                      0x1ffff
#define HWIO_IPA_SECURED_PIPES_ENDPOINTS_SHFT                                                          0x0

#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_ADDR                                                (IPA_EE_REG_BASE      + 0x000010d4)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_PHYS                                                (IPA_EE_REG_BASE_PHYS + 0x000010d4)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_OFFS                                                (IPA_EE_REG_BASE_OFFS + 0x000010d4)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_RMSK                                                       0x3
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_ATTR                                                       0x3
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_IN          \
        in_dword_masked(HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_ADDR, HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_RMSK)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_ADDR, m)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_OUT(v)      \
        out_dword(HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_ADDR,v)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_ADDR,m,v,HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_IN)
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_DCPH_CONTEXT_INDEX_SEL_BMSK                                0x3
#define HWIO_IPA_LTE_DECIPH_INIT_VALUES_CFG_DCPH_CONTEXT_INDEX_SEL_SHFT                                0x0

#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_ADDR                                               (IPA_EE_REG_BASE      + 0x00001200)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_PHYS                                               (IPA_EE_REG_BASE_PHYS + 0x00001200)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_OFFS                                               (IPA_EE_REG_BASE_OFFS + 0x00001200)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_RMSK                                                      0x1
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_ATTR                                                      0x3
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_IN          \
        in_dword_masked(HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_ADDR, HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_RMSK)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_ADDR, m)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_OUT(v)      \
        out_dword(HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_ADDR,v)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_ADDR,m,v,HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_IN)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_UC_ENABLE_BMSK                                            0x1
#define HWIO_IPA_UC_REGS_INSIDE_IPA__CONTROL_UC_ENABLE_SHFT                                            0x0

#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_ADDR                                                   (IPA_EE_REG_BASE      + 0x00001204)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_PHYS                                                   (IPA_EE_REG_BASE_PHYS + 0x00001204)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_OFFS                                                   (IPA_EE_REG_BASE_OFFS + 0x00001204)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_RMSK                                                          0x1
#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_ATTR                                                          0x2
#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_OUT(v)      \
        out_dword(HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_ADDR,v)
#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_PULSE_BMSK                                                    0x1
#define HWIO_IPA_UC_REGS_INSIDE_IPA__NMI_PULSE_SHFT                                                    0x0

#define HWIO_IPA_SET_UC_IRQ_EE_n_ADDR(n)                                                        (IPA_EE_REG_BASE      + 0x00002048 + 0x4 * (n))
#define HWIO_IPA_SET_UC_IRQ_EE_n_PHYS(n)                                                        (IPA_EE_REG_BASE_PHYS + 0x00002048 + 0x4 * (n))
#define HWIO_IPA_SET_UC_IRQ_EE_n_OFFS(n)                                                        (IPA_EE_REG_BASE_OFFS + 0x00002048 + 0x4 * (n))
#define HWIO_IPA_SET_UC_IRQ_EE_n_RMSK                                                                  0xf
#define HWIO_IPA_SET_UC_IRQ_EE_n_MAXn                                                                    3
#define HWIO_IPA_SET_UC_IRQ_EE_n_ATTR                                                                  0x2
#define HWIO_IPA_SET_UC_IRQ_EE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_SET_UC_IRQ_EE_n_ADDR(n),val)
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_3_BMSK                                                     0x8
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_3_SHFT                                                     0x3
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_2_BMSK                                                     0x4
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_2_SHFT                                                     0x2
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_1_BMSK                                                     0x2
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_1_SHFT                                                     0x1
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_0_BMSK                                                     0x1
#define HWIO_IPA_SET_UC_IRQ_EE_n_SET_UC_IRQ_0_SHFT                                                     0x0

#define HWIO_IPA_SET_UC_IRQ_ALL_EES_ADDR                                                        (IPA_EE_REG_BASE      + 0x00002058)
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_PHYS                                                        (IPA_EE_REG_BASE_PHYS + 0x00002058)
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_OFFS                                                        (IPA_EE_REG_BASE_OFFS + 0x00002058)
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_RMSK                                                               0xf
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_ATTR                                                               0x2
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_OUT(v)      \
        out_dword(HWIO_IPA_SET_UC_IRQ_ALL_EES_ADDR,v)
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_3_BMSK                                                  0x8
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_3_SHFT                                                  0x3
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_2_BMSK                                                  0x4
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_2_SHFT                                                  0x2
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_1_BMSK                                                  0x2
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_1_SHFT                                                  0x1
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_0_BMSK                                                  0x1
#define HWIO_IPA_SET_UC_IRQ_ALL_EES_SET_UC_IRQ_0_SHFT                                                  0x0

#define HWIO_IPA_UCP_RESUME_ADDR                                                                (IPA_EE_REG_BASE      + 0x000030a0)
#define HWIO_IPA_UCP_RESUME_PHYS                                                                (IPA_EE_REG_BASE_PHYS + 0x000030a0)
#define HWIO_IPA_UCP_RESUME_OFFS                                                                (IPA_EE_REG_BASE_OFFS + 0x000030a0)
#define HWIO_IPA_UCP_RESUME_RMSK                                                                   0x11ff6
#define HWIO_IPA_UCP_RESUME_ATTR                                                                       0x2
#define HWIO_IPA_UCP_RESUME_OUT(v)      \
        out_dword(HWIO_IPA_UCP_RESUME_ADDR,v)
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_EXCEPTION_BMSK                                          0x10000
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_EXCEPTION_SHFT                                             0x10
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_DEST_PIPE_VALUE_BMSK                                     0x1f00
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_DEST_PIPE_VALUE_SHFT                                        0x8
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_BLIND_CHECKSUM_INVALIDATE_BMSK                             0x80
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_BLIND_CHECKSUM_INVALIDATE_SHFT                              0x7
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_BLIND_CHECKSUM_FIX_EN_BMSK                                 0x40
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_BLIND_CHECKSUM_FIX_EN_SHFT                                  0x6
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_TPORT_CHECKSUM_FIX_EN_BMSK                                 0x20
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_TPORT_CHECKSUM_FIX_EN_SHFT                                  0x5
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_IP_CHECKSUM_FIX_EN_BMSK                                    0x10
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_IP_CHECKSUM_FIX_EN_SHFT                                     0x4
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_DEST_PIPE_OVERRIDE_BMSK                                     0x4
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_DEST_PIPE_OVERRIDE_SHFT                                     0x2
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_IPH_SCND_EN_BMSK                                            0x2
#define HWIO_IPA_UCP_RESUME_IPA_UCP_RESUME_IPH_SCND_EN_SHFT                                            0x1

#define HWIO_IPA_PROC_UCP_CFG_ADDR                                                              (IPA_EE_REG_BASE      + 0x000030a4)
#define HWIO_IPA_PROC_UCP_CFG_PHYS                                                              (IPA_EE_REG_BASE_PHYS + 0x000030a4)
#define HWIO_IPA_PROC_UCP_CFG_OFFS                                                              (IPA_EE_REG_BASE_OFFS + 0x000030a4)
#define HWIO_IPA_PROC_UCP_CFG_RMSK                                                                     0x3
#define HWIO_IPA_PROC_UCP_CFG_ATTR                                                                     0x3
#define HWIO_IPA_PROC_UCP_CFG_IN          \
        in_dword_masked(HWIO_IPA_PROC_UCP_CFG_ADDR, HWIO_IPA_PROC_UCP_CFG_RMSK)
#define HWIO_IPA_PROC_UCP_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_PROC_UCP_CFG_ADDR, m)
#define HWIO_IPA_PROC_UCP_CFG_OUT(v)      \
        out_dword(HWIO_IPA_PROC_UCP_CFG_ADDR,v)
#define HWIO_IPA_PROC_UCP_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROC_UCP_CFG_ADDR,m,v,HWIO_IPA_PROC_UCP_CFG_IN)
#define HWIO_IPA_PROC_UCP_CFG_IPA_UCP_BLIND_INVALIDATE_TPORT_OFFSET_DISABLE_BMSK                       0x2
#define HWIO_IPA_PROC_UCP_CFG_IPA_UCP_BLIND_INVALIDATE_TPORT_OFFSET_DISABLE_SHFT                       0x1
#define HWIO_IPA_PROC_UCP_CFG_IPA_UCP_IRQ_SW_EVENTS_UC_MUX_EN_BMSK                                     0x1
#define HWIO_IPA_PROC_UCP_CFG_IPA_UCP_IRQ_SW_EVENTS_UC_MUX_EN_SHFT                                     0x0

#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_ADDR                                                (IPA_EE_REG_BASE      + 0x000030a8)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_PHYS                                                (IPA_EE_REG_BASE_PHYS + 0x000030a8)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_OFFS                                                (IPA_EE_REG_BASE_OFFS + 0x000030a8)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_RMSK                                                   0x1ffff
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_ATTR                                                       0x3
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_IN          \
        in_dword_masked(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_ADDR, HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_RMSK)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_ADDR, m)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_OUT(v)      \
        out_dword(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_ADDR,v)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_ADDR,m,v,HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_IN)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_IPA_UC_PKT_PROCESS_CONTEXT_BASE_BMSK                   0x1ffff
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_0_IPA_UC_PKT_PROCESS_CONTEXT_BASE_SHFT                       0x0

#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_ADDR                                                (IPA_EE_REG_BASE      + 0x000030ac)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_PHYS                                                (IPA_EE_REG_BASE_PHYS + 0x000030ac)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_OFFS                                                (IPA_EE_REG_BASE_OFFS + 0x000030ac)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_RMSK                                                   0x1ffff
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_ATTR                                                       0x3
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_IN          \
        in_dword_masked(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_ADDR, HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_RMSK)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_ADDR, m)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_OUT(v)      \
        out_dword(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_ADDR,v)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_ADDR,m,v,HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_IN)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_IPA_UC_PKT_PROCESS_PKT_BASE_BMSK                       0x1ffff
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_1_IPA_UC_PKT_PROCESS_PKT_BASE_SHFT                           0x0

#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_ADDR                                                (IPA_EE_REG_BASE      + 0x000030b0)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_PHYS                                                (IPA_EE_REG_BASE_PHYS + 0x000030b0)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_OFFS                                                (IPA_EE_REG_BASE_OFFS + 0x000030b0)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_RMSK                                                   0x1ffff
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_ATTR                                                       0x3
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_IN          \
        in_dword_masked(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_ADDR, HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_RMSK)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_ADDR, m)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_OUT(v)      \
        out_dword(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_ADDR,v)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_ADDR,m,v,HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_IN)
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_IPA_UC_PKT_PROCESS_HDR_BASE_BMSK                       0x1ffff
#define HWIO_IPA_UC_PKT_PROCESS_BASE_ADDR_2_IPA_UC_PKT_PROCESS_HDR_BASE_SHFT                           0x0

/*----------------------------------------------------------------------------
 * MODULE: IPA_DEBUG
 *--------------------------------------------------------------------------*/

#define IPA_DEBUG_REG_BASE                                                                       (IPA_IPA_WRAPPER_BASE      + 0x00042000)
#define IPA_DEBUG_REG_BASE_PHYS                                                                  (IPA_IPA_WRAPPER_BASE_PHYS + 0x00042000)
#define IPA_DEBUG_REG_BASE_OFFS                                                                  0x00042000

#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x00000000)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000000)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000000)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_RMSK                                                        0x3f
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_ATTR                                                         0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_STATUS_BMSK                                                 0x3f
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_STATUS_STATUS_SHFT                                                  0x0

#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ADDR                                            (IPA_DEBUG_REG_BASE      + 0x00000004)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_PHYS                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000004)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_OFFS                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000004)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_RMSK                                                 0x171
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ATTR                                                   0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                            0x100
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                              0x8
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                                  0x70
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                                   0x4
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                         0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                         0x0

#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000008)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000008)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000008)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_RMSK                                                       0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_ATTR                                                       0x3
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_MASK_BMSK                                                  0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_MASK_MASK_SHFT                                                  0x0

#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x0000000c)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x0000000c)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x0000000c)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_RMSK                                                      0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_ATTR                                                      0x3
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                                0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                                0x0

#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000010)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000010)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000010)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_RMSK                                                           0x11
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_ATTR                                                            0x2
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                       0x10
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                        0x4
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                              0x1
#define HWIO_IPA_HPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                              0x0

#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x00000014)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000014)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000014)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_RMSK                                                     0x1ffff
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_ATTR                                                         0x1
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_STATUS_BMSK                                              0x1ffff
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_STATUS_STATUS_SHFT                                                  0x0

#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ADDR                                            (IPA_DEBUG_REG_BASE      + 0x00000018)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_PHYS                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000018)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_OFFS                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000018)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_RMSK                                                0x11f1
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ATTR                                                   0x1
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                           0x1000
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                              0xc
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                                 0x1f0
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                                   0x4
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                         0x1
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                         0x0

#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x0000001c)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000001c)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000001c)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_RMSK                                                   0x1ffff
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_ATTR                                                       0x3
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_MASK_BMSK                                              0x1ffff
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_MASK_MASK_SHFT                                                  0x0

#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000020)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000020)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000020)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_RMSK                                                  0x1ffff
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_ATTR                                                      0x3
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                            0x1ffff
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                                0x0

#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000024)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000024)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000024)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_RMSK                                                          0x1f1
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_ATTR                                                            0x2
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                      0x1f0
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                        0x4
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                              0x1
#define HWIO_IPA_DPS_FTCH_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                              0x0

#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_ADDR                                            (IPA_DEBUG_REG_BASE      + 0x00000028)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_PHYS                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000028)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_OFFS                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000028)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_RMSK                                                   0x7
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_ATTR                                                   0x1
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_STATUS_BMSK                                            0x7
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_STATUS_STATUS_SHFT                                            0x0

#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_ADDR                                      (IPA_DEBUG_REG_BASE      + 0x0000002c)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_PHYS                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000002c)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_OFFS                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000002c)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_RMSK                                          0x1031
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_ATTR                                             0x1
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                     0x1000
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                        0xc
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                            0x30
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                             0x4
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                   0x1
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                   0x0

#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_ADDR                                          (IPA_DEBUG_REG_BASE      + 0x00000030)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_PHYS                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000030)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_OFFS                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000030)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_RMSK                                                 0x7
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_ATTR                                                 0x3
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_MASK_BMSK                                            0x7
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_MASK_MASK_SHFT                                            0x0

#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_ADDR                                         (IPA_DEBUG_REG_BASE      + 0x00000034)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_PHYS                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000034)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_OFFS                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000034)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_RMSK                                                0x7
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_ATTR                                                0x3
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                          0x7
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                          0x0

#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000038)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000038)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000038)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_RMSK                                                     0x31
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_ATTR                                                      0x2
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                 0x30
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                  0x4
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                        0x1
#define HWIO_IPA_RSRC_MNGR_FUNC_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                        0x0

#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_ADDR                                           (IPA_DEBUG_REG_BASE      + 0x0000003c)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_PHYS                                           (IPA_DEBUG_REG_BASE_PHYS + 0x0000003c)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_OFFS                                           (IPA_DEBUG_REG_BASE_OFFS + 0x0000003c)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_RMSK                                           0xffffffff
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_ATTR                                                  0x1
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_STATUS_BMSK                                    0xffffffff
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_STATUS_STATUS_SHFT                                           0x0

#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_ADDR                                     (IPA_DEBUG_REG_BASE      + 0x00000040)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_PHYS                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000040)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_OFFS                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000040)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_RMSK                                         0x11f1
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_ATTR                                            0x1
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                    0x1000
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                       0xc
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                          0x1f0
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                            0x4
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                  0x1
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                  0x0

#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_ADDR                                         (IPA_DEBUG_REG_BASE      + 0x00000044)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_PHYS                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000044)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_OFFS                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000044)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_RMSK                                         0xffffffff
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_ATTR                                                0x3
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_MASK_BMSK                                    0xffffffff
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_MASK_MASK_SHFT                                           0x0

#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_ADDR                                        (IPA_DEBUG_REG_BASE      + 0x00000048)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_PHYS                                        (IPA_DEBUG_REG_BASE_PHYS + 0x00000048)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_OFFS                                        (IPA_DEBUG_REG_BASE_OFFS + 0x00000048)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_RMSK                                        0xffffffff
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_ATTR                                               0x3
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                  0xffffffff
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                         0x0

#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_ADDR                                              (IPA_DEBUG_REG_BASE      + 0x0000004c)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_PHYS                                              (IPA_DEBUG_REG_BASE_PHYS + 0x0000004c)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_OFFS                                              (IPA_DEBUG_REG_BASE_OFFS + 0x0000004c)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_RMSK                                                   0x1f1
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_ATTR                                                     0x2
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                               0x1f0
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                 0x4
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                       0x1
#define HWIO_IPA_RSRC_MNGR_ALLOC_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                       0x0

#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_ADDR                                            (IPA_DEBUG_REG_BASE      + 0x00000050)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_PHYS                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000050)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_OFFS                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000050)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_RMSK                                            0xffffffff
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_ATTR                                                   0x1
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_STATUS_BMSK                                     0xffffffff
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_STATUS_STATUS_SHFT                                            0x0

#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_ADDR                                      (IPA_DEBUG_REG_BASE      + 0x00000054)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_PHYS                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000054)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_OFFS                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000054)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_RMSK                                          0x11f1
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_ATTR                                             0x1
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                     0x1000
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                        0xc
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                           0x1f0
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                             0x4
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                   0x1
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                   0x0

#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_ADDR                                          (IPA_DEBUG_REG_BASE      + 0x00000058)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_PHYS                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000058)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_OFFS                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000058)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_RMSK                                          0xffffffff
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_ATTR                                                 0x3
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_MASK_BMSK                                     0xffffffff
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_MASK_MASK_SHFT                                            0x0

#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_ADDR                                         (IPA_DEBUG_REG_BASE      + 0x0000005c)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_PHYS                                         (IPA_DEBUG_REG_BASE_PHYS + 0x0000005c)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_OFFS                                         (IPA_DEBUG_REG_BASE_OFFS + 0x0000005c)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_RMSK                                         0xffffffff
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_ATTR                                                0x3
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                   0xffffffff
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                          0x0

#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000060)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000060)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000060)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_RMSK                                                    0x1f1
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_ATTR                                                      0x2
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                0x1f0
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                  0x4
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                        0x1
#define HWIO_IPA_RSRC_MNGR_SRCH_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                        0x0

#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000064)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000064)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000064)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_RMSK                                             0xffffffff
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_ATTR                                                    0x1
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_STATUS_BMSK                                      0xffffffff
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_STATUS_STATUS_SHFT                                             0x0

#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_ADDR                                       (IPA_DEBUG_REG_BASE      + 0x00000068)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_PHYS                                       (IPA_DEBUG_REG_BASE_PHYS + 0x00000068)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_OFFS                                       (IPA_DEBUG_REG_BASE_OFFS + 0x00000068)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_RMSK                                           0x11f1
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_ATTR                                              0x1
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                      0x1000
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                         0xc
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                            0x1f0
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                              0x4
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                    0x1
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                    0x0

#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_ADDR                                           (IPA_DEBUG_REG_BASE      + 0x0000006c)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_PHYS                                           (IPA_DEBUG_REG_BASE_PHYS + 0x0000006c)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_OFFS                                           (IPA_DEBUG_REG_BASE_OFFS + 0x0000006c)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_RMSK                                           0xffffffff
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_ATTR                                                  0x3
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_MASK_BMSK                                      0xffffffff
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_MASK_MASK_SHFT                                             0x0

#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_ADDR                                          (IPA_DEBUG_REG_BASE      + 0x00000070)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_PHYS                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000070)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_OFFS                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000070)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_RMSK                                          0xffffffff
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_ATTR                                                 0x3
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                    0xffffffff
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                           0x0

#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000074)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000074)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000074)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_RMSK                                                     0x1f1
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_ATTR                                                       0x2
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                 0x1f0
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                   0x4
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                         0x1
#define HWIO_IPA_RSRC_MNGR_REL_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                         0x0

#define HWIO_IPA_TX_ARB_DEBUG_STATUS_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x00000078)
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x00000078)
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x00000078)
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_RMSK                                                           0x1ffff
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_ATTR                                                               0x1
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_TX_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_STATUS_BMSK                                                    0x1ffff
#define HWIO_IPA_TX_ARB_DEBUG_STATUS_STATUS_SHFT                                                        0x0

#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x0000007c)
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x0000007c)
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x0000007c)
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_RMSK                                                      0x11f1
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_ATTR                                                         0x1
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                                 0x1000
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                                    0xc
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                                       0x1f0
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                                         0x4
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                               0x1
#define HWIO_IPA_TX_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                               0x0

#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000080)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000080)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000080)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_RMSK                                                         0x1ffff
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_ATTR                                                             0x3
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_MASK_BMSK                                                    0x1ffff
#define HWIO_IPA_TX_ARB_DEBUG_CFG_MASK_MASK_SHFT                                                        0x0

#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000084)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000084)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000084)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_RMSK                                                        0x1ffff
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_ATTR                                                            0x3
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                                  0x1ffff
#define HWIO_IPA_TX_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                                      0x0

#define HWIO_IPA_TX_ARB_DEBUG_CMD_ADDR                                                           (IPA_DEBUG_REG_BASE      + 0x00000088)
#define HWIO_IPA_TX_ARB_DEBUG_CMD_PHYS                                                           (IPA_DEBUG_REG_BASE_PHYS + 0x00000088)
#define HWIO_IPA_TX_ARB_DEBUG_CMD_OFFS                                                           (IPA_DEBUG_REG_BASE_OFFS + 0x00000088)
#define HWIO_IPA_TX_ARB_DEBUG_CMD_RMSK                                                                0x1f1
#define HWIO_IPA_TX_ARB_DEBUG_CMD_ATTR                                                                  0x2
#define HWIO_IPA_TX_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_TX_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_TX_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                            0x1f0
#define HWIO_IPA_TX_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                              0x4
#define HWIO_IPA_TX_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                                    0x1
#define HWIO_IPA_TX_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                                    0x0

#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000008c)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000008c)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000008c)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_RMSK                                                         0xff
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_ATTR                                                          0x1
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_STATUS_BMSK                                                  0xff
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_STATUS_STATUS_SHFT                                                   0x0

#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000090)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000090)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000090)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_RMSK                                                 0x1071
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ATTR                                                    0x1
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                            0x1000
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                               0xc
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                                   0x70
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                                    0x4
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                          0x1
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                          0x0

#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000094)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000094)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000094)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_RMSK                                                       0xff
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_ATTR                                                        0x3
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_MASK_BMSK                                                  0xff
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_MASK_MASK_SHFT                                                   0x0

#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000098)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000098)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000098)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_RMSK                                                      0xff
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_ATTR                                                       0x3
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                                0xff
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                                 0x0

#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000009c)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000009c)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000009c)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_RMSK                                                            0x71
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_ATTR                                                             0x2
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                        0x70
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                         0x4
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                               0x1
#define HWIO_IPA_HPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                               0x0

#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000100)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000100)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000100)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_RMSK                                                         0xff
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_ATTR                                                          0x1
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_ADDR, HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_RMSK)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_ADDR, m)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_STATUS_BMSK                                                  0xff
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_STATUS_STATUS_SHFT                                                   0x0

#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000104)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000104)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000104)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_RMSK                                                 0x1071
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ATTR                                                    0x1
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ADDR, HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_RMSK)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_ADDR, m)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_BMSK                            0x1000
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_RELEASE_STATUS_SHFT                               0xc
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_BMSK                                   0x70
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_INDEX_SHFT                                    0x4
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_BMSK                                          0x1
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_BLOCK_STATUS_BLOCK_IRQ_SHFT                                          0x0

#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000108)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000108)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000108)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_RMSK                                                       0xff
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_ATTR                                                        0x3
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR, HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_RMSK)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR, m)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_OUT(v)      \
        out_dword(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR,v)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_ADDR,m,v,HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_IN)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_MASK_BMSK                                                  0xff
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_MASK_MASK_SHFT                                                   0x0

#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x0000010c)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000010c)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000010c)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_RMSK                                                      0xff
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_ATTR                                                       0x3
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR, HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_RMSK)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR, m)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_OUT(v)      \
        out_dword(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR,v)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_ADDR,m,v,HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_IN)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_BLOCK_BMSK                                                0xff
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CFG_BLOCK_BLOCK_SHFT                                                 0x0

#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000110)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000110)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000110)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_RMSK                                                            0x71
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_ATTR                                                             0x2
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_OUT(v)      \
        out_dword(HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_ADDR,v)
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_BMSK                                        0x70
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_INDEX_SHFT                                         0x4
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_BMSK                                               0x1
#define HWIO_IPA_DPS_SEQ_ARB_DEBUG_CMD_BLOCK_RELEASE_SHFT                                               0x0

#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ADDR                                              (IPA_DEBUG_REG_BASE      + 0x00000114)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_PHYS                                              (IPA_DEBUG_REG_BASE_PHYS + 0x00000114)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_OFFS                                              (IPA_DEBUG_REG_BASE_OFFS + 0x00000114)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_RMSK                                               0x13f3f17
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ATTR                                                     0x3
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ADDR, HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_RMSK)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ADDR,m,v,HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_IN)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_HOLD_BMSK                                    0x1000000
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_HOLD_SHFT                                         0x18
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_LIST_ID_BMSK                                  0x3f0000
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_LIST_ID_SHFT                                      0x10
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_RSRC_ID_CURR_BMSK                               0x3f00
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_RSRC_ID_CURR_SHFT                                  0x8
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_RSRC_GRP_BMSK                                     0x10
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_RSRC_GRP_SHFT                                      0x4
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_RSRC_TYPE_BMSK                                     0x7
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_ALLOC_CFG_ALLOC_RSRC_TYPE_SHFT                                     0x0

#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000118)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000118)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000118)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_RMSK                                                  0x3f7f7
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_ATTR                                                      0x3
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_ADDR, HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_RMSK)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_ADDR,m,v,HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_IN)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_SRCH_LIST_ID_BMSK                                     0x3f000
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_SRCH_LIST_ID_SHFT                                         0xc
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_SRCH_RSRC_CNT_BMSK                                      0x7f0
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_SRCH_RSRC_CNT_SHFT                                        0x4
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_SRCH_RSRC_TYPE_BMSK                                       0x7
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_SRCH_CFG_SRCH_RSRC_TYPE_SHFT                                       0x0

#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x0000011c)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000011c)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000011c)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_RMSK                                                  0x3f3f17
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_ATTR                                                       0x3
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_ADDR, HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_RMSK)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_ADDR,m,v,HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_IN)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_LIST_ID_BMSK                                      0x3f0000
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_LIST_ID_SHFT                                          0x10
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_RSRC_ID_BMSK                                        0x3f00
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_RSRC_ID_SHFT                                           0x8
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_RSRC_GRP_BMSK                                         0x10
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_RSRC_GRP_SHFT                                          0x4
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_RSRC_TYPE_BMSK                                         0x7
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_REL_CFG_REL_RSRC_TYPE_SHFT                                         0x0

#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x00000120)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x00000120)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x00000120)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_RMSK                                                           0x7
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_ATTR                                                           0x2
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_REL_VALID_BMSK                                                 0x4
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_REL_VALID_SHFT                                                 0x2
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_SRCH_VALID_BMSK                                                0x2
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_SRCH_VALID_SHFT                                                0x1
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_ALLOC_VALID_BMSK                                               0x1
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_CMD_ALLOC_VALID_SHFT                                               0x0

#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000124)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000124)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000124)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_RMSK                                                    0x3f3f7
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ATTR                                                        0x1
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ADDR, HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_RMSK)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_SRCH_RSRC_ID_NEXT_BMSK                                  0x3f000
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_SRCH_RSRC_ID_NEXT_SHFT                                      0xc
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ALLOC_RSRC_ID_NEXT_BMSK                                   0x3f0
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ALLOC_RSRC_ID_NEXT_SHFT                                     0x4
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_REL_READY_BMSK                                              0x4
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_REL_READY_SHFT                                              0x2
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_SRCH_READY_BMSK                                             0x2
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_SRCH_READY_SHFT                                             0x1
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ALLOC_READY_BMSK                                            0x1
#define HWIO_IPA_RSRC_MNGR_SW_ACCESS_STATUS_ALLOC_READY_SHFT                                            0x0

#define HWIO_IPA_RSRC_MNGR_DB_CFG_ADDR                                                           (IPA_DEBUG_REG_BASE      + 0x00000128)
#define HWIO_IPA_RSRC_MNGR_DB_CFG_PHYS                                                           (IPA_DEBUG_REG_BASE_PHYS + 0x00000128)
#define HWIO_IPA_RSRC_MNGR_DB_CFG_OFFS                                                           (IPA_DEBUG_REG_BASE_OFFS + 0x00000128)
#define HWIO_IPA_RSRC_MNGR_DB_CFG_RMSK                                                               0x3f71
#define HWIO_IPA_RSRC_MNGR_DB_CFG_ATTR                                                                  0x3
#define HWIO_IPA_RSRC_MNGR_DB_CFG_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_DB_CFG_ADDR, HWIO_IPA_RSRC_MNGR_DB_CFG_RMSK)
#define HWIO_IPA_RSRC_MNGR_DB_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_DB_CFG_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_DB_CFG_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_MNGR_DB_CFG_ADDR,v)
#define HWIO_IPA_RSRC_MNGR_DB_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_MNGR_DB_CFG_ADDR,m,v,HWIO_IPA_RSRC_MNGR_DB_CFG_IN)
#define HWIO_IPA_RSRC_MNGR_DB_CFG_RSRC_ID_SEL_BMSK                                                   0x3f00
#define HWIO_IPA_RSRC_MNGR_DB_CFG_RSRC_ID_SEL_SHFT                                                      0x8
#define HWIO_IPA_RSRC_MNGR_DB_CFG_RSRC_TYPE_SEL_BMSK                                                   0x70
#define HWIO_IPA_RSRC_MNGR_DB_CFG_RSRC_TYPE_SEL_SHFT                                                    0x4
#define HWIO_IPA_RSRC_MNGR_DB_CFG_RSRC_GRP_SEL_BMSK                                                     0x1
#define HWIO_IPA_RSRC_MNGR_DB_CFG_RSRC_GRP_SEL_SHFT                                                     0x0

#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x0000012c)
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x0000012c)
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x0000012c)
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RMSK                                                          0x3f3
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_ATTR                                                            0x1
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_ADDR, HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RMSK)
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RSRC_NEXT_INDEX_BMSK                                          0x3f0
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RSRC_NEXT_INDEX_SHFT                                            0x4
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RSRC_NEXT_VALID_BMSK                                            0x2
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RSRC_NEXT_VALID_SHFT                                            0x1
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RSRC_OCCUPIED_BMSK                                              0x1
#define HWIO_IPA_RSRC_MNGR_DB_RSRC_READ_RSRC_OCCUPIED_SHFT                                              0x0

#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000130)
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000130)
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000130)
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RMSK                                                      0x7f7f3f3
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_ATTR                                                            0x1
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_DB_LIST_READ_ADDR, HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RMSK)
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_DB_LIST_READ_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_ENTRY_CNT_BMSK                                  0x7f00000
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_ENTRY_CNT_SHFT                                       0x14
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_HEAD_CNT_BMSK                                     0x7f000
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_HEAD_CNT_SHFT                                         0xc
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_HEAD_RSRC_BMSK                                      0x3f0
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_HEAD_RSRC_SHFT                                        0x4
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_HOLD_BMSK                                             0x2
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_HOLD_SHFT                                             0x1
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_VALID_BMSK                                            0x1
#define HWIO_IPA_RSRC_MNGR_DB_LIST_READ_RSRC_LIST_VALID_SHFT                                            0x0

#define HWIO_IPA_RSRC_MNGR_CONTEXTS_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x00000134)
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000134)
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000134)
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_RMSK                                                             0xffff
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_ATTR                                                                0x1
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_IN          \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_CONTEXTS_ADDR, HWIO_IPA_RSRC_MNGR_CONTEXTS_RMSK)
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_MNGR_CONTEXTS_ADDR, m)
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_RSRC_OCCUPIED_CONTEXTS_BITMAP_BMSK                               0xffff
#define HWIO_IPA_RSRC_MNGR_CONTEXTS_RSRC_OCCUPIED_CONTEXTS_BITMAP_SHFT                                  0x0

#define HWIO_IPA_BRESP_DB_CFG_ADDR                                                               (IPA_DEBUG_REG_BASE      + 0x00000138)
#define HWIO_IPA_BRESP_DB_CFG_PHYS                                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000138)
#define HWIO_IPA_BRESP_DB_CFG_OFFS                                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000138)
#define HWIO_IPA_BRESP_DB_CFG_RMSK                                                                     0xff
#define HWIO_IPA_BRESP_DB_CFG_ATTR                                                                      0x3
#define HWIO_IPA_BRESP_DB_CFG_IN          \
        in_dword_masked(HWIO_IPA_BRESP_DB_CFG_ADDR, HWIO_IPA_BRESP_DB_CFG_RMSK)
#define HWIO_IPA_BRESP_DB_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_BRESP_DB_CFG_ADDR, m)
#define HWIO_IPA_BRESP_DB_CFG_OUT(v)      \
        out_dword(HWIO_IPA_BRESP_DB_CFG_ADDR,v)
#define HWIO_IPA_BRESP_DB_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_BRESP_DB_CFG_ADDR,m,v,HWIO_IPA_BRESP_DB_CFG_IN)
#define HWIO_IPA_BRESP_DB_CFG_SEL_PIPE_BMSK                                                            0xf8
#define HWIO_IPA_BRESP_DB_CFG_SEL_PIPE_SHFT                                                             0x3
#define HWIO_IPA_BRESP_DB_CFG_SEL_ENTRY_BMSK                                                            0x7
#define HWIO_IPA_BRESP_DB_CFG_SEL_ENTRY_SHFT                                                            0x0

#define HWIO_IPA_BRESP_DB_DATA_ADDR                                                              (IPA_DEBUG_REG_BASE      + 0x0000013c)
#define HWIO_IPA_BRESP_DB_DATA_PHYS                                                              (IPA_DEBUG_REG_BASE_PHYS + 0x0000013c)
#define HWIO_IPA_BRESP_DB_DATA_OFFS                                                              (IPA_DEBUG_REG_BASE_OFFS + 0x0000013c)
#define HWIO_IPA_BRESP_DB_DATA_RMSK                                                              0xffffffff
#define HWIO_IPA_BRESP_DB_DATA_ATTR                                                                     0x1
#define HWIO_IPA_BRESP_DB_DATA_IN          \
        in_dword_masked(HWIO_IPA_BRESP_DB_DATA_ADDR, HWIO_IPA_BRESP_DB_DATA_RMSK)
#define HWIO_IPA_BRESP_DB_DATA_INM(m)      \
        in_dword_masked(HWIO_IPA_BRESP_DB_DATA_ADDR, m)
#define HWIO_IPA_BRESP_DB_DATA_DATA_BMSK                                                         0xffffffff
#define HWIO_IPA_BRESP_DB_DATA_DATA_SHFT                                                                0x0

#define HWIO_IPA_DEBUG_DATA_ADDR                                                                 (IPA_DEBUG_REG_BASE      + 0x00000204)
#define HWIO_IPA_DEBUG_DATA_PHYS                                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000204)
#define HWIO_IPA_DEBUG_DATA_OFFS                                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000204)
#define HWIO_IPA_DEBUG_DATA_RMSK                                                                 0xffffffff
#define HWIO_IPA_DEBUG_DATA_ATTR                                                                        0x1
#define HWIO_IPA_DEBUG_DATA_IN          \
        in_dword_masked(HWIO_IPA_DEBUG_DATA_ADDR, HWIO_IPA_DEBUG_DATA_RMSK)
#define HWIO_IPA_DEBUG_DATA_INM(m)      \
        in_dword_masked(HWIO_IPA_DEBUG_DATA_ADDR, m)
#define HWIO_IPA_DEBUG_DATA_DEBUG_DATA_BMSK                                                      0xffffffff
#define HWIO_IPA_DEBUG_DATA_DEBUG_DATA_SHFT                                                             0x0

#define HWIO_IPA_TESTBUS_SEL_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x00000208)
#define HWIO_IPA_TESTBUS_SEL_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000208)
#define HWIO_IPA_TESTBUS_SEL_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000208)
#define HWIO_IPA_TESTBUS_SEL_RMSK                                                                 0x1fffff1
#define HWIO_IPA_TESTBUS_SEL_ATTR                                                                       0x3
#define HWIO_IPA_TESTBUS_SEL_IN          \
        in_dword_masked(HWIO_IPA_TESTBUS_SEL_ADDR, HWIO_IPA_TESTBUS_SEL_RMSK)
#define HWIO_IPA_TESTBUS_SEL_INM(m)      \
        in_dword_masked(HWIO_IPA_TESTBUS_SEL_ADDR, m)
#define HWIO_IPA_TESTBUS_SEL_OUT(v)      \
        out_dword(HWIO_IPA_TESTBUS_SEL_ADDR,v)
#define HWIO_IPA_TESTBUS_SEL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TESTBUS_SEL_ADDR,m,v,HWIO_IPA_TESTBUS_SEL_IN)
#define HWIO_IPA_TESTBUS_SEL_PIPE_SELECT_BMSK                                                     0x1f00000
#define HWIO_IPA_TESTBUS_SEL_PIPE_SELECT_SHFT                                                          0x14
#define HWIO_IPA_TESTBUS_SEL_INTERNAL_BLOCK_SELECT_BMSK                                             0xff000
#define HWIO_IPA_TESTBUS_SEL_INTERNAL_BLOCK_SELECT_SHFT                                                 0xc
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_BMSK                                               0xff0
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_SHFT                                                 0x4
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_RX_FVAL                                          0x0
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_TX0_FVAL                                         0x1
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_FRAG_FVAL                                        0x2
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_UCP_FVAL                                         0x3
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_ENQUEUER_FVAL                                    0x4
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_ROUTER_FVAL                                      0x5
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_PKT_PARSER_FVAL                                  0x6
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_FILTER_NAT_FVAL                                  0x7
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_HDRI_RSRCREL_FVAL                                0x8
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_AHB2AHB_FVAL                                     0x9
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_MAXI2AXI_FVAL                                    0xa
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_DPS_DCMP_FVAL                                        0xb
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_DPS_DISPATCHER_FVAL                                  0xc
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_DPS_D_DCPH_FVAL                                      0xd
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_GSI_TEST_BUS_FVAL                                    0xe
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_DEADBEAF_FVAL                                        0xf
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_MISC_FVAL                                       0x10
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_STTS_SNIFFER_FVAL                               0x11
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_QMB_0_FVAL                                      0x12
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_QMB_1_FVAL                                      0x13
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_UC_ACKQ_FVAL                                    0x14
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_RX_ACKQ_FVAL                                    0x15
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_TX1_FVAL                                        0x16
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_H_DCPH_FVAL                                     0x17
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_RX_HPS_CMDQ_FVAL                                    0x18
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_DPS_CMDQ_FVAL                                   0x19
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_DPS_TX_CMDQ_FVAL                                    0x1a
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_CMDQ_L_FVAL                                     0x1b
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_RX_LEGACY_CMDQ_INT_FVAL                         0x1c
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_CTX_HANDLER_FVAL                                0x1d
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_GSI_FVAL                                        0x1e
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_ACK_MNGR_CMDQ_FVAL                                  0x1f
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_ENDP_INIT_CTRL_SUSPEND_FVAL                         0x20
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_ENDP_INIT_CTRL_DELAY_VEC_FVAL                       0x21
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_ACL_WRAPPER_FVAL                                    0x22
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_TX_WRAPPER_FVAL                                 0x23
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_AHB2AHB_BRIDGE_FVAL                                 0x24
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_RSRC_TYPE_FVAL                                      0x31
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_RSRC_FVAL                                           0x32
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_ACKMNGR_FVAL                                        0x33
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_SEQ_FVAL                                        0x34
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_DPS_SEQ_FVAL                                        0x35
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_FTCH_FVAL                                       0x36
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_DPS_FTCH_FVAL                                       0x37
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_HPS_D_DCPH_2_FVAL                                   0x38
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_NTF_TX_CMDQ_FVAL                                    0x39
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_PROD_ACK_MNGR_CMDQ_FVAL                             0x3a
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_PROD_ACKMNGR_FVAL                                   0x3b
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_GSI_AHB2AHB_FVAL                                0x3c
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_MAXI2AXI_PCIE_FVAL                              0x3d
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_QSB2AXI_FVAL                                    0x3e
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_UC_FVAL                                         0x3f
#define HWIO_IPA_TESTBUS_SEL_EXTERNAL_BLOCK_SELECT_IPA_GSI_SPLITTER_RAM_SLAVEWAY_FVAL                  0x46
#define HWIO_IPA_TESTBUS_SEL_TESTBUS_EN_BMSK                                                            0x1
#define HWIO_IPA_TESTBUS_SEL_TESTBUS_EN_SHFT                                                            0x0

#define HWIO_IPA_STEP_MODE_BREAKPOINTS_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000020c)
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000020c)
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000020c)
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_RMSK                                                      0xffffffff
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_ATTR                                                             0x3
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_BREAKPOINTS_ADDR, HWIO_IPA_STEP_MODE_BREAKPOINTS_RMSK)
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_BREAKPOINTS_ADDR, m)
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_OUT(v)      \
        out_dword(HWIO_IPA_STEP_MODE_BREAKPOINTS_ADDR,v)
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_STEP_MODE_BREAKPOINTS_ADDR,m,v,HWIO_IPA_STEP_MODE_BREAKPOINTS_IN)
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_HW_EN_BMSK                                                0xffffffff
#define HWIO_IPA_STEP_MODE_BREAKPOINTS_HW_EN_SHFT                                                       0x0

#define HWIO_IPA_STEP_MODE_STATUS_ADDR                                                           (IPA_DEBUG_REG_BASE      + 0x00000210)
#define HWIO_IPA_STEP_MODE_STATUS_PHYS                                                           (IPA_DEBUG_REG_BASE_PHYS + 0x00000210)
#define HWIO_IPA_STEP_MODE_STATUS_OFFS                                                           (IPA_DEBUG_REG_BASE_OFFS + 0x00000210)
#define HWIO_IPA_STEP_MODE_STATUS_RMSK                                                           0xffffffff
#define HWIO_IPA_STEP_MODE_STATUS_ATTR                                                                  0x1
#define HWIO_IPA_STEP_MODE_STATUS_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_STATUS_ADDR, HWIO_IPA_STEP_MODE_STATUS_RMSK)
#define HWIO_IPA_STEP_MODE_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_STATUS_ADDR, m)
#define HWIO_IPA_STEP_MODE_STATUS_HW_EN_BMSK                                                     0xffffffff
#define HWIO_IPA_STEP_MODE_STATUS_HW_EN_SHFT                                                            0x0

#define HWIO_IPA_STEP_MODE_GO_ADDR                                                               (IPA_DEBUG_REG_BASE      + 0x00000214)
#define HWIO_IPA_STEP_MODE_GO_PHYS                                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000214)
#define HWIO_IPA_STEP_MODE_GO_OFFS                                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000214)
#define HWIO_IPA_STEP_MODE_GO_RMSK                                                               0xffffffff
#define HWIO_IPA_STEP_MODE_GO_ATTR                                                                      0x2
#define HWIO_IPA_STEP_MODE_GO_OUT(v)      \
        out_dword(HWIO_IPA_STEP_MODE_GO_ADDR,v)
#define HWIO_IPA_STEP_MODE_GO_HW_EN_BMSK                                                         0xffffffff
#define HWIO_IPA_STEP_MODE_GO_HW_EN_SHFT                                                                0x0

#define HWIO_IPA_HW_EVENTS_CFG_ADDR                                                              (IPA_DEBUG_REG_BASE      + 0x00000218)
#define HWIO_IPA_HW_EVENTS_CFG_PHYS                                                              (IPA_DEBUG_REG_BASE_PHYS + 0x00000218)
#define HWIO_IPA_HW_EVENTS_CFG_OFFS                                                              (IPA_DEBUG_REG_BASE_OFFS + 0x00000218)
#define HWIO_IPA_HW_EVENTS_CFG_RMSK                                                                   0x1ff
#define HWIO_IPA_HW_EVENTS_CFG_ATTR                                                                     0x3
#define HWIO_IPA_HW_EVENTS_CFG_IN          \
        in_dword_masked(HWIO_IPA_HW_EVENTS_CFG_ADDR, HWIO_IPA_HW_EVENTS_CFG_RMSK)
#define HWIO_IPA_HW_EVENTS_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_HW_EVENTS_CFG_ADDR, m)
#define HWIO_IPA_HW_EVENTS_CFG_OUT(v)      \
        out_dword(HWIO_IPA_HW_EVENTS_CFG_ADDR,v)
#define HWIO_IPA_HW_EVENTS_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HW_EVENTS_CFG_ADDR,m,v,HWIO_IPA_HW_EVENTS_CFG_IN)
#define HWIO_IPA_HW_EVENTS_CFG_RX_EVENTS_PIPE_SELECT_BMSK                                             0x1f0
#define HWIO_IPA_HW_EVENTS_CFG_RX_EVENTS_PIPE_SELECT_SHFT                                               0x4
#define HWIO_IPA_HW_EVENTS_CFG_HW_EVENTS_SELECT_BMSK                                                    0xf
#define HWIO_IPA_HW_EVENTS_CFG_HW_EVENTS_SELECT_SHFT                                                    0x0

#define HWIO_IPA_LOG_ADDR                                                                        (IPA_DEBUG_REG_BASE      + 0x0000021c)
#define HWIO_IPA_LOG_PHYS                                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x0000021c)
#define HWIO_IPA_LOG_OFFS                                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x0000021c)
#define HWIO_IPA_LOG_RMSK                                                                          0x3ff1f2
#define HWIO_IPA_LOG_ATTR                                                                               0x3
#define HWIO_IPA_LOG_IN          \
        in_dword_masked(HWIO_IPA_LOG_ADDR, HWIO_IPA_LOG_RMSK)
#define HWIO_IPA_LOG_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_ADDR, m)
#define HWIO_IPA_LOG_OUT(v)      \
        out_dword(HWIO_IPA_LOG_ADDR,v)
#define HWIO_IPA_LOG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_ADDR,m,v,HWIO_IPA_LOG_IN)
#define HWIO_IPA_LOG_LOG_DPL_L2_REMOVE_EN_BMSK                                                     0x200000
#define HWIO_IPA_LOG_LOG_DPL_L2_REMOVE_EN_SHFT                                                         0x15
#define HWIO_IPA_LOG_LOG_REDUCTION_EN_BMSK                                                         0x100000
#define HWIO_IPA_LOG_LOG_REDUCTION_EN_SHFT                                                             0x14
#define HWIO_IPA_LOG_LOG_LENGTH_BMSK                                                                0xff000
#define HWIO_IPA_LOG_LOG_LENGTH_SHFT                                                                    0xc
#define HWIO_IPA_LOG_LOG_PIPE_BMSK                                                                    0x1f0
#define HWIO_IPA_LOG_LOG_PIPE_SHFT                                                                      0x4
#define HWIO_IPA_LOG_LOG_EN_BMSK                                                                        0x2
#define HWIO_IPA_LOG_LOG_EN_SHFT                                                                        0x1

#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x00000224)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x00000224)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x00000224)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_RMSK                                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_ATTR                                                               0x3
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_ADDR, HWIO_IPA_LOG_BUF_HW_CMD_ADDR_RMSK)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_ADDR,v)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_ADDR,m,v,HWIO_IPA_LOG_BUF_HW_CMD_ADDR_IN)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_START_ADDR_BMSK                                             0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_START_ADDR_SHFT                                                    0x0

#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x00000228)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x00000228)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x00000228)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_RMSK                                                    0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_ATTR                                                           0x3
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_ADDR, HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_RMSK)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_ADDR,v)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_ADDR,m,v,HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_IN)
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_START_ADDR_BMSK                                         0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_ADDR_MSB_START_ADDR_SHFT                                                0x0

#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000022c)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000022c)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000022c)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_RMSK                                                   0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_ATTR                                                          0x1
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_ADDR, HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_RMSK)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_WRITR_ADDR_BMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_WRITR_ADDR_SHFT                                               0x0

#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000230)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000230)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000230)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_RMSK                                               0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_ATTR                                                      0x1
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_ADDR, HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_RMSK)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_WRITR_ADDR_BMSK                                    0xffffffff
#define HWIO_IPA_LOG_BUF_HW_CMD_WRITE_PTR_MSB_WRITR_ADDR_SHFT                                           0x0

#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x00000234)
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000234)
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000234)
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_RMSK                                                            0x3ffff
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_ATTR                                                                0x3
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_CFG_ADDR, HWIO_IPA_LOG_BUF_HW_CMD_CFG_RMSK)
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_CFG_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_HW_CMD_CFG_ADDR,v)
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_CMD_CFG_ADDR,m,v,HWIO_IPA_LOG_BUF_HW_CMD_CFG_IN)
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_SKIP_DDR_DMA_BMSK                                               0x20000
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_SKIP_DDR_DMA_SHFT                                                  0x11
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_ENABLE_BMSK                                                     0x10000
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_ENABLE_SHFT                                                        0x10
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_SIZE_BMSK                                                        0xffff
#define HWIO_IPA_LOG_BUF_HW_CMD_CFG_SIZE_SHFT                                                           0x0

#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000238)
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000238)
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000238)
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_RMSK                                                     0xbfff3fff
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_ATTR                                                            0x1
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_ADDR, HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_RMSK)
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_SKIP_DDR_WRAP_HAPPENED_BMSK                              0x80000000
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_SKIP_DDR_WRAP_HAPPENED_SHFT                                    0x1f
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_WRITE_PTR_BMSK                                           0x3fff0000
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_WRITE_PTR_SHFT                                                 0x10
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_READ_PTR_BMSK                                                0x3fff
#define HWIO_IPA_LOG_BUF_HW_CMD_RAM_PTR_READ_PTR_SHFT                                                   0x0

#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x0000023c)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000023c)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000023c)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_RMSK                                                0xffffffff
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ATTR                                                       0x3
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ADDR, HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_RMSK)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ADDR, m)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_OUT(v)      \
        out_dword(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ADDR,v)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ADDR,m,v,HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_IN)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ADDR_LSB_BMSK                                       0xffffffff
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_LSB_ADDR_LSB_SHFT                                              0x0

#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000240)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000240)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000240)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_RMSK                                                0xffffffff
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ATTR                                                       0x3
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ADDR, HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_RMSK)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ADDR, m)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_OUT(v)      \
        out_dword(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ADDR,v)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ADDR,m,v,HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_IN)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ADDR_MSB_BMSK                                       0xffffffff
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_MSB_ADDR_MSB_SHFT                                              0x0

#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000244)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000244)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000244)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_RMSK                                                0xfffff
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_ATTR                                                    0x1
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_ADDR, HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_RMSK)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_ADDR, m)
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_REP_F_BMSK                                          0x80000
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_REP_F_SHFT                                             0x13
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_OPCODE_F_BMSK                                       0x60000
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_OPCODE_F_SHFT                                          0x11
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_SRC_PIPE_F_BMSK                                     0x1f000
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_SRC_PIPE_F_SHFT                                         0xc
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_SRC_ID_F_BMSK                                         0xff0
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_SRC_ID_F_SHFT                                           0x4
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_CTX_ID_F_BMSK                                           0xf
#define HWIO_IPA_STEP_MODE_HFETCHER_ADDR_RESULT_CTX_ID_F_SHFT                                           0x0

#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x00000248)
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000248)
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000248)
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_RMSK                                                  0xffffffff
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ATTR                                                         0x3
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ADDR, HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_RMSK)
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ADDR, m)
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_OUT(v)      \
        out_dword(HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ADDR,v)
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ADDR,m,v,HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_IN)
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ACL_ID_V_BMSK                                         0x80000000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ACL_ID_V_SHFT                                               0x1f
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_REP_V_BMSK                                            0x40000000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_REP_V_SHFT                                                  0x1e
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_OPCODE_V_BMSK                                         0x20000000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_OPCODE_V_SHFT                                               0x1d
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_PIPE_V_BMSK                                       0x10000000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_PIPE_V_SHFT                                             0x1c
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_ID_V_BMSK                                          0x8000000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_ID_V_SHFT                                               0x1b
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_CTX_ID_V_BMSK                                          0x4000000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_CTX_ID_V_SHFT                                               0x1a
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ACL_ID_F_BMSK                                          0x3f00000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_ACL_ID_F_SHFT                                               0x14
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_REP_F_BMSK                                               0x80000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_REP_F_SHFT                                                  0x13
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_OPCODE_F_BMSK                                            0x60000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_OPCODE_F_SHFT                                               0x11
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_PIPE_F_BMSK                                          0x1f000
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_PIPE_F_SHFT                                              0xc
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_ID_F_BMSK                                              0xff0
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_SRC_ID_F_SHFT                                                0x4
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_CTX_ID_F_BMSK                                                0xf
#define HWIO_IPA_STEP_MODE_HSEQ_BREAKPOINT_CTX_ID_F_SHFT                                                0x0

#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000024c)
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000024c)
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000024c)
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_RMSK                                                       0x3ffffff
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_ATTR                                                             0x1
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_HSEQ_STATUS_ADDR, HWIO_IPA_STEP_MODE_HSEQ_STATUS_RMSK)
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_HSEQ_STATUS_ADDR, m)
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_ACL_ID_F_BMSK                                              0x3f00000
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_ACL_ID_F_SHFT                                                   0x14
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_REP_F_BMSK                                                   0x80000
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_REP_F_SHFT                                                      0x13
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_OPCODE_F_BMSK                                                0x60000
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_OPCODE_F_SHFT                                                   0x11
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_SRC_PIPE_F_BMSK                                              0x1f000
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_SRC_PIPE_F_SHFT                                                  0xc
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_SRC_ID_F_BMSK                                                  0xff0
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_SRC_ID_F_SHFT                                                    0x4
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_CTX_ID_F_BMSK                                                    0xf
#define HWIO_IPA_STEP_MODE_HSEQ_STATUS_CTX_ID_F_SHFT                                                    0x0

#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x00000250)
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000250)
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000250)
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_RMSK                                                  0xffffffff
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ATTR                                                         0x3
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ADDR, HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_RMSK)
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ADDR, m)
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_OUT(v)      \
        out_dword(HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ADDR,v)
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ADDR,m,v,HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_IN)
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ACL_ID_V_BMSK                                         0x80000000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ACL_ID_V_SHFT                                               0x1f
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_REP_V_BMSK                                            0x40000000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_REP_V_SHFT                                                  0x1e
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_OPCODE_V_BMSK                                         0x20000000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_OPCODE_V_SHFT                                               0x1d
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_PIPE_V_BMSK                                       0x10000000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_PIPE_V_SHFT                                             0x1c
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_ID_V_BMSK                                          0x8000000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_ID_V_SHFT                                               0x1b
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_CTX_ID_V_BMSK                                          0x4000000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_CTX_ID_V_SHFT                                               0x1a
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ACL_ID_F_BMSK                                          0x3f00000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_ACL_ID_F_SHFT                                               0x14
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_REP_F_BMSK                                               0x80000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_REP_F_SHFT                                                  0x13
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_OPCODE_F_BMSK                                            0x60000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_OPCODE_F_SHFT                                               0x11
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_PIPE_F_BMSK                                          0x1f000
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_PIPE_F_SHFT                                              0xc
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_ID_F_BMSK                                              0xff0
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_SRC_ID_F_SHFT                                                0x4
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_CTX_ID_F_BMSK                                                0xf
#define HWIO_IPA_STEP_MODE_DSEQ_BREAKPOINT_CTX_ID_F_SHFT                                                0x0

#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000254)
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000254)
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000254)
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_RMSK                                                       0x3ffffff
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_ATTR                                                             0x1
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_STEP_MODE_DSEQ_STATUS_ADDR, HWIO_IPA_STEP_MODE_DSEQ_STATUS_RMSK)
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_STEP_MODE_DSEQ_STATUS_ADDR, m)
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_ACL_ID_F_BMSK                                              0x3f00000
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_ACL_ID_F_SHFT                                                   0x14
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_REP_F_BMSK                                                   0x80000
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_REP_F_SHFT                                                      0x13
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_OPCODE_F_BMSK                                                0x60000
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_OPCODE_F_SHFT                                                   0x11
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_SRC_PIPE_F_BMSK                                              0x1f000
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_SRC_PIPE_F_SHFT                                                  0xc
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_SRC_ID_F_BMSK                                                  0xff0
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_SRC_ID_F_SHFT                                                    0x4
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_CTX_ID_F_BMSK                                                    0xf
#define HWIO_IPA_STEP_MODE_DSEQ_STATUS_CTX_ID_F_SHFT                                                    0x0

#define HWIO_IPA_RX_ACKQ_CMD_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x00000258)
#define HWIO_IPA_RX_ACKQ_CMD_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000258)
#define HWIO_IPA_RX_ACKQ_CMD_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000258)
#define HWIO_IPA_RX_ACKQ_CMD_RMSK                                                                       0xf
#define HWIO_IPA_RX_ACKQ_CMD_ATTR                                                                       0x2
#define HWIO_IPA_RX_ACKQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_RX_ACKQ_CMD_ADDR,v)
#define HWIO_IPA_RX_ACKQ_CMD_RELEASE_WR_CMD_BMSK                                                        0x8
#define HWIO_IPA_RX_ACKQ_CMD_RELEASE_WR_CMD_SHFT                                                        0x3
#define HWIO_IPA_RX_ACKQ_CMD_RELEASE_RD_CMD_BMSK                                                        0x4
#define HWIO_IPA_RX_ACKQ_CMD_RELEASE_RD_CMD_SHFT                                                        0x2
#define HWIO_IPA_RX_ACKQ_CMD_POP_CMD_BMSK                                                               0x2
#define HWIO_IPA_RX_ACKQ_CMD_POP_CMD_SHFT                                                               0x1
#define HWIO_IPA_RX_ACKQ_CMD_WRITE_CMD_BMSK                                                             0x1
#define HWIO_IPA_RX_ACKQ_CMD_WRITE_CMD_SHFT                                                             0x0

#define HWIO_IPA_RX_ACKQ_CFG_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x0000025c)
#define HWIO_IPA_RX_ACKQ_CFG_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000025c)
#define HWIO_IPA_RX_ACKQ_CFG_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000025c)
#define HWIO_IPA_RX_ACKQ_CFG_RMSK                                                                       0x3
#define HWIO_IPA_RX_ACKQ_CFG_ATTR                                                                       0x3
#define HWIO_IPA_RX_ACKQ_CFG_IN          \
        in_dword_masked(HWIO_IPA_RX_ACKQ_CFG_ADDR, HWIO_IPA_RX_ACKQ_CFG_RMSK)
#define HWIO_IPA_RX_ACKQ_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_ACKQ_CFG_ADDR, m)
#define HWIO_IPA_RX_ACKQ_CFG_OUT(v)      \
        out_dword(HWIO_IPA_RX_ACKQ_CFG_ADDR,v)
#define HWIO_IPA_RX_ACKQ_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_ACKQ_CFG_ADDR,m,v,HWIO_IPA_RX_ACKQ_CFG_IN)
#define HWIO_IPA_RX_ACKQ_CFG_BLOCK_WR_BMSK                                                              0x2
#define HWIO_IPA_RX_ACKQ_CFG_BLOCK_WR_SHFT                                                              0x1
#define HWIO_IPA_RX_ACKQ_CFG_BLOCK_RD_BMSK                                                              0x1
#define HWIO_IPA_RX_ACKQ_CFG_BLOCK_RD_SHFT                                                              0x0

#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000260)
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000260)
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000260)
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_RMSK                                                          0xffffffff
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ATTR                                                                 0x3
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_RX_ACKQ_DATA_WR_0_ADDR, HWIO_IPA_RX_ACKQ_DATA_WR_0_RMSK)
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_ACKQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_RX_ACKQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_ACKQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_RX_ACKQ_DATA_WR_0_IN)
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE2_TYPE_BMSK                                          0xf0000000
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE2_TYPE_SHFT                                                0x1c
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE1_TYPE_BMSK                                           0xf000000
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE1_TYPE_SHFT                                                0x18
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE2_BMSK                                                 0xff0000
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE2_SHFT                                                     0x10
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE1_BMSK                                                   0xffff
#define HWIO_IPA_RX_ACKQ_DATA_WR_0_ACK_VALUE1_SHFT                                                      0x0

#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000264)
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000264)
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000264)
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_RMSK                                                          0xffffffff
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ATTR                                                                 0x1
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_RX_ACKQ_DATA_RD_0_ADDR, HWIO_IPA_RX_ACKQ_DATA_RD_0_RMSK)
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_ACKQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE2_TYPE_BMSK                                          0xf0000000
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE2_TYPE_SHFT                                                0x1c
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE1_TYPE_BMSK                                           0xf000000
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE1_TYPE_SHFT                                                0x18
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE2_BMSK                                                 0xff0000
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE2_SHFT                                                     0x10
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE1_BMSK                                                   0xffff
#define HWIO_IPA_RX_ACKQ_DATA_RD_0_ACK_VALUE1_SHFT                                                      0x0

#define HWIO_IPA_RX_ACKQ_STATUS_ADDR                                                             (IPA_DEBUG_REG_BASE      + 0x00000268)
#define HWIO_IPA_RX_ACKQ_STATUS_PHYS                                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000268)
#define HWIO_IPA_RX_ACKQ_STATUS_OFFS                                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000268)
#define HWIO_IPA_RX_ACKQ_STATUS_RMSK                                                                  0xff7
#define HWIO_IPA_RX_ACKQ_STATUS_ATTR                                                                    0x1
#define HWIO_IPA_RX_ACKQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RX_ACKQ_STATUS_ADDR, HWIO_IPA_RX_ACKQ_STATUS_RMSK)
#define HWIO_IPA_RX_ACKQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_ACKQ_STATUS_ADDR, m)
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_DEPTH_BMSK                                                       0xf00
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_DEPTH_SHFT                                                         0x8
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_COUNT_BMSK                                                        0xf0
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_COUNT_SHFT                                                         0x4
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_FULL_BMSK                                                          0x4
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_FULL_SHFT                                                          0x2
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_EMPTY_BMSK                                                         0x2
#define HWIO_IPA_RX_ACKQ_STATUS_ACKQ_EMPTY_SHFT                                                         0x1
#define HWIO_IPA_RX_ACKQ_STATUS_STATUS_BMSK                                                             0x1
#define HWIO_IPA_RX_ACKQ_STATUS_STATUS_SHFT                                                             0x0

#define HWIO_IPA_UC_ACKQ_CMD_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x0000026c)
#define HWIO_IPA_UC_ACKQ_CMD_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000026c)
#define HWIO_IPA_UC_ACKQ_CMD_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000026c)
#define HWIO_IPA_UC_ACKQ_CMD_RMSK                                                                       0xf
#define HWIO_IPA_UC_ACKQ_CMD_ATTR                                                                       0x2
#define HWIO_IPA_UC_ACKQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_UC_ACKQ_CMD_ADDR,v)
#define HWIO_IPA_UC_ACKQ_CMD_RELEASE_WR_CMD_BMSK                                                        0x8
#define HWIO_IPA_UC_ACKQ_CMD_RELEASE_WR_CMD_SHFT                                                        0x3
#define HWIO_IPA_UC_ACKQ_CMD_RELEASE_RD_CMD_BMSK                                                        0x4
#define HWIO_IPA_UC_ACKQ_CMD_RELEASE_RD_CMD_SHFT                                                        0x2
#define HWIO_IPA_UC_ACKQ_CMD_POP_CMD_BMSK                                                               0x2
#define HWIO_IPA_UC_ACKQ_CMD_POP_CMD_SHFT                                                               0x1
#define HWIO_IPA_UC_ACKQ_CMD_WRITE_CMD_BMSK                                                             0x1
#define HWIO_IPA_UC_ACKQ_CMD_WRITE_CMD_SHFT                                                             0x0

#define HWIO_IPA_UC_ACKQ_CFG_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x00000270)
#define HWIO_IPA_UC_ACKQ_CFG_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000270)
#define HWIO_IPA_UC_ACKQ_CFG_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000270)
#define HWIO_IPA_UC_ACKQ_CFG_RMSK                                                                       0x3
#define HWIO_IPA_UC_ACKQ_CFG_ATTR                                                                       0x3
#define HWIO_IPA_UC_ACKQ_CFG_IN          \
        in_dword_masked(HWIO_IPA_UC_ACKQ_CFG_ADDR, HWIO_IPA_UC_ACKQ_CFG_RMSK)
#define HWIO_IPA_UC_ACKQ_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_ACKQ_CFG_ADDR, m)
#define HWIO_IPA_UC_ACKQ_CFG_OUT(v)      \
        out_dword(HWIO_IPA_UC_ACKQ_CFG_ADDR,v)
#define HWIO_IPA_UC_ACKQ_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_ACKQ_CFG_ADDR,m,v,HWIO_IPA_UC_ACKQ_CFG_IN)
#define HWIO_IPA_UC_ACKQ_CFG_BLOCK_WR_BMSK                                                              0x2
#define HWIO_IPA_UC_ACKQ_CFG_BLOCK_WR_SHFT                                                              0x1
#define HWIO_IPA_UC_ACKQ_CFG_BLOCK_RD_BMSK                                                              0x1
#define HWIO_IPA_UC_ACKQ_CFG_BLOCK_RD_SHFT                                                              0x0

#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000274)
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000274)
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000274)
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_RMSK                                                          0xffffffff
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ATTR                                                                 0x3
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_UC_ACKQ_DATA_WR_0_ADDR, HWIO_IPA_UC_ACKQ_DATA_WR_0_RMSK)
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_ACKQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_UC_ACKQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_ACKQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_UC_ACKQ_DATA_WR_0_IN)
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE2_TYPE_BMSK                                          0xf0000000
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE2_TYPE_SHFT                                                0x1c
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE1_TYPE_BMSK                                           0xf000000
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE1_TYPE_SHFT                                                0x18
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE2_BMSK                                                 0xff0000
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE2_SHFT                                                     0x10
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE1_BMSK                                                   0xffff
#define HWIO_IPA_UC_ACKQ_DATA_WR_0_ACK_VALUE1_SHFT                                                      0x0

#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000278)
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000278)
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000278)
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_RMSK                                                          0xffffffff
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ATTR                                                                 0x1
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_UC_ACKQ_DATA_RD_0_ADDR, HWIO_IPA_UC_ACKQ_DATA_RD_0_RMSK)
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_ACKQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE2_TYPE_BMSK                                          0xf0000000
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE2_TYPE_SHFT                                                0x1c
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE1_TYPE_BMSK                                           0xf000000
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE1_TYPE_SHFT                                                0x18
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE2_BMSK                                                 0xff0000
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE2_SHFT                                                     0x10
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE1_BMSK                                                   0xffff
#define HWIO_IPA_UC_ACKQ_DATA_RD_0_ACK_VALUE1_SHFT                                                      0x0

#define HWIO_IPA_UC_ACKQ_STATUS_ADDR                                                             (IPA_DEBUG_REG_BASE      + 0x0000027c)
#define HWIO_IPA_UC_ACKQ_STATUS_PHYS                                                             (IPA_DEBUG_REG_BASE_PHYS + 0x0000027c)
#define HWIO_IPA_UC_ACKQ_STATUS_OFFS                                                             (IPA_DEBUG_REG_BASE_OFFS + 0x0000027c)
#define HWIO_IPA_UC_ACKQ_STATUS_RMSK                                                                0x1f1f7
#define HWIO_IPA_UC_ACKQ_STATUS_ATTR                                                                    0x1
#define HWIO_IPA_UC_ACKQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_UC_ACKQ_STATUS_ADDR, HWIO_IPA_UC_ACKQ_STATUS_RMSK)
#define HWIO_IPA_UC_ACKQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_ACKQ_STATUS_ADDR, m)
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_DEPTH_BMSK                                                     0x1f000
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_DEPTH_SHFT                                                         0xc
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_COUNT_BMSK                                                       0x1f0
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_COUNT_SHFT                                                         0x4
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_FULL_BMSK                                                          0x4
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_FULL_SHFT                                                          0x2
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_EMPTY_BMSK                                                         0x2
#define HWIO_IPA_UC_ACKQ_STATUS_ACKQ_EMPTY_SHFT                                                         0x1
#define HWIO_IPA_UC_ACKQ_STATUS_STATUS_BMSK                                                             0x1
#define HWIO_IPA_UC_ACKQ_STATUS_STATUS_SHFT                                                             0x0

#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_ADDR(n)                                                      (IPA_DEBUG_REG_BASE      + 0x00000280 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_PHYS(n)                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000280 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_OFFS(n)                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000280 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RMSK                                                               0x7f
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_MAXn                                                                  0
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_ATTR                                                                0x2
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_RX_SPLT_CMDQ_CMD_n_ADDR(n),val)
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_RD_PKT_ENHANCED_BMSK                                       0x40
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_RD_PKT_ENHANCED_SHFT                                        0x6
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_WR_PKT_BMSK                                                0x20
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_WR_PKT_SHFT                                                 0x5
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_RD_PKT_BMSK                                                0x10
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_RD_PKT_SHFT                                                 0x4
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_WR_CMD_BMSK                                                 0x8
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_WR_CMD_SHFT                                                 0x3
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_RD_CMD_BMSK                                                 0x4
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_RELEASE_RD_CMD_SHFT                                                 0x2
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_POP_CMD_BMSK                                                        0x2
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_POP_CMD_SHFT                                                        0x1
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_WRITE_CMD_BMSK                                                      0x1
#define HWIO_IPA_RX_SPLT_CMDQ_CMD_n_WRITE_CMD_SHFT                                                      0x0

#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_ADDR(n)                                                      (IPA_DEBUG_REG_BASE      + 0x00000284 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_PHYS(n)                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000284 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_OFFS(n)                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000284 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_RMSK                                                                0x3
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_MAXn                                                                  0
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_ATTR                                                                0x3
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_CFG_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_CFG_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_CFG_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_RX_SPLT_CMDQ_CFG_n_ADDR(n),val)
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_RX_SPLT_CMDQ_CFG_n_ADDR(n),mask,val,HWIO_IPA_RX_SPLT_CMDQ_CFG_n_INI(n))
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_BLOCK_WR_BMSK                                                       0x2
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_BLOCK_WR_SHFT                                                       0x1
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_BLOCK_RD_BMSK                                                       0x1
#define HWIO_IPA_RX_SPLT_CMDQ_CFG_n_BLOCK_RD_SHFT                                                       0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x00000288 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000288 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000288 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_ATTR                                                          0x3
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_ADDR(n),val)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_ADDR(n),mask,val,HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_INI(n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_CMDQ_SRC_LEN_F_BMSK                                    0xffff0000
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_CMDQ_SRC_LEN_F_SHFT                                          0x10
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_CMDQ_PACKET_LEN_F_BMSK                                     0xffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_0_n_CMDQ_PACKET_LEN_F_SHFT                                        0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x0000028c + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000028c + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000028c + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_ATTR                                                          0x3
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_ADDR(n),val)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_ADDR(n),mask,val,HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_INI(n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_METADATA_F_BMSK                                   0xff000000
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_METADATA_F_SHFT                                         0x18
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_OPCODE_F_BMSK                                       0xff0000
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_OPCODE_F_SHFT                                           0x10
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_FLAGS_F_BMSK                                          0xfc00
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_FLAGS_F_SHFT                                             0xa
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_ORDER_F_BMSK                                           0x300
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_ORDER_F_SHFT                                             0x8
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_SRC_PIPE_F_BMSK                                         0xff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_1_n_CMDQ_SRC_PIPE_F_SHFT                                          0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x00000290 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000290 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000290 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_ATTR                                                          0x3
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_ADDR(n),val)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_ADDR(n),mask,val,HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_INI(n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_CMDQ_ADDR_LSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_2_n_CMDQ_ADDR_LSB_F_SHFT                                          0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x00000294 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000294 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000294 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_ATTR                                                          0x3
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_ADDR(n),val)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_ADDR(n),mask,val,HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_INI(n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_CMDQ_ADDR_MSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_WR_3_n_CMDQ_ADDR_MSB_F_SHFT                                          0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x00000298 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000298 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000298 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_ATTR                                                          0x1
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_CMDQ_SRC_LEN_F_BMSK                                    0xffff0000
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_CMDQ_SRC_LEN_F_SHFT                                          0x10
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_CMDQ_PACKET_LEN_F_BMSK                                     0xffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_0_n_CMDQ_PACKET_LEN_F_SHFT                                        0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x0000029c + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000029c + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000029c + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_ATTR                                                          0x1
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_METADATA_F_BMSK                                   0xff000000
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_METADATA_F_SHFT                                         0x18
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_OPCODE_F_BMSK                                       0xff0000
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_OPCODE_F_SHFT                                           0x10
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_FLAGS_F_BMSK                                          0xfc00
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_FLAGS_F_SHFT                                             0xa
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_ORDER_F_BMSK                                           0x300
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_ORDER_F_SHFT                                             0x8
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_SRC_PIPE_F_BMSK                                         0xff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_1_n_CMDQ_SRC_PIPE_F_SHFT                                          0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x000002a0 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x000002a0 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x000002a0 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_ATTR                                                          0x1
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_CMDQ_ADDR_LSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_2_n_CMDQ_ADDR_LSB_F_SHFT                                          0x0

#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_ADDR(n)                                                (IPA_DEBUG_REG_BASE      + 0x000002a4 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_PHYS(n)                                                (IPA_DEBUG_REG_BASE_PHYS + 0x000002a4 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_OFFS(n)                                                (IPA_DEBUG_REG_BASE_OFFS + 0x000002a4 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_RMSK                                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_MAXn                                                            0
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_ATTR                                                          0x1
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_CMDQ_ADDR_MSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_RX_SPLT_CMDQ_DATA_RD_3_n_CMDQ_ADDR_MSB_F_SHFT                                          0x0

#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_ADDR(n)                                                   (IPA_DEBUG_REG_BASE      + 0x000002a8 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_PHYS(n)                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x000002a8 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_OFFS(n)                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x000002a8 + 0x2C * (n))
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_RMSK                                                            0x7f
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_MAXn                                                               0
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_ATTR                                                             0x1
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_ADDR(n), HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_RMSK)
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_ADDR(n), mask)
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_DEPTH_BMSK                                                 0x60
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_DEPTH_SHFT                                                  0x5
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_COUNT_BMSK                                                 0x18
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_COUNT_SHFT                                                  0x3
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_FULL_BMSK                                                   0x4
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_FULL_SHFT                                                   0x2
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_EMPTY_BMSK                                                  0x2
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_CMDQ_EMPTY_SHFT                                                  0x1
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_STATUS_BMSK                                                      0x1
#define HWIO_IPA_RX_SPLT_CMDQ_STATUS_n_STATUS_SHFT                                                      0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000035c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000035c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000035c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_RMSK                                                            0x17
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_ATTR                                                             0x2
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_TX_COMMANDER_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_RELEASE_WR_PKT_BMSK                                             0x10
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_RELEASE_WR_PKT_SHFT                                              0x4
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_RELEASE_WR_CMD_BMSK                                              0x4
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_RELEASE_WR_CMD_SHFT                                              0x2
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_POP_CMD_BMSK                                                     0x2
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_POP_CMD_SHFT                                                     0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_WRITE_CMD_BMSK                                                   0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_CMD_WRITE_CMD_SHFT                                                   0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000360)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000360)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000360)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_RMSK                                                            0x11
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_ATTR                                                             0x3
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_CFG_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_CFG_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_CFG_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_OUT(v)      \
        out_dword(HWIO_IPA_TX_COMMANDER_CMDQ_CFG_ADDR,v)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TX_COMMANDER_CMDQ_CFG_ADDR,m,v,HWIO_IPA_TX_COMMANDER_CMDQ_CFG_IN)
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_TX_SELECT_BMSK                                                  0x10
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_TX_SELECT_SHFT                                                   0x4
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_BLOCK_WR_BMSK                                                    0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_CFG_BLOCK_WR_SHFT                                                    0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000364)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000364)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000364)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_RMSK                                                0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_ATTR                                                       0x3
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_IN)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_CMDQ_DEST_LEN_F_BMSK                                0xffff0000
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_CMDQ_DEST_LEN_F_SHFT                                      0x10
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_CMDQ_PACKET_LEN_F_BMSK                                  0xffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_0_CMDQ_PACKET_LEN_F_SHFT                                     0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000368)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000368)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000368)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_RMSK                                                0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_ATTR                                                       0x3
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_OUT(v)      \
        out_dword(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_ADDR,v)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_ADDR,m,v,HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_IN)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_RSRC_ARG_F_BMSK                                0xff000000
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_RSRC_ARG_F_SHFT                                      0x18
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_RSRC_TYPE_F_BMSK                                 0xff0000
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_RSRC_TYPE_F_SHFT                                     0x10
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_FLAGS_F_BMSK                                       0xfc00
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_FLAGS_F_SHFT                                          0xa
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_ORDER_F_BMSK                                        0x300
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_ORDER_F_SHFT                                          0x8
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_DEST_PIPE_F_BMSK                                     0xff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_1_CMDQ_DEST_PIPE_F_SHFT                                      0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x0000036c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x0000036c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x0000036c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_RMSK                                                0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_ATTR                                                       0x3
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_OUT(v)      \
        out_dword(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_ADDR,v)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_ADDR,m,v,HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_IN)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_CMDQ_ADDR_F_BMSK                                    0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_WR_2_CMDQ_ADDR_F_SHFT                                           0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000370)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000370)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000370)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_RMSK                                                0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_ATTR                                                       0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_CMDQ_DEST_LEN_F_BMSK                                0xffff0000
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_CMDQ_DEST_LEN_F_SHFT                                      0x10
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_CMDQ_PACKET_LEN_F_BMSK                                  0xffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_0_CMDQ_PACKET_LEN_F_SHFT                                     0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000374)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000374)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000374)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_RMSK                                                0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_ATTR                                                       0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_RSRC_ARG_F_BMSK                                0xff000000
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_RSRC_ARG_F_SHFT                                      0x18
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_RSRC_TYPE_F_BMSK                                 0xff0000
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_RSRC_TYPE_F_SHFT                                     0x10
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_FLAGS_F_BMSK                                       0xfc00
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_FLAGS_F_SHFT                                          0xa
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_ORDER_F_BMSK                                        0x300
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_ORDER_F_SHFT                                          0x8
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_DEST_PIPE_F_BMSK                                     0xff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_1_CMDQ_DEST_PIPE_F_SHFT                                      0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_ADDR                                                (IPA_DEBUG_REG_BASE      + 0x00000378)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_PHYS                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000378)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_OFFS                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000378)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_RMSK                                                0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_ATTR                                                       0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_CMDQ_ADDR_F_BMSK                                    0xffffffff
#define HWIO_IPA_TX_COMMANDER_CMDQ_DATA_RD_2_CMDQ_ADDR_F_SHFT                                           0x0

#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000037c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000037c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000037c)
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_RMSK                                                          0x7
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_ATTR                                                          0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_ADDR, HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_RMSK)
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_CMDQ_FULL_BMSK                                                0x4
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_CMDQ_FULL_SHFT                                                0x2
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_CMDQ_EMPTY_BMSK                                               0x2
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_CMDQ_EMPTY_SHFT                                               0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_STATUS_BMSK                                                   0x1
#define HWIO_IPA_TX_COMMANDER_CMDQ_STATUS_STATUS_SHFT                                                   0x0

#define HWIO_IPA_RX_HPS_CMDQ_CMD_ADDR                                                            (IPA_DEBUG_REG_BASE      + 0x00000380)
#define HWIO_IPA_RX_HPS_CMDQ_CMD_PHYS                                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000380)
#define HWIO_IPA_RX_HPS_CMDQ_CMD_OFFS                                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000380)
#define HWIO_IPA_RX_HPS_CMDQ_CMD_RMSK                                                                  0x27
#define HWIO_IPA_RX_HPS_CMDQ_CMD_ATTR                                                                   0x3
#define HWIO_IPA_RX_HPS_CMDQ_CMD_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_CMD_ADDR, HWIO_IPA_RX_HPS_CMDQ_CMD_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_CMD_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_CMD_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_CMD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CMDQ_CMD_ADDR,m,v,HWIO_IPA_RX_HPS_CMDQ_CMD_IN)
#define HWIO_IPA_RX_HPS_CMDQ_CMD_RD_REQ_BMSK                                                           0x20
#define HWIO_IPA_RX_HPS_CMDQ_CMD_RD_REQ_SHFT                                                            0x5
#define HWIO_IPA_RX_HPS_CMDQ_CMD_CMD_CLIENT_BMSK                                                        0x4
#define HWIO_IPA_RX_HPS_CMDQ_CMD_CMD_CLIENT_SHFT                                                        0x2
#define HWIO_IPA_RX_HPS_CMDQ_CMD_POP_CMD_BMSK                                                           0x2
#define HWIO_IPA_RX_HPS_CMDQ_CMD_POP_CMD_SHFT                                                           0x1
#define HWIO_IPA_RX_HPS_CMDQ_CMD_WRITE_CMD_BMSK                                                         0x1
#define HWIO_IPA_RX_HPS_CMDQ_CMD_WRITE_CMD_SHFT                                                         0x0

#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000384)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000384)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000384)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_RMSK                                                            0x1
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_ATTR                                                            0x2
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_RELEASE_WR_CMD_BMSK                                             0x1
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_WR_RELEASE_WR_CMD_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000388)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000388)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000388)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_RMSK                                                            0x1
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_ATTR                                                            0x2
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_RELEASE_RD_CMD_BMSK                                             0x1
#define HWIO_IPA_RX_HPS_CMDQ_RELEASE_RD_RELEASE_RD_CMD_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x0000038c)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x0000038c)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x0000038c)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_RMSK                                                                0x1
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_ATTR                                                                0x3
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_CFG_WR_ADDR, HWIO_IPA_RX_HPS_CMDQ_CFG_WR_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_CFG_WR_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_CFG_WR_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CMDQ_CFG_WR_ADDR,m,v,HWIO_IPA_RX_HPS_CMDQ_CFG_WR_IN)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_BLOCK_WR_BMSK                                                       0x1
#define HWIO_IPA_RX_HPS_CMDQ_CFG_WR_BLOCK_WR_SHFT                                                       0x0

#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x00000390)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000390)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000390)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_RMSK                                                                0x1
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_ATTR                                                                0x3
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_CFG_RD_ADDR, HWIO_IPA_RX_HPS_CMDQ_CFG_RD_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_CFG_RD_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_CFG_RD_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CMDQ_CFG_RD_ADDR,m,v,HWIO_IPA_RX_HPS_CMDQ_CFG_RD_IN)
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_BLOCK_RD_BMSK                                                       0x1
#define HWIO_IPA_RX_HPS_CMDQ_CFG_RD_BLOCK_RD_SHFT                                                       0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000394)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000394)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000394)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_ATTR                                                             0x3
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_IN)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_CMDQ_DEST_LEN_F_BMSK                                      0xffff0000
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_CMDQ_DEST_LEN_F_SHFT                                            0x10
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_CMDQ_PACKET_LEN_F_BMSK                                        0xffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_0_CMDQ_PACKET_LEN_F_SHFT                                           0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000398)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000398)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000398)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_ATTR                                                             0x3
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_ADDR,m,v,HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_IN)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_METADATA_F_BMSK                                      0xff000000
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_METADATA_F_SHFT                                            0x18
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_OPCODE_F_BMSK                                          0xff0000
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_OPCODE_F_SHFT                                              0x10
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_FLAGS_F_BMSK                                             0xfc00
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_FLAGS_F_SHFT                                                0xa
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_ORDER_F_BMSK                                              0x300
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_ORDER_F_SHFT                                                0x8
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_SRC_PIPE_F_BMSK                                            0xff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_1_CMDQ_SRC_PIPE_F_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000039c)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000039c)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000039c)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_ATTR                                                             0x3
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_ADDR,m,v,HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_IN)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_CMDQ_ADDR_LSB_F_BMSK                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_2_CMDQ_ADDR_LSB_F_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000003a0)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000003a0)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000003a0)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_ATTR                                                             0x3
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_ADDR,v)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_ADDR,m,v,HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_IN)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_CMDQ_ADDR_MSB_F_BMSK                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_WR_3_CMDQ_ADDR_MSB_F_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000003a4)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000003a4)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000003a4)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_ATTR                                                             0x1
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_CMDQ_DEST_LEN_F_BMSK                                      0xffff0000
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_CMDQ_DEST_LEN_F_SHFT                                            0x10
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_CMDQ_PACKET_LEN_F_BMSK                                        0xffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_0_CMDQ_PACKET_LEN_F_SHFT                                           0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000003a8)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000003a8)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000003a8)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_ATTR                                                             0x1
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_METADATA_F_BMSK                                      0xff000000
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_METADATA_F_SHFT                                            0x18
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_OPCODE_F_BMSK                                          0xff0000
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_OPCODE_F_SHFT                                              0x10
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_FLAGS_F_BMSK                                             0xfc00
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_FLAGS_F_SHFT                                                0xa
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_ORDER_F_BMSK                                              0x300
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_ORDER_F_SHFT                                                0x8
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_SRC_PIPE_F_BMSK                                            0xff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_1_CMDQ_SRC_PIPE_F_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000003ac)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000003ac)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000003ac)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_ATTR                                                             0x1
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_CMDQ_ADDR_LSB_F_BMSK                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_2_CMDQ_ADDR_LSB_F_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000003b0)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000003b0)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000003b0)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_RMSK                                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_ATTR                                                             0x1
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_ADDR, HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_CMDQ_ADDR_MSB_F_BMSK                                      0xffffffff
#define HWIO_IPA_RX_HPS_CMDQ_DATA_RD_3_CMDQ_ADDR_MSB_F_SHFT                                             0x0

#define HWIO_IPA_RX_HPS_CMDQ_STATUS_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x000003b4)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x000003b4)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x000003b4)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_RMSK                                                              0x1ff
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_ATTR                                                                0x1
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_STATUS_ADDR, HWIO_IPA_RX_HPS_CMDQ_STATUS_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_CMDQ_DEPTH_BMSK                                                   0x1fc
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_CMDQ_DEPTH_SHFT                                                     0x2
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_CMDQ_FULL_BMSK                                                      0x2
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_CMDQ_FULL_SHFT                                                      0x1
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_STATUS_BMSK                                                         0x1
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_STATUS_SHFT                                                         0x0

#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x000003b8)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x000003b8)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x000003b8)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_RMSK                                                          0x1
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_ATTR                                                          0x1
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_ADDR, HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_BMSK                                               0x1
#define HWIO_IPA_RX_HPS_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_SHFT                                               0x0

#define HWIO_IPA_RX_HPS_SNP_ADDR                                                                 (IPA_DEBUG_REG_BASE      + 0x000003bc)
#define HWIO_IPA_RX_HPS_SNP_PHYS                                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x000003bc)
#define HWIO_IPA_RX_HPS_SNP_OFFS                                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x000003bc)
#define HWIO_IPA_RX_HPS_SNP_RMSK                                                                   0x39e79f
#define HWIO_IPA_RX_HPS_SNP_ATTR                                                                        0x3
#define HWIO_IPA_RX_HPS_SNP_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_SNP_ADDR, HWIO_IPA_RX_HPS_SNP_RMSK)
#define HWIO_IPA_RX_HPS_SNP_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_SNP_ADDR, m)
#define HWIO_IPA_RX_HPS_SNP_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_SNP_ADDR,v)
#define HWIO_IPA_RX_HPS_SNP_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_SNP_ADDR,m,v,HWIO_IPA_RX_HPS_SNP_IN)
#define HWIO_IPA_RX_HPS_SNP_SNP_NEXT_IS_VALID_BMSK                                                 0x200000
#define HWIO_IPA_RX_HPS_SNP_SNP_NEXT_IS_VALID_SHFT                                                     0x15
#define HWIO_IPA_RX_HPS_SNP_SNP_VALID_BMSK                                                         0x100000
#define HWIO_IPA_RX_HPS_SNP_SNP_VALID_SHFT                                                             0x14
#define HWIO_IPA_RX_HPS_SNP_SNP_WRITE_BMSK                                                          0x80000
#define HWIO_IPA_RX_HPS_SNP_SNP_WRITE_SHFT                                                             0x13
#define HWIO_IPA_RX_HPS_SNP_SNP_ADDR_BMSK                                                           0x1e000
#define HWIO_IPA_RX_HPS_SNP_SNP_ADDR_SHFT                                                               0xd
#define HWIO_IPA_RX_HPS_SNP_SNP_HEAD_BMSK                                                             0x780
#define HWIO_IPA_RX_HPS_SNP_SNP_HEAD_SHFT                                                               0x7
#define HWIO_IPA_RX_HPS_SNP_SNP_NEXT_BMSK                                                              0x1e
#define HWIO_IPA_RX_HPS_SNP_SNP_NEXT_SHFT                                                               0x1
#define HWIO_IPA_RX_HPS_SNP_SNP_LAST_BMSK                                                               0x1
#define HWIO_IPA_RX_HPS_SNP_SNP_LAST_SHFT                                                               0x0

#define HWIO_IPA_RX_HPS_CMDQ_COUNT_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x000003c0)
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x000003c0)
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x000003c0)
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_RMSK                                                                0x7f
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_ATTR                                                                 0x1
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_COUNT_ADDR, HWIO_IPA_RX_HPS_CMDQ_COUNT_RMSK)
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CMDQ_COUNT_ADDR, m)
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_FIFO_COUNT_BMSK                                                     0x7f
#define HWIO_IPA_RX_HPS_CMDQ_COUNT_FIFO_COUNT_SHFT                                                      0x0

#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x000003c4)
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x000003c4)
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x000003c4)
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_RMSK                                                  0xf0f0f0f
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_ATTR                                                        0x3
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_ADDR, HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_RMSK)
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_ADDR, m)
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_ADDR,v)
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_ADDR,m,v,HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_IN)
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_3_MIN_DEPTH_BMSK                               0xf000000
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_3_MIN_DEPTH_SHFT                                    0x18
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_2_MIN_DEPTH_BMSK                                 0xf0000
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_2_MIN_DEPTH_SHFT                                    0x10
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_1_MIN_DEPTH_BMSK                                   0xf00
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_1_MIN_DEPTH_SHFT                                     0x8
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_0_MIN_DEPTH_BMSK                                     0xf
#define HWIO_IPA_RX_HPS_CLIENTS_MIN_DEPTH_0_CLIENT_0_MIN_DEPTH_SHFT                                     0x0

#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x000003cc)
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x000003cc)
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x000003cc)
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_RMSK                                                  0xf0f0f0f
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_ATTR                                                        0x3
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_IN          \
        in_dword_masked(HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_ADDR, HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_RMSK)
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_INM(m)      \
        in_dword_masked(HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_ADDR, m)
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_OUT(v)      \
        out_dword(HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_ADDR,v)
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_ADDR,m,v,HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_IN)
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_3_MAX_DEPTH_BMSK                               0xf000000
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_3_MAX_DEPTH_SHFT                                    0x18
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_2_MAX_DEPTH_BMSK                                 0xf0000
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_2_MAX_DEPTH_SHFT                                    0x10
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_1_MAX_DEPTH_BMSK                                   0xf00
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_1_MAX_DEPTH_SHFT                                     0x8
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_0_MAX_DEPTH_BMSK                                     0xf
#define HWIO_IPA_RX_HPS_CLIENTS_MAX_DEPTH_0_CLIENT_0_MAX_DEPTH_SHFT                                     0x0

#define HWIO_IPA_HPS_DPS_CMDQ_CMD_ADDR                                                           (IPA_DEBUG_REG_BASE      + 0x000003d4)
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_PHYS                                                           (IPA_DEBUG_REG_BASE_PHYS + 0x000003d4)
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_OFFS                                                           (IPA_DEBUG_REG_BASE_OFFS + 0x000003d4)
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_RMSK                                                                 0xff
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_ATTR                                                                  0x3
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_CMD_ADDR, HWIO_IPA_HPS_DPS_CMDQ_CMD_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_CMD_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_DPS_CMDQ_CMD_ADDR,m,v,HWIO_IPA_HPS_DPS_CMDQ_CMD_IN)
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_RD_REQ_BMSK                                                          0x80
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_RD_REQ_SHFT                                                           0x7
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_CMD_CLIENT_BMSK                                                      0x7c
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_CMD_CLIENT_SHFT                                                       0x2
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_POP_CMD_BMSK                                                          0x2
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_POP_CMD_SHFT                                                          0x1
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_WRITE_CMD_BMSK                                                        0x1
#define HWIO_IPA_HPS_DPS_CMDQ_CMD_WRITE_CMD_SHFT                                                        0x0

#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x000003d8)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x000003d8)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x000003d8)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_RMSK                                                       0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_ATTR                                                           0x2
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_ADDR,v)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_RELEASE_WR_CMD_BMSK                                        0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_WR_RELEASE_WR_CMD_SHFT                                            0x0

#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x000003dc)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x000003dc)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x000003dc)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_RMSK                                                       0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_ATTR                                                           0x2
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_ADDR,v)
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_RELEASE_RD_CMD_BMSK                                        0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_RELEASE_RD_RELEASE_RD_CMD_SHFT                                            0x0

#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000003e0)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000003e0)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000003e0)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_RMSK                                                           0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_ATTR                                                               0x3
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_ADDR, HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_ADDR,v)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_ADDR,m,v,HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_IN)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_BLOCK_WR_BMSK                                                  0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_WR_BLOCK_WR_SHFT                                                      0x0

#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000003e4)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000003e4)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000003e4)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_RMSK                                                           0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_ATTR                                                               0x3
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_ADDR, HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_ADDR,v)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_ADDR,m,v,HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_IN)
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_BLOCK_RD_BMSK                                                  0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_CFG_RD_BLOCK_RD_SHFT                                                      0x0

#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x000003e8)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x000003e8)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x000003e8)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_RMSK                                                        0xfffff
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_ATTR                                                            0x3
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_ADDR, HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_IN)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_REP_F_BMSK                                             0x80000
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_REP_F_SHFT                                                0x13
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_OPCODE_F_BMSK                                          0x60000
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_OPCODE_F_SHFT                                             0x11
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_SRC_PIPE_F_BMSK                                        0x1f000
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_SRC_PIPE_F_SHFT                                            0xc
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_SRC_ID_F_BMSK                                            0xff0
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_SRC_ID_F_SHFT                                              0x4
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_CTX_ID_F_BMSK                                              0xf
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_WR_0_CMDQ_CTX_ID_F_SHFT                                              0x0

#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x000003ec)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x000003ec)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x000003ec)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_RMSK                                                        0xfffff
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_ATTR                                                            0x1
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_ADDR, HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_REP_F_BMSK                                             0x80000
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_REP_F_SHFT                                                0x13
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_OPCODE_F_BMSK                                          0x60000
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_OPCODE_F_SHFT                                             0x11
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_SRC_PIPE_F_BMSK                                        0x1f000
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_SRC_PIPE_F_SHFT                                            0xc
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_SRC_ID_F_BMSK                                            0xff0
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_SRC_ID_F_SHFT                                              0x4
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_CTX_ID_F_BMSK                                              0xf
#define HWIO_IPA_HPS_DPS_CMDQ_DATA_RD_0_CMDQ_CTX_ID_F_SHFT                                              0x0

#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000003f0)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000003f0)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000003f0)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_RMSK                                                              0x7f
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_ATTR                                                               0x1
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_STATUS_ADDR, HWIO_IPA_HPS_DPS_CMDQ_STATUS_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_CMDQ_DEPTH_BMSK                                                   0x7c
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_CMDQ_DEPTH_SHFT                                                    0x2
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_CMDQ_FULL_BMSK                                                     0x2
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_CMDQ_FULL_SHFT                                                     0x1
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_STATUS_BMSK                                                        0x1
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_STATUS_SHFT                                                        0x0

#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x000003f4)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x000003f4)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x000003f4)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_RMSK                                                     0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_ATTR                                                         0x1
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_ADDR, HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_BMSK                                          0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_SHFT                                              0x0

#define HWIO_IPA_HPS_DPS_SNP_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x000003f8)
#define HWIO_IPA_HPS_DPS_SNP_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x000003f8)
#define HWIO_IPA_HPS_DPS_SNP_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x000003f8)
#define HWIO_IPA_HPS_DPS_SNP_RMSK                                                                    0xffff
#define HWIO_IPA_HPS_DPS_SNP_ATTR                                                                       0x3
#define HWIO_IPA_HPS_DPS_SNP_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_SNP_ADDR, HWIO_IPA_HPS_DPS_SNP_RMSK)
#define HWIO_IPA_HPS_DPS_SNP_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_SNP_ADDR, m)
#define HWIO_IPA_HPS_DPS_SNP_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_SNP_ADDR,v)
#define HWIO_IPA_HPS_DPS_SNP_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_DPS_SNP_ADDR,m,v,HWIO_IPA_HPS_DPS_SNP_IN)
#define HWIO_IPA_HPS_DPS_SNP_SNP_NEXT_IS_VALID_BMSK                                                  0x8000
#define HWIO_IPA_HPS_DPS_SNP_SNP_NEXT_IS_VALID_SHFT                                                     0xf
#define HWIO_IPA_HPS_DPS_SNP_SNP_VALID_BMSK                                                          0x4000
#define HWIO_IPA_HPS_DPS_SNP_SNP_VALID_SHFT                                                             0xe
#define HWIO_IPA_HPS_DPS_SNP_SNP_WRITE_BMSK                                                          0x2000
#define HWIO_IPA_HPS_DPS_SNP_SNP_WRITE_SHFT                                                             0xd
#define HWIO_IPA_HPS_DPS_SNP_SNP_ADDR_BMSK                                                           0x1e00
#define HWIO_IPA_HPS_DPS_SNP_SNP_ADDR_SHFT                                                              0x9
#define HWIO_IPA_HPS_DPS_SNP_SNP_HEAD_BMSK                                                            0x1e0
#define HWIO_IPA_HPS_DPS_SNP_SNP_HEAD_SHFT                                                              0x5
#define HWIO_IPA_HPS_DPS_SNP_SNP_NEXT_BMSK                                                             0x1e
#define HWIO_IPA_HPS_DPS_SNP_SNP_NEXT_SHFT                                                              0x1
#define HWIO_IPA_HPS_DPS_SNP_SNP_LAST_BMSK                                                              0x1
#define HWIO_IPA_HPS_DPS_SNP_SNP_LAST_SHFT                                                              0x0

#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x000003fc)
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x000003fc)
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x000003fc)
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_RMSK                                                               0x1f
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_ATTR                                                                0x1
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_COUNT_ADDR, HWIO_IPA_HPS_DPS_CMDQ_COUNT_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_COUNT_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_FIFO_COUNT_BMSK                                                    0x1f
#define HWIO_IPA_HPS_DPS_CMDQ_COUNT_FIFO_COUNT_SHFT                                                     0x0

#define HWIO_IPA_DPS_TX_CMDQ_CMD_ADDR                                                            (IPA_DEBUG_REG_BASE      + 0x00000400)
#define HWIO_IPA_DPS_TX_CMDQ_CMD_PHYS                                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000400)
#define HWIO_IPA_DPS_TX_CMDQ_CMD_OFFS                                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000400)
#define HWIO_IPA_DPS_TX_CMDQ_CMD_RMSK                                                                  0x9f
#define HWIO_IPA_DPS_TX_CMDQ_CMD_ATTR                                                                   0x3
#define HWIO_IPA_DPS_TX_CMDQ_CMD_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_CMD_ADDR, HWIO_IPA_DPS_TX_CMDQ_CMD_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_CMD_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_CMD_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_DPS_TX_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_DPS_TX_CMDQ_CMD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_TX_CMDQ_CMD_ADDR,m,v,HWIO_IPA_DPS_TX_CMDQ_CMD_IN)
#define HWIO_IPA_DPS_TX_CMDQ_CMD_RD_REQ_BMSK                                                           0x80
#define HWIO_IPA_DPS_TX_CMDQ_CMD_RD_REQ_SHFT                                                            0x7
#define HWIO_IPA_DPS_TX_CMDQ_CMD_CMD_CLIENT_BMSK                                                       0x1c
#define HWIO_IPA_DPS_TX_CMDQ_CMD_CMD_CLIENT_SHFT                                                        0x2
#define HWIO_IPA_DPS_TX_CMDQ_CMD_POP_CMD_BMSK                                                           0x2
#define HWIO_IPA_DPS_TX_CMDQ_CMD_POP_CMD_SHFT                                                           0x1
#define HWIO_IPA_DPS_TX_CMDQ_CMD_WRITE_CMD_BMSK                                                         0x1
#define HWIO_IPA_DPS_TX_CMDQ_CMD_WRITE_CMD_SHFT                                                         0x0

#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000404)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000404)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000404)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_RMSK                                                            0x3
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_ATTR                                                            0x2
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_OUT(v)      \
        out_dword(HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_ADDR,v)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_RELEASE_WR_CMD_BMSK                                             0x3
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_WR_RELEASE_WR_CMD_SHFT                                             0x0

#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000408)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000408)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000408)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_RMSK                                                            0x3
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_ATTR                                                            0x2
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_OUT(v)      \
        out_dword(HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_ADDR,v)
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_RELEASE_RD_CMD_BMSK                                             0x3
#define HWIO_IPA_DPS_TX_CMDQ_RELEASE_RD_RELEASE_RD_CMD_SHFT                                             0x0

#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x0000040c)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x0000040c)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x0000040c)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_RMSK                                                                0x3
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_ATTR                                                                0x3
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_CFG_WR_ADDR, HWIO_IPA_DPS_TX_CMDQ_CFG_WR_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_CFG_WR_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_OUT(v)      \
        out_dword(HWIO_IPA_DPS_TX_CMDQ_CFG_WR_ADDR,v)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_TX_CMDQ_CFG_WR_ADDR,m,v,HWIO_IPA_DPS_TX_CMDQ_CFG_WR_IN)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_BLOCK_WR_BMSK                                                       0x3
#define HWIO_IPA_DPS_TX_CMDQ_CFG_WR_BLOCK_WR_SHFT                                                       0x0

#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x00000410)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000410)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000410)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_RMSK                                                                0x3
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_ATTR                                                                0x3
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_CFG_RD_ADDR, HWIO_IPA_DPS_TX_CMDQ_CFG_RD_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_CFG_RD_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_OUT(v)      \
        out_dword(HWIO_IPA_DPS_TX_CMDQ_CFG_RD_ADDR,v)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_TX_CMDQ_CFG_RD_ADDR,m,v,HWIO_IPA_DPS_TX_CMDQ_CFG_RD_IN)
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_BLOCK_RD_BMSK                                                       0x3
#define HWIO_IPA_DPS_TX_CMDQ_CFG_RD_BLOCK_RD_SHFT                                                       0x0

#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000414)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000414)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000414)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_RMSK                                                         0xfffff
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_ATTR                                                             0x3
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_ADDR, HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_IN)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_REP_F_BMSK                                              0x80000
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_REP_F_SHFT                                                 0x13
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_OPCODE_F_BMSK                                           0x60000
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_OPCODE_F_SHFT                                              0x11
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_SRC_PIPE_F_BMSK                                         0x1f000
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_SRC_PIPE_F_SHFT                                             0xc
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_SRC_ID_F_BMSK                                             0xff0
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_SRC_ID_F_SHFT                                               0x4
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_CTX_ID_F_BMSK                                               0xf
#define HWIO_IPA_DPS_TX_CMDQ_DATA_WR_0_CMDQ_CTX_ID_F_SHFT                                               0x0

#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000418)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000418)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000418)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_RMSK                                                         0xfffff
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_ATTR                                                             0x1
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_ADDR, HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_REP_F_BMSK                                              0x80000
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_REP_F_SHFT                                                 0x13
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_OPCODE_F_BMSK                                           0x60000
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_OPCODE_F_SHFT                                              0x11
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_SRC_PIPE_F_BMSK                                         0x1f000
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_SRC_PIPE_F_SHFT                                             0xc
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_SRC_ID_F_BMSK                                             0xff0
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_SRC_ID_F_SHFT                                               0x4
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_CTX_ID_F_BMSK                                               0xf
#define HWIO_IPA_DPS_TX_CMDQ_DATA_RD_0_CMDQ_CTX_ID_F_SHFT                                               0x0

#define HWIO_IPA_DPS_TX_CMDQ_STATUS_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x0000041c)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x0000041c)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x0000041c)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_RMSK                                                              0x1ff
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_ATTR                                                                0x1
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_STATUS_ADDR, HWIO_IPA_DPS_TX_CMDQ_STATUS_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_CMDQ_DEPTH_BMSK                                                   0x1fc
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_CMDQ_DEPTH_SHFT                                                     0x2
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_CMDQ_FULL_BMSK                                                      0x2
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_CMDQ_FULL_SHFT                                                      0x1
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_STATUS_BMSK                                                         0x1
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_STATUS_SHFT                                                         0x0

#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000420)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000420)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000420)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_RMSK                                                          0x3
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_ATTR                                                          0x1
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_ADDR, HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_BMSK                                               0x3
#define HWIO_IPA_DPS_TX_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_SHFT                                               0x0

#define HWIO_IPA_DPS_TX_SNP_ADDR                                                                 (IPA_DEBUG_REG_BASE      + 0x00000424)
#define HWIO_IPA_DPS_TX_SNP_PHYS                                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000424)
#define HWIO_IPA_DPS_TX_SNP_OFFS                                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000424)
#define HWIO_IPA_DPS_TX_SNP_RMSK                                                                   0x39efbf
#define HWIO_IPA_DPS_TX_SNP_ATTR                                                                        0x3
#define HWIO_IPA_DPS_TX_SNP_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_SNP_ADDR, HWIO_IPA_DPS_TX_SNP_RMSK)
#define HWIO_IPA_DPS_TX_SNP_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_SNP_ADDR, m)
#define HWIO_IPA_DPS_TX_SNP_OUT(v)      \
        out_dword(HWIO_IPA_DPS_TX_SNP_ADDR,v)
#define HWIO_IPA_DPS_TX_SNP_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPS_TX_SNP_ADDR,m,v,HWIO_IPA_DPS_TX_SNP_IN)
#define HWIO_IPA_DPS_TX_SNP_SNP_NEXT_IS_VALID_BMSK                                                 0x200000
#define HWIO_IPA_DPS_TX_SNP_SNP_NEXT_IS_VALID_SHFT                                                     0x15
#define HWIO_IPA_DPS_TX_SNP_SNP_VALID_BMSK                                                         0x100000
#define HWIO_IPA_DPS_TX_SNP_SNP_VALID_SHFT                                                             0x14
#define HWIO_IPA_DPS_TX_SNP_SNP_WRITE_BMSK                                                          0x80000
#define HWIO_IPA_DPS_TX_SNP_SNP_WRITE_SHFT                                                             0x13
#define HWIO_IPA_DPS_TX_SNP_SNP_ADDR_BMSK                                                           0x1e000
#define HWIO_IPA_DPS_TX_SNP_SNP_ADDR_SHFT                                                               0xd
#define HWIO_IPA_DPS_TX_SNP_SNP_HEAD_BMSK                                                             0xf80
#define HWIO_IPA_DPS_TX_SNP_SNP_HEAD_SHFT                                                               0x7
#define HWIO_IPA_DPS_TX_SNP_SNP_NEXT_BMSK                                                              0x3e
#define HWIO_IPA_DPS_TX_SNP_SNP_NEXT_SHFT                                                               0x1
#define HWIO_IPA_DPS_TX_SNP_SNP_LAST_BMSK                                                               0x1
#define HWIO_IPA_DPS_TX_SNP_SNP_LAST_SHFT                                                               0x0

#define HWIO_IPA_DPS_TX_CMDQ_COUNT_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000428)
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000428)
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000428)
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_RMSK                                                                0x7f
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_ATTR                                                                 0x1
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_IN          \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_COUNT_ADDR, HWIO_IPA_DPS_TX_CMDQ_COUNT_RMSK)
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_TX_CMDQ_COUNT_ADDR, m)
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_FIFO_COUNT_BMSK                                                     0x7f
#define HWIO_IPA_DPS_TX_CMDQ_COUNT_FIFO_COUNT_SHFT                                                      0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000042c)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000042c)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000042c)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_RMSK                                                             0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_ADDR, HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_ADDR,v)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_ADDR,m,v,HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_IN)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_BITMAP_BMSK                                                      0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_EN_BITMAP_SHFT                                                      0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000430)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000430)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000430)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_RMSK                                                    0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_ATTR                                                    0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_ADDR, HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_ADDR,v)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_ADDR,m,v,HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_IN)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_BITMAP_BMSK                                             0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_WR_N_RD_SEL_BITMAP_SHFT                                             0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000434)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000434)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000434)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_RMSK                                                       0xff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ATTR                                                        0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ADDR, HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ADDR,v)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ADDR,m,v,HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_IN)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ALL_CLI_MUX_CONCAT_BMSK                                    0xff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_CLI_MUX_ALL_CLI_MUX_CONCAT_SHFT                                     0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x00000438 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000438 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000438 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_0_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x0000043c + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x0000043c + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x0000043c + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_1_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x00000440 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000440 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000440 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_2_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x00000444 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000444 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000444 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_COMP_VAL_3_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x00000468 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000468 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000468 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_0_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x0000046c + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x0000046c + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x0000046c + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_1_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x00000470 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000470 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000470 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_2_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_ADDR(n)                                     (IPA_DEBUG_REG_BASE      + 0x00000474 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_PHYS(n)                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000474 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_OFFS(n)                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000474 + 0x10 * (n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_RMSK                                        0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_MAXn                                                 1
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_ATTR                                               0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_INI(n)        \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_ADDR(n), HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_ADDR(n), mask)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_ADDR(n),val)
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_ADDR(n),mask,val,HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_INI(n))
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_VALUE_BMSK                                  0xffffffff
#define HWIO_IPA_LOG_BUF_HW_SNIF_EL_MASK_VAL_3_CLI_n_VALUE_SHFT                                         0x0

#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x00000498)
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000498)
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000498)
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_RMSK                                                         0x1
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_ATTR                                                         0x3
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_ADDR, HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_RMSK)
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_ADDR, m)
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_ADDR,v)
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_ADDR,m,v,HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_IN)
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_SRC_GROUP_SEL_BMSK                                           0x1
#define HWIO_IPA_LOG_BUF_HW_SNIF_LEGACY_RX_SRC_GROUP_SEL_SHFT                                           0x0

#define HWIO_IPA_ACKMNGR_CMDQ_CMD_ADDR                                                           (IPA_DEBUG_REG_BASE      + 0x000004a0)
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_PHYS                                                           (IPA_DEBUG_REG_BASE_PHYS + 0x000004a0)
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_OFFS                                                           (IPA_DEBUG_REG_BASE_OFFS + 0x000004a0)
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_RMSK                                                                 0xff
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_ATTR                                                                  0x3
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_CMD_ADDR, HWIO_IPA_ACKMNGR_CMDQ_CMD_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_CMD_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CMDQ_CMD_ADDR,m,v,HWIO_IPA_ACKMNGR_CMDQ_CMD_IN)
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_RD_REQ_BMSK                                                          0x80
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_RD_REQ_SHFT                                                           0x7
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_CMD_CLIENT_BMSK                                                      0x7c
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_CMD_CLIENT_SHFT                                                       0x2
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_POP_CMD_BMSK                                                          0x2
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_POP_CMD_SHFT                                                          0x1
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_WRITE_CMD_BMSK                                                        0x1
#define HWIO_IPA_ACKMNGR_CMDQ_CMD_WRITE_CMD_SHFT                                                        0x0

#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x000004a4)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x000004a4)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x000004a4)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_RMSK                                                          0xff
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_ATTR                                                           0x2
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_ADDR,v)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_RELEASE_WR_CMD_BMSK                                           0xff
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_WR_RELEASE_WR_CMD_SHFT                                            0x0

#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x000004a8)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x000004a8)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x000004a8)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_RMSK                                                          0xff
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_ATTR                                                           0x2
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_ADDR,v)
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_RELEASE_RD_CMD_BMSK                                           0xff
#define HWIO_IPA_ACKMNGR_CMDQ_RELEASE_RD_RELEASE_RD_CMD_SHFT                                            0x0

#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000004ac)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000004ac)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000004ac)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_RMSK                                                              0xff
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_ATTR                                                               0x3
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_ADDR, HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_ADDR,v)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_ADDR,m,v,HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_IN)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_BLOCK_WR_BMSK                                                     0xff
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_WR_BLOCK_WR_SHFT                                                      0x0

#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000004b0)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000004b0)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000004b0)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_RMSK                                                              0xff
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_ATTR                                                               0x3
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_ADDR, HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_ADDR,v)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_ADDR,m,v,HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_IN)
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_BLOCK_RD_BMSK                                                     0xff
#define HWIO_IPA_ACKMNGR_CMDQ_CFG_RD_BLOCK_RD_SHFT                                                      0x0

#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_ADDR                                                       (IPA_DEBUG_REG_BASE      + 0x000004b4)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_PHYS                                                       (IPA_DEBUG_REG_BASE_PHYS + 0x000004b4)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_OFFS                                                       (IPA_DEBUG_REG_BASE_OFFS + 0x000004b4)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_RMSK                                                        0x7ffffff
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_ATTR                                                              0x3
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_ADDR, HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_ADDR,v)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_ADDR,m,v,HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_IN)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_VALID_BMSK                                      0x4000000
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_VALID_SHFT                                           0x1a
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_SENT_BMSK                                              0x2000000
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_SENT_SHFT                                                   0x19
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_ORIGIN_BMSK                                            0x1000000
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_ORIGIN_SHFT                                                 0x18
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_LENGTH_BMSK                                             0xffff00
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_LENGTH_SHFT                                                  0x8
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_BMSK                                                 0xff
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_SHFT                                                  0x0

#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_ADDR                                                       (IPA_DEBUG_REG_BASE      + 0x000004b8)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_PHYS                                                       (IPA_DEBUG_REG_BASE_PHYS + 0x000004b8)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_OFFS                                                       (IPA_DEBUG_REG_BASE_OFFS + 0x000004b8)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_RMSK                                                        0x7ffffff
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_ATTR                                                              0x1
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_ADDR, HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_VALID_BMSK                                      0x4000000
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_VALID_SHFT                                           0x1a
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_SENT_BMSK                                              0x2000000
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_SENT_SHFT                                                   0x19
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_ORIGIN_BMSK                                            0x1000000
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_ORIGIN_SHFT                                                 0x18
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_LENGTH_BMSK                                             0xffff00
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_LENGTH_SHFT                                                  0x8
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_BMSK                                                 0xff
#define HWIO_IPA_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_SHFT                                                  0x0

#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000004bc)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000004bc)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000004bc)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_RMSK                                                             0x1ff
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_ATTR                                                               0x1
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_STATUS_ADDR, HWIO_IPA_ACKMNGR_CMDQ_STATUS_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_CMDQ_DEPTH_BMSK                                                  0x1fc
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_CMDQ_DEPTH_SHFT                                                    0x2
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_CMDQ_FULL_BMSK                                                     0x2
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_CMDQ_FULL_SHFT                                                     0x1
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_STATUS_BMSK                                                        0x1
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_STATUS_SHFT                                                        0x0

#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x000004c0)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x000004c0)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x000004c0)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_RMSK                                                        0xff
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_ATTR                                                         0x1
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_ADDR, HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_BMSK                                             0xff
#define HWIO_IPA_ACKMNGR_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_SHFT                                              0x0

#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x000004c4)
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x000004c4)
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x000004c4)
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_RMSK                                                               0x7f
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_ATTR                                                                0x1
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_COUNT_ADDR, HWIO_IPA_ACKMNGR_CMDQ_COUNT_RMSK)
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CMDQ_COUNT_ADDR, m)
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_FIFO_COUNT_BMSK                                                    0x7f
#define HWIO_IPA_ACKMNGR_CMDQ_COUNT_FIFO_COUNT_SHFT                                                     0x0

#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_ADDR                                                       (IPA_DEBUG_REG_BASE      + 0x000004c8)
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_PHYS                                                       (IPA_DEBUG_REG_BASE_PHYS + 0x000004c8)
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_OFFS                                                       (IPA_DEBUG_REG_BASE_OFFS + 0x000004c8)
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_RMSK                                                             0x3f
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_ATTR                                                              0x3
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_IN          \
        in_dword_masked(HWIO_IPA_GSI_FIFO_STATUS_CTRL_ADDR, HWIO_IPA_GSI_FIFO_STATUS_CTRL_RMSK)
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_FIFO_STATUS_CTRL_ADDR, m)
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_OUT(v)      \
        out_dword(HWIO_IPA_GSI_FIFO_STATUS_CTRL_ADDR,v)
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_GSI_FIFO_STATUS_CTRL_ADDR,m,v,HWIO_IPA_GSI_FIFO_STATUS_CTRL_IN)
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_IPA_GSI_FIFO_STATUS_EN_BMSK                                      0x20
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_IPA_GSI_FIFO_STATUS_EN_SHFT                                       0x5
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_IPA_GSI_FIFO_STATUS_PORT_SEL_BMSK                                0x1f
#define HWIO_IPA_GSI_FIFO_STATUS_CTRL_IPA_GSI_FIFO_STATUS_PORT_SEL_SHFT                                 0x0

#define HWIO_IPA_GSI_TLV_FIFO_STATUS_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000004cc)
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000004cc)
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000004cc)
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_RMSK                                                        0xc007ffff
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_ATTR                                                               0x1
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_IN          \
        in_dword_masked(HWIO_IPA_GSI_TLV_FIFO_STATUS_ADDR, HWIO_IPA_GSI_TLV_FIFO_STATUS_RMSK)
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_TLV_FIFO_STATUS_ADDR, m)
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_FSM_STATE_BMSK                                              0xc0000000
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_FSM_STATE_SHFT                                                    0x1e
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_EMPTY_BMSK                                                     0x40000
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_EMPTY_SHFT                                                        0x12
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_WR_ADDR_BMSK                                                   0x3fe00
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_WR_ADDR_SHFT                                                       0x9
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_RD_ADDR_BMSK                                                     0x1ff
#define HWIO_IPA_GSI_TLV_FIFO_STATUS_RD_ADDR_SHFT                                                       0x0

#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x000004d0)
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x000004d0)
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x000004d0)
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_RMSK                                                    0xc007ffff
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_ATTR                                                           0x1
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_IN          \
        in_dword_masked(HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_ADDR, HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_RMSK)
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_ADDR, m)
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_FSM_STATE_BMSK                                          0xc0000000
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_FSM_STATE_SHFT                                                0x1e
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_EMPTY_PUB_BMSK                                             0x40000
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_EMPTY_PUB_SHFT                                                0x12
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_WR_ADDR_BMSK                                               0x3fe00
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_WR_ADDR_SHFT                                                   0x9
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_RD_ADDR_PUB_BMSK                                             0x1ff
#define HWIO_IPA_GSI_TLV_PUB_FIFO_STATUS_RD_ADDR_PUB_SHFT                                               0x0

#define HWIO_IPA_GSI_AOS_FIFO_STATUS_ADDR                                                        (IPA_DEBUG_REG_BASE      + 0x000004d4)
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_PHYS                                                        (IPA_DEBUG_REG_BASE_PHYS + 0x000004d4)
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_OFFS                                                        (IPA_DEBUG_REG_BASE_OFFS + 0x000004d4)
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_RMSK                                                        0xe01fffff
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_ATTR                                                               0x1
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_IN          \
        in_dword_masked(HWIO_IPA_GSI_AOS_FIFO_STATUS_ADDR, HWIO_IPA_GSI_AOS_FIFO_STATUS_RMSK)
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_AOS_FIFO_STATUS_ADDR, m)
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_FSM_STATE_BMSK                                              0xe0000000
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_FSM_STATE_SHFT                                                    0x1d
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_EMPTY_BMSK                                                    0x100000
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_EMPTY_SHFT                                                        0x14
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_WR_ADDR_BMSK                                                   0xffc00
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_WR_ADDR_SHFT                                                       0xa
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_RD_ADDR_BMSK                                                     0x3ff
#define HWIO_IPA_GSI_AOS_FIFO_STATUS_RD_ADDR_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004d8)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004d8)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004d8)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_0_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004dc)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004dc)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004dc)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_1_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004e0)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004e0)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004e0)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_2_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004e4)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004e4)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004e4)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_3_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004e8)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004e8)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004e8)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_4_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004ec)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004ec)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004ec)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_5_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004f0)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004f0)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004f0)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_6_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004f4)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004f4)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004f4)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_ADDR, HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_RMSK)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_IN)
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_COMP_VAL_7_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004f8)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004f8)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004f8)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_0_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x000004fc)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000004fc)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000004fc)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_1_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000500)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000500)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000500)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_2_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000504)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000504)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000504)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_3_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000508)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000508)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000508)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_4_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000050c)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000050c)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000050c)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_5_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000510)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000510)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000510)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_6_VALUE_SHFT                                                       0x0

#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000514)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000514)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000514)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_RMSK                                                      0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_ATTR                                                             0x3
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_IN          \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_ADDR, HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_RMSK)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_INM(m)      \
        in_dword_masked(HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_ADDR, m)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_OUT(v)      \
        out_dword(HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_ADDR,v)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_ADDR,m,v,HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_IN)
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_VALUE_BMSK                                                0xffffffff
#define HWIO_IPA_LOG_BUF_SW_MASK_VAL_7_VALUE_SHFT                                                       0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x00000518)
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000518)
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000518)
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RMSK                                                               0x7f
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_ATTR                                                                0x2
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_UC_RX_HND_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_RD_PKT_ENHANCED_BMSK                                       0x40
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_RD_PKT_ENHANCED_SHFT                                        0x6
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_WR_PKT_BMSK                                                0x20
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_WR_PKT_SHFT                                                 0x5
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_RD_PKT_BMSK                                                0x10
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_RD_PKT_SHFT                                                 0x4
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_WR_CMD_BMSK                                                 0x8
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_WR_CMD_SHFT                                                 0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_RD_CMD_BMSK                                                 0x4
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_RELEASE_RD_CMD_SHFT                                                 0x2
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_POP_CMD_BMSK                                                        0x2
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_POP_CMD_SHFT                                                        0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_WRITE_CMD_BMSK                                                      0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_CMD_WRITE_CMD_SHFT                                                      0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x0000051c)
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x0000051c)
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x0000051c)
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_RMSK                                                                0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_ATTR                                                                0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_CFG_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_CFG_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_CFG_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_OUT(v)      \
        out_dword(HWIO_IPA_UC_RX_HND_CMDQ_CFG_ADDR,v)
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_RX_HND_CMDQ_CFG_ADDR,m,v,HWIO_IPA_UC_RX_HND_CMDQ_CFG_IN)
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_BLOCK_WR_BMSK                                                       0x2
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_BLOCK_WR_SHFT                                                       0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_BLOCK_RD_BMSK                                                       0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_CFG_BLOCK_RD_SHFT                                                       0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000520)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000520)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000520)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_ATTR                                                          0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_IN)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_CMDQ_SRC_LEN_F_BMSK                                    0xffff0000
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_CMDQ_SRC_LEN_F_SHFT                                          0x10
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_CMDQ_PACKET_LEN_F_BMSK                                     0xffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_0_CMDQ_PACKET_LEN_F_SHFT                                        0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000524)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000524)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000524)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_ATTR                                                          0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_OUT(v)      \
        out_dword(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_ADDR,v)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_ADDR,m,v,HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_IN)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_METADATA_F_BMSK                                   0xff000000
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_METADATA_F_SHFT                                         0x18
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_OPCODE_F_BMSK                                       0xff0000
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_OPCODE_F_SHFT                                           0x10
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_FLAGS_F_BMSK                                          0xfc00
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_FLAGS_F_SHFT                                             0xa
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_ORDER_F_BMSK                                           0x300
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_ORDER_F_SHFT                                             0x8
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_SRC_PIPE_F_BMSK                                         0xff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_1_CMDQ_SRC_PIPE_F_SHFT                                          0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000528)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000528)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000528)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_ATTR                                                          0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_OUT(v)      \
        out_dword(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_ADDR,v)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_ADDR,m,v,HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_IN)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_CMDQ_ADDR_LSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_2_CMDQ_ADDR_LSB_F_SHFT                                          0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000052c)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000052c)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000052c)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_ATTR                                                          0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_OUT(v)      \
        out_dword(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_ADDR,v)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_ADDR,m,v,HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_IN)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_CMDQ_ADDR_MSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_WR_3_CMDQ_ADDR_MSB_F_SHFT                                          0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000530)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000530)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000530)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_ATTR                                                          0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_CMDQ_SRC_LEN_F_BMSK                                    0xffff0000
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_CMDQ_SRC_LEN_F_SHFT                                          0x10
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_CMDQ_PACKET_LEN_F_BMSK                                     0xffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_0_CMDQ_PACKET_LEN_F_SHFT                                        0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000534)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000534)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000534)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_ATTR                                                          0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_METADATA_F_BMSK                                   0xff000000
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_METADATA_F_SHFT                                         0x18
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_OPCODE_F_BMSK                                       0xff0000
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_OPCODE_F_SHFT                                           0x10
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_FLAGS_F_BMSK                                          0xfc00
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_FLAGS_F_SHFT                                             0xa
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_ORDER_F_BMSK                                           0x300
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_ORDER_F_SHFT                                             0x8
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_SRC_PIPE_F_BMSK                                         0xff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_1_CMDQ_SRC_PIPE_F_SHFT                                          0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000538)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000538)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000538)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_ATTR                                                          0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_CMDQ_ADDR_LSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_2_CMDQ_ADDR_LSB_F_SHFT                                          0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000053c)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000053c)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000053c)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_RMSK                                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_ATTR                                                          0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_CMDQ_ADDR_MSB_F_BMSK                                   0xffffffff
#define HWIO_IPA_UC_RX_HND_CMDQ_DATA_RD_3_CMDQ_ADDR_MSB_F_SHFT                                          0x0

#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000540)
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000540)
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000540)
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_RMSK                                                           0x7ff
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_ATTR                                                             0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_STATUS_ADDR, HWIO_IPA_UC_RX_HND_CMDQ_STATUS_RMSK)
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_UC_RX_HND_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_DEPTH_BMSK                                                0x780
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_DEPTH_SHFT                                                  0x7
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_COUNT_BMSK                                                 0x78
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_COUNT_SHFT                                                  0x3
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_FULL_BMSK                                                   0x4
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_FULL_SHFT                                                   0x2
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_EMPTY_BMSK                                                  0x2
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_CMDQ_EMPTY_SHFT                                                  0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_STATUS_BMSK                                                      0x1
#define HWIO_IPA_UC_RX_HND_CMDQ_STATUS_STATUS_SHFT                                                      0x0

#define HWIO_IPA_HPS_UC2SEQ_PUSH_ADDR                                                            (IPA_DEBUG_REG_BASE      + 0x00000580)
#define HWIO_IPA_HPS_UC2SEQ_PUSH_PHYS                                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000580)
#define HWIO_IPA_HPS_UC2SEQ_PUSH_OFFS                                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000580)
#define HWIO_IPA_HPS_UC2SEQ_PUSH_RMSK                                                            0x800fffdf
#define HWIO_IPA_HPS_UC2SEQ_PUSH_ATTR                                                                   0x2
#define HWIO_IPA_HPS_UC2SEQ_PUSH_OUT(v)      \
        out_dword(HWIO_IPA_HPS_UC2SEQ_PUSH_ADDR,v)
#define HWIO_IPA_HPS_UC2SEQ_PUSH_REP_BMSK                                                        0x80000000
#define HWIO_IPA_HPS_UC2SEQ_PUSH_REP_SHFT                                                              0x1f
#define HWIO_IPA_HPS_UC2SEQ_PUSH_CTX_ID_BMSK                                                        0xf0000
#define HWIO_IPA_HPS_UC2SEQ_PUSH_CTX_ID_SHFT                                                           0x10
#define HWIO_IPA_HPS_UC2SEQ_PUSH_SRC_ID_BMSK                                                         0xff00
#define HWIO_IPA_HPS_UC2SEQ_PUSH_SRC_ID_SHFT                                                            0x8
#define HWIO_IPA_HPS_UC2SEQ_PUSH_SRC_FLAGS_BMSK                                                        0xc0
#define HWIO_IPA_HPS_UC2SEQ_PUSH_SRC_FLAGS_SHFT                                                         0x6
#define HWIO_IPA_HPS_UC2SEQ_PUSH_SRC_PIPE_BMSK                                                         0x1f
#define HWIO_IPA_HPS_UC2SEQ_PUSH_SRC_PIPE_SHFT                                                          0x0

#define HWIO_IPA_HPS_UC2SEQ_STATUS_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000584)
#define HWIO_IPA_HPS_UC2SEQ_STATUS_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000584)
#define HWIO_IPA_HPS_UC2SEQ_STATUS_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000584)
#define HWIO_IPA_HPS_UC2SEQ_STATUS_RMSK                                                                 0xf
#define HWIO_IPA_HPS_UC2SEQ_STATUS_ATTR                                                                 0x1
#define HWIO_IPA_HPS_UC2SEQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_HPS_UC2SEQ_STATUS_ADDR, HWIO_IPA_HPS_UC2SEQ_STATUS_RMSK)
#define HWIO_IPA_HPS_UC2SEQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_UC2SEQ_STATUS_ADDR, m)
#define HWIO_IPA_HPS_UC2SEQ_STATUS_FILL_LEVEL_BMSK                                                      0xf
#define HWIO_IPA_HPS_UC2SEQ_STATUS_FILL_LEVEL_SHFT                                                      0x0

#define HWIO_IPA_HPS_SEQ2UC_RD_ADDR                                                              (IPA_DEBUG_REG_BASE      + 0x00000588)
#define HWIO_IPA_HPS_SEQ2UC_RD_PHYS                                                              (IPA_DEBUG_REG_BASE_PHYS + 0x00000588)
#define HWIO_IPA_HPS_SEQ2UC_RD_OFFS                                                              (IPA_DEBUG_REG_BASE_OFFS + 0x00000588)
#define HWIO_IPA_HPS_SEQ2UC_RD_RMSK                                                              0x800fffdf
#define HWIO_IPA_HPS_SEQ2UC_RD_ATTR                                                                     0x1
#define HWIO_IPA_HPS_SEQ2UC_RD_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQ2UC_RD_ADDR, HWIO_IPA_HPS_SEQ2UC_RD_RMSK)
#define HWIO_IPA_HPS_SEQ2UC_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQ2UC_RD_ADDR, m)
#define HWIO_IPA_HPS_SEQ2UC_RD_REP_BMSK                                                          0x80000000
#define HWIO_IPA_HPS_SEQ2UC_RD_REP_SHFT                                                                0x1f
#define HWIO_IPA_HPS_SEQ2UC_RD_CTX_ID_BMSK                                                          0xf0000
#define HWIO_IPA_HPS_SEQ2UC_RD_CTX_ID_SHFT                                                             0x10
#define HWIO_IPA_HPS_SEQ2UC_RD_SRC_ID_BMSK                                                           0xff00
#define HWIO_IPA_HPS_SEQ2UC_RD_SRC_ID_SHFT                                                              0x8
#define HWIO_IPA_HPS_SEQ2UC_RD_SRC_FLAGS_BMSK                                                          0xc0
#define HWIO_IPA_HPS_SEQ2UC_RD_SRC_FLAGS_SHFT                                                           0x6
#define HWIO_IPA_HPS_SEQ2UC_RD_SRC_PIPE_BMSK                                                           0x1f
#define HWIO_IPA_HPS_SEQ2UC_RD_SRC_PIPE_SHFT                                                            0x0

#define HWIO_IPA_HPS_SEQ2UC_STATUS_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x0000058c)
#define HWIO_IPA_HPS_SEQ2UC_STATUS_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x0000058c)
#define HWIO_IPA_HPS_SEQ2UC_STATUS_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x0000058c)
#define HWIO_IPA_HPS_SEQ2UC_STATUS_RMSK                                                                 0xf
#define HWIO_IPA_HPS_SEQ2UC_STATUS_ATTR                                                                 0x1
#define HWIO_IPA_HPS_SEQ2UC_STATUS_IN          \
        in_dword_masked(HWIO_IPA_HPS_SEQ2UC_STATUS_ADDR, HWIO_IPA_HPS_SEQ2UC_STATUS_RMSK)
#define HWIO_IPA_HPS_SEQ2UC_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_SEQ2UC_STATUS_ADDR, m)
#define HWIO_IPA_HPS_SEQ2UC_STATUS_FILL_LEVEL_BMSK                                                      0xf
#define HWIO_IPA_HPS_SEQ2UC_STATUS_FILL_LEVEL_SHFT                                                      0x0

#define HWIO_IPA_HPS_SEQ2UC_CMD_ADDR                                                             (IPA_DEBUG_REG_BASE      + 0x00000590)
#define HWIO_IPA_HPS_SEQ2UC_CMD_PHYS                                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000590)
#define HWIO_IPA_HPS_SEQ2UC_CMD_OFFS                                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000590)
#define HWIO_IPA_HPS_SEQ2UC_CMD_RMSK                                                                    0x1
#define HWIO_IPA_HPS_SEQ2UC_CMD_ATTR                                                                    0x2
#define HWIO_IPA_HPS_SEQ2UC_CMD_OUT(v)      \
        out_dword(HWIO_IPA_HPS_SEQ2UC_CMD_ADDR,v)
#define HWIO_IPA_HPS_SEQ2UC_CMD_POP_BMSK                                                                0x1
#define HWIO_IPA_HPS_SEQ2UC_CMD_POP_SHFT                                                                0x0

#define HWIO_IPA_DPS_UC2SEQ_PUSH_ADDR                                                            (IPA_DEBUG_REG_BASE      + 0x00000594)
#define HWIO_IPA_DPS_UC2SEQ_PUSH_PHYS                                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000594)
#define HWIO_IPA_DPS_UC2SEQ_PUSH_OFFS                                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000594)
#define HWIO_IPA_DPS_UC2SEQ_PUSH_RMSK                                                            0x9f0fffdf
#define HWIO_IPA_DPS_UC2SEQ_PUSH_ATTR                                                                   0x2
#define HWIO_IPA_DPS_UC2SEQ_PUSH_OUT(v)      \
        out_dword(HWIO_IPA_DPS_UC2SEQ_PUSH_ADDR,v)
#define HWIO_IPA_DPS_UC2SEQ_PUSH_REP_BMSK                                                        0x80000000
#define HWIO_IPA_DPS_UC2SEQ_PUSH_REP_SHFT                                                              0x1f
#define HWIO_IPA_DPS_UC2SEQ_PUSH_DEST_PIPE_BMSK                                                  0x1f000000
#define HWIO_IPA_DPS_UC2SEQ_PUSH_DEST_PIPE_SHFT                                                        0x18
#define HWIO_IPA_DPS_UC2SEQ_PUSH_CTX_ID_BMSK                                                        0xf0000
#define HWIO_IPA_DPS_UC2SEQ_PUSH_CTX_ID_SHFT                                                           0x10
#define HWIO_IPA_DPS_UC2SEQ_PUSH_SRC_ID_BMSK                                                         0xff00
#define HWIO_IPA_DPS_UC2SEQ_PUSH_SRC_ID_SHFT                                                            0x8
#define HWIO_IPA_DPS_UC2SEQ_PUSH_SRC_FLAGS_BMSK                                                        0xc0
#define HWIO_IPA_DPS_UC2SEQ_PUSH_SRC_FLAGS_SHFT                                                         0x6
#define HWIO_IPA_DPS_UC2SEQ_PUSH_SRC_PIPE_BMSK                                                         0x1f
#define HWIO_IPA_DPS_UC2SEQ_PUSH_SRC_PIPE_SHFT                                                          0x0

#define HWIO_IPA_DPS_UC2SEQ_STATUS_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000598)
#define HWIO_IPA_DPS_UC2SEQ_STATUS_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000598)
#define HWIO_IPA_DPS_UC2SEQ_STATUS_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000598)
#define HWIO_IPA_DPS_UC2SEQ_STATUS_RMSK                                                                 0xf
#define HWIO_IPA_DPS_UC2SEQ_STATUS_ATTR                                                                 0x1
#define HWIO_IPA_DPS_UC2SEQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_DPS_UC2SEQ_STATUS_ADDR, HWIO_IPA_DPS_UC2SEQ_STATUS_RMSK)
#define HWIO_IPA_DPS_UC2SEQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_UC2SEQ_STATUS_ADDR, m)
#define HWIO_IPA_DPS_UC2SEQ_STATUS_FILL_LEVEL_BMSK                                                      0xf
#define HWIO_IPA_DPS_UC2SEQ_STATUS_FILL_LEVEL_SHFT                                                      0x0

#define HWIO_IPA_DPS_SEQ2UC_RD_ADDR                                                              (IPA_DEBUG_REG_BASE      + 0x0000059c)
#define HWIO_IPA_DPS_SEQ2UC_RD_PHYS                                                              (IPA_DEBUG_REG_BASE_PHYS + 0x0000059c)
#define HWIO_IPA_DPS_SEQ2UC_RD_OFFS                                                              (IPA_DEBUG_REG_BASE_OFFS + 0x0000059c)
#define HWIO_IPA_DPS_SEQ2UC_RD_RMSK                                                              0x9f0fffdf
#define HWIO_IPA_DPS_SEQ2UC_RD_ATTR                                                                     0x1
#define HWIO_IPA_DPS_SEQ2UC_RD_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQ2UC_RD_ADDR, HWIO_IPA_DPS_SEQ2UC_RD_RMSK)
#define HWIO_IPA_DPS_SEQ2UC_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQ2UC_RD_ADDR, m)
#define HWIO_IPA_DPS_SEQ2UC_RD_REP_BMSK                                                          0x80000000
#define HWIO_IPA_DPS_SEQ2UC_RD_REP_SHFT                                                                0x1f
#define HWIO_IPA_DPS_SEQ2UC_RD_DEST_PIPE_BMSK                                                    0x1f000000
#define HWIO_IPA_DPS_SEQ2UC_RD_DEST_PIPE_SHFT                                                          0x18
#define HWIO_IPA_DPS_SEQ2UC_RD_CTX_ID_BMSK                                                          0xf0000
#define HWIO_IPA_DPS_SEQ2UC_RD_CTX_ID_SHFT                                                             0x10
#define HWIO_IPA_DPS_SEQ2UC_RD_SRC_ID_BMSK                                                           0xff00
#define HWIO_IPA_DPS_SEQ2UC_RD_SRC_ID_SHFT                                                              0x8
#define HWIO_IPA_DPS_SEQ2UC_RD_SRC_FLAGS_BMSK                                                          0xc0
#define HWIO_IPA_DPS_SEQ2UC_RD_SRC_FLAGS_SHFT                                                           0x6
#define HWIO_IPA_DPS_SEQ2UC_RD_SRC_PIPE_BMSK                                                           0x1f
#define HWIO_IPA_DPS_SEQ2UC_RD_SRC_PIPE_SHFT                                                            0x0

#define HWIO_IPA_DPS_SEQ2UC_STATUS_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x000005a0)
#define HWIO_IPA_DPS_SEQ2UC_STATUS_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x000005a0)
#define HWIO_IPA_DPS_SEQ2UC_STATUS_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x000005a0)
#define HWIO_IPA_DPS_SEQ2UC_STATUS_RMSK                                                                 0xf
#define HWIO_IPA_DPS_SEQ2UC_STATUS_ATTR                                                                 0x1
#define HWIO_IPA_DPS_SEQ2UC_STATUS_IN          \
        in_dword_masked(HWIO_IPA_DPS_SEQ2UC_STATUS_ADDR, HWIO_IPA_DPS_SEQ2UC_STATUS_RMSK)
#define HWIO_IPA_DPS_SEQ2UC_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_DPS_SEQ2UC_STATUS_ADDR, m)
#define HWIO_IPA_DPS_SEQ2UC_STATUS_FILL_LEVEL_BMSK                                                      0xf
#define HWIO_IPA_DPS_SEQ2UC_STATUS_FILL_LEVEL_SHFT                                                      0x0

#define HWIO_IPA_DPS_SEQ2UC_CMD_ADDR                                                             (IPA_DEBUG_REG_BASE      + 0x000005a4)
#define HWIO_IPA_DPS_SEQ2UC_CMD_PHYS                                                             (IPA_DEBUG_REG_BASE_PHYS + 0x000005a4)
#define HWIO_IPA_DPS_SEQ2UC_CMD_OFFS                                                             (IPA_DEBUG_REG_BASE_OFFS + 0x000005a4)
#define HWIO_IPA_DPS_SEQ2UC_CMD_RMSK                                                                    0x1
#define HWIO_IPA_DPS_SEQ2UC_CMD_ATTR                                                                    0x2
#define HWIO_IPA_DPS_SEQ2UC_CMD_OUT(v)      \
        out_dword(HWIO_IPA_DPS_SEQ2UC_CMD_ADDR,v)
#define HWIO_IPA_DPS_SEQ2UC_CMD_POP_BMSK                                                                0x1
#define HWIO_IPA_DPS_SEQ2UC_CMD_POP_SHFT                                                                0x0

#define HWIO_IPA_NTF_TX_CMDQ_CMD_ADDR                                                            (IPA_DEBUG_REG_BASE      + 0x00000600)
#define HWIO_IPA_NTF_TX_CMDQ_CMD_PHYS                                                            (IPA_DEBUG_REG_BASE_PHYS + 0x00000600)
#define HWIO_IPA_NTF_TX_CMDQ_CMD_OFFS                                                            (IPA_DEBUG_REG_BASE_OFFS + 0x00000600)
#define HWIO_IPA_NTF_TX_CMDQ_CMD_RMSK                                                                  0xff
#define HWIO_IPA_NTF_TX_CMDQ_CMD_ATTR                                                                   0x3
#define HWIO_IPA_NTF_TX_CMDQ_CMD_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_CMD_ADDR, HWIO_IPA_NTF_TX_CMDQ_CMD_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_CMD_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_CMD_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_NTF_TX_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_NTF_TX_CMDQ_CMD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_NTF_TX_CMDQ_CMD_ADDR,m,v,HWIO_IPA_NTF_TX_CMDQ_CMD_IN)
#define HWIO_IPA_NTF_TX_CMDQ_CMD_RD_REQ_BMSK                                                           0x80
#define HWIO_IPA_NTF_TX_CMDQ_CMD_RD_REQ_SHFT                                                            0x7
#define HWIO_IPA_NTF_TX_CMDQ_CMD_CMD_CLIENT_BMSK                                                       0x7c
#define HWIO_IPA_NTF_TX_CMDQ_CMD_CMD_CLIENT_SHFT                                                        0x2
#define HWIO_IPA_NTF_TX_CMDQ_CMD_POP_CMD_BMSK                                                           0x2
#define HWIO_IPA_NTF_TX_CMDQ_CMD_POP_CMD_SHFT                                                           0x1
#define HWIO_IPA_NTF_TX_CMDQ_CMD_WRITE_CMD_BMSK                                                         0x1
#define HWIO_IPA_NTF_TX_CMDQ_CMD_WRITE_CMD_SHFT                                                         0x0

#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000604)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000604)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000604)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_RMSK                                                        0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_ATTR                                                            0x2
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_OUT(v)      \
        out_dword(HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_ADDR,v)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_RELEASE_WR_CMD_BMSK                                         0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_WR_RELEASE_WR_CMD_SHFT                                             0x0

#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_ADDR                                                     (IPA_DEBUG_REG_BASE      + 0x00000608)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_PHYS                                                     (IPA_DEBUG_REG_BASE_PHYS + 0x00000608)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_OFFS                                                     (IPA_DEBUG_REG_BASE_OFFS + 0x00000608)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_RMSK                                                        0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_ATTR                                                            0x2
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_OUT(v)      \
        out_dword(HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_ADDR,v)
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_RELEASE_RD_CMD_BMSK                                         0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_RELEASE_RD_RELEASE_RD_CMD_SHFT                                             0x0

#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x0000060c)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x0000060c)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x0000060c)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_RMSK                                                            0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_ATTR                                                                0x3
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_CFG_WR_ADDR, HWIO_IPA_NTF_TX_CMDQ_CFG_WR_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_CFG_WR_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_OUT(v)      \
        out_dword(HWIO_IPA_NTF_TX_CMDQ_CFG_WR_ADDR,v)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_NTF_TX_CMDQ_CFG_WR_ADDR,m,v,HWIO_IPA_NTF_TX_CMDQ_CFG_WR_IN)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_BLOCK_WR_BMSK                                                   0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_CFG_WR_BLOCK_WR_SHFT                                                       0x0

#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x00000610)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000610)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000610)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_RMSK                                                            0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_ATTR                                                                0x3
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_CFG_RD_ADDR, HWIO_IPA_NTF_TX_CMDQ_CFG_RD_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_CFG_RD_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_OUT(v)      \
        out_dword(HWIO_IPA_NTF_TX_CMDQ_CFG_RD_ADDR,v)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_NTF_TX_CMDQ_CFG_RD_ADDR,m,v,HWIO_IPA_NTF_TX_CMDQ_CFG_RD_IN)
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_BLOCK_RD_BMSK                                                   0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_CFG_RD_BLOCK_RD_SHFT                                                       0x0

#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000614)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000614)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000614)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_RMSK                                                         0xfffff
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_ATTR                                                             0x3
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_ADDR, HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_OUT(v)      \
        out_dword(HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_ADDR,v)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_ADDR,m,v,HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_IN)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_REP_F_BMSK                                              0x80000
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_REP_F_SHFT                                                 0x13
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_OPCODE_F_BMSK                                           0x60000
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_OPCODE_F_SHFT                                              0x11
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_SRC_PIPE_F_BMSK                                         0x1f000
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_SRC_PIPE_F_SHFT                                             0xc
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_SRC_ID_F_BMSK                                             0xff0
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_SRC_ID_F_SHFT                                               0x4
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_CTX_ID_F_BMSK                                               0xf
#define HWIO_IPA_NTF_TX_CMDQ_DATA_WR_0_CMDQ_CTX_ID_F_SHFT                                               0x0

#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000618)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000618)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000618)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_RMSK                                                         0xfffff
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_ATTR                                                             0x1
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_ADDR, HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_REP_F_BMSK                                              0x80000
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_REP_F_SHFT                                                 0x13
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_OPCODE_F_BMSK                                           0x60000
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_OPCODE_F_SHFT                                              0x11
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_SRC_PIPE_F_BMSK                                         0x1f000
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_SRC_PIPE_F_SHFT                                             0xc
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_SRC_ID_F_BMSK                                             0xff0
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_SRC_ID_F_SHFT                                               0x4
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_CTX_ID_F_BMSK                                               0xf
#define HWIO_IPA_NTF_TX_CMDQ_DATA_RD_0_CMDQ_CTX_ID_F_SHFT                                               0x0

#define HWIO_IPA_NTF_TX_CMDQ_STATUS_ADDR                                                         (IPA_DEBUG_REG_BASE      + 0x0000061c)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_PHYS                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x0000061c)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_OFFS                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x0000061c)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_RMSK                                                              0x1ff
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_ATTR                                                                0x1
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_STATUS_ADDR, HWIO_IPA_NTF_TX_CMDQ_STATUS_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_CMDQ_DEPTH_BMSK                                                   0x1fc
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_CMDQ_DEPTH_SHFT                                                     0x2
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_CMDQ_FULL_BMSK                                                      0x2
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_CMDQ_FULL_SHFT                                                      0x1
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_STATUS_BMSK                                                         0x1
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_STATUS_SHFT                                                         0x0

#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000620)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000620)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000620)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_RMSK                                                      0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_ATTR                                                          0x1
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_ADDR, HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_BMSK                                           0x1ffff
#define HWIO_IPA_NTF_TX_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_SHFT                                               0x0

#define HWIO_IPA_NTF_TX_SNP_ADDR                                                                 (IPA_DEBUG_REG_BASE      + 0x00000624)
#define HWIO_IPA_NTF_TX_SNP_PHYS                                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000624)
#define HWIO_IPA_NTF_TX_SNP_OFFS                                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000624)
#define HWIO_IPA_NTF_TX_SNP_RMSK                                                                   0x3befbf
#define HWIO_IPA_NTF_TX_SNP_ATTR                                                                        0x3
#define HWIO_IPA_NTF_TX_SNP_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_SNP_ADDR, HWIO_IPA_NTF_TX_SNP_RMSK)
#define HWIO_IPA_NTF_TX_SNP_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_SNP_ADDR, m)
#define HWIO_IPA_NTF_TX_SNP_OUT(v)      \
        out_dword(HWIO_IPA_NTF_TX_SNP_ADDR,v)
#define HWIO_IPA_NTF_TX_SNP_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_NTF_TX_SNP_ADDR,m,v,HWIO_IPA_NTF_TX_SNP_IN)
#define HWIO_IPA_NTF_TX_SNP_SNP_NEXT_IS_VALID_BMSK                                                 0x200000
#define HWIO_IPA_NTF_TX_SNP_SNP_NEXT_IS_VALID_SHFT                                                     0x15
#define HWIO_IPA_NTF_TX_SNP_SNP_VALID_BMSK                                                         0x100000
#define HWIO_IPA_NTF_TX_SNP_SNP_VALID_SHFT                                                             0x14
#define HWIO_IPA_NTF_TX_SNP_SNP_WRITE_BMSK                                                          0x80000
#define HWIO_IPA_NTF_TX_SNP_SNP_WRITE_SHFT                                                             0x13
#define HWIO_IPA_NTF_TX_SNP_SNP_ADDR_BMSK                                                           0x3e000
#define HWIO_IPA_NTF_TX_SNP_SNP_ADDR_SHFT                                                               0xd
#define HWIO_IPA_NTF_TX_SNP_SNP_HEAD_BMSK                                                             0xf80
#define HWIO_IPA_NTF_TX_SNP_SNP_HEAD_SHFT                                                               0x7
#define HWIO_IPA_NTF_TX_SNP_SNP_NEXT_BMSK                                                              0x3e
#define HWIO_IPA_NTF_TX_SNP_SNP_NEXT_SHFT                                                               0x1
#define HWIO_IPA_NTF_TX_SNP_SNP_LAST_BMSK                                                               0x1
#define HWIO_IPA_NTF_TX_SNP_SNP_LAST_SHFT                                                               0x0

#define HWIO_IPA_NTF_TX_CMDQ_COUNT_ADDR                                                          (IPA_DEBUG_REG_BASE      + 0x00000628)
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_PHYS                                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000628)
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_OFFS                                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000628)
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_RMSK                                                                0x7f
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_ATTR                                                                 0x1
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_IN          \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_COUNT_ADDR, HWIO_IPA_NTF_TX_CMDQ_COUNT_RMSK)
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_INM(m)      \
        in_dword_masked(HWIO_IPA_NTF_TX_CMDQ_COUNT_ADDR, m)
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_FIFO_COUNT_BMSK                                                     0x7f
#define HWIO_IPA_NTF_TX_CMDQ_COUNT_FIFO_COUNT_SHFT                                                      0x0

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000700)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000700)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000700)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_RMSK                                                            0xff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_ATTR                                                             0x3
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_IN)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_RD_REQ_BMSK                                                     0x80
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_RD_REQ_SHFT                                                      0x7
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_CMD_CLIENT_BMSK                                                 0x7c
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_CMD_CLIENT_SHFT                                                  0x2
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_POP_CMD_BMSK                                                     0x2
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_POP_CMD_SHFT                                                     0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_WRITE_CMD_BMSK                                                   0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CMD_WRITE_CMD_SHFT                                                   0x0

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000704)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000704)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000704)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_RMSK                                                  0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_ATTR                                                      0x2
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_RELEASE_WR_CMD_BMSK                                   0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_WR_RELEASE_WR_CMD_SHFT                                       0x8

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000708)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000708)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000708)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_RMSK                                                  0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_ATTR                                                      0x2
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_RELEASE_RD_CMD_BMSK                                   0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_RELEASE_RD_RELEASE_RD_CMD_SHFT                                       0x8

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000070c)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000070c)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000070c)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_RMSK                                                      0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_ATTR                                                          0x3
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_IN)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_BLOCK_WR_BMSK                                             0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_WR_BLOCK_WR_SHFT                                                 0x8

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000710)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000710)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000710)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_RMSK                                                      0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_ATTR                                                          0x3
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_IN)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_BLOCK_RD_BMSK                                             0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_CFG_RD_BLOCK_RD_SHFT                                                 0x8

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x00000714)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000714)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000714)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_RMSK                                                   0x7ffffff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_ATTR                                                         0x3
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_IN)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_VALID_BMSK                                 0x4000000
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_VALID_SHFT                                      0x1a
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_SENT_BMSK                                         0x2000000
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_SENT_SHFT                                              0x19
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_ORIGIN_BMSK                                       0x1000000
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_ORIGIN_SHFT                                            0x18
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_LENGTH_BMSK                                        0xffff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_LENGTH_SHFT                                             0x8
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_BMSK                                            0xff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_WR_CMDQ_SRC_ID_SHFT                                             0x0

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_ADDR                                                  (IPA_DEBUG_REG_BASE      + 0x00000718)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_PHYS                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000718)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_OFFS                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000718)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_RMSK                                                   0x7ffffff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_ATTR                                                         0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_VALID_BMSK                                 0x4000000
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_VALID_SHFT                                      0x1a
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_SENT_BMSK                                         0x2000000
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_SENT_SHFT                                              0x19
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_ORIGIN_BMSK                                       0x1000000
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_ORIGIN_SHFT                                            0x18
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_LENGTH_BMSK                                        0xffff00
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_LENGTH_SHFT                                             0x8
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_BMSK                                            0xff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_DATA_RD_CMDQ_SRC_ID_SHFT                                             0x0

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000071c)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000071c)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000071c)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_RMSK                                                        0x1ff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_ATTR                                                          0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_CMDQ_DEPTH_BMSK                                             0x1fc
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_CMDQ_DEPTH_SHFT                                               0x2
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_CMDQ_FULL_BMSK                                                0x2
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_CMDQ_FULL_SHFT                                                0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_STATUS_BMSK                                                   0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_STATUS_SHFT                                                   0x0

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000720)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000720)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000720)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_RMSK                                                0x1ffff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_ATTR                                                    0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_BMSK                                     0x1ffff
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_STATUS_EMPTY_CMDQ_EMPTY_SHFT                                         0x0

#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_ADDR                                                    (IPA_DEBUG_REG_BASE      + 0x00000724)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_PHYS                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x00000724)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_OFFS                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x00000724)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_RMSK                                                          0x7f
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_ATTR                                                           0x1
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_ADDR, HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_FIFO_COUNT_BMSK                                               0x7f
#define HWIO_IPA_PROD_ACKMNGR_CMDQ_COUNT_FIFO_COUNT_SHFT                                                0x0

#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000728)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000728)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000728)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_RMSK                                                           0x331
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ATTR                                                             0x3
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ADDR, HWIO_IPA_ACKMNGR_CONTROL_CFG_0_RMSK)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ADDR, m)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ADDR,v)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ADDR,m,v,HWIO_IPA_ACKMNGR_CONTROL_CFG_0_IN)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ACKPOP_MASK_ORIGIN_BMSK                                        0x300
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ACKPOP_MASK_ORIGIN_SHFT                                          0x8
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ACKUPD_BLOCK_CLIENT_BMSK                                        0x30
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ACKUPD_BLOCK_CLIENT_SHFT                                         0x4
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ACKINJ_BLOCK_CLIENT_BMSK                                         0x1
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_0_ACKINJ_BLOCK_CLIENT_SHFT                                         0x0

#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000072c)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000072c)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000072c)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_RMSK                                                            0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ATTR                                                             0x3
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ADDR, HWIO_IPA_ACKMNGR_CONTROL_CFG_1_RMSK)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ADDR, m)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ADDR,v)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ADDR,m,v,HWIO_IPA_ACKMNGR_CONTROL_CFG_1_IN)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ACKINJ_MASK_PIPE_BMSK                                           0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_1_ACKINJ_MASK_PIPE_SHFT                                            0x0

#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000730)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000730)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000730)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_RMSK                                                            0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ATTR                                                             0x3
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ADDR, HWIO_IPA_ACKMNGR_CONTROL_CFG_2_RMSK)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ADDR, m)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ADDR,v)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ADDR,m,v,HWIO_IPA_ACKMNGR_CONTROL_CFG_2_IN)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ACKUPD_MASK_PIPE_BMSK                                           0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_2_ACKUPD_MASK_PIPE_SHFT                                            0x0

#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000734)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000734)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000734)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_RMSK                                                            0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ATTR                                                             0x3
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ADDR, HWIO_IPA_ACKMNGR_CONTROL_CFG_3_RMSK)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ADDR, m)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ADDR,v)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ADDR,m,v,HWIO_IPA_ACKMNGR_CONTROL_CFG_3_IN)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ACKPOP_BLOCK_PIPE_BMSK                                          0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_3_ACKPOP_BLOCK_PIPE_SHFT                                           0x0

#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000738)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000738)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000738)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_RMSK                                                            0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ATTR                                                             0x3
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ADDR, HWIO_IPA_ACKMNGR_CONTROL_CFG_4_RMSK)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ADDR, m)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ADDR,v)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ADDR,m,v,HWIO_IPA_ACKMNGR_CONTROL_CFG_4_IN)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ACKPOP_MASK_PIPE_BMSK                                           0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_4_ACKPOP_MASK_PIPE_SHFT                                            0x0

#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000073c)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000073c)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000073c)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_RMSK                                                            0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ATTR                                                             0x3
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ADDR, HWIO_IPA_ACKMNGR_CONTROL_CFG_5_RMSK)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ADDR, m)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ADDR,v)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ADDR,m,v,HWIO_IPA_ACKMNGR_CONTROL_CFG_5_IN)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ACKPOP_REL_MASK_PIPE_BMSK                                       0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_5_ACKPOP_REL_MASK_PIPE_SHFT                                        0x0

#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000740)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000740)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000740)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_RMSK                                                            0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_ATTR                                                             0x3
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_6_ADDR, HWIO_IPA_ACKMNGR_CONTROL_CFG_6_RMSK)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_CONTROL_CFG_6_ADDR, m)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_CONTROL_CFG_6_ADDR,v)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_CONTROL_CFG_6_ADDR,m,v,HWIO_IPA_ACKMNGR_CONTROL_CFG_6_IN)
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_HPS_FETCHER_ACK_ENTRY_ALLOC_MASK_PIPE_BMSK                      0xff
#define HWIO_IPA_ACKMNGR_CONTROL_CFG_6_HPS_FETCHER_ACK_ENTRY_ALLOC_MASK_PIPE_SHFT                       0x0

#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000744)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000744)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000744)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_RMSK                                               0xffffffff
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ATTR                                                      0x3
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR, HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_RMSK)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR, m)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR,v)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR,m,v,HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_IN)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_LENGTH_BMSK                                 0xffff0000
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_LENGTH_SHFT                                       0x10
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_BMSK                                     0xff00
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_SHFT                                        0x8
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SENT_BMSK                                         0x80
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SENT_SHFT                                          0x7
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_ORIGIN_BMSK                                       0x40
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_ORIGIN_SHFT                                        0x6
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_VALID_BMSK                                 0x20
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_VALID_SHFT                                  0x5
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_PIPE_BMSK                                     0x1f
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_PIPE_SHFT                                      0x0

#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR                                               (IPA_DEBUG_REG_BASE      + 0x00000748)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_PHYS                                               (IPA_DEBUG_REG_BASE_PHYS + 0x00000748)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_OFFS                                               (IPA_DEBUG_REG_BASE_OFFS + 0x00000748)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_RMSK                                                   0xff1f
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ATTR                                                      0x3
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR, HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_RMSK)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR, m)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR,v)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR,m,v,HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_IN)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_ID_BMSK                                     0xff00
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_ID_SHFT                                        0x8
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_PIPE_BMSK                                     0x1f
#define HWIO_IPA_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_PIPE_SHFT                                      0x0

#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x0000074c)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x0000074c)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x0000074c)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_RMSK                                                             0x3
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_ATTR                                                             0x2
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_OUT(v)      \
        out_dword(HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_ADDR,v)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_ACKUPD_VALID_BMSK                                                0x2
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_ACKUPD_VALID_SHFT                                                0x1
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_ACKINJ_VALID_BMSK                                                0x1
#define HWIO_IPA_ACKMNGR_SW_ACCESS_CMD_ACKINJ_VALID_SHFT                                                0x0

#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000750)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000750)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000750)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_RMSK                                                          0x3
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ATTR                                                          0x1
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_IN          \
        in_dword_masked(HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ADDR, HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_RMSK)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ADDR, m)
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ACKUPD_READY_BMSK                                             0x2
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ACKUPD_READY_SHFT                                             0x1
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ACKINJ_READY_BMSK                                             0x1
#define HWIO_IPA_ACKMNGR_SW_ACCESS_STATUS_ACKINJ_READY_SHFT                                             0x0

#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000754)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000754)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000754)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_RMSK                                                      0x331
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ATTR                                                        0x3
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ADDR, HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_IN)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ACKPOP_MASK_ORIGIN_BMSK                                   0x300
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ACKPOP_MASK_ORIGIN_SHFT                                     0x8
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ACKUPD_BLOCK_CLIENT_BMSK                                   0x30
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ACKUPD_BLOCK_CLIENT_SHFT                                    0x4
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ACKINJ_BLOCK_CLIENT_BMSK                                    0x1
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_0_ACKINJ_BLOCK_CLIENT_SHFT                                    0x0

#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000758)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000758)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000758)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_RMSK                                                    0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ATTR                                                        0x3
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ADDR, HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_IN)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ACKINJ_MASK_PIPE_BMSK                                   0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_1_ACKINJ_MASK_PIPE_SHFT                                       0x8

#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x0000075c)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x0000075c)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x0000075c)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_RMSK                                                    0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ATTR                                                        0x3
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ADDR, HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_IN)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ACKUPD_MASK_PIPE_BMSK                                   0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_2_ACKUPD_MASK_PIPE_SHFT                                       0x8

#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000760)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000760)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000760)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_RMSK                                                    0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ATTR                                                        0x3
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ADDR, HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_IN)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ACKPOP_BLOCK_PIPE_BMSK                                  0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_3_ACKPOP_BLOCK_PIPE_SHFT                                      0x8

#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000764)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000764)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000764)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_RMSK                                                    0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ATTR                                                        0x3
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ADDR, HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_IN)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ACKPOP_MASK_PIPE_BMSK                                   0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_4_ACKPOP_MASK_PIPE_SHFT                                       0x8

#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000768)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000768)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000768)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_RMSK                                                    0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ATTR                                                        0x3
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ADDR, HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_IN)
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ACKPOP_REL_MASK_PIPE_BMSK                               0x1ff00
#define HWIO_IPA_PROD_ACKMNGR_CONTROL_CFG_5_ACKPOP_REL_MASK_PIPE_SHFT                                   0x8

#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR                                          (IPA_DEBUG_REG_BASE      + 0x0000076c)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_PHYS                                          (IPA_DEBUG_REG_BASE_PHYS + 0x0000076c)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_OFFS                                          (IPA_DEBUG_REG_BASE_OFFS + 0x0000076c)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_RMSK                                          0xffffffff
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ATTR                                                 0x3
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR, HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_IN)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_LENGTH_BMSK                            0xffff0000
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_LENGTH_SHFT                                  0x10
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_BMSK                                0xff00
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_SHFT                                   0x8
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SENT_BMSK                                    0x80
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SENT_SHFT                                     0x7
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_ORIGIN_BMSK                                  0x40
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_ORIGIN_SHFT                                   0x6
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_VALID_BMSK                            0x20
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_ID_VALID_SHFT                             0x5
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_PIPE_BMSK                                0x1f
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKINJ_CFG_ACKINJ_SRC_PIPE_SHFT                                 0x0

#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR                                          (IPA_DEBUG_REG_BASE      + 0x00000770)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_PHYS                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000770)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_OFFS                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000770)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_RMSK                                              0xff1f
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ATTR                                                 0x3
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR, HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ADDR,m,v,HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_IN)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_ID_BMSK                                0xff00
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_ID_SHFT                                   0x8
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_PIPE_BMSK                                0x1f
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_ACKUPD_CFG_ACKUPD_SRC_PIPE_SHFT                                 0x0

#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_ADDR                                                 (IPA_DEBUG_REG_BASE      + 0x00000774)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_PHYS                                                 (IPA_DEBUG_REG_BASE_PHYS + 0x00000774)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_OFFS                                                 (IPA_DEBUG_REG_BASE_OFFS + 0x00000774)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_RMSK                                                        0x3
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_ATTR                                                        0x2
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_OUT(v)      \
        out_dword(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_ADDR,v)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_ACKUPD_VALID_BMSK                                           0x2
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_ACKUPD_VALID_SHFT                                           0x1
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_ACKINJ_VALID_BMSK                                           0x1
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_CMD_ACKINJ_VALID_SHFT                                           0x0

#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ADDR                                              (IPA_DEBUG_REG_BASE      + 0x00000778)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_PHYS                                              (IPA_DEBUG_REG_BASE_PHYS + 0x00000778)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_OFFS                                              (IPA_DEBUG_REG_BASE_OFFS + 0x00000778)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_RMSK                                                     0x3
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ATTR                                                     0x1
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_IN          \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ADDR, HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_RMSK)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_INM(m)      \
        in_dword_masked(HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ADDR, m)
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ACKUPD_READY_BMSK                                        0x2
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ACKUPD_READY_SHFT                                        0x1
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ACKINJ_READY_BMSK                                        0x1
#define HWIO_IPA_PROD_ACKMNGR_SW_ACCESS_STATUS_ACKINJ_READY_SHFT                                        0x0

#define HWIO_IPA_SPARE_REG_1_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x00000780)
#define HWIO_IPA_SPARE_REG_1_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000780)
#define HWIO_IPA_SPARE_REG_1_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000780)
#define HWIO_IPA_SPARE_REG_1_RMSK                                                                0xffffffff
#define HWIO_IPA_SPARE_REG_1_ATTR                                                                       0x3
#define HWIO_IPA_SPARE_REG_1_IN          \
        in_dword_masked(HWIO_IPA_SPARE_REG_1_ADDR, HWIO_IPA_SPARE_REG_1_RMSK)
#define HWIO_IPA_SPARE_REG_1_INM(m)      \
        in_dword_masked(HWIO_IPA_SPARE_REG_1_ADDR, m)
#define HWIO_IPA_SPARE_REG_1_OUT(v)      \
        out_dword(HWIO_IPA_SPARE_REG_1_ADDR,v)
#define HWIO_IPA_SPARE_REG_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SPARE_REG_1_ADDR,m,v,HWIO_IPA_SPARE_REG_1_IN)
#define HWIO_IPA_SPARE_REG_1_GENERAL_CONFIG_BMSK                                                 0xffffffff
#define HWIO_IPA_SPARE_REG_1_GENERAL_CONFIG_SHFT                                                        0x0

#define HWIO_IPA_SPARE_REG_2_ADDR                                                                (IPA_DEBUG_REG_BASE      + 0x00000784)
#define HWIO_IPA_SPARE_REG_2_PHYS                                                                (IPA_DEBUG_REG_BASE_PHYS + 0x00000784)
#define HWIO_IPA_SPARE_REG_2_OFFS                                                                (IPA_DEBUG_REG_BASE_OFFS + 0x00000784)
#define HWIO_IPA_SPARE_REG_2_RMSK                                                                0xffffffff
#define HWIO_IPA_SPARE_REG_2_ATTR                                                                       0x3
#define HWIO_IPA_SPARE_REG_2_IN          \
        in_dword_masked(HWIO_IPA_SPARE_REG_2_ADDR, HWIO_IPA_SPARE_REG_2_RMSK)
#define HWIO_IPA_SPARE_REG_2_INM(m)      \
        in_dword_masked(HWIO_IPA_SPARE_REG_2_ADDR, m)
#define HWIO_IPA_SPARE_REG_2_OUT(v)      \
        out_dword(HWIO_IPA_SPARE_REG_2_ADDR,v)
#define HWIO_IPA_SPARE_REG_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SPARE_REG_2_ADDR,m,v,HWIO_IPA_SPARE_REG_2_IN)
#define HWIO_IPA_SPARE_REG_2_GENERAL_CONFIG_BMSK                                                 0xffffffff
#define HWIO_IPA_SPARE_REG_2_GENERAL_CONFIG_SHFT                                                        0x0

#define HWIO_IPA_ENDP_GSI_CFG1_n_ADDR(n)                                                         (IPA_DEBUG_REG_BASE      + 0x00000794 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG1_n_PHYS(n)                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000794 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG1_n_OFFS(n)                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000794 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG1_n_RMSK                                                            0x80011f0f
#define HWIO_IPA_ENDP_GSI_CFG1_n_MAXn                                                                    16
#define HWIO_IPA_ENDP_GSI_CFG1_n_ATTR                                                                   0x3
#define HWIO_IPA_ENDP_GSI_CFG1_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG1_n_ADDR(n), HWIO_IPA_ENDP_GSI_CFG1_n_RMSK)
#define HWIO_IPA_ENDP_GSI_CFG1_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG1_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_GSI_CFG1_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_GSI_CFG1_n_ADDR(n),val)
#define HWIO_IPA_ENDP_GSI_CFG1_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_GSI_CFG1_n_ADDR(n),mask,val,HWIO_IPA_ENDP_GSI_CFG1_n_INI(n))
#define HWIO_IPA_ENDP_GSI_CFG1_n_INIT_ENDP_BMSK                                                  0x80000000
#define HWIO_IPA_ENDP_GSI_CFG1_n_INIT_ENDP_SHFT                                                        0x1f
#define HWIO_IPA_ENDP_GSI_CFG1_n_ENDP_EN_BMSK                                                       0x10000
#define HWIO_IPA_ENDP_GSI_CFG1_n_ENDP_EN_SHFT                                                          0x10
#define HWIO_IPA_ENDP_GSI_CFG1_n_CHID_BMSK                                                           0x1f00
#define HWIO_IPA_ENDP_GSI_CFG1_n_CHID_SHFT                                                              0x8
#define HWIO_IPA_ENDP_GSI_CFG1_n_EE_BMSK                                                                0xf
#define HWIO_IPA_ENDP_GSI_CFG1_n_EE_SHFT                                                                0x0

#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000908)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000908)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000908)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_RMSK                                             0xffffffff
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_ATTR                                                    0x3
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_IN          \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_ADDR, HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_RMSK)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_ADDR, m)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_OUT(v)      \
        out_dword(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_ADDR,v)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_ADDR,m,v,HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_IN)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_GEN_TLV_OUT_ADDR_LSB_BMSK                        0xffffffff
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_1_GEN_TLV_OUT_ADDR_LSB_SHFT                               0x0

#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x0000090c)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x0000090c)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x0000090c)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_RMSK                                             0xffffffff
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_ATTR                                                    0x3
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_IN          \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_ADDR, HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_RMSK)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_ADDR, m)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_OUT(v)      \
        out_dword(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_ADDR,v)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_ADDR,m,v,HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_IN)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_EE_BMSK                              0xf0000000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_EE_SHFT                                    0x1c
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_ROUTINE_BMSK                          0xf000000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_ROUTINE_SHFT                               0x18
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_LENGTH_BMSK                            0xffff00
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_LENGTH_SHFT                                 0x8
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_ADDR_MSB_BMSK                              0xff
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_2_GEN_TLV_OUT_ADDR_MSB_SHFT                               0x0

#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_ADDR                                             (IPA_DEBUG_REG_BASE      + 0x00000910)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_PHYS                                             (IPA_DEBUG_REG_BASE_PHYS + 0x00000910)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_OFFS                                             (IPA_DEBUG_REG_BASE_OFFS + 0x00000910)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_RMSK                                             0xffff3f1f
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_ATTR                                                    0x3
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_IN          \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_ADDR, HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_RMSK)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_ADDR, m)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_OUT(v)      \
        out_dword(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_ADDR,v)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_ADDR,m,v,HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_IN)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_USER_DATA_BMSK                       0xfffe0000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_USER_DATA_SHFT                             0x11
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_CHAIN_BMSK                              0x10000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_CHAIN_SHFT                                 0x10
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_TOP_ADDR_BIT_BMSK                        0x2000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_TOP_ADDR_BIT_SHFT                           0xd
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_DIRECTION_BMSK                           0x1000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_DIRECTION_SHFT                              0xc
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_TYPE_BMSK                                 0xf00
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_TYPE_SHFT                                   0x8
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_CHID_BMSK                                  0x1f
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_3_GEN_TLV_OUT_CHID_SHFT                                   0x0

#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_ADDR                                          (IPA_DEBUG_REG_BASE      + 0x00000914)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_PHYS                                          (IPA_DEBUG_REG_BASE_PHYS + 0x00000914)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_OFFS                                          (IPA_DEBUG_REG_BASE_OFFS + 0x00000914)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_RMSK                                            0x1100f1
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_ATTR                                                 0x3
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_IN          \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_ADDR, HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_RMSK)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_ADDR, m)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_OUT(v)      \
        out_dword(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_ADDR,v)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_ADDR,m,v,HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_IN)
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_EN_BMSK                             0x100000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_EN_SHFT                                 0x14
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_ACTIVATE_BMSK                        0x10000
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_ACTIVATE_SHFT                           0x10
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_STATUS_BMSK                             0xf0
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_STATUS_SHFT                              0x4
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_RDY_BMSK                                 0x1
#define HWIO_IPA_GSI_IPA_IF_TLV_OUT_GENERATOR_CTRL_GEN_TLV_OUT_RDY_SHFT                                 0x0

#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_ADDR                                                      (IPA_DEBUG_REG_BASE      + 0x00000918)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_PHYS                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000918)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_OFFS                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000918)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_RMSK                                                             0x1
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_ATTR                                                             0x3
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_IN          \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_ADDR, HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_RMSK)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_ADDR, m)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_OUT(v)      \
        out_dword(HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_ADDR,v)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_ADDR,m,v,HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_IN)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_GEN_TLV_IN_RDY_BMSK                                              0x1
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_RDY_GEN_TLV_IN_RDY_SHFT                                              0x0

#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x0000091c)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x0000091c)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x0000091c)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_RMSK                                                   0xffffffff
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_ATTR                                                          0x1
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_IN          \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_ADDR, HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_RMSK)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_ADDR, m)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_GEN_TLV_IN_LENGTH_BMSK                                 0xffff0000
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_GEN_TLV_IN_LENGTH_SHFT                                       0x10
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_GEN_TLV_IN_USER_DATA_BMSK                                  0xffff
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_1_GEN_TLV_IN_USER_DATA_SHFT                                     0x0

#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_ADDR                                                   (IPA_DEBUG_REG_BASE      + 0x00000920)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_PHYS                                                   (IPA_DEBUG_REG_BASE_PHYS + 0x00000920)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_OFFS                                                   (IPA_DEBUG_REG_BASE_OFFS + 0x00000920)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_RMSK                                                   0xf00f1ff1
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_ATTR                                                          0x3
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_IN          \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_ADDR, HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_RMSK)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_INM(m)      \
        in_dword_masked(HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_ADDR, m)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_OUT(v)      \
        out_dword(HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_ADDR,v)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_ADDR,m,v,HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_IN)
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_ROUTINE_BMSK                                0xf0000000
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_ROUTINE_SHFT                                      0x1c
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_STATUS_BMSK                                    0xf0000
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_STATUS_SHFT                                       0x10
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_CHID_BMSK                                       0x1f00
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_CHID_SHFT                                          0x8
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_EE_BMSK                                           0xf0
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_EE_SHFT                                            0x4
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_EOT_BMSK                                           0x1
#define HWIO_IPA_GSI_IPA_IF_TLV_IN_DATA_2_GEN_TLV_IN_EOT_SHFT                                           0x0

#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_ADDR(n)                                                      (IPA_DEBUG_REG_BASE      + 0x00000924 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_PHYS(n)                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x00000924 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_OFFS(n)                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x00000924 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_RMSK                                                           0x3f01ff
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_MAXn                                                                 16
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_ATTR                                                                0x3
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG_TLV_n_ADDR(n), HWIO_IPA_ENDP_GSI_CFG_TLV_n_RMSK)
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG_TLV_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_GSI_CFG_TLV_n_ADDR(n),val)
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_GSI_CFG_TLV_n_ADDR(n),mask,val,HWIO_IPA_ENDP_GSI_CFG_TLV_n_INI(n))
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_TLV_FIFO_SIZE_BMSK                                             0x3f0000
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_TLV_FIFO_SIZE_SHFT                                                 0x10
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_TLV_FIFO_START_ADDR_BMSK                                          0x1ff
#define HWIO_IPA_ENDP_GSI_CFG_TLV_n_TLV_FIFO_START_ADDR_SHFT                                            0x0

#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_ADDR(n)                                                      (IPA_DEBUG_REG_BASE      + 0x000009a8 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_PHYS(n)                                                      (IPA_DEBUG_REG_BASE_PHYS + 0x000009a8 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_OFFS(n)                                                      (IPA_DEBUG_REG_BASE_OFFS + 0x000009a8 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_RMSK                                                           0x7f03ff
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_MAXn                                                                 16
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_ATTR                                                                0x3
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG_AOS_n_ADDR(n), HWIO_IPA_ENDP_GSI_CFG_AOS_n_RMSK)
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG_AOS_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_GSI_CFG_AOS_n_ADDR(n),val)
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_GSI_CFG_AOS_n_ADDR(n),mask,val,HWIO_IPA_ENDP_GSI_CFG_AOS_n_INI(n))
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_AOS_FIFO_SIZE_BMSK                                             0x7f0000
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_AOS_FIFO_SIZE_SHFT                                                 0x10
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_AOS_FIFO_START_ADDR_BMSK                                          0x3ff
#define HWIO_IPA_ENDP_GSI_CFG_AOS_n_AOS_FIFO_START_ADDR_SHFT                                            0x0

#define HWIO_IPA_ENDP_GSI_CFG2_n_ADDR(n)                                                         (IPA_DEBUG_REG_BASE      + 0x00000a28 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG2_n_PHYS(n)                                                         (IPA_DEBUG_REG_BASE_PHYS + 0x00000a28 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG2_n_OFFS(n)                                                         (IPA_DEBUG_REG_BASE_OFFS + 0x00000a28 + 0x4 * (n))
#define HWIO_IPA_ENDP_GSI_CFG2_n_RMSK                                                                0xffff
#define HWIO_IPA_ENDP_GSI_CFG2_n_MAXn                                                                     7
#define HWIO_IPA_ENDP_GSI_CFG2_n_ATTR                                                                   0x3
#define HWIO_IPA_ENDP_GSI_CFG2_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG2_n_ADDR(n), HWIO_IPA_ENDP_GSI_CFG2_n_RMSK)
#define HWIO_IPA_ENDP_GSI_CFG2_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_GSI_CFG2_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_GSI_CFG2_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_GSI_CFG2_n_ADDR(n),val)
#define HWIO_IPA_ENDP_GSI_CFG2_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_GSI_CFG2_n_ADDR(n),mask,val,HWIO_IPA_ENDP_GSI_CFG2_n_INI(n))
#define HWIO_IPA_ENDP_GSI_CFG2_n_PUBLISH_THRESHOLD_BMSK                                              0xffff
#define HWIO_IPA_ENDP_GSI_CFG2_n_PUBLISH_THRESHOLD_SHFT                                                 0x0

#define HWIO_IPA_CTXH_CTRL_ADDR                                                                  (IPA_DEBUG_REG_BASE      + 0x00000afc)
#define HWIO_IPA_CTXH_CTRL_PHYS                                                                  (IPA_DEBUG_REG_BASE_PHYS + 0x00000afc)
#define HWIO_IPA_CTXH_CTRL_OFFS                                                                  (IPA_DEBUG_REG_BASE_OFFS + 0x00000afc)
#define HWIO_IPA_CTXH_CTRL_RMSK                                                                  0x8000000f
#define HWIO_IPA_CTXH_CTRL_ATTR                                                                         0x3
#define HWIO_IPA_CTXH_CTRL_IN          \
        in_dword_masked(HWIO_IPA_CTXH_CTRL_ADDR, HWIO_IPA_CTXH_CTRL_RMSK)
#define HWIO_IPA_CTXH_CTRL_INM(m)      \
        in_dword_masked(HWIO_IPA_CTXH_CTRL_ADDR, m)
#define HWIO_IPA_CTXH_CTRL_OUT(v)      \
        out_dword(HWIO_IPA_CTXH_CTRL_ADDR,v)
#define HWIO_IPA_CTXH_CTRL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_CTXH_CTRL_ADDR,m,v,HWIO_IPA_CTXH_CTRL_IN)
#define HWIO_IPA_CTXH_CTRL_CTXH_LOCK_BMSK                                                        0x80000000
#define HWIO_IPA_CTXH_CTRL_CTXH_LOCK_SHFT                                                              0x1f
#define HWIO_IPA_CTXH_CTRL_CTXH_LOCK_ID_BMSK                                                            0xf
#define HWIO_IPA_CTXH_CTRL_CTXH_LOCK_ID_SHFT                                                            0x0

#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_ADDR(m,n)                                                    (IPA_DEBUG_REG_BASE      + 0x00000b00 + 0x80 * (m) + 0x4 * (n))
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_PHYS(m,n)                                                    (IPA_DEBUG_REG_BASE_PHYS + 0x00000b00 + 0x80 * (m) + 0x4 * (n))
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_OFFS(m,n)                                                    (IPA_DEBUG_REG_BASE_OFFS + 0x00000b00 + 0x80 * (m) + 0x4 * (n))
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_RMSK                                                         0xffffffff
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_MAXm                                                                  2
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_MAXn                                                                 31
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_ATTR                                                                0x3
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_INI2(m,n)        \
        in_dword_masked(HWIO_IPA_CTX_ID_m_CTX_NUM_n_ADDR(m,n), HWIO_IPA_CTX_ID_m_CTX_NUM_n_RMSK)
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_INMI2(m,n,mask)    \
        in_dword_masked(HWIO_IPA_CTX_ID_m_CTX_NUM_n_ADDR(m,n), mask)
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_OUTI2(m,n,val)    \
        out_dword(HWIO_IPA_CTX_ID_m_CTX_NUM_n_ADDR(m,n),val)
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_OUTMI2(m,n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_CTX_ID_m_CTX_NUM_n_ADDR(m,n),mask,val,HWIO_IPA_CTX_ID_m_CTX_NUM_n_INI2(m,n))
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_IPA_CTXH_DATA_BMSK                                           0xffffffff
#define HWIO_IPA_CTX_ID_m_CTX_NUM_n_IPA_CTXH_DATA_SHFT                                                  0x0

/*----------------------------------------------------------------------------
 * MODULE: IPA_CFG
 *--------------------------------------------------------------------------*/

#define IPA_CFG_REG_BASE                                                                                          (IPA_IPA_WRAPPER_BASE      + 0x00040000)
#define IPA_CFG_REG_BASE_PHYS                                                                                     (IPA_IPA_WRAPPER_BASE_PHYS + 0x00040000)
#define IPA_CFG_REG_BASE_OFFS                                                                                     0x00040000

#define HWIO_IPA_COMP_HW_VERSION_ADDR                                                                             (IPA_CFG_REG_BASE      + 0x00000030)
#define HWIO_IPA_COMP_HW_VERSION_PHYS                                                                             (IPA_CFG_REG_BASE_PHYS + 0x00000030)
#define HWIO_IPA_COMP_HW_VERSION_OFFS                                                                             (IPA_CFG_REG_BASE_OFFS + 0x00000030)
#define HWIO_IPA_COMP_HW_VERSION_RMSK                                                                             0xffffffff
#define HWIO_IPA_COMP_HW_VERSION_ATTR                                                                                    0x1
#define HWIO_IPA_COMP_HW_VERSION_IN          \
        in_dword_masked(HWIO_IPA_COMP_HW_VERSION_ADDR, HWIO_IPA_COMP_HW_VERSION_RMSK)
#define HWIO_IPA_COMP_HW_VERSION_INM(m)      \
        in_dword_masked(HWIO_IPA_COMP_HW_VERSION_ADDR, m)
#define HWIO_IPA_COMP_HW_VERSION_MAJOR_BMSK                                                                       0xf0000000
#define HWIO_IPA_COMP_HW_VERSION_MAJOR_SHFT                                                                             0x1c
#define HWIO_IPA_COMP_HW_VERSION_MINOR_BMSK                                                                        0xfff0000
#define HWIO_IPA_COMP_HW_VERSION_MINOR_SHFT                                                                             0x10
#define HWIO_IPA_COMP_HW_VERSION_STEP_BMSK                                                                            0xffff
#define HWIO_IPA_COMP_HW_VERSION_STEP_SHFT                                                                               0x0

#define HWIO_IPA_VERSION_ADDR                                                                                     (IPA_CFG_REG_BASE      + 0x00000034)
#define HWIO_IPA_VERSION_PHYS                                                                                     (IPA_CFG_REG_BASE_PHYS + 0x00000034)
#define HWIO_IPA_VERSION_OFFS                                                                                     (IPA_CFG_REG_BASE_OFFS + 0x00000034)
#define HWIO_IPA_VERSION_RMSK                                                                                     0xffffffff
#define HWIO_IPA_VERSION_ATTR                                                                                            0x1
#define HWIO_IPA_VERSION_IN          \
        in_dword_masked(HWIO_IPA_VERSION_ADDR, HWIO_IPA_VERSION_RMSK)
#define HWIO_IPA_VERSION_INM(m)      \
        in_dword_masked(HWIO_IPA_VERSION_ADDR, m)
#define HWIO_IPA_VERSION_IPA_R_REV_BMSK                                                                           0xff000000
#define HWIO_IPA_VERSION_IPA_R_REV_SHFT                                                                                 0x18
#define HWIO_IPA_VERSION_IPA_Q_REV_BMSK                                                                             0xff0000
#define HWIO_IPA_VERSION_IPA_Q_REV_SHFT                                                                                 0x10
#define HWIO_IPA_VERSION_IPA_P_REV_BMSK                                                                               0xff00
#define HWIO_IPA_VERSION_IPA_P_REV_SHFT                                                                                  0x8
#define HWIO_IPA_VERSION_IPA_ECO_REV_BMSK                                                                               0xff
#define HWIO_IPA_VERSION_IPA_ECO_REV_SHFT                                                                                0x0

#define HWIO_IPA_ENABLED_PIPES_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x00000038)
#define HWIO_IPA_ENABLED_PIPES_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x00000038)
#define HWIO_IPA_ENABLED_PIPES_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x00000038)
#define HWIO_IPA_ENABLED_PIPES_RMSK                                                                                     0x1f
#define HWIO_IPA_ENABLED_PIPES_ATTR                                                                                      0x1
#define HWIO_IPA_ENABLED_PIPES_IN          \
        in_dword_masked(HWIO_IPA_ENABLED_PIPES_ADDR, HWIO_IPA_ENABLED_PIPES_RMSK)
#define HWIO_IPA_ENABLED_PIPES_INM(m)      \
        in_dword_masked(HWIO_IPA_ENABLED_PIPES_ADDR, m)
#define HWIO_IPA_ENABLED_PIPES_ENABLED_PIPES_BMSK                                                                       0x1f
#define HWIO_IPA_ENABLED_PIPES_ENABLED_PIPES_SHFT                                                                        0x0

#define HWIO_IPA_COMP_CFG_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x0000003c)
#define HWIO_IPA_COMP_CFG_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x0000003c)
#define HWIO_IPA_COMP_CFG_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x0000003c)
#define HWIO_IPA_COMP_CFG_RMSK                                                                                      0x1fffff
#define HWIO_IPA_COMP_CFG_ATTR                                                                                           0x3
#define HWIO_IPA_COMP_CFG_IN          \
        in_dword_masked(HWIO_IPA_COMP_CFG_ADDR, HWIO_IPA_COMP_CFG_RMSK)
#define HWIO_IPA_COMP_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_COMP_CFG_ADDR, m)
#define HWIO_IPA_COMP_CFG_OUT(v)      \
        out_dword(HWIO_IPA_COMP_CFG_ADDR,v)
#define HWIO_IPA_COMP_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_COMP_CFG_ADDR,m,v,HWIO_IPA_COMP_CFG_IN)
#define HWIO_IPA_COMP_CFG_IPA_ATOMIC_FETCHER_ARB_LOCK_DIS_BMSK                                                      0x1e0000
#define HWIO_IPA_COMP_CFG_IPA_ATOMIC_FETCHER_ARB_LOCK_DIS_SHFT                                                          0x11
#define HWIO_IPA_COMP_CFG_IPA_QMB_SELECT_BY_ADDRESS_GLOBAL_EN_BMSK                                                   0x10000
#define HWIO_IPA_COMP_CFG_IPA_QMB_SELECT_BY_ADDRESS_GLOBAL_EN_SHFT                                                      0x10
#define HWIO_IPA_COMP_CFG_GSI_MULTI_AXI_MASTERS_DIS_BMSK                                                              0x8000
#define HWIO_IPA_COMP_CFG_GSI_MULTI_AXI_MASTERS_DIS_SHFT                                                                 0xf
#define HWIO_IPA_COMP_CFG_GSI_SNOC_CNOC_LOOP_PROTECTION_DISABLE_BMSK                                                  0x4000
#define HWIO_IPA_COMP_CFG_GSI_SNOC_CNOC_LOOP_PROTECTION_DISABLE_SHFT                                                     0xe
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_SNOC_CNOC_LOOP_PROTECTION_DISABLE_BMSK                                            0x2000
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_SNOC_CNOC_LOOP_PROTECTION_DISABLE_SHFT                                               0xd
#define HWIO_IPA_COMP_CFG_GEN_QMB_1_MULTI_INORDER_WR_DIS_BMSK                                                         0x1000
#define HWIO_IPA_COMP_CFG_GEN_QMB_1_MULTI_INORDER_WR_DIS_SHFT                                                            0xc
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_MULTI_INORDER_WR_DIS_BMSK                                                          0x800
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_MULTI_INORDER_WR_DIS_SHFT                                                            0xb
#define HWIO_IPA_COMP_CFG_GEN_QMB_1_MULTI_INORDER_RD_DIS_BMSK                                                          0x400
#define HWIO_IPA_COMP_CFG_GEN_QMB_1_MULTI_INORDER_RD_DIS_SHFT                                                            0xa
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_MULTI_INORDER_RD_DIS_BMSK                                                          0x200
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_MULTI_INORDER_RD_DIS_SHFT                                                            0x9
#define HWIO_IPA_COMP_CFG_GSI_MULTI_INORDER_WR_DIS_BMSK                                                                0x100
#define HWIO_IPA_COMP_CFG_GSI_MULTI_INORDER_WR_DIS_SHFT                                                                  0x8
#define HWIO_IPA_COMP_CFG_GSI_MULTI_INORDER_RD_DIS_BMSK                                                                 0x80
#define HWIO_IPA_COMP_CFG_GSI_MULTI_INORDER_RD_DIS_SHFT                                                                  0x7
#define HWIO_IPA_COMP_CFG_IPA_QMB_SELECT_BY_ADDRESS_PROD_EN_BMSK                                                        0x40
#define HWIO_IPA_COMP_CFG_IPA_QMB_SELECT_BY_ADDRESS_PROD_EN_SHFT                                                         0x6
#define HWIO_IPA_COMP_CFG_IPA_QMB_SELECT_BY_ADDRESS_CONS_EN_BMSK                                                        0x20
#define HWIO_IPA_COMP_CFG_IPA_QMB_SELECT_BY_ADDRESS_CONS_EN_SHFT                                                         0x5
#define HWIO_IPA_COMP_CFG_IPA_DCMP_FAST_CLK_EN_BMSK                                                                     0x10
#define HWIO_IPA_COMP_CFG_IPA_DCMP_FAST_CLK_EN_SHFT                                                                      0x4
#define HWIO_IPA_COMP_CFG_GEN_QMB_1_SNOC_BYPASS_DIS_BMSK                                                                 0x8
#define HWIO_IPA_COMP_CFG_GEN_QMB_1_SNOC_BYPASS_DIS_SHFT                                                                 0x3
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_SNOC_BYPASS_DIS_BMSK                                                                 0x4
#define HWIO_IPA_COMP_CFG_GEN_QMB_0_SNOC_BYPASS_DIS_SHFT                                                                 0x2
#define HWIO_IPA_COMP_CFG_GSI_SNOC_BYPASS_DIS_BMSK                                                                       0x2
#define HWIO_IPA_COMP_CFG_GSI_SNOC_BYPASS_DIS_SHFT                                                                       0x1
#define HWIO_IPA_COMP_CFG_ENABLE_BMSK                                                                                    0x1
#define HWIO_IPA_COMP_CFG_ENABLE_SHFT                                                                                    0x0

#define HWIO_IPA_COMP_SW_RESET_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x00000040)
#define HWIO_IPA_COMP_SW_RESET_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x00000040)
#define HWIO_IPA_COMP_SW_RESET_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x00000040)
#define HWIO_IPA_COMP_SW_RESET_RMSK                                                                                      0x1
#define HWIO_IPA_COMP_SW_RESET_ATTR                                                                                      0x2
#define HWIO_IPA_COMP_SW_RESET_OUT(v)      \
        out_dword(HWIO_IPA_COMP_SW_RESET_ADDR,v)
#define HWIO_IPA_COMP_SW_RESET_SW_RESET_BMSK                                                                             0x1
#define HWIO_IPA_COMP_SW_RESET_SW_RESET_SHFT                                                                             0x0

#define HWIO_IPA_CLKON_CFG_ADDR                                                                                   (IPA_CFG_REG_BASE      + 0x00000044)
#define HWIO_IPA_CLKON_CFG_PHYS                                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000044)
#define HWIO_IPA_CLKON_CFG_OFFS                                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000044)
#define HWIO_IPA_CLKON_CFG_RMSK                                                                                   0x3fffffff
#define HWIO_IPA_CLKON_CFG_ATTR                                                                                          0x3
#define HWIO_IPA_CLKON_CFG_IN          \
        in_dword_masked(HWIO_IPA_CLKON_CFG_ADDR, HWIO_IPA_CLKON_CFG_RMSK)
#define HWIO_IPA_CLKON_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_CLKON_CFG_ADDR, m)
#define HWIO_IPA_CLKON_CFG_OUT(v)      \
        out_dword(HWIO_IPA_CLKON_CFG_ADDR,v)
#define HWIO_IPA_CLKON_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_CLKON_CFG_ADDR,m,v,HWIO_IPA_CLKON_CFG_IN)
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_GLOBAL_2X_CLK_BMSK                                                            0x20000000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_GLOBAL_2X_CLK_SHFT                                                                  0x1d
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_GLOBAL_BMSK                                                                   0x10000000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_GLOBAL_SHFT                                                                         0x1c
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_GSI_IF_BMSK                                                                    0x8000000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_GSI_IF_SHFT                                                                         0x1b
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_WEIGHT_ARB_BMSK                                                                0x4000000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_WEIGHT_ARB_SHFT                                                                     0x1a
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_QMB_BMSK                                                                       0x2000000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_QMB_SHFT                                                                            0x19
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RAM_SLAVEWAY_BMSK                                                              0x1000000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RAM_SLAVEWAY_SHFT                                                                   0x18
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_AGGR_WRAPPER_BMSK                                                               0x800000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_AGGR_WRAPPER_SHFT                                                                   0x17
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_QSB2AXI_CMDQ_L_BMSK                                                             0x400000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_QSB2AXI_CMDQ_L_SHFT                                                                 0x16
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_FNR_BMSK                                                                        0x200000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_FNR_SHFT                                                                            0x15
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_TX_1_BMSK                                                                       0x100000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_TX_1_SHFT                                                                           0x14
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_TX_0_BMSK                                                                        0x80000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_TX_0_SHFT                                                                           0x13
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_NTF_TX_CMDQS_BMSK                                                                0x40000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_NTF_TX_CMDQS_SHFT                                                                   0x12
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_DCMP_BMSK                                                                        0x20000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_DCMP_SHFT                                                                           0x11
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_H_DCPH_BMSK                                                                      0x10000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_H_DCPH_SHFT                                                                         0x10
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_D_DCPH_BMSK                                                                       0x8000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_D_DCPH_SHFT                                                                          0xf
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_ACK_MNGR_BMSK                                                                     0x4000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_ACK_MNGR_SHFT                                                                        0xe
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_CTX_HANDLER_BMSK                                                                  0x2000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_CTX_HANDLER_SHFT                                                                     0xd
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RSRC_MNGR_BMSK                                                                    0x1000
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RSRC_MNGR_SHFT                                                                       0xc
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_DPS_TX_CMDQS_BMSK                                                                  0x800
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_DPS_TX_CMDQS_SHFT                                                                    0xb
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_HPS_DPS_CMDQS_BMSK                                                                 0x400
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_HPS_DPS_CMDQS_SHFT                                                                   0xa
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RX_HPS_CMDQS_BMSK                                                                  0x200
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RX_HPS_CMDQS_SHFT                                                                    0x9
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_DPS_BMSK                                                                           0x100
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_DPS_SHFT                                                                             0x8
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_HPS_BMSK                                                                            0x80
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_HPS_SHFT                                                                             0x7
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_FTCH_DPS_BMSK                                                                       0x40
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_FTCH_DPS_SHFT                                                                        0x6
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_FTCH_HPS_BMSK                                                                       0x20
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_FTCH_HPS_SHFT                                                                        0x5
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RAM_ARB_BMSK                                                                        0x10
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RAM_ARB_SHFT                                                                         0x4
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_MISC_BMSK                                                                            0x8
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_MISC_SHFT                                                                            0x3
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_TX_WRAPPER_BMSK                                                                      0x4
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_TX_WRAPPER_SHFT                                                                      0x2
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_PROC_BMSK                                                                            0x2
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_PROC_SHFT                                                                            0x1
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RX_BMSK                                                                              0x1
#define HWIO_IPA_CLKON_CFG_CGC_OPEN_RX_SHFT                                                                              0x0

#define HWIO_IPA_ROUTE_ADDR                                                                                       (IPA_CFG_REG_BASE      + 0x00000048)
#define HWIO_IPA_ROUTE_PHYS                                                                                       (IPA_CFG_REG_BASE_PHYS + 0x00000048)
#define HWIO_IPA_ROUTE_OFFS                                                                                       (IPA_CFG_REG_BASE_OFFS + 0x00000048)
#define HWIO_IPA_ROUTE_RMSK                                                                                        0x13fffff
#define HWIO_IPA_ROUTE_ATTR                                                                                              0x3
#define HWIO_IPA_ROUTE_IN          \
        in_dword_masked(HWIO_IPA_ROUTE_ADDR, HWIO_IPA_ROUTE_RMSK)
#define HWIO_IPA_ROUTE_INM(m)      \
        in_dword_masked(HWIO_IPA_ROUTE_ADDR, m)
#define HWIO_IPA_ROUTE_OUT(v)      \
        out_dword(HWIO_IPA_ROUTE_ADDR,v)
#define HWIO_IPA_ROUTE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_ROUTE_ADDR,m,v,HWIO_IPA_ROUTE_IN)
#define HWIO_IPA_ROUTE_ROUTE_DEF_RETAIN_HDR_BMSK                                                                   0x1000000
#define HWIO_IPA_ROUTE_ROUTE_DEF_RETAIN_HDR_SHFT                                                                        0x18
#define HWIO_IPA_ROUTE_ROUTE_FRAG_DEF_PIPE_BMSK                                                                     0x3e0000
#define HWIO_IPA_ROUTE_ROUTE_FRAG_DEF_PIPE_SHFT                                                                         0x11
#define HWIO_IPA_ROUTE_ROUTE_DEF_HDR_OFST_BMSK                                                                       0x1ff80
#define HWIO_IPA_ROUTE_ROUTE_DEF_HDR_OFST_SHFT                                                                           0x7
#define HWIO_IPA_ROUTE_ROUTE_DEF_HDR_TABLE_BMSK                                                                         0x40
#define HWIO_IPA_ROUTE_ROUTE_DEF_HDR_TABLE_SHFT                                                                          0x6
#define HWIO_IPA_ROUTE_ROUTE_DEF_PIPE_BMSK                                                                              0x3e
#define HWIO_IPA_ROUTE_ROUTE_DEF_PIPE_SHFT                                                                               0x1
#define HWIO_IPA_ROUTE_ROUTE_DIS_BMSK                                                                                    0x1
#define HWIO_IPA_ROUTE_ROUTE_DIS_SHFT                                                                                    0x0

#define HWIO_IPA_FILTER_ADDR                                                                                      (IPA_CFG_REG_BASE      + 0x0000004c)
#define HWIO_IPA_FILTER_PHYS                                                                                      (IPA_CFG_REG_BASE_PHYS + 0x0000004c)
#define HWIO_IPA_FILTER_OFFS                                                                                      (IPA_CFG_REG_BASE_OFFS + 0x0000004c)
#define HWIO_IPA_FILTER_RMSK                                                                                             0x1
#define HWIO_IPA_FILTER_ATTR                                                                                             0x3
#define HWIO_IPA_FILTER_IN          \
        in_dword_masked(HWIO_IPA_FILTER_ADDR, HWIO_IPA_FILTER_RMSK)
#define HWIO_IPA_FILTER_INM(m)      \
        in_dword_masked(HWIO_IPA_FILTER_ADDR, m)
#define HWIO_IPA_FILTER_OUT(v)      \
        out_dword(HWIO_IPA_FILTER_ADDR,v)
#define HWIO_IPA_FILTER_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_FILTER_ADDR,m,v,HWIO_IPA_FILTER_IN)
#define HWIO_IPA_FILTER_FILTER_DIS_BMSK                                                                                  0x1
#define HWIO_IPA_FILTER_FILTER_DIS_SHFT                                                                                  0x0

#define HWIO_IPA_MASTER_PRIORITY_ADDR                                                                             (IPA_CFG_REG_BASE      + 0x00000050)
#define HWIO_IPA_MASTER_PRIORITY_PHYS                                                                             (IPA_CFG_REG_BASE_PHYS + 0x00000050)
#define HWIO_IPA_MASTER_PRIORITY_OFFS                                                                             (IPA_CFG_REG_BASE_OFFS + 0x00000050)
#define HWIO_IPA_MASTER_PRIORITY_RMSK                                                                             0xffffffff
#define HWIO_IPA_MASTER_PRIORITY_ATTR                                                                                    0x3
#define HWIO_IPA_MASTER_PRIORITY_IN          \
        in_dword_masked(HWIO_IPA_MASTER_PRIORITY_ADDR, HWIO_IPA_MASTER_PRIORITY_RMSK)
#define HWIO_IPA_MASTER_PRIORITY_INM(m)      \
        in_dword_masked(HWIO_IPA_MASTER_PRIORITY_ADDR, m)
#define HWIO_IPA_MASTER_PRIORITY_OUT(v)      \
        out_dword(HWIO_IPA_MASTER_PRIORITY_ADDR,v)
#define HWIO_IPA_MASTER_PRIORITY_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_MASTER_PRIORITY_ADDR,m,v,HWIO_IPA_MASTER_PRIORITY_IN)
#define HWIO_IPA_MASTER_PRIORITY_MASTER_7_WR_BMSK                                                                 0xc0000000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_7_WR_SHFT                                                                       0x1e
#define HWIO_IPA_MASTER_PRIORITY_MASTER_7_RD_BMSK                                                                 0x30000000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_7_RD_SHFT                                                                       0x1c
#define HWIO_IPA_MASTER_PRIORITY_MASTER_6_WR_BMSK                                                                  0xc000000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_6_WR_SHFT                                                                       0x1a
#define HWIO_IPA_MASTER_PRIORITY_MASTER_6_RD_BMSK                                                                  0x3000000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_6_RD_SHFT                                                                       0x18
#define HWIO_IPA_MASTER_PRIORITY_MASTER_5_WR_BMSK                                                                   0xc00000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_5_WR_SHFT                                                                       0x16
#define HWIO_IPA_MASTER_PRIORITY_MASTER_5_RD_BMSK                                                                   0x300000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_5_RD_SHFT                                                                       0x14
#define HWIO_IPA_MASTER_PRIORITY_MASTER_4_WR_BMSK                                                                    0xc0000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_4_WR_SHFT                                                                       0x12
#define HWIO_IPA_MASTER_PRIORITY_MASTER_4_RD_BMSK                                                                    0x30000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_4_RD_SHFT                                                                       0x10
#define HWIO_IPA_MASTER_PRIORITY_MASTER_3_WR_BMSK                                                                     0xc000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_3_WR_SHFT                                                                        0xe
#define HWIO_IPA_MASTER_PRIORITY_MASTER_3_RD_BMSK                                                                     0x3000
#define HWIO_IPA_MASTER_PRIORITY_MASTER_3_RD_SHFT                                                                        0xc
#define HWIO_IPA_MASTER_PRIORITY_MASTER_2_WR_BMSK                                                                      0xc00
#define HWIO_IPA_MASTER_PRIORITY_MASTER_2_WR_SHFT                                                                        0xa
#define HWIO_IPA_MASTER_PRIORITY_MASTER_2_RD_BMSK                                                                      0x300
#define HWIO_IPA_MASTER_PRIORITY_MASTER_2_RD_SHFT                                                                        0x8
#define HWIO_IPA_MASTER_PRIORITY_MASTER_1_WR_BMSK                                                                       0xc0
#define HWIO_IPA_MASTER_PRIORITY_MASTER_1_WR_SHFT                                                                        0x6
#define HWIO_IPA_MASTER_PRIORITY_MASTER_1_RD_BMSK                                                                       0x30
#define HWIO_IPA_MASTER_PRIORITY_MASTER_1_RD_SHFT                                                                        0x4
#define HWIO_IPA_MASTER_PRIORITY_MASTER_0_WR_BMSK                                                                        0xc
#define HWIO_IPA_MASTER_PRIORITY_MASTER_0_WR_SHFT                                                                        0x2
#define HWIO_IPA_MASTER_PRIORITY_MASTER_0_RD_BMSK                                                                        0x3
#define HWIO_IPA_MASTER_PRIORITY_MASTER_0_RD_SHFT                                                                        0x0

#define HWIO_IPA_SHARED_MEM_SIZE_ADDR                                                                             (IPA_CFG_REG_BASE      + 0x00000054)
#define HWIO_IPA_SHARED_MEM_SIZE_PHYS                                                                             (IPA_CFG_REG_BASE_PHYS + 0x00000054)
#define HWIO_IPA_SHARED_MEM_SIZE_OFFS                                                                             (IPA_CFG_REG_BASE_OFFS + 0x00000054)
#define HWIO_IPA_SHARED_MEM_SIZE_RMSK                                                                             0xffffffff
#define HWIO_IPA_SHARED_MEM_SIZE_ATTR                                                                                    0x1
#define HWIO_IPA_SHARED_MEM_SIZE_IN          \
        in_dword_masked(HWIO_IPA_SHARED_MEM_SIZE_ADDR, HWIO_IPA_SHARED_MEM_SIZE_RMSK)
#define HWIO_IPA_SHARED_MEM_SIZE_INM(m)      \
        in_dword_masked(HWIO_IPA_SHARED_MEM_SIZE_ADDR, m)
#define HWIO_IPA_SHARED_MEM_SIZE_SHARED_MEM_BADDR_BMSK                                                            0xffff0000
#define HWIO_IPA_SHARED_MEM_SIZE_SHARED_MEM_BADDR_SHFT                                                                  0x10
#define HWIO_IPA_SHARED_MEM_SIZE_SHARED_MEM_SIZE_BMSK                                                                 0xffff
#define HWIO_IPA_SHARED_MEM_SIZE_SHARED_MEM_SIZE_SHFT                                                                    0x0

#define HWIO_IPA_NAT_TIMER_ADDR                                                                                   (IPA_CFG_REG_BASE      + 0x00000058)
#define HWIO_IPA_NAT_TIMER_PHYS                                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000058)
#define HWIO_IPA_NAT_TIMER_OFFS                                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000058)
#define HWIO_IPA_NAT_TIMER_RMSK                                                                                     0xffffff
#define HWIO_IPA_NAT_TIMER_ATTR                                                                                          0x1
#define HWIO_IPA_NAT_TIMER_IN          \
        in_dword_masked(HWIO_IPA_NAT_TIMER_ADDR, HWIO_IPA_NAT_TIMER_RMSK)
#define HWIO_IPA_NAT_TIMER_INM(m)      \
        in_dword_masked(HWIO_IPA_NAT_TIMER_ADDR, m)
#define HWIO_IPA_NAT_TIMER_NAT_TIMER_BMSK                                                                           0xffffff
#define HWIO_IPA_NAT_TIMER_NAT_TIMER_SHFT                                                                                0x0

#define HWIO_IPA_NAT_TIMER_RESET_ADDR                                                                             (IPA_CFG_REG_BASE      + 0x0000005c)
#define HWIO_IPA_NAT_TIMER_RESET_PHYS                                                                             (IPA_CFG_REG_BASE_PHYS + 0x0000005c)
#define HWIO_IPA_NAT_TIMER_RESET_OFFS                                                                             (IPA_CFG_REG_BASE_OFFS + 0x0000005c)
#define HWIO_IPA_NAT_TIMER_RESET_RMSK                                                                                    0x1
#define HWIO_IPA_NAT_TIMER_RESET_ATTR                                                                                    0x2
#define HWIO_IPA_NAT_TIMER_RESET_OUT(v)      \
        out_dword(HWIO_IPA_NAT_TIMER_RESET_ADDR,v)
#define HWIO_IPA_NAT_TIMER_RESET_NAT_TIMER_RESET_BMSK                                                                    0x1
#define HWIO_IPA_NAT_TIMER_RESET_NAT_TIMER_RESET_SHFT                                                                    0x0

#define HWIO_IPA_TAG_TIMER_ADDR                                                                                   (IPA_CFG_REG_BASE      + 0x00000060)
#define HWIO_IPA_TAG_TIMER_PHYS                                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000060)
#define HWIO_IPA_TAG_TIMER_OFFS                                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000060)
#define HWIO_IPA_TAG_TIMER_RMSK                                                                                     0xffffff
#define HWIO_IPA_TAG_TIMER_ATTR                                                                                          0x3
#define HWIO_IPA_TAG_TIMER_IN          \
        in_dword_masked(HWIO_IPA_TAG_TIMER_ADDR, HWIO_IPA_TAG_TIMER_RMSK)
#define HWIO_IPA_TAG_TIMER_INM(m)      \
        in_dword_masked(HWIO_IPA_TAG_TIMER_ADDR, m)
#define HWIO_IPA_TAG_TIMER_OUT(v)      \
        out_dword(HWIO_IPA_TAG_TIMER_ADDR,v)
#define HWIO_IPA_TAG_TIMER_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TAG_TIMER_ADDR,m,v,HWIO_IPA_TAG_TIMER_IN)
#define HWIO_IPA_TAG_TIMER_TAG_TIMER_BMSK                                                                           0xffffff
#define HWIO_IPA_TAG_TIMER_TAG_TIMER_SHFT                                                                                0x0

#define HWIO_IPA_FRAG_RULES_CLR_ADDR                                                                              (IPA_CFG_REG_BASE      + 0x0000006c)
#define HWIO_IPA_FRAG_RULES_CLR_PHYS                                                                              (IPA_CFG_REG_BASE_PHYS + 0x0000006c)
#define HWIO_IPA_FRAG_RULES_CLR_OFFS                                                                              (IPA_CFG_REG_BASE_OFFS + 0x0000006c)
#define HWIO_IPA_FRAG_RULES_CLR_RMSK                                                                                     0x1
#define HWIO_IPA_FRAG_RULES_CLR_ATTR                                                                                     0x2
#define HWIO_IPA_FRAG_RULES_CLR_OUT(v)      \
        out_dword(HWIO_IPA_FRAG_RULES_CLR_ADDR,v)
#define HWIO_IPA_FRAG_RULES_CLR_CLR_BMSK                                                                                 0x1
#define HWIO_IPA_FRAG_RULES_CLR_CLR_SHFT                                                                                 0x0

#define HWIO_IPA_PROC_IPH_CFG_ADDR                                                                                (IPA_CFG_REG_BASE      + 0x00000070)
#define HWIO_IPA_PROC_IPH_CFG_PHYS                                                                                (IPA_CFG_REG_BASE_PHYS + 0x00000070)
#define HWIO_IPA_PROC_IPH_CFG_OFFS                                                                                (IPA_CFG_REG_BASE_OFFS + 0x00000070)
#define HWIO_IPA_PROC_IPH_CFG_RMSK                                                                                  0xff0fff
#define HWIO_IPA_PROC_IPH_CFG_ATTR                                                                                       0x3
#define HWIO_IPA_PROC_IPH_CFG_IN          \
        in_dword_masked(HWIO_IPA_PROC_IPH_CFG_ADDR, HWIO_IPA_PROC_IPH_CFG_RMSK)
#define HWIO_IPA_PROC_IPH_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_PROC_IPH_CFG_ADDR, m)
#define HWIO_IPA_PROC_IPH_CFG_OUT(v)      \
        out_dword(HWIO_IPA_PROC_IPH_CFG_ADDR,v)
#define HWIO_IPA_PROC_IPH_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PROC_IPH_CFG_ADDR,m,v,HWIO_IPA_PROC_IPH_CFG_IN)
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_VALUE_BMSK                                               0xff0000
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_VALUE_SHFT                                                   0x10
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_IHL_TO_2ND_FRAG_EN_BMSK                                                   0x800
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_IHL_TO_2ND_FRAG_EN_SHFT                                                     0xb
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_DEST_BMSK                                                   0x400
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_DEST_SHFT                                                     0xa
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_HOP_BMSK                                                    0x200
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_HOP_SHFT                                                      0x9
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_ENABLE_BMSK                                                 0x100
#define HWIO_IPA_PROC_IPH_CFG_IPH_PKT_PARSER_PROTOCOL_STOP_ENABLE_SHFT                                                   0x8
#define HWIO_IPA_PROC_IPH_CFG_FTCH_DCPH_OVERLAP_ENABLE_BMSK                                                             0x80
#define HWIO_IPA_PROC_IPH_CFG_FTCH_DCPH_OVERLAP_ENABLE_SHFT                                                              0x7
#define HWIO_IPA_PROC_IPH_CFG_PIPESTAGE_OVERLAP_DISABLE_BMSK                                                            0x40
#define HWIO_IPA_PROC_IPH_CFG_PIPESTAGE_OVERLAP_DISABLE_SHFT                                                             0x6
#define HWIO_IPA_PROC_IPH_CFG_IPH_NAT_BLIND_INVALIDATE_TPORT_OFFSET_DISABLE_BMSK                                        0x20
#define HWIO_IPA_PROC_IPH_CFG_IPH_NAT_BLIND_INVALIDATE_TPORT_OFFSET_DISABLE_SHFT                                         0x5
#define HWIO_IPA_PROC_IPH_CFG_STATUS_FROM_IPH_FRST_ALWAYS_BMSK                                                          0x10
#define HWIO_IPA_PROC_IPH_CFG_STATUS_FROM_IPH_FRST_ALWAYS_SHFT                                                           0x4
#define HWIO_IPA_PROC_IPH_CFG_IPH_TIME_CNT_CLK_SRC_BMSK                                                                  0x8
#define HWIO_IPA_PROC_IPH_CFG_IPH_TIME_CNT_CLK_SRC_SHFT                                                                  0x3
#define HWIO_IPA_PROC_IPH_CFG_IPH_PIPELINING_DISABLE_BMSK                                                                0x4
#define HWIO_IPA_PROC_IPH_CFG_IPH_PIPELINING_DISABLE_SHFT                                                                0x2
#define HWIO_IPA_PROC_IPH_CFG_IPH_THRESHOLD_BMSK                                                                         0x3
#define HWIO_IPA_PROC_IPH_CFG_IPH_THRESHOLD_SHFT                                                                         0x0

#define HWIO_IPA_QSB_MAX_WRITES_ADDR                                                                              (IPA_CFG_REG_BASE      + 0x00000074)
#define HWIO_IPA_QSB_MAX_WRITES_PHYS                                                                              (IPA_CFG_REG_BASE_PHYS + 0x00000074)
#define HWIO_IPA_QSB_MAX_WRITES_OFFS                                                                              (IPA_CFG_REG_BASE_OFFS + 0x00000074)
#define HWIO_IPA_QSB_MAX_WRITES_RMSK                                                                                    0xff
#define HWIO_IPA_QSB_MAX_WRITES_ATTR                                                                                     0x3
#define HWIO_IPA_QSB_MAX_WRITES_IN          \
        in_dword_masked(HWIO_IPA_QSB_MAX_WRITES_ADDR, HWIO_IPA_QSB_MAX_WRITES_RMSK)
#define HWIO_IPA_QSB_MAX_WRITES_INM(m)      \
        in_dword_masked(HWIO_IPA_QSB_MAX_WRITES_ADDR, m)
#define HWIO_IPA_QSB_MAX_WRITES_OUT(v)      \
        out_dword(HWIO_IPA_QSB_MAX_WRITES_ADDR,v)
#define HWIO_IPA_QSB_MAX_WRITES_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_QSB_MAX_WRITES_ADDR,m,v,HWIO_IPA_QSB_MAX_WRITES_IN)
#define HWIO_IPA_QSB_MAX_WRITES_GEN_QMB_1_MAX_WRITES_BMSK                                                               0xf0
#define HWIO_IPA_QSB_MAX_WRITES_GEN_QMB_1_MAX_WRITES_SHFT                                                                0x4
#define HWIO_IPA_QSB_MAX_WRITES_GEN_QMB_0_MAX_WRITES_BMSK                                                                0xf
#define HWIO_IPA_QSB_MAX_WRITES_GEN_QMB_0_MAX_WRITES_SHFT                                                                0x0

#define HWIO_IPA_QSB_MAX_READS_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x00000078)
#define HWIO_IPA_QSB_MAX_READS_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x00000078)
#define HWIO_IPA_QSB_MAX_READS_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x00000078)
#define HWIO_IPA_QSB_MAX_READS_RMSK                                                                               0xffff00ff
#define HWIO_IPA_QSB_MAX_READS_ATTR                                                                                      0x3
#define HWIO_IPA_QSB_MAX_READS_IN          \
        in_dword_masked(HWIO_IPA_QSB_MAX_READS_ADDR, HWIO_IPA_QSB_MAX_READS_RMSK)
#define HWIO_IPA_QSB_MAX_READS_INM(m)      \
        in_dword_masked(HWIO_IPA_QSB_MAX_READS_ADDR, m)
#define HWIO_IPA_QSB_MAX_READS_OUT(v)      \
        out_dword(HWIO_IPA_QSB_MAX_READS_ADDR,v)
#define HWIO_IPA_QSB_MAX_READS_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_QSB_MAX_READS_ADDR,m,v,HWIO_IPA_QSB_MAX_READS_IN)
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_1_MAX_READ_BEATS_BMSK                                                      0xff000000
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_1_MAX_READ_BEATS_SHFT                                                            0x18
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_0_MAX_READ_BEATS_BMSK                                                        0xff0000
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_0_MAX_READ_BEATS_SHFT                                                            0x10
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_1_MAX_READS_BMSK                                                                 0xf0
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_1_MAX_READS_SHFT                                                                  0x4
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_0_MAX_READS_BMSK                                                                  0xf
#define HWIO_IPA_QSB_MAX_READS_GEN_QMB_0_MAX_READS_SHFT                                                                  0x0

#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_ADDR                                                                     (IPA_CFG_REG_BASE      + 0x0000007c)
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_PHYS                                                                     (IPA_CFG_REG_BASE_PHYS + 0x0000007c)
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_OFFS                                                                     (IPA_CFG_REG_BASE_OFFS + 0x0000007c)
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_RMSK                                                                     0x1f1f1f1f
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_ATTR                                                                            0x1
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_IN          \
        in_dword_masked(HWIO_IPA_QSB_OUTSTANDING_COUNTER_ADDR, HWIO_IPA_QSB_OUTSTANDING_COUNTER_RMSK)
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_INM(m)      \
        in_dword_masked(HWIO_IPA_QSB_OUTSTANDING_COUNTER_ADDR, m)
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_1_WRITES_CNT_BMSK                                                0x1f000000
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_1_WRITES_CNT_SHFT                                                      0x18
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_0_WRITES_CNT_BMSK                                                  0x1f0000
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_0_WRITES_CNT_SHFT                                                      0x10
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_1_READS_CNT_BMSK                                                     0x1f00
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_1_READS_CNT_SHFT                                                        0x8
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_0_READS_CNT_BMSK                                                       0x1f
#define HWIO_IPA_QSB_OUTSTANDING_COUNTER_GEN_QMB_0_READS_CNT_SHFT                                                        0x0

#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_ADDR                                                               (IPA_CFG_REG_BASE      + 0x00000080)
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_PHYS                                                               (IPA_CFG_REG_BASE_PHYS + 0x00000080)
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_OFFS                                                               (IPA_CFG_REG_BASE_OFFS + 0x00000080)
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_RMSK                                                                   0xffff
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_ATTR                                                                      0x1
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_IN          \
        in_dword_masked(HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_ADDR, HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_RMSK)
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_INM(m)      \
        in_dword_masked(HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_ADDR, m)
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_GEN_QMB_1_READ_BEATS_CNT_BMSK                                          0xff00
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_GEN_QMB_1_READ_BEATS_CNT_SHFT                                             0x8
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_GEN_QMB_0_READ_BEATS_CNT_BMSK                                            0xff
#define HWIO_IPA_QSB_OUTSTANDING_BEATS_COUNTER_GEN_QMB_0_READ_BEATS_CNT_SHFT                                             0x0

#define HWIO_IPA_QSB_READ_CFG_ADDR                                                                                (IPA_CFG_REG_BASE      + 0x00000084)
#define HWIO_IPA_QSB_READ_CFG_PHYS                                                                                (IPA_CFG_REG_BASE_PHYS + 0x00000084)
#define HWIO_IPA_QSB_READ_CFG_OFFS                                                                                (IPA_CFG_REG_BASE_OFFS + 0x00000084)
#define HWIO_IPA_QSB_READ_CFG_RMSK                                                                                       0x3
#define HWIO_IPA_QSB_READ_CFG_ATTR                                                                                       0x3
#define HWIO_IPA_QSB_READ_CFG_IN          \
        in_dword_masked(HWIO_IPA_QSB_READ_CFG_ADDR, HWIO_IPA_QSB_READ_CFG_RMSK)
#define HWIO_IPA_QSB_READ_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_QSB_READ_CFG_ADDR, m)
#define HWIO_IPA_QSB_READ_CFG_OUT(v)      \
        out_dword(HWIO_IPA_QSB_READ_CFG_ADDR,v)
#define HWIO_IPA_QSB_READ_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_QSB_READ_CFG_ADDR,m,v,HWIO_IPA_QSB_READ_CFG_IN)
#define HWIO_IPA_QSB_READ_CFG_GEN_QMB_1_SWAP_BMSK                                                                        0x2
#define HWIO_IPA_QSB_READ_CFG_GEN_QMB_1_SWAP_SHFT                                                                        0x1
#define HWIO_IPA_QSB_READ_CFG_GEN_QMB_0_SWAP_BMSK                                                                        0x1
#define HWIO_IPA_QSB_READ_CFG_GEN_QMB_0_SWAP_SHFT                                                                        0x0

#define HWIO_IPA_DPL_TIMER_LSB_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x00000088)
#define HWIO_IPA_DPL_TIMER_LSB_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x00000088)
#define HWIO_IPA_DPL_TIMER_LSB_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x00000088)
#define HWIO_IPA_DPL_TIMER_LSB_RMSK                                                                               0xffffffff
#define HWIO_IPA_DPL_TIMER_LSB_ATTR                                                                                      0x3
#define HWIO_IPA_DPL_TIMER_LSB_IN          \
        in_dword_masked(HWIO_IPA_DPL_TIMER_LSB_ADDR, HWIO_IPA_DPL_TIMER_LSB_RMSK)
#define HWIO_IPA_DPL_TIMER_LSB_INM(m)      \
        in_dword_masked(HWIO_IPA_DPL_TIMER_LSB_ADDR, m)
#define HWIO_IPA_DPL_TIMER_LSB_OUT(v)      \
        out_dword(HWIO_IPA_DPL_TIMER_LSB_ADDR,v)
#define HWIO_IPA_DPL_TIMER_LSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPL_TIMER_LSB_ADDR,m,v,HWIO_IPA_DPL_TIMER_LSB_IN)
#define HWIO_IPA_DPL_TIMER_LSB_TOD_LSB_BMSK                                                                       0xffffffff
#define HWIO_IPA_DPL_TIMER_LSB_TOD_LSB_SHFT                                                                              0x0

#define HWIO_IPA_DPL_TIMER_MSB_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x0000008c)
#define HWIO_IPA_DPL_TIMER_MSB_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x0000008c)
#define HWIO_IPA_DPL_TIMER_MSB_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x0000008c)
#define HWIO_IPA_DPL_TIMER_MSB_RMSK                                                                               0x8000ffff
#define HWIO_IPA_DPL_TIMER_MSB_ATTR                                                                                      0x3
#define HWIO_IPA_DPL_TIMER_MSB_IN          \
        in_dword_masked(HWIO_IPA_DPL_TIMER_MSB_ADDR, HWIO_IPA_DPL_TIMER_MSB_RMSK)
#define HWIO_IPA_DPL_TIMER_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_DPL_TIMER_MSB_ADDR, m)
#define HWIO_IPA_DPL_TIMER_MSB_OUT(v)      \
        out_dword(HWIO_IPA_DPL_TIMER_MSB_ADDR,v)
#define HWIO_IPA_DPL_TIMER_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DPL_TIMER_MSB_ADDR,m,v,HWIO_IPA_DPL_TIMER_MSB_IN)
#define HWIO_IPA_DPL_TIMER_MSB_TIMER_EN_BMSK                                                                      0x80000000
#define HWIO_IPA_DPL_TIMER_MSB_TIMER_EN_SHFT                                                                            0x1f
#define HWIO_IPA_DPL_TIMER_MSB_TOD_MSB_BMSK                                                                           0xffff
#define HWIO_IPA_DPL_TIMER_MSB_TOD_MSB_SHFT                                                                              0x0

#define HWIO_IPA_STATE_TX_WRAPPER_ADDR                                                                            (IPA_CFG_REG_BASE      + 0x00000090)
#define HWIO_IPA_STATE_TX_WRAPPER_PHYS                                                                            (IPA_CFG_REG_BASE_PHYS + 0x00000090)
#define HWIO_IPA_STATE_TX_WRAPPER_OFFS                                                                            (IPA_CFG_REG_BASE_OFFS + 0x00000090)
#define HWIO_IPA_STATE_TX_WRAPPER_RMSK                                                                                 0x3ff
#define HWIO_IPA_STATE_TX_WRAPPER_ATTR                                                                                   0x1
#define HWIO_IPA_STATE_TX_WRAPPER_IN          \
        in_dword_masked(HWIO_IPA_STATE_TX_WRAPPER_ADDR, HWIO_IPA_STATE_TX_WRAPPER_RMSK)
#define HWIO_IPA_STATE_TX_WRAPPER_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_TX_WRAPPER_ADDR, m)
#define HWIO_IPA_STATE_TX_WRAPPER_PKT_DROP_CNT_IDLE_BMSK                                                               0x200
#define HWIO_IPA_STATE_TX_WRAPPER_PKT_DROP_CNT_IDLE_SHFT                                                                 0x9
#define HWIO_IPA_STATE_TX_WRAPPER_TRNSEQ_FORCE_VALID_BMSK                                                              0x100
#define HWIO_IPA_STATE_TX_WRAPPER_TRNSEQ_FORCE_VALID_SHFT                                                                0x8
#define HWIO_IPA_STATE_TX_WRAPPER_MBIM_EXPIRY_BMSK                                                                      0x80
#define HWIO_IPA_STATE_TX_WRAPPER_MBIM_EXPIRY_SHFT                                                                       0x7
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_MBIM_PKT_FMS_IDLE_BMSK                                                            0x40
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_MBIM_PKT_FMS_IDLE_SHFT                                                             0x6
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_BRESP_TOGGLE_IDLE_BMSK                                                       0x20
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_BRESP_TOGGLE_IDLE_SHFT                                                        0x5
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_BRESP_EMPTY_BMSK                                                             0x10
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_BRESP_EMPTY_SHFT                                                              0x4
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_ACKMNGR_STATE_IDLE_BMSK                                                       0x8
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_ACKMNGR_STATE_IDLE_SHFT                                                       0x3
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_ACKMNGR_DB_EMPTY_BMSK                                                         0x4
#define HWIO_IPA_STATE_TX_WRAPPER_IPA_PROD_ACKMNGR_DB_EMPTY_SHFT                                                         0x2
#define HWIO_IPA_STATE_TX_WRAPPER_TX1_IDLE_BMSK                                                                          0x2
#define HWIO_IPA_STATE_TX_WRAPPER_TX1_IDLE_SHFT                                                                          0x1
#define HWIO_IPA_STATE_TX_WRAPPER_TX0_IDLE_BMSK                                                                          0x1
#define HWIO_IPA_STATE_TX_WRAPPER_TX0_IDLE_SHFT                                                                          0x0

#define HWIO_IPA_STATE_TX1_ADDR                                                                                   (IPA_CFG_REG_BASE      + 0x00000094)
#define HWIO_IPA_STATE_TX1_PHYS                                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000094)
#define HWIO_IPA_STATE_TX1_OFFS                                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000094)
#define HWIO_IPA_STATE_TX1_RMSK                                                                                    0xfffffff
#define HWIO_IPA_STATE_TX1_ATTR                                                                                          0x1
#define HWIO_IPA_STATE_TX1_IN          \
        in_dword_masked(HWIO_IPA_STATE_TX1_ADDR, HWIO_IPA_STATE_TX1_RMSK)
#define HWIO_IPA_STATE_TX1_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_TX1_ADDR, m)
#define HWIO_IPA_STATE_TX1_LAST_CMD_PIPE_BMSK                                                                      0xf800000
#define HWIO_IPA_STATE_TX1_LAST_CMD_PIPE_SHFT                                                                           0x17
#define HWIO_IPA_STATE_TX1_CS_SNIF_IDLE_BMSK                                                                        0x400000
#define HWIO_IPA_STATE_TX1_CS_SNIF_IDLE_SHFT                                                                            0x16
#define HWIO_IPA_STATE_TX1_SUSPEND_EMPTY_BMSK                                                                       0x200000
#define HWIO_IPA_STATE_TX1_SUSPEND_EMPTY_SHFT                                                                           0x15
#define HWIO_IPA_STATE_TX1_RSRCREL_IDLE_BMSK                                                                        0x100000
#define HWIO_IPA_STATE_TX1_RSRCREL_IDLE_SHFT                                                                            0x14
#define HWIO_IPA_STATE_TX1_HOLB_MASK_IDLE_BMSK                                                                       0x80000
#define HWIO_IPA_STATE_TX1_HOLB_MASK_IDLE_SHFT                                                                          0x13
#define HWIO_IPA_STATE_TX1_HOLB_IDLE_BMSK                                                                            0x40000
#define HWIO_IPA_STATE_TX1_HOLB_IDLE_SHFT                                                                               0x12
#define HWIO_IPA_STATE_TX1_ALIGNER_EMPTY_BMSK                                                                        0x20000
#define HWIO_IPA_STATE_TX1_ALIGNER_EMPTY_SHFT                                                                           0x11
#define HWIO_IPA_STATE_TX1_PF_EMPTY_BMSK                                                                             0x10000
#define HWIO_IPA_STATE_TX1_PF_EMPTY_SHFT                                                                                0x10
#define HWIO_IPA_STATE_TX1_PF_IDLE_BMSK                                                                               0x8000
#define HWIO_IPA_STATE_TX1_PF_IDLE_SHFT                                                                                  0xf
#define HWIO_IPA_STATE_TX1_DMAW_LAST_OUTSD_IDLE_BMSK                                                                  0x4000
#define HWIO_IPA_STATE_TX1_DMAW_LAST_OUTSD_IDLE_SHFT                                                                     0xe
#define HWIO_IPA_STATE_TX1_DMAW_IDLE_BMSK                                                                             0x2000
#define HWIO_IPA_STATE_TX1_DMAW_IDLE_SHFT                                                                                0xd
#define HWIO_IPA_STATE_TX1_AR_IDLE_BMSK                                                                               0x1000
#define HWIO_IPA_STATE_TX1_AR_IDLE_SHFT                                                                                  0xc
#define HWIO_IPA_STATE_TX1_TX_CMD_BRESP_INJ_IDLE_BMSK                                                                  0x800
#define HWIO_IPA_STATE_TX1_TX_CMD_BRESP_INJ_IDLE_SHFT                                                                    0xb
#define HWIO_IPA_STATE_TX1_TX_CMD_BRESP_ALOC_IDLE_BMSK                                                                 0x400
#define HWIO_IPA_STATE_TX1_TX_CMD_BRESP_ALOC_IDLE_SHFT                                                                   0xa
#define HWIO_IPA_STATE_TX1_TX_CMD_SNIF_IDLE_BMSK                                                                       0x200
#define HWIO_IPA_STATE_TX1_TX_CMD_SNIF_IDLE_SHFT                                                                         0x9
#define HWIO_IPA_STATE_TX1_TX_CMD_TRNSEQ_IDLE_BMSK                                                                     0x100
#define HWIO_IPA_STATE_TX1_TX_CMD_TRNSEQ_IDLE_SHFT                                                                       0x8
#define HWIO_IPA_STATE_TX1_TX_CMD_MAIN_IDLE_BMSK                                                                        0x80
#define HWIO_IPA_STATE_TX1_TX_CMD_MAIN_IDLE_SHFT                                                                         0x7
#define HWIO_IPA_STATE_TX1_PA_PUB_CNT_EMPTY_BMSK                                                                        0x40
#define HWIO_IPA_STATE_TX1_PA_PUB_CNT_EMPTY_SHFT                                                                         0x6
#define HWIO_IPA_STATE_TX1_PA_CTX_IDLE_BMSK                                                                             0x20
#define HWIO_IPA_STATE_TX1_PA_CTX_IDLE_SHFT                                                                              0x5
#define HWIO_IPA_STATE_TX1_PA_IDLE_BMSK                                                                                 0x10
#define HWIO_IPA_STATE_TX1_PA_IDLE_SHFT                                                                                  0x4
#define HWIO_IPA_STATE_TX1_NEXT_ARBIT_TYPE_BMSK                                                                          0xc
#define HWIO_IPA_STATE_TX1_NEXT_ARBIT_TYPE_SHFT                                                                          0x2
#define HWIO_IPA_STATE_TX1_LAST_ARBIT_TYPE_BMSK                                                                          0x3
#define HWIO_IPA_STATE_TX1_LAST_ARBIT_TYPE_SHFT                                                                          0x0

#define HWIO_IPA_STATE_FETCHER_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x00000098)
#define HWIO_IPA_STATE_FETCHER_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x00000098)
#define HWIO_IPA_STATE_FETCHER_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x00000098)
#define HWIO_IPA_STATE_FETCHER_RMSK                                                                                0x7ffffff
#define HWIO_IPA_STATE_FETCHER_ATTR                                                                                      0x1
#define HWIO_IPA_STATE_FETCHER_IN          \
        in_dword_masked(HWIO_IPA_STATE_FETCHER_ADDR, HWIO_IPA_STATE_FETCHER_RMSK)
#define HWIO_IPA_STATE_FETCHER_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_FETCHER_ADDR, m)
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_IMM_CMD_EXEC_STATE_IDLE_BMSK                                                0x4000000
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_IMM_CMD_EXEC_STATE_IDLE_SHFT                                                     0x1a
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_DMAR_SLOT_STATE_IDLE_BMSK                                                   0x3f80000
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_DMAR_SLOT_STATE_IDLE_SHFT                                                        0x13
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_DMAR_REP_STATE_IDLE_BMSK                                                      0x7f000
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_DMAR_REP_STATE_IDLE_SHFT                                                          0xc
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_DMAR_STATE_IDLE_BMSK                                                            0xfe0
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_DMAR_STATE_IDLE_SHFT                                                              0x5
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_CMPLT_STATE_IDLE_BMSK                                                       0x10
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_CMPLT_STATE_IDLE_SHFT                                                        0x4
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_IMM_STATE_IDLE_BMSK                                                          0x8
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_IMM_STATE_IDLE_SHFT                                                          0x3
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_PKT_STATE_IDLE_BMSK                                                          0x4
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_PKT_STATE_IDLE_SHFT                                                          0x2
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_ALLOC_STATE_IDLE_BMSK                                                        0x2
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_ALLOC_STATE_IDLE_SHFT                                                        0x1
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_STATE_IDLE_BMSK                                                              0x1
#define HWIO_IPA_STATE_FETCHER_IPA_HPS_FTCH_STATE_IDLE_SHFT                                                              0x0

#define HWIO_IPA_STATE_FETCHER_MASK_ADDR                                                                          (IPA_CFG_REG_BASE      + 0x0000009c)
#define HWIO_IPA_STATE_FETCHER_MASK_PHYS                                                                          (IPA_CFG_REG_BASE_PHYS + 0x0000009c)
#define HWIO_IPA_STATE_FETCHER_MASK_OFFS                                                                          (IPA_CFG_REG_BASE_OFFS + 0x0000009c)
#define HWIO_IPA_STATE_FETCHER_MASK_RMSK                                                                           0xfffffff
#define HWIO_IPA_STATE_FETCHER_MASK_ATTR                                                                                 0x1
#define HWIO_IPA_STATE_FETCHER_MASK_IN          \
        in_dword_masked(HWIO_IPA_STATE_FETCHER_MASK_ADDR, HWIO_IPA_STATE_FETCHER_MASK_RMSK)
#define HWIO_IPA_STATE_FETCHER_MASK_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_FETCHER_MASK_ADDR, m)
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_STEP_MODE_BMSK                                                      0xf000000
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_STEP_MODE_SHFT                                                           0x18
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_ARB_LOCK_BMSK                                                        0xf00000
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_ARB_LOCK_SHFT                                                            0x14
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_NO_RESOURCES_ACK_ENTRY_BMSK                                           0xf0000
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_NO_RESOURCES_ACK_ENTRY_SHFT                                              0x10
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_NO_RESOURCES_HPS_DMAR_BMSK                                             0xf000
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_NO_RESOURCES_HPS_DMAR_SHFT                                                0xc
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_NO_RESOURCES_CONTEXT_BMSK                                               0xf00
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_NO_RESOURCES_CONTEXT_SHFT                                                 0x8
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_IMM_EXEC_BMSK                                                            0xf0
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_IMM_EXEC_SHFT                                                             0x4
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_DMAR_USES_QUEUE_BMSK                                                      0xf
#define HWIO_IPA_STATE_FETCHER_MASK_MASK_QUEUE_DMAR_USES_QUEUE_SHFT                                                      0x0

#define HWIO_IPA_STATE_DFETCHER_ADDR                                                                              (IPA_CFG_REG_BASE      + 0x000000a0)
#define HWIO_IPA_STATE_DFETCHER_PHYS                                                                              (IPA_CFG_REG_BASE_PHYS + 0x000000a0)
#define HWIO_IPA_STATE_DFETCHER_OFFS                                                                              (IPA_CFG_REG_BASE_OFFS + 0x000000a0)
#define HWIO_IPA_STATE_DFETCHER_RMSK                                                                                 0x3f3f3
#define HWIO_IPA_STATE_DFETCHER_ATTR                                                                                     0x1
#define HWIO_IPA_STATE_DFETCHER_IN          \
        in_dword_masked(HWIO_IPA_STATE_DFETCHER_ADDR, HWIO_IPA_STATE_DFETCHER_RMSK)
#define HWIO_IPA_STATE_DFETCHER_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_DFETCHER_ADDR, m)
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_DMAR_SLOT_STATE_IDLE_BMSK                                                    0x3f000
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_DMAR_SLOT_STATE_IDLE_SHFT                                                        0xc
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_DMAR_STATE_IDLE_BMSK                                                           0x3f0
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_DMAR_STATE_IDLE_SHFT                                                             0x4
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_FTCH_CMPLT_STATE_IDLE_BMSK                                                       0x2
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_FTCH_CMPLT_STATE_IDLE_SHFT                                                       0x1
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_FTCH_PKT_STATE_IDLE_BMSK                                                         0x1
#define HWIO_IPA_STATE_DFETCHER_IPA_DPS_FTCH_PKT_STATE_IDLE_SHFT                                                         0x0

#define HWIO_IPA_STATE_ACL_ADDR                                                                                   (IPA_CFG_REG_BASE      + 0x000000a4)
#define HWIO_IPA_STATE_ACL_PHYS                                                                                   (IPA_CFG_REG_BASE_PHYS + 0x000000a4)
#define HWIO_IPA_STATE_ACL_OFFS                                                                                   (IPA_CFG_REG_BASE_OFFS + 0x000000a4)
#define HWIO_IPA_STATE_ACL_RMSK                                                                                     0xffffff
#define HWIO_IPA_STATE_ACL_ATTR                                                                                          0x1
#define HWIO_IPA_STATE_ACL_IN          \
        in_dword_masked(HWIO_IPA_STATE_ACL_ADDR, HWIO_IPA_STATE_ACL_RMSK)
#define HWIO_IPA_STATE_ACL_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_ACL_ADDR, m)
#define HWIO_IPA_STATE_ACL_IPA_DPS_SEQUENCER_IDLE_BMSK                                                              0x800000
#define HWIO_IPA_STATE_ACL_IPA_DPS_SEQUENCER_IDLE_SHFT                                                                  0x17
#define HWIO_IPA_STATE_ACL_IPA_HPS_SEQUENCER_IDLE_BMSK                                                              0x400000
#define HWIO_IPA_STATE_ACL_IPA_HPS_SEQUENCER_IDLE_SHFT                                                                  0x16
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_2_ACTIVE_BMSK                                                             0x200000
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_2_ACTIVE_SHFT                                                                 0x15
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_2_EMPTY_BMSK                                                              0x100000
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_2_EMPTY_SHFT                                                                  0x14
#define HWIO_IPA_STATE_ACL_IPA_DPS_DISPATCHER_ACTIVE_BMSK                                                            0x80000
#define HWIO_IPA_STATE_ACL_IPA_DPS_DISPATCHER_ACTIVE_SHFT                                                               0x13
#define HWIO_IPA_STATE_ACL_IPA_DPS_DISPATCHER_EMPTY_BMSK                                                             0x40000
#define HWIO_IPA_STATE_ACL_IPA_DPS_DISPATCHER_EMPTY_SHFT                                                                0x12
#define HWIO_IPA_STATE_ACL_IPA_DPS_DCMP_ACTIVE_BMSK                                                                  0x20000
#define HWIO_IPA_STATE_ACL_IPA_DPS_DCMP_ACTIVE_SHFT                                                                     0x11
#define HWIO_IPA_STATE_ACL_IPA_DPS_DCMP_EMPTY_BMSK                                                                   0x10000
#define HWIO_IPA_STATE_ACL_IPA_DPS_DCMP_EMPTY_SHFT                                                                      0x10
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_ACTIVE_BMSK                                                                 0x8000
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_ACTIVE_SHFT                                                                    0xf
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_EMPTY_BMSK                                                                  0x4000
#define HWIO_IPA_STATE_ACL_IPA_DPS_D_DCPH_EMPTY_SHFT                                                                     0xe
#define HWIO_IPA_STATE_ACL_IPA_HPS_ENQUEUER_ACTIVE_BMSK                                                               0x2000
#define HWIO_IPA_STATE_ACL_IPA_HPS_ENQUEUER_ACTIVE_SHFT                                                                  0xd
#define HWIO_IPA_STATE_ACL_IPA_HPS_ENQUEUER_EMPTY_BMSK                                                                0x1000
#define HWIO_IPA_STATE_ACL_IPA_HPS_ENQUEUER_EMPTY_SHFT                                                                   0xc
#define HWIO_IPA_STATE_ACL_IPA_HPS_UCP_ACTIVE_BMSK                                                                     0x800
#define HWIO_IPA_STATE_ACL_IPA_HPS_UCP_ACTIVE_SHFT                                                                       0xb
#define HWIO_IPA_STATE_ACL_IPA_HPS_UCP_EMPTY_BMSK                                                                      0x400
#define HWIO_IPA_STATE_ACL_IPA_HPS_UCP_EMPTY_SHFT                                                                        0xa
#define HWIO_IPA_STATE_ACL_IPA_HPS_HDRI_ACTIVE_BMSK                                                                    0x200
#define HWIO_IPA_STATE_ACL_IPA_HPS_HDRI_ACTIVE_SHFT                                                                      0x9
#define HWIO_IPA_STATE_ACL_IPA_HPS_HDRI_EMPTY_BMSK                                                                     0x100
#define HWIO_IPA_STATE_ACL_IPA_HPS_HDRI_EMPTY_SHFT                                                                       0x8
#define HWIO_IPA_STATE_ACL_IPA_HPS_ROUTER_ACTIVE_BMSK                                                                   0x80
#define HWIO_IPA_STATE_ACL_IPA_HPS_ROUTER_ACTIVE_SHFT                                                                    0x7
#define HWIO_IPA_STATE_ACL_IPA_HPS_ROUTER_EMPTY_BMSK                                                                    0x40
#define HWIO_IPA_STATE_ACL_IPA_HPS_ROUTER_EMPTY_SHFT                                                                     0x6
#define HWIO_IPA_STATE_ACL_IPA_HPS_FILTER_NAT_ACTIVE_BMSK                                                               0x20
#define HWIO_IPA_STATE_ACL_IPA_HPS_FILTER_NAT_ACTIVE_SHFT                                                                0x5
#define HWIO_IPA_STATE_ACL_IPA_HPS_FILTER_NAT_EMPTY_BMSK                                                                0x10
#define HWIO_IPA_STATE_ACL_IPA_HPS_FILTER_NAT_EMPTY_SHFT                                                                 0x4
#define HWIO_IPA_STATE_ACL_IPA_HPS_PKT_PARSER_ACTIVE_BMSK                                                                0x8
#define HWIO_IPA_STATE_ACL_IPA_HPS_PKT_PARSER_ACTIVE_SHFT                                                                0x3
#define HWIO_IPA_STATE_ACL_IPA_HPS_PKT_PARSER_EMPTY_BMSK                                                                 0x4
#define HWIO_IPA_STATE_ACL_IPA_HPS_PKT_PARSER_EMPTY_SHFT                                                                 0x2
#define HWIO_IPA_STATE_ACL_IPA_HPS_H_DCPH_ACTIVE_BMSK                                                                    0x2
#define HWIO_IPA_STATE_ACL_IPA_HPS_H_DCPH_ACTIVE_SHFT                                                                    0x1
#define HWIO_IPA_STATE_ACL_IPA_HPS_H_DCPH_EMPTY_BMSK                                                                     0x1
#define HWIO_IPA_STATE_ACL_IPA_HPS_H_DCPH_EMPTY_SHFT                                                                     0x0

#define HWIO_IPA_STATE_GSI_TLV_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x000000b8)
#define HWIO_IPA_STATE_GSI_TLV_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x000000b8)
#define HWIO_IPA_STATE_GSI_TLV_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x000000b8)
#define HWIO_IPA_STATE_GSI_TLV_RMSK                                                                                     0xff
#define HWIO_IPA_STATE_GSI_TLV_ATTR                                                                                      0x1
#define HWIO_IPA_STATE_GSI_TLV_IN          \
        in_dword_masked(HWIO_IPA_STATE_GSI_TLV_ADDR, HWIO_IPA_STATE_GSI_TLV_RMSK)
#define HWIO_IPA_STATE_GSI_TLV_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_GSI_TLV_ADDR, m)
#define HWIO_IPA_STATE_GSI_TLV_IPA_GSI_TOGGLE_FSM_IDLE_BMSK                                                             0xff
#define HWIO_IPA_STATE_GSI_TLV_IPA_GSI_TOGGLE_FSM_IDLE_SHFT                                                              0x0

#define HWIO_IPA_STATE_GSI_AOS_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x000000bc)
#define HWIO_IPA_STATE_GSI_AOS_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x000000bc)
#define HWIO_IPA_STATE_GSI_AOS_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x000000bc)
#define HWIO_IPA_STATE_GSI_AOS_RMSK                                                                                  0x1ffff
#define HWIO_IPA_STATE_GSI_AOS_ATTR                                                                                      0x1
#define HWIO_IPA_STATE_GSI_AOS_IN          \
        in_dword_masked(HWIO_IPA_STATE_GSI_AOS_ADDR, HWIO_IPA_STATE_GSI_AOS_RMSK)
#define HWIO_IPA_STATE_GSI_AOS_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_GSI_AOS_ADDR, m)
#define HWIO_IPA_STATE_GSI_AOS_IPA_GSI_AOS_FSM_IDLE_BMSK                                                             0x1ffff
#define HWIO_IPA_STATE_GSI_AOS_IPA_GSI_AOS_FSM_IDLE_SHFT                                                                 0x0

#define HWIO_IPA_STATE_GSI_IF_ADDR                                                                                (IPA_CFG_REG_BASE      + 0x000000c0)
#define HWIO_IPA_STATE_GSI_IF_PHYS                                                                                (IPA_CFG_REG_BASE_PHYS + 0x000000c0)
#define HWIO_IPA_STATE_GSI_IF_OFFS                                                                                (IPA_CFG_REG_BASE_OFFS + 0x000000c0)
#define HWIO_IPA_STATE_GSI_IF_RMSK                                                                                       0xf
#define HWIO_IPA_STATE_GSI_IF_ATTR                                                                                       0x1
#define HWIO_IPA_STATE_GSI_IF_IN          \
        in_dword_masked(HWIO_IPA_STATE_GSI_IF_ADDR, HWIO_IPA_STATE_GSI_IF_RMSK)
#define HWIO_IPA_STATE_GSI_IF_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_GSI_IF_ADDR, m)
#define HWIO_IPA_STATE_GSI_IF_IPA_GSI_PROD_FSM_TX_1_BMSK                                                                 0xc
#define HWIO_IPA_STATE_GSI_IF_IPA_GSI_PROD_FSM_TX_1_SHFT                                                                 0x2
#define HWIO_IPA_STATE_GSI_IF_IPA_GSI_PROD_FSM_TX_0_BMSK                                                                 0x3
#define HWIO_IPA_STATE_GSI_IF_IPA_GSI_PROD_FSM_TX_0_SHFT                                                                 0x0

#define HWIO_IPA_STATE_GSI_SKIP_ADDR                                                                              (IPA_CFG_REG_BASE      + 0x000000c4)
#define HWIO_IPA_STATE_GSI_SKIP_PHYS                                                                              (IPA_CFG_REG_BASE_PHYS + 0x000000c4)
#define HWIO_IPA_STATE_GSI_SKIP_OFFS                                                                              (IPA_CFG_REG_BASE_OFFS + 0x000000c4)
#define HWIO_IPA_STATE_GSI_SKIP_RMSK                                                                                 0x3ffff
#define HWIO_IPA_STATE_GSI_SKIP_ATTR                                                                                     0x1
#define HWIO_IPA_STATE_GSI_SKIP_IN          \
        in_dword_masked(HWIO_IPA_STATE_GSI_SKIP_ADDR, HWIO_IPA_STATE_GSI_SKIP_RMSK)
#define HWIO_IPA_STATE_GSI_SKIP_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_GSI_SKIP_ADDR, m)
#define HWIO_IPA_STATE_GSI_SKIP_IPA_GSI_SKIP_FSM_BMSK                                                                0x3ffff
#define HWIO_IPA_STATE_GSI_SKIP_IPA_GSI_SKIP_FSM_SHFT                                                                    0x0

#define HWIO_IPA_STATE_GSI_IF_CONS_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x000000c8)
#define HWIO_IPA_STATE_GSI_IF_CONS_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x000000c8)
#define HWIO_IPA_STATE_GSI_IF_CONS_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x000000c8)
#define HWIO_IPA_STATE_GSI_IF_CONS_RMSK                                                                            0x3ffffff
#define HWIO_IPA_STATE_GSI_IF_CONS_ATTR                                                                                  0x1
#define HWIO_IPA_STATE_GSI_IF_CONS_IN          \
        in_dword_masked(HWIO_IPA_STATE_GSI_IF_CONS_ADDR, HWIO_IPA_STATE_GSI_IF_CONS_RMSK)
#define HWIO_IPA_STATE_GSI_IF_CONS_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_GSI_IF_CONS_ADDR, m)
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_RX_REQ_NO_ZERO_BMSK                                       0x3ff0000
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_RX_REQ_NO_ZERO_SHFT                                            0x10
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_RX_REQ_BMSK                                                  0xffc0
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_RX_REQ_SHFT                                                     0x6
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_CACHE_VLD_BMSK                                                 0x38
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_CACHE_VLD_SHFT                                                  0x3
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_STATE_BMSK                                                      0x7
#define HWIO_IPA_STATE_GSI_IF_CONS_IPA_STATE_GSI_IF_CONS_STATE_SHFT                                                      0x0

#define HWIO_IPA_STATE_ADDR                                                                                       (IPA_CFG_REG_BASE      + 0x000000a8)
#define HWIO_IPA_STATE_PHYS                                                                                       (IPA_CFG_REG_BASE_PHYS + 0x000000a8)
#define HWIO_IPA_STATE_OFFS                                                                                       (IPA_CFG_REG_BASE_OFFS + 0x000000a8)
#define HWIO_IPA_STATE_RMSK                                                                                       0xf0fdfff7
#define HWIO_IPA_STATE_ATTR                                                                                              0x1
#define HWIO_IPA_STATE_IN          \
        in_dword_masked(HWIO_IPA_STATE_ADDR, HWIO_IPA_STATE_RMSK)
#define HWIO_IPA_STATE_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_ADDR, m)
#define HWIO_IPA_STATE_IPA_UC_RX_HND_CMDQ_EMPTY_BMSK                                                              0x80000000
#define HWIO_IPA_STATE_IPA_UC_RX_HND_CMDQ_EMPTY_SHFT                                                                    0x1f
#define HWIO_IPA_STATE_IPA_DPS_TX_EMPTY_BMSK                                                                      0x40000000
#define HWIO_IPA_STATE_IPA_DPS_TX_EMPTY_SHFT                                                                            0x1e
#define HWIO_IPA_STATE_IPA_HPS_DPS_EMPTY_BMSK                                                                     0x20000000
#define HWIO_IPA_STATE_IPA_HPS_DPS_EMPTY_SHFT                                                                           0x1d
#define HWIO_IPA_STATE_IPA_RX_HPS_EMPTY_BMSK                                                                      0x10000000
#define HWIO_IPA_STATE_IPA_RX_HPS_EMPTY_SHFT                                                                            0x1c
#define HWIO_IPA_STATE_IPA_RX_SPLT_CMDQ_EMPTY_BMSK                                                                  0x800000
#define HWIO_IPA_STATE_IPA_RX_SPLT_CMDQ_EMPTY_SHFT                                                                      0x17
#define HWIO_IPA_STATE_IPA_TX_COMMANDER_CMDQ_EMPTY_BMSK                                                             0x400000
#define HWIO_IPA_STATE_IPA_TX_COMMANDER_CMDQ_EMPTY_SHFT                                                                 0x16
#define HWIO_IPA_STATE_IPA_RX_ACKQ_EMPTY_BMSK                                                                       0x200000
#define HWIO_IPA_STATE_IPA_RX_ACKQ_EMPTY_SHFT                                                                           0x15
#define HWIO_IPA_STATE_IPA_UC_ACKQ_EMPTY_BMSK                                                                       0x100000
#define HWIO_IPA_STATE_IPA_UC_ACKQ_EMPTY_SHFT                                                                           0x14
#define HWIO_IPA_STATE_IPA_TX_ACKQ_EMPTY_BMSK                                                                        0x80000
#define HWIO_IPA_STATE_IPA_TX_ACKQ_EMPTY_SHFT                                                                           0x13
#define HWIO_IPA_STATE_IPA_NTF_TX_EMPTY_BMSK                                                                         0x40000
#define HWIO_IPA_STATE_IPA_NTF_TX_EMPTY_SHFT                                                                            0x12
#define HWIO_IPA_STATE_IPA_PROD_BRESP_IDLE_BMSK                                                                      0x10000
#define HWIO_IPA_STATE_IPA_PROD_BRESP_IDLE_SHFT                                                                         0x10
#define HWIO_IPA_STATE_IPA_PROD_ACKMNGR_STATE_IDLE_BMSK                                                               0x8000
#define HWIO_IPA_STATE_IPA_PROD_ACKMNGR_STATE_IDLE_SHFT                                                                  0xf
#define HWIO_IPA_STATE_IPA_PROD_ACKMNGR_DB_EMPTY_BMSK                                                                 0x4000
#define HWIO_IPA_STATE_IPA_PROD_ACKMNGR_DB_EMPTY_SHFT                                                                    0xe
#define HWIO_IPA_STATE_IPA_TX_ACKQ_FULL_BMSK                                                                          0x2000
#define HWIO_IPA_STATE_IPA_TX_ACKQ_FULL_SHFT                                                                             0xd
#define HWIO_IPA_STATE_IPA_ACKMNGR_STATE_IDLE_BMSK                                                                    0x1000
#define HWIO_IPA_STATE_IPA_ACKMNGR_STATE_IDLE_SHFT                                                                       0xc
#define HWIO_IPA_STATE_IPA_ACKMNGR_DB_EMPTY_BMSK                                                                       0x800
#define HWIO_IPA_STATE_IPA_ACKMNGR_DB_EMPTY_SHFT                                                                         0xb
#define HWIO_IPA_STATE_IPA_RSRC_STATE_IDLE_BMSK                                                                        0x400
#define HWIO_IPA_STATE_IPA_RSRC_STATE_IDLE_SHFT                                                                          0xa
#define HWIO_IPA_STATE_IPA_RSRC_MNGR_DB_EMPTY_BMSK                                                                     0x200
#define HWIO_IPA_STATE_IPA_RSRC_MNGR_DB_EMPTY_SHFT                                                                       0x9
#define HWIO_IPA_STATE_MBIM_AGGR_IDLE_BMSK                                                                             0x100
#define HWIO_IPA_STATE_MBIM_AGGR_IDLE_SHFT                                                                               0x8
#define HWIO_IPA_STATE_AGGR_IDLE_BMSK                                                                                   0x80
#define HWIO_IPA_STATE_AGGR_IDLE_SHFT                                                                                    0x7
#define HWIO_IPA_STATE_IPA_NOC_IDLE_BMSK                                                                                0x40
#define HWIO_IPA_STATE_IPA_NOC_IDLE_SHFT                                                                                 0x6
#define HWIO_IPA_STATE_IPA_STATUS_SNIFFER_IDLE_BMSK                                                                     0x20
#define HWIO_IPA_STATE_IPA_STATUS_SNIFFER_IDLE_SHFT                                                                      0x5
#define HWIO_IPA_STATE_BAM_GSI_IDLE_BMSK                                                                                0x10
#define HWIO_IPA_STATE_BAM_GSI_IDLE_SHFT                                                                                 0x4
#define HWIO_IPA_STATE_TX_IDLE_BMSK                                                                                      0x4
#define HWIO_IPA_STATE_TX_IDLE_SHFT                                                                                      0x2
#define HWIO_IPA_STATE_RX_IDLE_BMSK                                                                                      0x2
#define HWIO_IPA_STATE_RX_IDLE_SHFT                                                                                      0x1
#define HWIO_IPA_STATE_RX_WAIT_BMSK                                                                                      0x1
#define HWIO_IPA_STATE_RX_WAIT_SHFT                                                                                      0x0

#define HWIO_IPA_STATE_RX_ACTIVE_ADDR                                                                             (IPA_CFG_REG_BASE      + 0x000000ac)
#define HWIO_IPA_STATE_RX_ACTIVE_PHYS                                                                             (IPA_CFG_REG_BASE_PHYS + 0x000000ac)
#define HWIO_IPA_STATE_RX_ACTIVE_OFFS                                                                             (IPA_CFG_REG_BASE_OFFS + 0x000000ac)
#define HWIO_IPA_STATE_RX_ACTIVE_RMSK                                                                                   0xff
#define HWIO_IPA_STATE_RX_ACTIVE_ATTR                                                                                    0x1
#define HWIO_IPA_STATE_RX_ACTIVE_IN          \
        in_dword_masked(HWIO_IPA_STATE_RX_ACTIVE_ADDR, HWIO_IPA_STATE_RX_ACTIVE_RMSK)
#define HWIO_IPA_STATE_RX_ACTIVE_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_RX_ACTIVE_ADDR, m)
#define HWIO_IPA_STATE_RX_ACTIVE_ENDPOINTS_BMSK                                                                         0xff
#define HWIO_IPA_STATE_RX_ACTIVE_ENDPOINTS_SHFT                                                                          0x0

#define HWIO_IPA_STATE_TX0_ADDR                                                                                   (IPA_CFG_REG_BASE      + 0x000000b0)
#define HWIO_IPA_STATE_TX0_PHYS                                                                                   (IPA_CFG_REG_BASE_PHYS + 0x000000b0)
#define HWIO_IPA_STATE_TX0_OFFS                                                                                   (IPA_CFG_REG_BASE_OFFS + 0x000000b0)
#define HWIO_IPA_STATE_TX0_RMSK                                                                                    0xfffffff
#define HWIO_IPA_STATE_TX0_ATTR                                                                                          0x1
#define HWIO_IPA_STATE_TX0_IN          \
        in_dword_masked(HWIO_IPA_STATE_TX0_ADDR, HWIO_IPA_STATE_TX0_RMSK)
#define HWIO_IPA_STATE_TX0_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_TX0_ADDR, m)
#define HWIO_IPA_STATE_TX0_LAST_CMD_PIPE_BMSK                                                                      0xf800000
#define HWIO_IPA_STATE_TX0_LAST_CMD_PIPE_SHFT                                                                           0x17
#define HWIO_IPA_STATE_TX0_CS_SNIF_IDLE_BMSK                                                                        0x400000
#define HWIO_IPA_STATE_TX0_CS_SNIF_IDLE_SHFT                                                                            0x16
#define HWIO_IPA_STATE_TX0_SUSPEND_EMPTY_BMSK                                                                       0x200000
#define HWIO_IPA_STATE_TX0_SUSPEND_EMPTY_SHFT                                                                           0x15
#define HWIO_IPA_STATE_TX0_RSRCREL_IDLE_BMSK                                                                        0x100000
#define HWIO_IPA_STATE_TX0_RSRCREL_IDLE_SHFT                                                                            0x14
#define HWIO_IPA_STATE_TX0_HOLB_MASK_IDLE_BMSK                                                                       0x80000
#define HWIO_IPA_STATE_TX0_HOLB_MASK_IDLE_SHFT                                                                          0x13
#define HWIO_IPA_STATE_TX0_HOLB_IDLE_BMSK                                                                            0x40000
#define HWIO_IPA_STATE_TX0_HOLB_IDLE_SHFT                                                                               0x12
#define HWIO_IPA_STATE_TX0_ALIGNER_EMPTY_BMSK                                                                        0x20000
#define HWIO_IPA_STATE_TX0_ALIGNER_EMPTY_SHFT                                                                           0x11
#define HWIO_IPA_STATE_TX0_PF_EMPTY_BMSK                                                                             0x10000
#define HWIO_IPA_STATE_TX0_PF_EMPTY_SHFT                                                                                0x10
#define HWIO_IPA_STATE_TX0_PF_IDLE_BMSK                                                                               0x8000
#define HWIO_IPA_STATE_TX0_PF_IDLE_SHFT                                                                                  0xf
#define HWIO_IPA_STATE_TX0_DMAW_LAST_OUTSD_IDLE_BMSK                                                                  0x4000
#define HWIO_IPA_STATE_TX0_DMAW_LAST_OUTSD_IDLE_SHFT                                                                     0xe
#define HWIO_IPA_STATE_TX0_DMAW_IDLE_BMSK                                                                             0x2000
#define HWIO_IPA_STATE_TX0_DMAW_IDLE_SHFT                                                                                0xd
#define HWIO_IPA_STATE_TX0_AR_IDLE_BMSK                                                                               0x1000
#define HWIO_IPA_STATE_TX0_AR_IDLE_SHFT                                                                                  0xc
#define HWIO_IPA_STATE_TX0_TX_CMD_BRESP_INJ_IDLE_BMSK                                                                  0x800
#define HWIO_IPA_STATE_TX0_TX_CMD_BRESP_INJ_IDLE_SHFT                                                                    0xb
#define HWIO_IPA_STATE_TX0_TX_CMD_BRESP_ALOC_IDLE_BMSK                                                                 0x400
#define HWIO_IPA_STATE_TX0_TX_CMD_BRESP_ALOC_IDLE_SHFT                                                                   0xa
#define HWIO_IPA_STATE_TX0_TX_CMD_SNIF_IDLE_BMSK                                                                       0x200
#define HWIO_IPA_STATE_TX0_TX_CMD_SNIF_IDLE_SHFT                                                                         0x9
#define HWIO_IPA_STATE_TX0_TX_CMD_TRNSEQ_IDLE_BMSK                                                                     0x100
#define HWIO_IPA_STATE_TX0_TX_CMD_TRNSEQ_IDLE_SHFT                                                                       0x8
#define HWIO_IPA_STATE_TX0_TX_CMD_MAIN_IDLE_BMSK                                                                        0x80
#define HWIO_IPA_STATE_TX0_TX_CMD_MAIN_IDLE_SHFT                                                                         0x7
#define HWIO_IPA_STATE_TX0_PA_PUB_CNT_EMPTY_BMSK                                                                        0x40
#define HWIO_IPA_STATE_TX0_PA_PUB_CNT_EMPTY_SHFT                                                                         0x6
#define HWIO_IPA_STATE_TX0_PA_CTX_IDLE_BMSK                                                                             0x20
#define HWIO_IPA_STATE_TX0_PA_CTX_IDLE_SHFT                                                                              0x5
#define HWIO_IPA_STATE_TX0_PA_IDLE_BMSK                                                                                 0x10
#define HWIO_IPA_STATE_TX0_PA_IDLE_SHFT                                                                                  0x4
#define HWIO_IPA_STATE_TX0_NEXT_ARBIT_TYPE_BMSK                                                                          0xc
#define HWIO_IPA_STATE_TX0_NEXT_ARBIT_TYPE_SHFT                                                                          0x2
#define HWIO_IPA_STATE_TX0_LAST_ARBIT_TYPE_BMSK                                                                          0x3
#define HWIO_IPA_STATE_TX0_LAST_ARBIT_TYPE_SHFT                                                                          0x0

#define HWIO_IPA_STATE_AGGR_ACTIVE_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x000000b4)
#define HWIO_IPA_STATE_AGGR_ACTIVE_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x000000b4)
#define HWIO_IPA_STATE_AGGR_ACTIVE_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x000000b4)
#define HWIO_IPA_STATE_AGGR_ACTIVE_RMSK                                                                              0x1ffff
#define HWIO_IPA_STATE_AGGR_ACTIVE_ATTR                                                                                  0x1
#define HWIO_IPA_STATE_AGGR_ACTIVE_IN          \
        in_dword_masked(HWIO_IPA_STATE_AGGR_ACTIVE_ADDR, HWIO_IPA_STATE_AGGR_ACTIVE_RMSK)
#define HWIO_IPA_STATE_AGGR_ACTIVE_INM(m)      \
        in_dword_masked(HWIO_IPA_STATE_AGGR_ACTIVE_ADDR, m)
#define HWIO_IPA_STATE_AGGR_ACTIVE_ENDPOINTS_BMSK                                                                    0x1ffff
#define HWIO_IPA_STATE_AGGR_ACTIVE_ENDPOINTS_SHFT                                                                        0x0

#define HWIO_IPA_YELLOW_MARKER_BELOW_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000110)
#define HWIO_IPA_YELLOW_MARKER_BELOW_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000110)
#define HWIO_IPA_YELLOW_MARKER_BELOW_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000110)
#define HWIO_IPA_YELLOW_MARKER_BELOW_RMSK                                                                            0x1ff00
#define HWIO_IPA_YELLOW_MARKER_BELOW_ATTR                                                                                0x1
#define HWIO_IPA_YELLOW_MARKER_BELOW_IN          \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_BELOW_ADDR, HWIO_IPA_YELLOW_MARKER_BELOW_RMSK)
#define HWIO_IPA_YELLOW_MARKER_BELOW_INM(m)      \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_BELOW_ADDR, m)
#define HWIO_IPA_YELLOW_MARKER_BELOW_ENDPOINTS_BMSK                                                                  0x1ff00
#define HWIO_IPA_YELLOW_MARKER_BELOW_ENDPOINTS_SHFT                                                                      0x8

#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x00000114)
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000114)
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000114)
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_RMSK                                                                         0x1ff00
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_ATTR                                                                             0x3
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_IN          \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_BELOW_EN_ADDR, HWIO_IPA_YELLOW_MARKER_BELOW_EN_RMSK)
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_BELOW_EN_ADDR, m)
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_OUT(v)      \
        out_dword(HWIO_IPA_YELLOW_MARKER_BELOW_EN_ADDR,v)
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_YELLOW_MARKER_BELOW_EN_ADDR,m,v,HWIO_IPA_YELLOW_MARKER_BELOW_EN_IN)
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_ENDPOINTS_BMSK                                                               0x1ff00
#define HWIO_IPA_YELLOW_MARKER_BELOW_EN_ENDPOINTS_SHFT                                                                   0x8

#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_ADDR                                                                     (IPA_CFG_REG_BASE      + 0x00000118)
#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_PHYS                                                                     (IPA_CFG_REG_BASE_PHYS + 0x00000118)
#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_OFFS                                                                     (IPA_CFG_REG_BASE_OFFS + 0x00000118)
#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_RMSK                                                                        0x1ff00
#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_ATTR                                                                            0x2
#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_OUT(v)      \
        out_dword(HWIO_IPA_YELLOW_MARKER_BELOW_CLR_ADDR,v)
#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_ENDPOINTS_BMSK                                                              0x1ff00
#define HWIO_IPA_YELLOW_MARKER_BELOW_CLR_ENDPOINTS_SHFT                                                                  0x8

#define HWIO_IPA_RED_MARKER_BELOW_ADDR                                                                            (IPA_CFG_REG_BASE      + 0x0000011c)
#define HWIO_IPA_RED_MARKER_BELOW_PHYS                                                                            (IPA_CFG_REG_BASE_PHYS + 0x0000011c)
#define HWIO_IPA_RED_MARKER_BELOW_OFFS                                                                            (IPA_CFG_REG_BASE_OFFS + 0x0000011c)
#define HWIO_IPA_RED_MARKER_BELOW_RMSK                                                                               0x1ff00
#define HWIO_IPA_RED_MARKER_BELOW_ATTR                                                                                   0x1
#define HWIO_IPA_RED_MARKER_BELOW_IN          \
        in_dword_masked(HWIO_IPA_RED_MARKER_BELOW_ADDR, HWIO_IPA_RED_MARKER_BELOW_RMSK)
#define HWIO_IPA_RED_MARKER_BELOW_INM(m)      \
        in_dword_masked(HWIO_IPA_RED_MARKER_BELOW_ADDR, m)
#define HWIO_IPA_RED_MARKER_BELOW_ENDPOINTS_BMSK                                                                     0x1ff00
#define HWIO_IPA_RED_MARKER_BELOW_ENDPOINTS_SHFT                                                                         0x8

#define HWIO_IPA_RED_MARKER_BELOW_EN_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000120)
#define HWIO_IPA_RED_MARKER_BELOW_EN_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000120)
#define HWIO_IPA_RED_MARKER_BELOW_EN_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000120)
#define HWIO_IPA_RED_MARKER_BELOW_EN_RMSK                                                                            0x1ff00
#define HWIO_IPA_RED_MARKER_BELOW_EN_ATTR                                                                                0x3
#define HWIO_IPA_RED_MARKER_BELOW_EN_IN          \
        in_dword_masked(HWIO_IPA_RED_MARKER_BELOW_EN_ADDR, HWIO_IPA_RED_MARKER_BELOW_EN_RMSK)
#define HWIO_IPA_RED_MARKER_BELOW_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_RED_MARKER_BELOW_EN_ADDR, m)
#define HWIO_IPA_RED_MARKER_BELOW_EN_OUT(v)      \
        out_dword(HWIO_IPA_RED_MARKER_BELOW_EN_ADDR,v)
#define HWIO_IPA_RED_MARKER_BELOW_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RED_MARKER_BELOW_EN_ADDR,m,v,HWIO_IPA_RED_MARKER_BELOW_EN_IN)
#define HWIO_IPA_RED_MARKER_BELOW_EN_ENDPOINTS_BMSK                                                                  0x1ff00
#define HWIO_IPA_RED_MARKER_BELOW_EN_ENDPOINTS_SHFT                                                                      0x8

#define HWIO_IPA_RED_MARKER_BELOW_CLR_ADDR                                                                        (IPA_CFG_REG_BASE      + 0x00000124)
#define HWIO_IPA_RED_MARKER_BELOW_CLR_PHYS                                                                        (IPA_CFG_REG_BASE_PHYS + 0x00000124)
#define HWIO_IPA_RED_MARKER_BELOW_CLR_OFFS                                                                        (IPA_CFG_REG_BASE_OFFS + 0x00000124)
#define HWIO_IPA_RED_MARKER_BELOW_CLR_RMSK                                                                           0x1ff00
#define HWIO_IPA_RED_MARKER_BELOW_CLR_ATTR                                                                               0x2
#define HWIO_IPA_RED_MARKER_BELOW_CLR_OUT(v)      \
        out_dword(HWIO_IPA_RED_MARKER_BELOW_CLR_ADDR,v)
#define HWIO_IPA_RED_MARKER_BELOW_CLR_ENDPOINTS_BMSK                                                                 0x1ff00
#define HWIO_IPA_RED_MARKER_BELOW_CLR_ENDPOINTS_SHFT                                                                     0x8

#define HWIO_IPA_YELLOW_MARKER_SHADOW_ADDR                                                                        (IPA_CFG_REG_BASE      + 0x00000128)
#define HWIO_IPA_YELLOW_MARKER_SHADOW_PHYS                                                                        (IPA_CFG_REG_BASE_PHYS + 0x00000128)
#define HWIO_IPA_YELLOW_MARKER_SHADOW_OFFS                                                                        (IPA_CFG_REG_BASE_OFFS + 0x00000128)
#define HWIO_IPA_YELLOW_MARKER_SHADOW_RMSK                                                                           0x1ff00
#define HWIO_IPA_YELLOW_MARKER_SHADOW_ATTR                                                                               0x1
#define HWIO_IPA_YELLOW_MARKER_SHADOW_IN          \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_SHADOW_ADDR, HWIO_IPA_YELLOW_MARKER_SHADOW_RMSK)
#define HWIO_IPA_YELLOW_MARKER_SHADOW_INM(m)      \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_SHADOW_ADDR, m)
#define HWIO_IPA_YELLOW_MARKER_SHADOW_ENDPOINTS_BMSK                                                                 0x1ff00
#define HWIO_IPA_YELLOW_MARKER_SHADOW_ENDPOINTS_SHFT                                                                     0x8

#define HWIO_IPA_RED_MARKER_SHADOW_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x0000012c)
#define HWIO_IPA_RED_MARKER_SHADOW_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x0000012c)
#define HWIO_IPA_RED_MARKER_SHADOW_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x0000012c)
#define HWIO_IPA_RED_MARKER_SHADOW_RMSK                                                                              0x1ff00
#define HWIO_IPA_RED_MARKER_SHADOW_ATTR                                                                                  0x1
#define HWIO_IPA_RED_MARKER_SHADOW_IN          \
        in_dword_masked(HWIO_IPA_RED_MARKER_SHADOW_ADDR, HWIO_IPA_RED_MARKER_SHADOW_RMSK)
#define HWIO_IPA_RED_MARKER_SHADOW_INM(m)      \
        in_dword_masked(HWIO_IPA_RED_MARKER_SHADOW_ADDR, m)
#define HWIO_IPA_RED_MARKER_SHADOW_ENDPOINTS_BMSK                                                                    0x1ff00
#define HWIO_IPA_RED_MARKER_SHADOW_ENDPOINTS_SHFT                                                                        0x8

#define HWIO_IPA_YELLOW_MARKER_ABOVE_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000130)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000130)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000130)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_RMSK                                                                            0x1ff00
#define HWIO_IPA_YELLOW_MARKER_ABOVE_ATTR                                                                                0x1
#define HWIO_IPA_YELLOW_MARKER_ABOVE_IN          \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_ABOVE_ADDR, HWIO_IPA_YELLOW_MARKER_ABOVE_RMSK)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_INM(m)      \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_ABOVE_ADDR, m)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_ENDPOINTS_BMSK                                                                  0x1ff00
#define HWIO_IPA_YELLOW_MARKER_ABOVE_ENDPOINTS_SHFT                                                                      0x8

#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x00000134)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000134)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000134)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_RMSK                                                                         0x1ff00
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ATTR                                                                             0x3
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_IN          \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ADDR, HWIO_IPA_YELLOW_MARKER_ABOVE_EN_RMSK)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ADDR, m)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_OUT(v)      \
        out_dword(HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ADDR,v)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ADDR,m,v,HWIO_IPA_YELLOW_MARKER_ABOVE_EN_IN)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ENDPOINTS_BMSK                                                               0x1ff00
#define HWIO_IPA_YELLOW_MARKER_ABOVE_EN_ENDPOINTS_SHFT                                                                   0x8

#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_ADDR                                                                     (IPA_CFG_REG_BASE      + 0x00000138)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_PHYS                                                                     (IPA_CFG_REG_BASE_PHYS + 0x00000138)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_OFFS                                                                     (IPA_CFG_REG_BASE_OFFS + 0x00000138)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_RMSK                                                                        0x1ff00
#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_ATTR                                                                            0x2
#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_OUT(v)      \
        out_dword(HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_ADDR,v)
#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_ENDPOINTS_BMSK                                                              0x1ff00
#define HWIO_IPA_YELLOW_MARKER_ABOVE_CLR_ENDPOINTS_SHFT                                                                  0x8

#define HWIO_IPA_RED_MARKER_ABOVE_ADDR                                                                            (IPA_CFG_REG_BASE      + 0x0000013c)
#define HWIO_IPA_RED_MARKER_ABOVE_PHYS                                                                            (IPA_CFG_REG_BASE_PHYS + 0x0000013c)
#define HWIO_IPA_RED_MARKER_ABOVE_OFFS                                                                            (IPA_CFG_REG_BASE_OFFS + 0x0000013c)
#define HWIO_IPA_RED_MARKER_ABOVE_RMSK                                                                               0x1ff00
#define HWIO_IPA_RED_MARKER_ABOVE_ATTR                                                                                   0x1
#define HWIO_IPA_RED_MARKER_ABOVE_IN          \
        in_dword_masked(HWIO_IPA_RED_MARKER_ABOVE_ADDR, HWIO_IPA_RED_MARKER_ABOVE_RMSK)
#define HWIO_IPA_RED_MARKER_ABOVE_INM(m)      \
        in_dword_masked(HWIO_IPA_RED_MARKER_ABOVE_ADDR, m)
#define HWIO_IPA_RED_MARKER_ABOVE_ENDPOINTS_BMSK                                                                     0x1ff00
#define HWIO_IPA_RED_MARKER_ABOVE_ENDPOINTS_SHFT                                                                         0x8

#define HWIO_IPA_RED_MARKER_ABOVE_EN_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000140)
#define HWIO_IPA_RED_MARKER_ABOVE_EN_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000140)
#define HWIO_IPA_RED_MARKER_ABOVE_EN_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000140)
#define HWIO_IPA_RED_MARKER_ABOVE_EN_RMSK                                                                            0x1ff00
#define HWIO_IPA_RED_MARKER_ABOVE_EN_ATTR                                                                                0x3
#define HWIO_IPA_RED_MARKER_ABOVE_EN_IN          \
        in_dword_masked(HWIO_IPA_RED_MARKER_ABOVE_EN_ADDR, HWIO_IPA_RED_MARKER_ABOVE_EN_RMSK)
#define HWIO_IPA_RED_MARKER_ABOVE_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_RED_MARKER_ABOVE_EN_ADDR, m)
#define HWIO_IPA_RED_MARKER_ABOVE_EN_OUT(v)      \
        out_dword(HWIO_IPA_RED_MARKER_ABOVE_EN_ADDR,v)
#define HWIO_IPA_RED_MARKER_ABOVE_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RED_MARKER_ABOVE_EN_ADDR,m,v,HWIO_IPA_RED_MARKER_ABOVE_EN_IN)
#define HWIO_IPA_RED_MARKER_ABOVE_EN_ENDPOINTS_BMSK                                                                  0x1ff00
#define HWIO_IPA_RED_MARKER_ABOVE_EN_ENDPOINTS_SHFT                                                                      0x8

#define HWIO_IPA_RED_MARKER_ABOVE_CLR_ADDR                                                                        (IPA_CFG_REG_BASE      + 0x00000144)
#define HWIO_IPA_RED_MARKER_ABOVE_CLR_PHYS                                                                        (IPA_CFG_REG_BASE_PHYS + 0x00000144)
#define HWIO_IPA_RED_MARKER_ABOVE_CLR_OFFS                                                                        (IPA_CFG_REG_BASE_OFFS + 0x00000144)
#define HWIO_IPA_RED_MARKER_ABOVE_CLR_RMSK                                                                           0x1ff00
#define HWIO_IPA_RED_MARKER_ABOVE_CLR_ATTR                                                                               0x2
#define HWIO_IPA_RED_MARKER_ABOVE_CLR_OUT(v)      \
        out_dword(HWIO_IPA_RED_MARKER_ABOVE_CLR_ADDR,v)
#define HWIO_IPA_RED_MARKER_ABOVE_CLR_ENDPOINTS_BMSK                                                                 0x1ff00
#define HWIO_IPA_RED_MARKER_ABOVE_CLR_ENDPOINTS_SHFT                                                                     0x8

#define HWIO_IPA_FILT_ROUT_HASH_EN_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x00000148)
#define HWIO_IPA_FILT_ROUT_HASH_EN_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x00000148)
#define HWIO_IPA_FILT_ROUT_HASH_EN_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x00000148)
#define HWIO_IPA_FILT_ROUT_HASH_EN_RMSK                                                                               0x1111
#define HWIO_IPA_FILT_ROUT_HASH_EN_ATTR                                                                                  0x3
#define HWIO_IPA_FILT_ROUT_HASH_EN_IN          \
        in_dword_masked(HWIO_IPA_FILT_ROUT_HASH_EN_ADDR, HWIO_IPA_FILT_ROUT_HASH_EN_RMSK)
#define HWIO_IPA_FILT_ROUT_HASH_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_FILT_ROUT_HASH_EN_ADDR, m)
#define HWIO_IPA_FILT_ROUT_HASH_EN_OUT(v)      \
        out_dword(HWIO_IPA_FILT_ROUT_HASH_EN_ADDR,v)
#define HWIO_IPA_FILT_ROUT_HASH_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_FILT_ROUT_HASH_EN_ADDR,m,v,HWIO_IPA_FILT_ROUT_HASH_EN_IN)
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV4_FILTER_HASH_EN_BMSK                                                           0x1000
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV4_FILTER_HASH_EN_SHFT                                                              0xc
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV4_ROUTER_HASH_EN_BMSK                                                            0x100
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV4_ROUTER_HASH_EN_SHFT                                                              0x8
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV6_FILTER_HASH_EN_BMSK                                                             0x10
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV6_FILTER_HASH_EN_SHFT                                                              0x4
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV6_ROUTER_HASH_EN_BMSK                                                              0x1
#define HWIO_IPA_FILT_ROUT_HASH_EN_IPV6_ROUTER_HASH_EN_SHFT                                                              0x0

#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_ADDR                                                                        (IPA_CFG_REG_BASE      + 0x0000014c)
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_PHYS                                                                        (IPA_CFG_REG_BASE_PHYS + 0x0000014c)
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_OFFS                                                                        (IPA_CFG_REG_BASE_OFFS + 0x0000014c)
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_RMSK                                                                            0x1111
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_ATTR                                                                               0x2
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_OUT(v)      \
        out_dword(HWIO_IPA_FILT_ROUT_HASH_FLUSH_ADDR,v)
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV4_FILTER_HASH_FLUSH_BMSK                                                     0x1000
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV4_FILTER_HASH_FLUSH_SHFT                                                        0xc
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV4_ROUTER_HASH_FLUSH_BMSK                                                      0x100
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV4_ROUTER_HASH_FLUSH_SHFT                                                        0x8
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV6_FILTER_HASH_FLUSH_BMSK                                                       0x10
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV6_FILTER_HASH_FLUSH_SHFT                                                        0x4
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV6_ROUTER_HASH_FLUSH_BMSK                                                        0x1
#define HWIO_IPA_FILT_ROUT_HASH_FLUSH_IPV6_ROUTER_HASH_FLUSH_SHFT                                                        0x0

#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_ADDR                                                                     (IPA_CFG_REG_BASE      + 0x00000160)
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_PHYS                                                                     (IPA_CFG_REG_BASE_PHYS + 0x00000160)
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_OFFS                                                                     (IPA_CFG_REG_BASE_OFFS + 0x00000160)
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_RMSK                                                                     0xffffffff
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_ATTR                                                                            0x1
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_IN          \
        in_dword_masked(HWIO_IPA_IPV4_FILTER_INIT_VALUES_ADDR, HWIO_IPA_IPV4_FILTER_INIT_VALUES_RMSK)
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_FILTER_INIT_VALUES_ADDR, m)
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_IP_V4_FILTER_INIT_NON_HASHED_ADDR_BMSK                                   0xffff0000
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_IP_V4_FILTER_INIT_NON_HASHED_ADDR_SHFT                                         0x10
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_IP_V4_FILTER_INIT_HASHED_ADDR_BMSK                                           0xffff
#define HWIO_IPA_IPV4_FILTER_INIT_VALUES_IP_V4_FILTER_INIT_HASHED_ADDR_SHFT                                              0x0

#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_ADDR                                                                     (IPA_CFG_REG_BASE      + 0x00000164)
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_PHYS                                                                     (IPA_CFG_REG_BASE_PHYS + 0x00000164)
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_OFFS                                                                     (IPA_CFG_REG_BASE_OFFS + 0x00000164)
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_RMSK                                                                     0xffffffff
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_ATTR                                                                            0x1
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_IN          \
        in_dword_masked(HWIO_IPA_IPV6_FILTER_INIT_VALUES_ADDR, HWIO_IPA_IPV6_FILTER_INIT_VALUES_RMSK)
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV6_FILTER_INIT_VALUES_ADDR, m)
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_IP_V6_FILTER_INIT_NON_HASHED_ADDR_BMSK                                   0xffff0000
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_IP_V6_FILTER_INIT_NON_HASHED_ADDR_SHFT                                         0x10
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_IP_V6_FILTER_INIT_HASHED_ADDR_BMSK                                           0xffff
#define HWIO_IPA_IPV6_FILTER_INIT_VALUES_IP_V6_FILTER_INIT_HASHED_ADDR_SHFT                                              0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x00000178)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000178)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000178)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_RMSK                                                                      0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_ATTR                                                                             0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_0_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_0_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_0_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_IP_V4_NAT_INIT_RULES_ADDR_BMSK                                            0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_IP_V4_NAT_INIT_RULES_ADDR_SHFT                                                   0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_ADDR                                                                  (IPA_CFG_REG_BASE      + 0x0000017c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_PHYS                                                                  (IPA_CFG_REG_BASE_PHYS + 0x0000017c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_OFFS                                                                  (IPA_CFG_REG_BASE_OFFS + 0x0000017c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_RMSK                                                                  0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_ATTR                                                                         0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_IP_V4_NAT_INIT_RULES_ADDR_BMSK                                        0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_0_MSB_IP_V4_NAT_INIT_RULES_ADDR_SHFT                                               0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x00000180)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000180)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000180)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_RMSK                                                                      0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_ATTR                                                                             0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_1_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_1_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_1_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_IP_V4_NAT_INIT_EXP_RULES_ADDR_BMSK                                        0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_IP_V4_NAT_INIT_EXP_RULES_ADDR_SHFT                                               0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_ADDR                                                                  (IPA_CFG_REG_BASE      + 0x00000184)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_PHYS                                                                  (IPA_CFG_REG_BASE_PHYS + 0x00000184)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_OFFS                                                                  (IPA_CFG_REG_BASE_OFFS + 0x00000184)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_RMSK                                                                  0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_ATTR                                                                         0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_IP_V4_NAT_INIT_EXP_RULES_ADDR_BMSK                                    0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_1_MSB_IP_V4_NAT_INIT_EXP_RULES_ADDR_SHFT                                           0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x00000188)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000188)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000188)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_RMSK                                                                      0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_ATTR                                                                             0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_2_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_2_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_2_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_IP_V4_NAT_INIT_INDEX_TABLE_ADDR_BMSK                                      0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_IP_V4_NAT_INIT_INDEX_TABLE_ADDR_SHFT                                             0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_ADDR                                                                  (IPA_CFG_REG_BASE      + 0x0000018c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_PHYS                                                                  (IPA_CFG_REG_BASE_PHYS + 0x0000018c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_OFFS                                                                  (IPA_CFG_REG_BASE_OFFS + 0x0000018c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_RMSK                                                                  0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_ATTR                                                                         0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_IP_V4_NAT_INIT_INDEX_TABLE_ADDR_BMSK                                  0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_2_MSB_IP_V4_NAT_INIT_INDEX_TABLE_ADDR_SHFT                                         0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x00000190)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000190)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000190)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_RMSK                                                                      0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_ATTR                                                                             0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_3_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_3_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_3_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_IP_V4_NAT_INIT_INDEX_TABLE_EXP_ADDR_BMSK                                  0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_IP_V4_NAT_INIT_INDEX_TABLE_EXP_ADDR_SHFT                                         0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_ADDR                                                                  (IPA_CFG_REG_BASE      + 0x00000194)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_PHYS                                                                  (IPA_CFG_REG_BASE_PHYS + 0x00000194)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_OFFS                                                                  (IPA_CFG_REG_BASE_OFFS + 0x00000194)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_RMSK                                                                  0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_ATTR                                                                         0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_IP_V4_NAT_INIT_INDEX_TABLE_EXP_ADDR_BMSK                              0xffffffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_3_MSB_IP_V4_NAT_INIT_INDEX_TABLE_EXP_ADDR_SHFT                                     0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x00000198)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000198)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000198)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_RMSK                                                                      0x3ffffff7
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_ATTR                                                                             0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_4_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_4_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_4_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_SIZE_EXP_TABLES_BMSK                                       0x3ff00000
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_SIZE_EXP_TABLES_SHFT                                             0x14
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_SIZE_BASE_TABLES_BMSK                                         0xfff00
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_SIZE_BASE_TABLES_SHFT                                             0x8
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_INDEX_TABLE_EXP_ADDR_TYPE_BMSK                                   0x80
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_INDEX_TABLE_EXP_ADDR_TYPE_SHFT                                    0x7
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_INDEX_TABLE_ADDR_TYPE_BMSK                                       0x40
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_INDEX_TABLE_ADDR_TYPE_SHFT                                        0x6
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_EXP_RULES_ADDR_TYPE_BMSK                                         0x20
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_EXP_RULES_ADDR_TYPE_SHFT                                          0x5
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_RULES_ADDR_TYPE_BMSK                                             0x10
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_RULES_ADDR_TYPE_SHFT                                              0x4
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_TABLE_INDEX_BMSK                                                  0x7
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_4_IP_V4_NAT_INIT_TABLE_INDEX_SHFT                                                  0x0

#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x0000019c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x0000019c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x0000019c)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_RMSK                                                                         0xfffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_ATTR                                                                             0x1
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_IN          \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_5_ADDR, HWIO_IPA_IPV4_NAT_INIT_VALUES_5_RMSK)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_NAT_INIT_VALUES_5_ADDR, m)
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_IP_V4_NAT_INIT_PDN_CONFIG_TABLE_ADDR_BMSK                                    0xfffff
#define HWIO_IPA_IPV4_NAT_INIT_VALUES_5_IP_V4_NAT_INIT_PDN_CONFIG_TABLE_ADDR_SHFT                                        0x0

#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x000001a0)
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x000001a0)
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x000001a0)
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_RMSK                                                                      0xffffffff
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_ATTR                                                                             0x1
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_IN          \
        in_dword_masked(HWIO_IPA_IPV4_ROUTE_INIT_VALUES_ADDR, HWIO_IPA_IPV4_ROUTE_INIT_VALUES_RMSK)
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV4_ROUTE_INIT_VALUES_ADDR, m)
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_IP_V4_ROUTE_INIT_NON_HASHED_ADDR_BMSK                                     0xffff0000
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_IP_V4_ROUTE_INIT_NON_HASHED_ADDR_SHFT                                           0x10
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_IP_V4_ROUTE_INIT_HASHED_ADDR_BMSK                                             0xffff
#define HWIO_IPA_IPV4_ROUTE_INIT_VALUES_IP_V4_ROUTE_INIT_HASHED_ADDR_SHFT                                                0x0

#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x000001a4)
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x000001a4)
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x000001a4)
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_RMSK                                                                      0xffffffff
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_ATTR                                                                             0x1
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_IN          \
        in_dword_masked(HWIO_IPA_IPV6_ROUTE_INIT_VALUES_ADDR, HWIO_IPA_IPV6_ROUTE_INIT_VALUES_RMSK)
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV6_ROUTE_INIT_VALUES_ADDR, m)
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_IP_V6_ROUTE_INIT_NON_HASHED_ADDR_BMSK                                     0xffff0000
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_IP_V6_ROUTE_INIT_NON_HASHED_ADDR_SHFT                                           0x10
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_IP_V6_ROUTE_INIT_HASHED_ADDR_BMSK                                             0xffff
#define HWIO_IPA_IPV6_ROUTE_INIT_VALUES_IP_V6_ROUTE_INIT_HASHED_ADDR_SHFT                                                0x0

#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_ADDR                                                               (IPA_CFG_REG_BASE      + 0x000001a8)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_PHYS                                                               (IPA_CFG_REG_BASE_PHYS + 0x000001a8)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_OFFS                                                               (IPA_CFG_REG_BASE_OFFS + 0x000001a8)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_RMSK                                                               0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_ATTR                                                                      0x1
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_IN          \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_ADDR, HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_RMSK)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_ADDR, m)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_IP_V6_CONN_TRACK_INIT_TABLE_ADDR_BMSK                              0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_IP_V6_CONN_TRACK_INIT_TABLE_ADDR_SHFT                                     0x0

#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_ADDR                                                           (IPA_CFG_REG_BASE      + 0x000001ac)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_PHYS                                                           (IPA_CFG_REG_BASE_PHYS + 0x000001ac)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_OFFS                                                           (IPA_CFG_REG_BASE_OFFS + 0x000001ac)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_RMSK                                                           0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_ATTR                                                                  0x1
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_IN          \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_ADDR, HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_RMSK)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_ADDR, m)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_IP_V6_CONN_TRACK_INIT_TABLE_ADDR_BMSK                          0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_0_MSB_IP_V6_CONN_TRACK_INIT_TABLE_ADDR_SHFT                                 0x0

#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_ADDR                                                               (IPA_CFG_REG_BASE      + 0x000001b0)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_PHYS                                                               (IPA_CFG_REG_BASE_PHYS + 0x000001b0)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_OFFS                                                               (IPA_CFG_REG_BASE_OFFS + 0x000001b0)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_RMSK                                                               0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_ATTR                                                                      0x1
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_IN          \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_ADDR, HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_RMSK)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_ADDR, m)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_IP_V6_CONN_TRACK_INIT_EXP_TABLE_ADDR_BMSK                          0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_IP_V6_CONN_TRACK_INIT_EXP_TABLE_ADDR_SHFT                                 0x0

#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_ADDR                                                           (IPA_CFG_REG_BASE      + 0x000001b4)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_PHYS                                                           (IPA_CFG_REG_BASE_PHYS + 0x000001b4)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_OFFS                                                           (IPA_CFG_REG_BASE_OFFS + 0x000001b4)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_RMSK                                                           0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_ATTR                                                                  0x1
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_IN          \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_ADDR, HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_RMSK)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_ADDR, m)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_IP_V6_CONN_TRACK_INIT_EXP_TABLE_ADDR_BMSK                      0xffffffff
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_1_MSB_IP_V6_CONN_TRACK_INIT_EXP_TABLE_ADDR_SHFT                             0x0

#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_ADDR                                                               (IPA_CFG_REG_BASE      + 0x000001b8)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_PHYS                                                               (IPA_CFG_REG_BASE_PHYS + 0x000001b8)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_OFFS                                                               (IPA_CFG_REG_BASE_OFFS + 0x000001b8)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_RMSK                                                               0x3fffff37
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_ATTR                                                                      0x1
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IN          \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_ADDR, HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_RMSK)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_INM(m)      \
        in_dword_masked(HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_ADDR, m)
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_SIZE_EXP_TABLES_BMSK                         0x3ff00000
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_SIZE_EXP_TABLES_SHFT                               0x14
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_SIZE_BASE_TABLES_BMSK                           0xfff00
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_SIZE_BASE_TABLES_SHFT                               0x8
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_EXP_TABLE_ADDR_TYPE_BMSK                           0x20
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_EXP_TABLE_ADDR_TYPE_SHFT                            0x5
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_TABLE_ADDR_TYPE_BMSK                               0x10
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_TABLE_ADDR_TYPE_SHFT                                0x4
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_TABLE_INDEX_BMSK                                    0x7
#define HWIO_IPA_IPV6_CONN_TRACK_INIT_VALUES_2_IP_V6_CONN_TRACK_INIT_TABLE_INDEX_SHFT                                    0x0

#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_ADDR                                                                       (IPA_CFG_REG_BASE      + 0x000001c0)
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_PHYS                                                                       (IPA_CFG_REG_BASE_PHYS + 0x000001c0)
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_OFFS                                                                       (IPA_CFG_REG_BASE_OFFS + 0x000001c0)
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_RMSK                                                                        0xffff000
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_ATTR                                                                              0x1
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_IN          \
        in_dword_masked(HWIO_IPA_HDR_INIT_LOCAL_VALUES_ADDR, HWIO_IPA_HDR_INIT_LOCAL_VALUES_RMSK)
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_HDR_INIT_LOCAL_VALUES_ADDR, m)
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_HDR_INIT_LOCAL_HDR_ADDR_BMSK                                                0xffff000
#define HWIO_IPA_HDR_INIT_LOCAL_VALUES_HDR_INIT_LOCAL_HDR_ADDR_SHFT                                                      0xc

#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_ADDR                                                                      (IPA_CFG_REG_BASE      + 0x000001c4)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_PHYS                                                                      (IPA_CFG_REG_BASE_PHYS + 0x000001c4)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_OFFS                                                                      (IPA_CFG_REG_BASE_OFFS + 0x000001c4)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_RMSK                                                                      0xffffffff
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_ATTR                                                                             0x1
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_IN          \
        in_dword_masked(HWIO_IPA_HDR_INIT_SYSTEM_VALUES_ADDR, HWIO_IPA_HDR_INIT_SYSTEM_VALUES_RMSK)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_HDR_INIT_SYSTEM_VALUES_ADDR, m)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_HDR_INIT_SYSTEM_HDR_TABLE_ADDR_BMSK                                       0xffffffff
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_HDR_INIT_SYSTEM_HDR_TABLE_ADDR_SHFT                                              0x0

#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_ADDR                                                                  (IPA_CFG_REG_BASE      + 0x000001c8)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_PHYS                                                                  (IPA_CFG_REG_BASE_PHYS + 0x000001c8)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_OFFS                                                                  (IPA_CFG_REG_BASE_OFFS + 0x000001c8)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_RMSK                                                                  0xffffffff
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_ATTR                                                                         0x1
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_IN          \
        in_dword_masked(HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_ADDR, HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_RMSK)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_ADDR, m)
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_HDR_INIT_SYSTEM_HDR_TABLE_ADDR_BMSK                                   0xffffffff
#define HWIO_IPA_HDR_INIT_SYSTEM_VALUES_MSB_HDR_INIT_SYSTEM_HDR_TABLE_ADDR_SHFT                                          0x0

#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_ADDR                                                                  (IPA_CFG_REG_BASE      + 0x000001cc)
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_PHYS                                                                  (IPA_CFG_REG_BASE_PHYS + 0x000001cc)
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_OFFS                                                                  (IPA_CFG_REG_BASE_OFFS + 0x000001cc)
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_RMSK                                                                   0x1ffffff
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_ATTR                                                                         0x1
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IN          \
        in_dword_masked(HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_ADDR, HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_RMSK)
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_ADDR, m)
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_GEN_PIPE_BMSK                                                  0x1f00000
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_GEN_PIPE_SHFT                                                       0x14
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_HDRI_PIPE_BMSK                                                   0xf8000
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_HDRI_PIPE_SHFT                                                       0xf
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_CONN_TRACK_PIPE_BMSK                                              0x7c00
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_CONN_TRACK_PIPE_SHFT                                                 0xa
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_NAT_PIPE_BMSK                                                      0x3e0
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_NAT_PIPE_SHFT                                                        0x5
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_FILTER_ROUTER_PIPE_BMSK                                             0x1f
#define HWIO_IPA_IMM_CMD_ACCESS_PIPE_VALUES_IMM_CMD_FILTER_ROUTER_PIPE_SHFT                                              0x0

#define HWIO_IPA_BCR_ADDR                                                                                         (IPA_CFG_REG_BASE      + 0x000001d0)
#define HWIO_IPA_BCR_PHYS                                                                                         (IPA_CFG_REG_BASE_PHYS + 0x000001d0)
#define HWIO_IPA_BCR_OFFS                                                                                         (IPA_CFG_REG_BASE_OFFS + 0x000001d0)
#define HWIO_IPA_BCR_RMSK                                                                                              0x3e4
#define HWIO_IPA_BCR_ATTR                                                                                                0x3
#define HWIO_IPA_BCR_IN          \
        in_dword_masked(HWIO_IPA_BCR_ADDR, HWIO_IPA_BCR_RMSK)
#define HWIO_IPA_BCR_INM(m)      \
        in_dword_masked(HWIO_IPA_BCR_ADDR, m)
#define HWIO_IPA_BCR_OUT(v)      \
        out_dword(HWIO_IPA_BCR_ADDR,v)
#define HWIO_IPA_BCR_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_BCR_ADDR,m,v,HWIO_IPA_BCR_IN)
#define HWIO_IPA_BCR_BCR_ROUTER_PREFETCH_EN_BMSK                                                                       0x200
#define HWIO_IPA_BCR_BCR_ROUTER_PREFETCH_EN_SHFT                                                                         0x9
#define HWIO_IPA_BCR_BCR_FILTER_PREFETCH_EN_BMSK                                                                       0x100
#define HWIO_IPA_BCR_BCR_FILTER_PREFETCH_EN_SHFT                                                                         0x8
#define HWIO_IPA_BCR_BCR_NOTIF_PRIORITY_OVER_ZLT_BMSK                                                                   0x80
#define HWIO_IPA_BCR_BCR_NOTIF_PRIORITY_OVER_ZLT_SHFT                                                                    0x7
#define HWIO_IPA_BCR_BCR_ENABLE_FILTER_DATA_CACHE_BMSK                                                                  0x40
#define HWIO_IPA_BCR_BCR_ENABLE_FILTER_DATA_CACHE_SHFT                                                                   0x6
#define HWIO_IPA_BCR_BCR_DUAL_TX_BMSK                                                                                   0x20
#define HWIO_IPA_BCR_BCR_DUAL_TX_SHFT                                                                                    0x5
#define HWIO_IPA_BCR_BCR_TX_SUSPEND_IRQ_ONLY_ASSERT_ONCE_PER_PKT_BMSK                                                    0x4
#define HWIO_IPA_BCR_BCR_TX_SUSPEND_IRQ_ONLY_ASSERT_ONCE_PER_PKT_SHFT                                                    0x2

#define HWIO_IPA_MVS_ADDR                                                                                         (IPA_CFG_REG_BASE      + 0x000001d4)
#define HWIO_IPA_MVS_PHYS                                                                                         (IPA_CFG_REG_BASE_PHYS + 0x000001d4)
#define HWIO_IPA_MVS_OFFS                                                                                         (IPA_CFG_REG_BASE_OFFS + 0x000001d4)
#define HWIO_IPA_MVS_RMSK                                                                                                0x1
#define HWIO_IPA_MVS_ATTR                                                                                                0x3
#define HWIO_IPA_MVS_IN          \
        in_dword_masked(HWIO_IPA_MVS_ADDR, HWIO_IPA_MVS_RMSK)
#define HWIO_IPA_MVS_INM(m)      \
        in_dword_masked(HWIO_IPA_MVS_ADDR, m)
#define HWIO_IPA_MVS_OUT(v)      \
        out_dword(HWIO_IPA_MVS_ADDR,v)
#define HWIO_IPA_MVS_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_MVS_ADDR,m,v,HWIO_IPA_MVS_IN)
#define HWIO_IPA_MVS_IPA_GCC_COLLAPSE_EN_BMSK                                                                            0x1
#define HWIO_IPA_MVS_IPA_GCC_COLLAPSE_EN_SHFT                                                                            0x0

#define HWIO_IPA_FRAG_VALUES_ADDR                                                                                 (IPA_CFG_REG_BASE      + 0x000001d8)
#define HWIO_IPA_FRAG_VALUES_PHYS                                                                                 (IPA_CFG_REG_BASE_PHYS + 0x000001d8)
#define HWIO_IPA_FRAG_VALUES_OFFS                                                                                 (IPA_CFG_REG_BASE_OFFS + 0x000001d8)
#define HWIO_IPA_FRAG_VALUES_RMSK                                                                                  0xf00ffff
#define HWIO_IPA_FRAG_VALUES_ATTR                                                                                        0x3
#define HWIO_IPA_FRAG_VALUES_IN          \
        in_dword_masked(HWIO_IPA_FRAG_VALUES_ADDR, HWIO_IPA_FRAG_VALUES_RMSK)
#define HWIO_IPA_FRAG_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_FRAG_VALUES_ADDR, m)
#define HWIO_IPA_FRAG_VALUES_OUT(v)      \
        out_dword(HWIO_IPA_FRAG_VALUES_ADDR,v)
#define HWIO_IPA_FRAG_VALUES_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_FRAG_VALUES_ADDR,m,v,HWIO_IPA_FRAG_VALUES_IN)
#define HWIO_IPA_FRAG_VALUES_IPA_FRAG_FAIRNESS_CNT_BMSK                                                            0xf000000
#define HWIO_IPA_FRAG_VALUES_IPA_FRAG_FAIRNESS_CNT_SHFT                                                                 0x18
#define HWIO_IPA_FRAG_VALUES_IPA_FRAG_RAM_LAST_ADDR_BMSK                                                              0xffff
#define HWIO_IPA_FRAG_VALUES_IPA_FRAG_RAM_LAST_ADDR_SHFT                                                                 0x0

#define HWIO_IPA_BAM_ACTIVATED_PORTS_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x000001dc)
#define HWIO_IPA_BAM_ACTIVATED_PORTS_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x000001dc)
#define HWIO_IPA_BAM_ACTIVATED_PORTS_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x000001dc)
#define HWIO_IPA_BAM_ACTIVATED_PORTS_RMSK                                                                            0x1ffff
#define HWIO_IPA_BAM_ACTIVATED_PORTS_ATTR                                                                                0x1
#define HWIO_IPA_BAM_ACTIVATED_PORTS_IN          \
        in_dword_masked(HWIO_IPA_BAM_ACTIVATED_PORTS_ADDR, HWIO_IPA_BAM_ACTIVATED_PORTS_RMSK)
#define HWIO_IPA_BAM_ACTIVATED_PORTS_INM(m)      \
        in_dword_masked(HWIO_IPA_BAM_ACTIVATED_PORTS_ADDR, m)
#define HWIO_IPA_BAM_ACTIVATED_PORTS_ENDPOINTS_BMSK                                                                  0x1ffff
#define HWIO_IPA_BAM_ACTIVATED_PORTS_ENDPOINTS_SHFT                                                                      0x0

#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ADDR                                                                     (IPA_CFG_REG_BASE      + 0x000001e0)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_PHYS                                                                     (IPA_CFG_REG_BASE_PHYS + 0x000001e0)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_OFFS                                                                     (IPA_CFG_REG_BASE_OFFS + 0x000001e0)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_RMSK                                                                     0xffffffff
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ATTR                                                                            0x3
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_IN          \
        in_dword_masked(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ADDR, HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_RMSK)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_INM(m)      \
        in_dword_masked(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ADDR, m)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_OUT(v)      \
        out_dword(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ADDR,v)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ADDR,m,v,HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_IN)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ADDR_BMSK                                                                0xfffffff8
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ADDR_SHFT                                                                       0x3
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ZERO_BMSK                                                                       0x7
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_ZERO_SHFT                                                                       0x0

#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ADDR                                                                 (IPA_CFG_REG_BASE      + 0x000001e4)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_PHYS                                                                 (IPA_CFG_REG_BASE_PHYS + 0x000001e4)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_OFFS                                                                 (IPA_CFG_REG_BASE_OFFS + 0x000001e4)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_RMSK                                                                 0xffffffff
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ATTR                                                                        0x3
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_IN          \
        in_dword_masked(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ADDR, HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_RMSK)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_INM(m)      \
        in_dword_masked(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ADDR, m)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_OUT(v)      \
        out_dword(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ADDR,v)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ADDR,m,v,HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_IN)
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ADDR_BMSK                                                            0xffffffff
#define HWIO_IPA_SYS_PKT_PROC_CNTXT_BASE_MSB_ADDR_SHFT                                                                   0x0

#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ADDR                                                                   (IPA_CFG_REG_BASE      + 0x000001e8)
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_PHYS                                                                   (IPA_CFG_REG_BASE_PHYS + 0x000001e8)
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_OFFS                                                                   (IPA_CFG_REG_BASE_OFFS + 0x000001e8)
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_RMSK                                                                      0x1ffff
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ATTR                                                                          0x3
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_IN          \
        in_dword_masked(HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ADDR, HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_RMSK)
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_INM(m)      \
        in_dword_masked(HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ADDR, m)
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_OUT(v)      \
        out_dword(HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ADDR,v)
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ADDR,m,v,HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_IN)
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ADDR_BMSK                                                                 0x1fff8
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ADDR_SHFT                                                                     0x3
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ZERO_BMSK                                                                     0x7
#define HWIO_IPA_LOCAL_PKT_PROC_CNTXT_BASE_ZERO_SHFT                                                                     0x0

#define HWIO_IPA_AGGR_FORCE_CLOSE_ADDR                                                                            (IPA_CFG_REG_BASE      + 0x000001ec)
#define HWIO_IPA_AGGR_FORCE_CLOSE_PHYS                                                                            (IPA_CFG_REG_BASE_PHYS + 0x000001ec)
#define HWIO_IPA_AGGR_FORCE_CLOSE_OFFS                                                                            (IPA_CFG_REG_BASE_OFFS + 0x000001ec)
#define HWIO_IPA_AGGR_FORCE_CLOSE_RMSK                                                                               0x1ffff
#define HWIO_IPA_AGGR_FORCE_CLOSE_ATTR                                                                                   0x2
#define HWIO_IPA_AGGR_FORCE_CLOSE_OUT(v)      \
        out_dword(HWIO_IPA_AGGR_FORCE_CLOSE_ADDR,v)
#define HWIO_IPA_AGGR_FORCE_CLOSE_AGGR_FORCE_CLOSE_PIPE_BITMAP_BMSK                                                  0x1ffff
#define HWIO_IPA_AGGR_FORCE_CLOSE_AGGR_FORCE_CLOSE_PIPE_BITMAP_SHFT                                                      0x0

#define HWIO_IPA_COUNTER_CFG_ADDR                                                                                 (IPA_CFG_REG_BASE      + 0x000001f0)
#define HWIO_IPA_COUNTER_CFG_PHYS                                                                                 (IPA_CFG_REG_BASE_PHYS + 0x000001f0)
#define HWIO_IPA_COUNTER_CFG_OFFS                                                                                 (IPA_CFG_REG_BASE_OFFS + 0x000001f0)
#define HWIO_IPA_COUNTER_CFG_RMSK                                                                                      0x1f0
#define HWIO_IPA_COUNTER_CFG_ATTR                                                                                        0x3
#define HWIO_IPA_COUNTER_CFG_IN          \
        in_dword_masked(HWIO_IPA_COUNTER_CFG_ADDR, HWIO_IPA_COUNTER_CFG_RMSK)
#define HWIO_IPA_COUNTER_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_COUNTER_CFG_ADDR, m)
#define HWIO_IPA_COUNTER_CFG_OUT(v)      \
        out_dword(HWIO_IPA_COUNTER_CFG_ADDR,v)
#define HWIO_IPA_COUNTER_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_COUNTER_CFG_ADDR,m,v,HWIO_IPA_COUNTER_CFG_IN)
#define HWIO_IPA_COUNTER_CFG_AGGR_GRANULARITY_BMSK                                                                     0x1f0
#define HWIO_IPA_COUNTER_CFG_AGGR_GRANULARITY_SHFT                                                                       0x4

#define HWIO_IPA_SCND_FRAG_VALUES_ADDR                                                                            (IPA_CFG_REG_BASE      + 0x000001f4)
#define HWIO_IPA_SCND_FRAG_VALUES_PHYS                                                                            (IPA_CFG_REG_BASE_PHYS + 0x000001f4)
#define HWIO_IPA_SCND_FRAG_VALUES_OFFS                                                                            (IPA_CFG_REG_BASE_OFFS + 0x000001f4)
#define HWIO_IPA_SCND_FRAG_VALUES_RMSK                                                                             0xf00ffff
#define HWIO_IPA_SCND_FRAG_VALUES_ATTR                                                                                   0x3
#define HWIO_IPA_SCND_FRAG_VALUES_IN          \
        in_dword_masked(HWIO_IPA_SCND_FRAG_VALUES_ADDR, HWIO_IPA_SCND_FRAG_VALUES_RMSK)
#define HWIO_IPA_SCND_FRAG_VALUES_INM(m)      \
        in_dword_masked(HWIO_IPA_SCND_FRAG_VALUES_ADDR, m)
#define HWIO_IPA_SCND_FRAG_VALUES_OUT(v)      \
        out_dword(HWIO_IPA_SCND_FRAG_VALUES_ADDR,v)
#define HWIO_IPA_SCND_FRAG_VALUES_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SCND_FRAG_VALUES_ADDR,m,v,HWIO_IPA_SCND_FRAG_VALUES_IN)
#define HWIO_IPA_SCND_FRAG_VALUES_IPA_SCND_FRAG_FAIRNESS_CNT_BMSK                                                  0xf000000
#define HWIO_IPA_SCND_FRAG_VALUES_IPA_SCND_FRAG_FAIRNESS_CNT_SHFT                                                       0x18
#define HWIO_IPA_SCND_FRAG_VALUES_IPA_SCND_FRAG_RAM_LAST_ADDR_BMSK                                                    0xffff
#define HWIO_IPA_SCND_FRAG_VALUES_IPA_SCND_FRAG_RAM_LAST_ADDR_SHFT                                                       0x0

#define HWIO_IPA_HOL_BLOCK_TIMER_START_ADDR                                                                       (IPA_CFG_REG_BASE      + 0x000001f8)
#define HWIO_IPA_HOL_BLOCK_TIMER_START_PHYS                                                                       (IPA_CFG_REG_BASE_PHYS + 0x000001f8)
#define HWIO_IPA_HOL_BLOCK_TIMER_START_OFFS                                                                       (IPA_CFG_REG_BASE_OFFS + 0x000001f8)
#define HWIO_IPA_HOL_BLOCK_TIMER_START_RMSK                                                                       0xffffffff
#define HWIO_IPA_HOL_BLOCK_TIMER_START_ATTR                                                                              0x3
#define HWIO_IPA_HOL_BLOCK_TIMER_START_IN          \
        in_dword_masked(HWIO_IPA_HOL_BLOCK_TIMER_START_ADDR, HWIO_IPA_HOL_BLOCK_TIMER_START_RMSK)
#define HWIO_IPA_HOL_BLOCK_TIMER_START_INM(m)      \
        in_dword_masked(HWIO_IPA_HOL_BLOCK_TIMER_START_ADDR, m)
#define HWIO_IPA_HOL_BLOCK_TIMER_START_OUT(v)      \
        out_dword(HWIO_IPA_HOL_BLOCK_TIMER_START_ADDR,v)
#define HWIO_IPA_HOL_BLOCK_TIMER_START_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HOL_BLOCK_TIMER_START_ADDR,m,v,HWIO_IPA_HOL_BLOCK_TIMER_START_IN)
#define HWIO_IPA_HOL_BLOCK_TIMER_START_TIMER_VALUE_BMSK                                                           0xffffffff
#define HWIO_IPA_HOL_BLOCK_TIMER_START_TIMER_VALUE_SHFT                                                                  0x0

#define HWIO_IPA_TX_CFG_ADDR                                                                                      (IPA_CFG_REG_BASE      + 0x000001fc)
#define HWIO_IPA_TX_CFG_PHYS                                                                                      (IPA_CFG_REG_BASE_PHYS + 0x000001fc)
#define HWIO_IPA_TX_CFG_OFFS                                                                                      (IPA_CFG_REG_BASE_OFFS + 0x000001fc)
#define HWIO_IPA_TX_CFG_RMSK                                                                                         0x1fffc
#define HWIO_IPA_TX_CFG_ATTR                                                                                             0x3
#define HWIO_IPA_TX_CFG_IN          \
        in_dword_masked(HWIO_IPA_TX_CFG_ADDR, HWIO_IPA_TX_CFG_RMSK)
#define HWIO_IPA_TX_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_TX_CFG_ADDR, m)
#define HWIO_IPA_TX_CFG_OUT(v)      \
        out_dword(HWIO_IPA_TX_CFG_ADDR,v)
#define HWIO_IPA_TX_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_TX_CFG_ADDR,m,v,HWIO_IPA_TX_CFG_IN)
#define HWIO_IPA_TX_CFG_PREFETCH_ALMOST_EMPTY_SIZE_TX1_BMSK                                                          0x1e000
#define HWIO_IPA_TX_CFG_PREFETCH_ALMOST_EMPTY_SIZE_TX1_SHFT                                                              0xd
#define HWIO_IPA_TX_CFG_PA_MASK_EN_BMSK                                                                               0x1000
#define HWIO_IPA_TX_CFG_PA_MASK_EN_SHFT                                                                                  0xc
#define HWIO_IPA_TX_CFG_DMAW_MAX_BEATS_256_DIS_BMSK                                                                    0x800
#define HWIO_IPA_TX_CFG_DMAW_MAX_BEATS_256_DIS_SHFT                                                                      0xb
#define HWIO_IPA_TX_CFG_DMAW_SCND_OUTSD_PRED_EN_BMSK                                                                   0x400
#define HWIO_IPA_TX_CFG_DMAW_SCND_OUTSD_PRED_EN_SHFT                                                                     0xa
#define HWIO_IPA_TX_CFG_DMAW_SCND_OUTSD_PRED_THRESHOLD_BMSK                                                            0x3c0
#define HWIO_IPA_TX_CFG_DMAW_SCND_OUTSD_PRED_THRESHOLD_SHFT                                                              0x6
#define HWIO_IPA_TX_CFG_PREFETCH_ALMOST_EMPTY_SIZE_TX0_BMSK                                                             0x3c
#define HWIO_IPA_TX_CFG_PREFETCH_ALMOST_EMPTY_SIZE_TX0_SHFT                                                              0x2

#define HWIO_IPA_RAM_INTLV_CFG_ADDR                                                                               (IPA_CFG_REG_BASE      + 0x0000020c)
#define HWIO_IPA_RAM_INTLV_CFG_PHYS                                                                               (IPA_CFG_REG_BASE_PHYS + 0x0000020c)
#define HWIO_IPA_RAM_INTLV_CFG_OFFS                                                                               (IPA_CFG_REG_BASE_OFFS + 0x0000020c)
#define HWIO_IPA_RAM_INTLV_CFG_RMSK                                                                                    0x3ff
#define HWIO_IPA_RAM_INTLV_CFG_ATTR                                                                                      0x3
#define HWIO_IPA_RAM_INTLV_CFG_IN          \
        in_dword_masked(HWIO_IPA_RAM_INTLV_CFG_ADDR, HWIO_IPA_RAM_INTLV_CFG_RMSK)
#define HWIO_IPA_RAM_INTLV_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_RAM_INTLV_CFG_ADDR, m)
#define HWIO_IPA_RAM_INTLV_CFG_OUT(v)      \
        out_dword(HWIO_IPA_RAM_INTLV_CFG_ADDR,v)
#define HWIO_IPA_RAM_INTLV_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RAM_INTLV_CFG_ADDR,m,v,HWIO_IPA_RAM_INTLV_CFG_IN)
#define HWIO_IPA_RAM_INTLV_CFG_IPA_RAM_INTLV_CFG_BMSK                                                                  0x3ff
#define HWIO_IPA_RAM_INTLV_CFG_IPA_RAM_INTLV_CFG_SHFT                                                                    0x0

#define HWIO_IPA_FLAVOR_0_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x00000210)
#define HWIO_IPA_FLAVOR_0_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x00000210)
#define HWIO_IPA_FLAVOR_0_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x00000210)
#define HWIO_IPA_FLAVOR_0_RMSK                                                                                     0xf1f1f1f
#define HWIO_IPA_FLAVOR_0_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_0_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_0_ADDR, HWIO_IPA_FLAVOR_0_RMSK)
#define HWIO_IPA_FLAVOR_0_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_0_ADDR, m)
#define HWIO_IPA_FLAVOR_0_IPA_PROD_LOWEST_BMSK                                                                     0xf000000
#define HWIO_IPA_FLAVOR_0_IPA_PROD_LOWEST_SHFT                                                                          0x18
#define HWIO_IPA_FLAVOR_0_IPA_PROD_PIPES_BMSK                                                                       0x1f0000
#define HWIO_IPA_FLAVOR_0_IPA_PROD_PIPES_SHFT                                                                           0x10
#define HWIO_IPA_FLAVOR_0_IPA_CONS_PIPES_BMSK                                                                         0x1f00
#define HWIO_IPA_FLAVOR_0_IPA_CONS_PIPES_SHFT                                                                            0x8
#define HWIO_IPA_FLAVOR_0_IPA_PIPES_BMSK                                                                                0x1f
#define HWIO_IPA_FLAVOR_0_IPA_PIPES_SHFT                                                                                 0x0

#define HWIO_IPA_FLAVOR_1_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x00000214)
#define HWIO_IPA_FLAVOR_1_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x00000214)
#define HWIO_IPA_FLAVOR_1_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x00000214)
#define HWIO_IPA_FLAVOR_1_RMSK                                                                                     0xfffdf3f
#define HWIO_IPA_FLAVOR_1_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_1_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_1_ADDR, HWIO_IPA_FLAVOR_1_RMSK)
#define HWIO_IPA_FLAVOR_1_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_1_ADDR, m)
#define HWIO_IPA_FLAVOR_1_PCIE_PATH_EN_BMSK                                                                        0x8000000
#define HWIO_IPA_FLAVOR_1_PCIE_PATH_EN_SHFT                                                                             0x1b
#define HWIO_IPA_FLAVOR_1_GSI_SLAVEWAY_EN_BMSK                                                                     0x4000000
#define HWIO_IPA_FLAVOR_1_GSI_SLAVEWAY_EN_SHFT                                                                          0x1a
#define HWIO_IPA_FLAVOR_1_RX_UC_HANDLER_EN_BMSK                                                                    0x2000000
#define HWIO_IPA_FLAVOR_1_RX_UC_HANDLER_EN_SHFT                                                                         0x19
#define HWIO_IPA_FLAVOR_1_RX_THRESHOLD_BASED_DMA_EN_BMSK                                                           0x1000000
#define HWIO_IPA_FLAVOR_1_RX_THRESHOLD_BASED_DMA_EN_SHFT                                                                0x18
#define HWIO_IPA_FLAVOR_1_DUAL_TX_EN_BMSK                                                                           0x800000
#define HWIO_IPA_FLAVOR_1_DUAL_TX_EN_SHFT                                                                               0x17
#define HWIO_IPA_FLAVOR_1_QMB1_EN_BMSK                                                                              0x400000
#define HWIO_IPA_FLAVOR_1_QMB1_EN_SHFT                                                                                  0x16
#define HWIO_IPA_FLAVOR_1_QMB1_SLAVEWAY_EN_BMSK                                                                     0x200000
#define HWIO_IPA_FLAVOR_1_QMB1_SLAVEWAY_EN_SHFT                                                                         0x15
#define HWIO_IPA_FLAVOR_1_QMB0_SLAVEWAY_EN_BMSK                                                                     0x100000
#define HWIO_IPA_FLAVOR_1_QMB0_SLAVEWAY_EN_SHFT                                                                         0x14
#define HWIO_IPA_FLAVOR_1_DPL_EN_BMSK                                                                                0x80000
#define HWIO_IPA_FLAVOR_1_DPL_EN_SHFT                                                                                   0x13
#define HWIO_IPA_FLAVOR_1_CPR_EN_BMSK                                                                                0x40000
#define HWIO_IPA_FLAVOR_1_CPR_EN_SHFT                                                                                   0x12
#define HWIO_IPA_FLAVOR_1_M3_EN_BMSK                                                                                 0x20000
#define HWIO_IPA_FLAVOR_1_M3_EN_SHFT                                                                                    0x11
#define HWIO_IPA_FLAVOR_1_VMIDMT_EN_BMSK                                                                             0x10000
#define HWIO_IPA_FLAVOR_1_VMIDMT_EN_SHFT                                                                                0x10
#define HWIO_IPA_FLAVOR_1_NAT_ACL_EN_BMSK                                                                             0x8000
#define HWIO_IPA_FLAVOR_1_NAT_ACL_EN_SHFT                                                                                0xf
#define HWIO_IPA_FLAVOR_1_FILTER_ROUTER_HASH_GEN_BMSK                                                                 0x4000
#define HWIO_IPA_FLAVOR_1_FILTER_ROUTER_HASH_GEN_SHFT                                                                    0xe
#define HWIO_IPA_FLAVOR_1_H_DCPH_EN_BMSK                                                                              0x1000
#define HWIO_IPA_FLAVOR_1_H_DCPH_EN_SHFT                                                                                 0xc
#define HWIO_IPA_FLAVOR_1_D_DCPH_EN_BMSK                                                                               0x800
#define HWIO_IPA_FLAVOR_1_D_DCPH_EN_SHFT                                                                                 0xb
#define HWIO_IPA_FLAVOR_1_D_DCPH_2_EN_BMSK                                                                             0x400
#define HWIO_IPA_FLAVOR_1_D_DCPH_2_EN_SHFT                                                                               0xa
#define HWIO_IPA_FLAVOR_1_UCP_EN_BMSK                                                                                  0x200
#define HWIO_IPA_FLAVOR_1_UCP_EN_SHFT                                                                                    0x9
#define HWIO_IPA_FLAVOR_1_MBIM_DEAGG_EN_BMSK                                                                           0x100
#define HWIO_IPA_FLAVOR_1_MBIM_DEAGG_EN_SHFT                                                                             0x8
#define HWIO_IPA_FLAVOR_1_CTX_N_BMSK                                                                                    0x3f
#define HWIO_IPA_FLAVOR_1_CTX_N_SHFT                                                                                     0x0

#define HWIO_IPA_FLAVOR_2_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x00000218)
#define HWIO_IPA_FLAVOR_2_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x00000218)
#define HWIO_IPA_FLAVOR_2_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x00000218)
#define HWIO_IPA_FLAVOR_2_RMSK                                                                                    0x3f3f3f3f
#define HWIO_IPA_FLAVOR_2_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_2_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_2_ADDR, HWIO_IPA_FLAVOR_2_RMSK)
#define HWIO_IPA_FLAVOR_2_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_2_ADDR, m)
#define HWIO_IPA_FLAVOR_2_QMB1_OUTST_RD_BMSK                                                                      0x3f000000
#define HWIO_IPA_FLAVOR_2_QMB1_OUTST_RD_SHFT                                                                            0x18
#define HWIO_IPA_FLAVOR_2_QMB1_OUTST_WR_BMSK                                                                        0x3f0000
#define HWIO_IPA_FLAVOR_2_QMB1_OUTST_WR_SHFT                                                                            0x10
#define HWIO_IPA_FLAVOR_2_QMB0_OUTST_RD_BMSK                                                                          0x3f00
#define HWIO_IPA_FLAVOR_2_QMB0_OUTST_RD_SHFT                                                                             0x8
#define HWIO_IPA_FLAVOR_2_QMB0_OUTST_WR_BMSK                                                                            0x3f
#define HWIO_IPA_FLAVOR_2_QMB0_OUTST_WR_SHFT                                                                             0x0

#define HWIO_IPA_FLAVOR_3_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x0000021c)
#define HWIO_IPA_FLAVOR_3_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x0000021c)
#define HWIO_IPA_FLAVOR_3_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x0000021c)
#define HWIO_IPA_FLAVOR_3_RMSK                                                                                        0xffff
#define HWIO_IPA_FLAVOR_3_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_3_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_3_ADDR, HWIO_IPA_FLAVOR_3_RMSK)
#define HWIO_IPA_FLAVOR_3_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_3_ADDR, m)
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_DST_NUM_DCMP_BMSK                                                                  0xf000
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_DST_NUM_DCMP_SHFT                                                                     0xc
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_DST_NUM_WOUT_DCMP_BMSK                                                              0xf00
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_DST_NUM_WOUT_DCMP_SHFT                                                                0x8
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_SRC_NUM_UC_BMSK                                                                      0xf0
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_SRC_NUM_UC_SHFT                                                                       0x4
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_SRC_NUM_WOUT_UC_BMSK                                                                  0xf
#define HWIO_IPA_FLAVOR_3_RSRC_GRP_SRC_NUM_WOUT_UC_SHFT                                                                  0x0

#define HWIO_IPA_FLAVOR_4_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x00000220)
#define HWIO_IPA_FLAVOR_4_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x00000220)
#define HWIO_IPA_FLAVOR_4_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x00000220)
#define HWIO_IPA_FLAVOR_4_RMSK                                                                                    0x30ff1f1f
#define HWIO_IPA_FLAVOR_4_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_4_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_4_ADDR, HWIO_IPA_FLAVOR_4_RMSK)
#define HWIO_IPA_FLAVOR_4_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_4_ADDR, m)
#define HWIO_IPA_FLAVOR_4_FRAG_TABLES_NUM_BMSK                                                                    0x30000000
#define HWIO_IPA_FLAVOR_4_FRAG_TABLES_NUM_SHFT                                                                          0x1c
#define HWIO_IPA_FLAVOR_4_MBIM_AGG_PIPES_BMSK                                                                       0xf00000
#define HWIO_IPA_FLAVOR_4_MBIM_AGG_PIPES_SHFT                                                                           0x14
#define HWIO_IPA_FLAVOR_4_DCPH_INIT_CTX_NUM_BMSK                                                                     0xf0000
#define HWIO_IPA_FLAVOR_4_DCPH_INIT_CTX_NUM_SHFT                                                                        0x10
#define HWIO_IPA_FLAVOR_4_GENERIC_DEAGG_PIPES_BMSK                                                                    0x1f00
#define HWIO_IPA_FLAVOR_4_GENERIC_DEAGG_PIPES_SHFT                                                                       0x8
#define HWIO_IPA_FLAVOR_4_GENERIC_AGG_PIPES_BMSK                                                                        0x1f
#define HWIO_IPA_FLAVOR_4_GENERIC_AGG_PIPES_SHFT                                                                         0x0

#define HWIO_IPA_FLAVOR_5_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x00000224)
#define HWIO_IPA_FLAVOR_5_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x00000224)
#define HWIO_IPA_FLAVOR_5_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x00000224)
#define HWIO_IPA_FLAVOR_5_RMSK                                                                                    0x3fff3f3f
#define HWIO_IPA_FLAVOR_5_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_5_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_5_ADDR, HWIO_IPA_FLAVOR_5_RMSK)
#define HWIO_IPA_FLAVOR_5_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_5_ADDR, m)
#define HWIO_IPA_FLAVOR_5_RX_HPS_CMDQ_Q_DEPTH_BMSK                                                                0x3f000000
#define HWIO_IPA_FLAVOR_5_RX_HPS_CMDQ_Q_DEPTH_SHFT                                                                      0x18
#define HWIO_IPA_FLAVOR_5_GSI_NUM_EES_BMSK                                                                          0xf00000
#define HWIO_IPA_FLAVOR_5_GSI_NUM_EES_SHFT                                                                              0x14
#define HWIO_IPA_FLAVOR_5_IPA_NUM_EES_BMSK                                                                           0xf0000
#define HWIO_IPA_FLAVOR_5_IPA_NUM_EES_SHFT                                                                              0x10
#define HWIO_IPA_FLAVOR_5_PRODUCER_ACK_MNGR_DB_DEPTH_BMSK                                                             0x3f00
#define HWIO_IPA_FLAVOR_5_PRODUCER_ACK_MNGR_DB_DEPTH_SHFT                                                                0x8
#define HWIO_IPA_FLAVOR_5_CONSUMER_ACK_MNGR_DB_DEPTH_BMSK                                                               0x3f
#define HWIO_IPA_FLAVOR_5_CONSUMER_ACK_MNGR_DB_DEPTH_SHFT                                                                0x0

#define HWIO_IPA_FLAVOR_6_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x00000228)
#define HWIO_IPA_FLAVOR_6_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x00000228)
#define HWIO_IPA_FLAVOR_6_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x00000228)
#define HWIO_IPA_FLAVOR_6_RMSK                                                                                    0x3fff3fff
#define HWIO_IPA_FLAVOR_6_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_6_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_6_ADDR, HWIO_IPA_FLAVOR_6_RMSK)
#define HWIO_IPA_FLAVOR_6_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_6_ADDR, m)
#define HWIO_IPA_FLAVOR_6_DATA_SECTORS_BMSK                                                                       0x3f000000
#define HWIO_IPA_FLAVOR_6_DATA_SECTORS_SHFT                                                                             0x18
#define HWIO_IPA_FLAVOR_6_DATA_DESCRIPTOR_BUFFERS_BMSK                                                              0xff0000
#define HWIO_IPA_FLAVOR_6_DATA_DESCRIPTOR_BUFFERS_SHFT                                                                  0x10
#define HWIO_IPA_FLAVOR_6_DATA_DESCRIPTOR_LISTS_BMSK                                                                  0x3f00
#define HWIO_IPA_FLAVOR_6_DATA_DESCRIPTOR_LISTS_SHFT                                                                     0x8
#define HWIO_IPA_FLAVOR_6_DPS_DMAR_NUM_BMSK                                                                             0xf0
#define HWIO_IPA_FLAVOR_6_DPS_DMAR_NUM_SHFT                                                                              0x4
#define HWIO_IPA_FLAVOR_6_HPS_DMAR_NUM_BMSK                                                                              0xf
#define HWIO_IPA_FLAVOR_6_HPS_DMAR_NUM_SHFT                                                                              0x0

#define HWIO_IPA_FLAVOR_7_ADDR                                                                                    (IPA_CFG_REG_BASE      + 0x0000022c)
#define HWIO_IPA_FLAVOR_7_PHYS                                                                                    (IPA_CFG_REG_BASE_PHYS + 0x0000022c)
#define HWIO_IPA_FLAVOR_7_OFFS                                                                                    (IPA_CFG_REG_BASE_OFFS + 0x0000022c)
#define HWIO_IPA_FLAVOR_7_RMSK                                                                                     0x3ff03ff
#define HWIO_IPA_FLAVOR_7_ATTR                                                                                           0x1
#define HWIO_IPA_FLAVOR_7_IN          \
        in_dword_masked(HWIO_IPA_FLAVOR_7_ADDR, HWIO_IPA_FLAVOR_7_RMSK)
#define HWIO_IPA_FLAVOR_7_INM(m)      \
        in_dword_masked(HWIO_IPA_FLAVOR_7_ADDR, m)
#define HWIO_IPA_FLAVOR_7_AOS_ENTRY_NUM_BMSK                                                                       0x3ff0000
#define HWIO_IPA_FLAVOR_7_AOS_ENTRY_NUM_SHFT                                                                            0x10
#define HWIO_IPA_FLAVOR_7_TLV_ENTRY_NUM_BMSK                                                                           0x3ff
#define HWIO_IPA_FLAVOR_7_TLV_ENTRY_NUM_SHFT                                                                             0x0

#define HWIO_IPA_IDLE_INDICATION_CFG_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000240)
#define HWIO_IPA_IDLE_INDICATION_CFG_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000240)
#define HWIO_IPA_IDLE_INDICATION_CFG_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000240)
#define HWIO_IPA_IDLE_INDICATION_CFG_RMSK                                                                            0x1ffff
#define HWIO_IPA_IDLE_INDICATION_CFG_ATTR                                                                                0x3
#define HWIO_IPA_IDLE_INDICATION_CFG_IN          \
        in_dword_masked(HWIO_IPA_IDLE_INDICATION_CFG_ADDR, HWIO_IPA_IDLE_INDICATION_CFG_RMSK)
#define HWIO_IPA_IDLE_INDICATION_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_IDLE_INDICATION_CFG_ADDR, m)
#define HWIO_IPA_IDLE_INDICATION_CFG_OUT(v)      \
        out_dword(HWIO_IPA_IDLE_INDICATION_CFG_ADDR,v)
#define HWIO_IPA_IDLE_INDICATION_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_IDLE_INDICATION_CFG_ADDR,m,v,HWIO_IPA_IDLE_INDICATION_CFG_IN)
#define HWIO_IPA_IDLE_INDICATION_CFG_CONST_NON_IDLE_ENABLE_BMSK                                                      0x10000
#define HWIO_IPA_IDLE_INDICATION_CFG_CONST_NON_IDLE_ENABLE_SHFT                                                         0x10
#define HWIO_IPA_IDLE_INDICATION_CFG_ENTER_IDLE_DEBOUNCE_THRESH_BMSK                                                  0xffff
#define HWIO_IPA_IDLE_INDICATION_CFG_ENTER_IDLE_DEBOUNCE_THRESH_SHFT                                                     0x0

#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_ADDR                                                                   (IPA_CFG_REG_BASE      + 0x00000334)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_PHYS                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000334)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_OFFS                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000334)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_RMSK                                                                         0xff
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_ATTR                                                                          0x3
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_IN          \
        in_dword_masked(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_ADDR, HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_RMSK)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_ADDR, m)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_OUT(v)      \
        out_dword(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_ADDR,v)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_ADDR,m,v,HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_IN)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_BMSK                                           0xff
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_IPA_SRC_RSRC_AMOUNT_REDUCE_EN_SHFT                                            0x0

#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR                                                             (IPA_CFG_REG_BASE      + 0x00000338)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_PHYS                                                             (IPA_CFG_REG_BASE_PHYS + 0x00000338)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_OFFS                                                             (IPA_CFG_REG_BASE_OFFS + 0x00000338)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_RMSK                                                             0x3f3f3f3f
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_ATTR                                                                    0x3
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IN          \
        in_dword_masked(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR, HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_RMSK)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_INM(m)      \
        in_dword_masked(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR, m)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_OUT(v)      \
        out_dword(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR,v)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR,m,v,HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IN)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_3_BMSK                0x3f000000
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_3_SHFT                      0x18
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_2_BMSK                  0x3f0000
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_2_SHFT                      0x10
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_1_BMSK                    0x3f00
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_1_SHFT                       0x8
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_0_BMSK                      0x3f
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_0_SHFT                       0x0

#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_ADDR                                                             (IPA_CFG_REG_BASE      + 0x0000033c)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_PHYS                                                             (IPA_CFG_REG_BASE_PHYS + 0x0000033c)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_OFFS                                                             (IPA_CFG_REG_BASE_OFFS + 0x0000033c)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_RMSK                                                                   0x3f
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_ATTR                                                                    0x3
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_IN          \
        in_dword_masked(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_ADDR, HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_RMSK)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_INM(m)      \
        in_dword_masked(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_ADDR, m)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_OUT(v)      \
        out_dword(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_ADDR,v)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_ADDR,m,v,HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_IN)
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_4_BMSK                      0x3f
#define HWIO_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUES_1_IPA_SRC_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_4_SHFT                       0x0

#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_ADDR                                                                   (IPA_CFG_REG_BASE      + 0x00000340)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_PHYS                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000340)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_OFFS                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000340)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_RMSK                                                                          0xf
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_ATTR                                                                          0x3
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_IN          \
        in_dword_masked(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_ADDR, HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_RMSK)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_INM(m)      \
        in_dword_masked(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_ADDR, m)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_OUT(v)      \
        out_dword(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_ADDR,v)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_ADDR,m,v,HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_IN)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_IPA_DST_RSRC_AMOUNT_REDUCE_EN_BMSK                                            0xf
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_EN_IPA_DST_RSRC_AMOUNT_REDUCE_EN_SHFT                                            0x0

#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR                                                             (IPA_CFG_REG_BASE      + 0x00000344)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_PHYS                                                             (IPA_CFG_REG_BASE_PHYS + 0x00000344)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_OFFS                                                             (IPA_CFG_REG_BASE_OFFS + 0x00000344)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_RMSK                                                                 0x3f3f
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_ATTR                                                                    0x3
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_IN          \
        in_dword_masked(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR, HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_RMSK)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_INM(m)      \
        in_dword_masked(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR, m)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_OUT(v)      \
        out_dword(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR,v)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_ADDR,m,v,HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_IN)
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_DST_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_1_BMSK                    0x3f00
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_DST_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_1_SHFT                       0x8
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_DST_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_0_BMSK                      0x3f
#define HWIO_IPA_DST_RSRC_AMOUNT_REDUCE_VALUES_0_IPA_DST_RSRC_AMOUNT_REDUCE_VALUE_RSRC_TYPE_0_SHFT                       0x0

#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ADDR                                                            (IPA_CFG_REG_BASE      + 0x00000348)
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_PHYS                                                            (IPA_CFG_REG_BASE_PHYS + 0x00000348)
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_OFFS                                                            (IPA_CFG_REG_BASE_OFFS + 0x00000348)
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_RMSK                                                               0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ATTR                                                                   0x3
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_IN          \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ADDR, HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_RMSK)
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_INM(m)      \
        in_dword_masked(HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ADDR, m)
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_OUT(v)      \
        out_dword(HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ADDR,v)
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ADDR,m,v,HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_IN)
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ENDPOINTS_BMSK                                                     0x1ffff
#define HWIO_IPA_HPS_DPS_CMDQ_RED_IRQ_MASK_ENABLE_ENDPOINTS_SHFT                                                         0x0

#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n)                                                              (IPA_CFG_REG_BASE      + 0x00000400 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_PHYS(n)                                                              (IPA_CFG_REG_BASE_PHYS + 0x00000400 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_OFFS(n)                                                              (IPA_CFG_REG_BASE_OFFS + 0x00000400 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_RMSK                                                                 0x3f3f3f3f
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_MAXn                                                                          4
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_ATTR                                                                        0x3
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n), HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_RMSK)
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n), mask)
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n),val)
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n),mask,val,HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_INI(n))
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_1_MAX_LIMIT_BMSK                                        0x3f000000
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_1_MAX_LIMIT_SHFT                                              0x18
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_1_MIN_LIMIT_BMSK                                          0x3f0000
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_1_MIN_LIMIT_SHFT                                              0x10
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_0_MAX_LIMIT_BMSK                                            0x3f00
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_0_MAX_LIMIT_SHFT                                               0x8
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_0_MIN_LIMIT_BMSK                                              0x3f
#define HWIO_IPA_SRC_RSRC_GRP_01_RSRC_TYPE_n_SRC_RSRC_GRP_0_MIN_LIMIT_SHFT                                               0x0

#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n)                                                              (IPA_CFG_REG_BASE      + 0x00000404 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_PHYS(n)                                                              (IPA_CFG_REG_BASE_PHYS + 0x00000404 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_OFFS(n)                                                              (IPA_CFG_REG_BASE_OFFS + 0x00000404 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_RMSK                                                                 0x3f3f3f3f
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_MAXn                                                                          4
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_ATTR                                                                        0x3
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n), HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_RMSK)
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n), mask)
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n),val)
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n),mask,val,HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_INI(n))
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_3_MAX_LIMIT_BMSK                                        0x3f000000
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_3_MAX_LIMIT_SHFT                                              0x18
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_3_MIN_LIMIT_BMSK                                          0x3f0000
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_3_MIN_LIMIT_SHFT                                              0x10
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_2_MAX_LIMIT_BMSK                                            0x3f00
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_2_MAX_LIMIT_SHFT                                               0x8
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_2_MIN_LIMIT_BMSK                                              0x3f
#define HWIO_IPA_SRC_RSRC_GRP_23_RSRC_TYPE_n_SRC_RSRC_GRP_2_MIN_LIMIT_SHFT                                               0x0

#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ADDR(n)                                                        (IPA_CFG_REG_BASE      + 0x00000410 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_PHYS(n)                                                        (IPA_CFG_REG_BASE_PHYS + 0x00000410 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_OFFS(n)                                                        (IPA_CFG_REG_BASE_OFFS + 0x00000410 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_RMSK                                                           0x3f3f3f3f
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_MAXn                                                                    4
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ATTR                                                                  0x1
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ADDR(n), HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_RMSK)
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ADDR(n), mask)
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_3_CNT_BMSK                                        0x3f000000
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_3_CNT_SHFT                                              0x18
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_2_CNT_BMSK                                          0x3f0000
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_2_CNT_SHFT                                              0x10
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_1_CNT_BMSK                                            0x3f00
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_1_CNT_SHFT                                               0x8
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_0_CNT_BMSK                                              0x3f
#define HWIO_IPA_SRC_RSRC_GRP_0123_RSRC_TYPE_CNT_n_SRC_RSRC_GRP_0_CNT_SHFT                                               0x0

#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_ADDR(n)                                                                   (IPA_CFG_REG_BASE      + 0x00000418 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_PHYS(n)                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000418 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_OFFS(n)                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000418 + 0x20 * (n))
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_RMSK                                                                            0x3f
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_MAXn                                                                               4
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_ATTR                                                                             0x1
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_INI(n)        \
        in_dword_masked(HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_ADDR(n), HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_RMSK)
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_ADDR(n), mask)
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_SRC_RSRC_TYPE_AMOUNT_BMSK                                                       0x3f
#define HWIO_IPA_SRC_RSRC_TYPE_AMOUNT_n_SRC_RSRC_TYPE_AMOUNT_SHFT                                                        0x0

#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n)                                                              (IPA_CFG_REG_BASE      + 0x00000500 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_PHYS(n)                                                              (IPA_CFG_REG_BASE_PHYS + 0x00000500 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_OFFS(n)                                                              (IPA_CFG_REG_BASE_OFFS + 0x00000500 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_RMSK                                                                 0x3f3f3f3f
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_MAXn                                                                          1
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_ATTR                                                                        0x3
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n), HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_RMSK)
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n), mask)
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n),val)
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_ADDR(n),mask,val,HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_INI(n))
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_1_MAX_LIMIT_BMSK                                        0x3f000000
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_1_MAX_LIMIT_SHFT                                              0x18
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_1_MIN_LIMIT_BMSK                                          0x3f0000
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_1_MIN_LIMIT_SHFT                                              0x10
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_0_MAX_LIMIT_BMSK                                            0x3f00
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_0_MAX_LIMIT_SHFT                                               0x8
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_0_MIN_LIMIT_BMSK                                              0x3f
#define HWIO_IPA_DST_RSRC_GRP_01_RSRC_TYPE_n_DST_RSRC_GRP_0_MIN_LIMIT_SHFT                                               0x0

#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n)                                                              (IPA_CFG_REG_BASE      + 0x00000504 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_PHYS(n)                                                              (IPA_CFG_REG_BASE_PHYS + 0x00000504 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_OFFS(n)                                                              (IPA_CFG_REG_BASE_OFFS + 0x00000504 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_RMSK                                                                 0x3f3f3f3f
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_MAXn                                                                          1
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_ATTR                                                                        0x3
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n), HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_RMSK)
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n), mask)
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n),val)
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_ADDR(n),mask,val,HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_INI(n))
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_3_MAX_LIMIT_BMSK                                        0x3f000000
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_3_MAX_LIMIT_SHFT                                              0x18
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_3_MIN_LIMIT_BMSK                                          0x3f0000
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_3_MIN_LIMIT_SHFT                                              0x10
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_2_MAX_LIMIT_BMSK                                            0x3f00
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_2_MAX_LIMIT_SHFT                                               0x8
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_2_MIN_LIMIT_BMSK                                              0x3f
#define HWIO_IPA_DST_RSRC_GRP_23_RSRC_TYPE_n_DST_RSRC_GRP_2_MIN_LIMIT_SHFT                                               0x0

#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ADDR(n)                                                        (IPA_CFG_REG_BASE      + 0x00000510 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_PHYS(n)                                                        (IPA_CFG_REG_BASE_PHYS + 0x00000510 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_OFFS(n)                                                        (IPA_CFG_REG_BASE_OFFS + 0x00000510 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_RMSK                                                           0x3f3f3f3f
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_MAXn                                                                    1
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ATTR                                                                  0x1
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_INI(n)        \
        in_dword_masked(HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ADDR(n), HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_RMSK)
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_ADDR(n), mask)
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_3_CNT_BMSK                                        0x3f000000
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_3_CNT_SHFT                                              0x18
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_2_CNT_BMSK                                          0x3f0000
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_2_CNT_SHFT                                              0x10
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_1_CNT_BMSK                                            0x3f00
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_1_CNT_SHFT                                               0x8
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_0_CNT_BMSK                                              0x3f
#define HWIO_IPA_DST_RSRC_GRP_0123_RSRC_TYPE_CNT_n_DST_RSRC_GRP_0_CNT_SHFT                                               0x0

#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_ADDR(n)                                                                   (IPA_CFG_REG_BASE      + 0x00000518 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_PHYS(n)                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000518 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_OFFS(n)                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000518 + 0x20 * (n))
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_RMSK                                                                            0x3f
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_MAXn                                                                               1
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_ATTR                                                                             0x1
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_INI(n)        \
        in_dword_masked(HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_ADDR(n), HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_RMSK)
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_ADDR(n), mask)
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_DST_RSRC_TYPE_AMOUNT_BMSK                                                       0x3f
#define HWIO_IPA_DST_RSRC_TYPE_AMOUNT_n_DST_RSRC_TYPE_AMOUNT_SHFT                                                        0x0

#define HWIO_IPA_RSRC_GRP_CFG_ADDR                                                                                (IPA_CFG_REG_BASE      + 0x000005a0)
#define HWIO_IPA_RSRC_GRP_CFG_PHYS                                                                                (IPA_CFG_REG_BASE_PHYS + 0x000005a0)
#define HWIO_IPA_RSRC_GRP_CFG_OFFS                                                                                (IPA_CFG_REG_BASE_OFFS + 0x000005a0)
#define HWIO_IPA_RSRC_GRP_CFG_RMSK                                                                                 0x311f111
#define HWIO_IPA_RSRC_GRP_CFG_ATTR                                                                                       0x3
#define HWIO_IPA_RSRC_GRP_CFG_IN          \
        in_dword_masked(HWIO_IPA_RSRC_GRP_CFG_ADDR, HWIO_IPA_RSRC_GRP_CFG_RMSK)
#define HWIO_IPA_RSRC_GRP_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_RSRC_GRP_CFG_ADDR, m)
#define HWIO_IPA_RSRC_GRP_CFG_OUT(v)      \
        out_dword(HWIO_IPA_RSRC_GRP_CFG_ADDR,v)
#define HWIO_IPA_RSRC_GRP_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_RSRC_GRP_CFG_ADDR,m,v,HWIO_IPA_RSRC_GRP_CFG_IN)
#define HWIO_IPA_RSRC_GRP_CFG_DST_GRP_SPECIAL_INDEX_BMSK                                                           0x3000000
#define HWIO_IPA_RSRC_GRP_CFG_DST_GRP_SPECIAL_INDEX_SHFT                                                                0x18
#define HWIO_IPA_RSRC_GRP_CFG_DST_GRP_SPECIAL_VALID_BMSK                                                            0x100000
#define HWIO_IPA_RSRC_GRP_CFG_DST_GRP_SPECIAL_VALID_SHFT                                                                0x14
#define HWIO_IPA_RSRC_GRP_CFG_DST_PIPE_SPECIAL_INDEX_BMSK                                                            0x1f000
#define HWIO_IPA_RSRC_GRP_CFG_DST_PIPE_SPECIAL_INDEX_SHFT                                                                0xc
#define HWIO_IPA_RSRC_GRP_CFG_DST_PIPE_SPECIAL_VALID_BMSK                                                              0x100
#define HWIO_IPA_RSRC_GRP_CFG_DST_PIPE_SPECIAL_VALID_SHFT                                                                0x8
#define HWIO_IPA_RSRC_GRP_CFG_SRC_GRP_SPECIAL_INDEX_BMSK                                                                0x10
#define HWIO_IPA_RSRC_GRP_CFG_SRC_GRP_SPECIAL_INDEX_SHFT                                                                 0x4
#define HWIO_IPA_RSRC_GRP_CFG_SRC_GRP_SPECIAL_VALID_BMSK                                                                 0x1
#define HWIO_IPA_RSRC_GRP_CFG_SRC_GRP_SPECIAL_VALID_SHFT                                                                 0x0

#define HWIO_IPA_PIPELINE_DISABLE_ADDR                                                                            (IPA_CFG_REG_BASE      + 0x000005a8)
#define HWIO_IPA_PIPELINE_DISABLE_PHYS                                                                            (IPA_CFG_REG_BASE_PHYS + 0x000005a8)
#define HWIO_IPA_PIPELINE_DISABLE_OFFS                                                                            (IPA_CFG_REG_BASE_OFFS + 0x000005a8)
#define HWIO_IPA_PIPELINE_DISABLE_RMSK                                                                                   0x2
#define HWIO_IPA_PIPELINE_DISABLE_ATTR                                                                                   0x3
#define HWIO_IPA_PIPELINE_DISABLE_IN          \
        in_dword_masked(HWIO_IPA_PIPELINE_DISABLE_ADDR, HWIO_IPA_PIPELINE_DISABLE_RMSK)
#define HWIO_IPA_PIPELINE_DISABLE_INM(m)      \
        in_dword_masked(HWIO_IPA_PIPELINE_DISABLE_ADDR, m)
#define HWIO_IPA_PIPELINE_DISABLE_OUT(v)      \
        out_dword(HWIO_IPA_PIPELINE_DISABLE_ADDR,v)
#define HWIO_IPA_PIPELINE_DISABLE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_PIPELINE_DISABLE_ADDR,m,v,HWIO_IPA_PIPELINE_DISABLE_IN)
#define HWIO_IPA_PIPELINE_DISABLE_RX_CMDQ_SPLITTER_DIS_BMSK                                                              0x2
#define HWIO_IPA_PIPELINE_DISABLE_RX_CMDQ_SPLITTER_DIS_SHFT                                                              0x1

#define HWIO_IPA_AXI_CFG_ADDR                                                                                     (IPA_CFG_REG_BASE      + 0x000005ac)
#define HWIO_IPA_AXI_CFG_PHYS                                                                                     (IPA_CFG_REG_BASE_PHYS + 0x000005ac)
#define HWIO_IPA_AXI_CFG_OFFS                                                                                     (IPA_CFG_REG_BASE_OFFS + 0x000005ac)
#define HWIO_IPA_AXI_CFG_RMSK                                                                                            0xf
#define HWIO_IPA_AXI_CFG_ATTR                                                                                            0x3
#define HWIO_IPA_AXI_CFG_IN          \
        in_dword_masked(HWIO_IPA_AXI_CFG_ADDR, HWIO_IPA_AXI_CFG_RMSK)
#define HWIO_IPA_AXI_CFG_INM(m)      \
        in_dword_masked(HWIO_IPA_AXI_CFG_ADDR, m)
#define HWIO_IPA_AXI_CFG_OUT(v)      \
        out_dword(HWIO_IPA_AXI_CFG_ADDR,v)
#define HWIO_IPA_AXI_CFG_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_AXI_CFG_ADDR,m,v,HWIO_IPA_AXI_CFG_IN)
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_IPA_WR_BMSK                                                                    0x8
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_IPA_WR_SHFT                                                                    0x3
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_IPA_RD_BMSK                                                                    0x4
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_IPA_RD_SHFT                                                                    0x2
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_GSI_WR_BMSK                                                                    0x2
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_GSI_WR_SHFT                                                                    0x1
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_GSI_RD_BMSK                                                                    0x1
#define HWIO_IPA_AXI_CFG_RELAXED_ORDERING_GSI_RD_SHFT                                                                    0x0

#define HWIO_STAT_QUOTA_BASE_n_ADDR(n)                                                                            (IPA_CFG_REG_BASE      + 0x00000700 + 0x4 * (n))
#define HWIO_STAT_QUOTA_BASE_n_PHYS(n)                                                                            (IPA_CFG_REG_BASE_PHYS + 0x00000700 + 0x4 * (n))
#define HWIO_STAT_QUOTA_BASE_n_OFFS(n)                                                                            (IPA_CFG_REG_BASE_OFFS + 0x00000700 + 0x4 * (n))
#define HWIO_STAT_QUOTA_BASE_n_RMSK                                                                                  0x7ffff
#define HWIO_STAT_QUOTA_BASE_n_MAXn                                                                                        1
#define HWIO_STAT_QUOTA_BASE_n_ATTR                                                                                      0x3
#define HWIO_STAT_QUOTA_BASE_n_INI(n)        \
        in_dword_masked(HWIO_STAT_QUOTA_BASE_n_ADDR(n), HWIO_STAT_QUOTA_BASE_n_RMSK)
#define HWIO_STAT_QUOTA_BASE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_STAT_QUOTA_BASE_n_ADDR(n), mask)
#define HWIO_STAT_QUOTA_BASE_n_OUTI(n,val)    \
        out_dword(HWIO_STAT_QUOTA_BASE_n_ADDR(n),val)
#define HWIO_STAT_QUOTA_BASE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_STAT_QUOTA_BASE_n_ADDR(n),mask,val,HWIO_STAT_QUOTA_BASE_n_INI(n))
#define HWIO_STAT_QUOTA_BASE_n_BASE_ADDR_BMSK                                                                        0x7fff8
#define HWIO_STAT_QUOTA_BASE_n_BASE_ADDR_SHFT                                                                            0x3
#define HWIO_STAT_QUOTA_BASE_n_BASE_ADDR_OFFSET_BMSK                                                                     0x7
#define HWIO_STAT_QUOTA_BASE_n_BASE_ADDR_OFFSET_SHFT                                                                     0x0

#define HWIO_STAT_QUOTA_MASK_n_ADDR(n)                                                                            (IPA_CFG_REG_BASE      + 0x00000708 + 0x4 * (n))
#define HWIO_STAT_QUOTA_MASK_n_PHYS(n)                                                                            (IPA_CFG_REG_BASE_PHYS + 0x00000708 + 0x4 * (n))
#define HWIO_STAT_QUOTA_MASK_n_OFFS(n)                                                                            (IPA_CFG_REG_BASE_OFFS + 0x00000708 + 0x4 * (n))
#define HWIO_STAT_QUOTA_MASK_n_RMSK                                                                               0xffffffff
#define HWIO_STAT_QUOTA_MASK_n_MAXn                                                                                        1
#define HWIO_STAT_QUOTA_MASK_n_ATTR                                                                                      0x3
#define HWIO_STAT_QUOTA_MASK_n_INI(n)        \
        in_dword_masked(HWIO_STAT_QUOTA_MASK_n_ADDR(n), HWIO_STAT_QUOTA_MASK_n_RMSK)
#define HWIO_STAT_QUOTA_MASK_n_INMI(n,mask)    \
        in_dword_masked(HWIO_STAT_QUOTA_MASK_n_ADDR(n), mask)
#define HWIO_STAT_QUOTA_MASK_n_OUTI(n,val)    \
        out_dword(HWIO_STAT_QUOTA_MASK_n_ADDR(n),val)
#define HWIO_STAT_QUOTA_MASK_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_STAT_QUOTA_MASK_n_ADDR(n),mask,val,HWIO_STAT_QUOTA_MASK_n_INI(n))
#define HWIO_STAT_QUOTA_MASK_n_PIPE_MASK_BMSK                                                                     0xffffffff
#define HWIO_STAT_QUOTA_MASK_n_PIPE_MASK_SHFT                                                                            0x0

#define HWIO_STAT_TETHERING_BASE_n_ADDR(n)                                                                        (IPA_CFG_REG_BASE      + 0x00000710 + 0x4 * (n))
#define HWIO_STAT_TETHERING_BASE_n_PHYS(n)                                                                        (IPA_CFG_REG_BASE_PHYS + 0x00000710 + 0x4 * (n))
#define HWIO_STAT_TETHERING_BASE_n_OFFS(n)                                                                        (IPA_CFG_REG_BASE_OFFS + 0x00000710 + 0x4 * (n))
#define HWIO_STAT_TETHERING_BASE_n_RMSK                                                                              0x7ffff
#define HWIO_STAT_TETHERING_BASE_n_MAXn                                                                                    1
#define HWIO_STAT_TETHERING_BASE_n_ATTR                                                                                  0x3
#define HWIO_STAT_TETHERING_BASE_n_INI(n)        \
        in_dword_masked(HWIO_STAT_TETHERING_BASE_n_ADDR(n), HWIO_STAT_TETHERING_BASE_n_RMSK)
#define HWIO_STAT_TETHERING_BASE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_STAT_TETHERING_BASE_n_ADDR(n), mask)
#define HWIO_STAT_TETHERING_BASE_n_OUTI(n,val)    \
        out_dword(HWIO_STAT_TETHERING_BASE_n_ADDR(n),val)
#define HWIO_STAT_TETHERING_BASE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_STAT_TETHERING_BASE_n_ADDR(n),mask,val,HWIO_STAT_TETHERING_BASE_n_INI(n))
#define HWIO_STAT_TETHERING_BASE_n_BASE_ADDR_BMSK                                                                    0x7fff8
#define HWIO_STAT_TETHERING_BASE_n_BASE_ADDR_SHFT                                                                        0x3
#define HWIO_STAT_TETHERING_BASE_n_BASE_ADDR_OFFSET_BMSK                                                                 0x7
#define HWIO_STAT_TETHERING_BASE_n_BASE_ADDR_OFFSET_SHFT                                                                 0x0

#define HWIO_STAT_TETHERING_MASK_n_ADDR(n)                                                                        (IPA_CFG_REG_BASE      + 0x00000718 + 0x4 * (n))
#define HWIO_STAT_TETHERING_MASK_n_PHYS(n)                                                                        (IPA_CFG_REG_BASE_PHYS + 0x00000718 + 0x4 * (n))
#define HWIO_STAT_TETHERING_MASK_n_OFFS(n)                                                                        (IPA_CFG_REG_BASE_OFFS + 0x00000718 + 0x4 * (n))
#define HWIO_STAT_TETHERING_MASK_n_RMSK                                                                           0xffffffff
#define HWIO_STAT_TETHERING_MASK_n_MAXn                                                                                    1
#define HWIO_STAT_TETHERING_MASK_n_ATTR                                                                                  0x3
#define HWIO_STAT_TETHERING_MASK_n_INI(n)        \
        in_dword_masked(HWIO_STAT_TETHERING_MASK_n_ADDR(n), HWIO_STAT_TETHERING_MASK_n_RMSK)
#define HWIO_STAT_TETHERING_MASK_n_INMI(n,mask)    \
        in_dword_masked(HWIO_STAT_TETHERING_MASK_n_ADDR(n), mask)
#define HWIO_STAT_TETHERING_MASK_n_OUTI(n,val)    \
        out_dword(HWIO_STAT_TETHERING_MASK_n_ADDR(n),val)
#define HWIO_STAT_TETHERING_MASK_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_STAT_TETHERING_MASK_n_ADDR(n),mask,val,HWIO_STAT_TETHERING_MASK_n_INI(n))
#define HWIO_STAT_TETHERING_MASK_n_PIPE_MASK_BMSK                                                                 0xffffffff
#define HWIO_STAT_TETHERING_MASK_n_PIPE_MASK_SHFT                                                                        0x0

#define HWIO_STAT_FILTER_IPV4_BASE_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x00000720)
#define HWIO_STAT_FILTER_IPV4_BASE_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x00000720)
#define HWIO_STAT_FILTER_IPV4_BASE_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x00000720)
#define HWIO_STAT_FILTER_IPV4_BASE_RMSK                                                                              0x7ffff
#define HWIO_STAT_FILTER_IPV4_BASE_ATTR                                                                                  0x3
#define HWIO_STAT_FILTER_IPV4_BASE_IN          \
        in_dword_masked(HWIO_STAT_FILTER_IPV4_BASE_ADDR, HWIO_STAT_FILTER_IPV4_BASE_RMSK)
#define HWIO_STAT_FILTER_IPV4_BASE_INM(m)      \
        in_dword_masked(HWIO_STAT_FILTER_IPV4_BASE_ADDR, m)
#define HWIO_STAT_FILTER_IPV4_BASE_OUT(v)      \
        out_dword(HWIO_STAT_FILTER_IPV4_BASE_ADDR,v)
#define HWIO_STAT_FILTER_IPV4_BASE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_FILTER_IPV4_BASE_ADDR,m,v,HWIO_STAT_FILTER_IPV4_BASE_IN)
#define HWIO_STAT_FILTER_IPV4_BASE_BASE_ADDR_BMSK                                                                    0x7fff8
#define HWIO_STAT_FILTER_IPV4_BASE_BASE_ADDR_SHFT                                                                        0x3
#define HWIO_STAT_FILTER_IPV4_BASE_BASE_ADDR_OFFSET_BMSK                                                                 0x7
#define HWIO_STAT_FILTER_IPV4_BASE_BASE_ADDR_OFFSET_SHFT                                                                 0x0

#define HWIO_STAT_FILTER_IPV6_BASE_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x00000724)
#define HWIO_STAT_FILTER_IPV6_BASE_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x00000724)
#define HWIO_STAT_FILTER_IPV6_BASE_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x00000724)
#define HWIO_STAT_FILTER_IPV6_BASE_RMSK                                                                              0x7ffff
#define HWIO_STAT_FILTER_IPV6_BASE_ATTR                                                                                  0x3
#define HWIO_STAT_FILTER_IPV6_BASE_IN          \
        in_dword_masked(HWIO_STAT_FILTER_IPV6_BASE_ADDR, HWIO_STAT_FILTER_IPV6_BASE_RMSK)
#define HWIO_STAT_FILTER_IPV6_BASE_INM(m)      \
        in_dword_masked(HWIO_STAT_FILTER_IPV6_BASE_ADDR, m)
#define HWIO_STAT_FILTER_IPV6_BASE_OUT(v)      \
        out_dword(HWIO_STAT_FILTER_IPV6_BASE_ADDR,v)
#define HWIO_STAT_FILTER_IPV6_BASE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_FILTER_IPV6_BASE_ADDR,m,v,HWIO_STAT_FILTER_IPV6_BASE_IN)
#define HWIO_STAT_FILTER_IPV6_BASE_BASE_ADDR_BMSK                                                                    0x7fff8
#define HWIO_STAT_FILTER_IPV6_BASE_BASE_ADDR_SHFT                                                                        0x3
#define HWIO_STAT_FILTER_IPV6_BASE_BASE_ADDR_OFFSET_BMSK                                                                 0x7
#define HWIO_STAT_FILTER_IPV6_BASE_BASE_ADDR_OFFSET_SHFT                                                                 0x0

#define HWIO_STAT_ROUTER_IPV4_BASE_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x00000728)
#define HWIO_STAT_ROUTER_IPV4_BASE_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x00000728)
#define HWIO_STAT_ROUTER_IPV4_BASE_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x00000728)
#define HWIO_STAT_ROUTER_IPV4_BASE_RMSK                                                                              0x7ffff
#define HWIO_STAT_ROUTER_IPV4_BASE_ATTR                                                                                  0x3
#define HWIO_STAT_ROUTER_IPV4_BASE_IN          \
        in_dword_masked(HWIO_STAT_ROUTER_IPV4_BASE_ADDR, HWIO_STAT_ROUTER_IPV4_BASE_RMSK)
#define HWIO_STAT_ROUTER_IPV4_BASE_INM(m)      \
        in_dword_masked(HWIO_STAT_ROUTER_IPV4_BASE_ADDR, m)
#define HWIO_STAT_ROUTER_IPV4_BASE_OUT(v)      \
        out_dword(HWIO_STAT_ROUTER_IPV4_BASE_ADDR,v)
#define HWIO_STAT_ROUTER_IPV4_BASE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_ROUTER_IPV4_BASE_ADDR,m,v,HWIO_STAT_ROUTER_IPV4_BASE_IN)
#define HWIO_STAT_ROUTER_IPV4_BASE_BASE_ADDR_BMSK                                                                    0x7fff8
#define HWIO_STAT_ROUTER_IPV4_BASE_BASE_ADDR_SHFT                                                                        0x3
#define HWIO_STAT_ROUTER_IPV4_BASE_BASE_ADDR_OFFSET_BMSK                                                                 0x7
#define HWIO_STAT_ROUTER_IPV4_BASE_BASE_ADDR_OFFSET_SHFT                                                                 0x0

#define HWIO_STAT_ROUTER_IPV6_BASE_ADDR                                                                           (IPA_CFG_REG_BASE      + 0x0000072c)
#define HWIO_STAT_ROUTER_IPV6_BASE_PHYS                                                                           (IPA_CFG_REG_BASE_PHYS + 0x0000072c)
#define HWIO_STAT_ROUTER_IPV6_BASE_OFFS                                                                           (IPA_CFG_REG_BASE_OFFS + 0x0000072c)
#define HWIO_STAT_ROUTER_IPV6_BASE_RMSK                                                                              0x7ffff
#define HWIO_STAT_ROUTER_IPV6_BASE_ATTR                                                                                  0x3
#define HWIO_STAT_ROUTER_IPV6_BASE_IN          \
        in_dword_masked(HWIO_STAT_ROUTER_IPV6_BASE_ADDR, HWIO_STAT_ROUTER_IPV6_BASE_RMSK)
#define HWIO_STAT_ROUTER_IPV6_BASE_INM(m)      \
        in_dword_masked(HWIO_STAT_ROUTER_IPV6_BASE_ADDR, m)
#define HWIO_STAT_ROUTER_IPV6_BASE_OUT(v)      \
        out_dword(HWIO_STAT_ROUTER_IPV6_BASE_ADDR,v)
#define HWIO_STAT_ROUTER_IPV6_BASE_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_ROUTER_IPV6_BASE_ADDR,m,v,HWIO_STAT_ROUTER_IPV6_BASE_IN)
#define HWIO_STAT_ROUTER_IPV6_BASE_BASE_ADDR_BMSK                                                                    0x7fff8
#define HWIO_STAT_ROUTER_IPV6_BASE_BASE_ADDR_SHFT                                                                        0x3
#define HWIO_STAT_ROUTER_IPV6_BASE_BASE_ADDR_OFFSET_BMSK                                                                 0x7
#define HWIO_STAT_ROUTER_IPV6_BASE_BASE_ADDR_OFFSET_SHFT                                                                 0x0

#define HWIO_STAT_FILTER_IPV4_START_ID_ADDR                                                                       (IPA_CFG_REG_BASE      + 0x00000730)
#define HWIO_STAT_FILTER_IPV4_START_ID_PHYS                                                                       (IPA_CFG_REG_BASE_PHYS + 0x00000730)
#define HWIO_STAT_FILTER_IPV4_START_ID_OFFS                                                                       (IPA_CFG_REG_BASE_OFFS + 0x00000730)
#define HWIO_STAT_FILTER_IPV4_START_ID_RMSK                                                                            0x3ff
#define HWIO_STAT_FILTER_IPV4_START_ID_ATTR                                                                              0x3
#define HWIO_STAT_FILTER_IPV4_START_ID_IN          \
        in_dword_masked(HWIO_STAT_FILTER_IPV4_START_ID_ADDR, HWIO_STAT_FILTER_IPV4_START_ID_RMSK)
#define HWIO_STAT_FILTER_IPV4_START_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_FILTER_IPV4_START_ID_ADDR, m)
#define HWIO_STAT_FILTER_IPV4_START_ID_OUT(v)      \
        out_dword(HWIO_STAT_FILTER_IPV4_START_ID_ADDR,v)
#define HWIO_STAT_FILTER_IPV4_START_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_FILTER_IPV4_START_ID_ADDR,m,v,HWIO_STAT_FILTER_IPV4_START_ID_IN)
#define HWIO_STAT_FILTER_IPV4_START_ID_RULE_ID_BMSK                                                                    0x3ff
#define HWIO_STAT_FILTER_IPV4_START_ID_RULE_ID_SHFT                                                                      0x0

#define HWIO_STAT_FILTER_IPV6_START_ID_ADDR                                                                       (IPA_CFG_REG_BASE      + 0x00000734)
#define HWIO_STAT_FILTER_IPV6_START_ID_PHYS                                                                       (IPA_CFG_REG_BASE_PHYS + 0x00000734)
#define HWIO_STAT_FILTER_IPV6_START_ID_OFFS                                                                       (IPA_CFG_REG_BASE_OFFS + 0x00000734)
#define HWIO_STAT_FILTER_IPV6_START_ID_RMSK                                                                            0x3ff
#define HWIO_STAT_FILTER_IPV6_START_ID_ATTR                                                                              0x3
#define HWIO_STAT_FILTER_IPV6_START_ID_IN          \
        in_dword_masked(HWIO_STAT_FILTER_IPV6_START_ID_ADDR, HWIO_STAT_FILTER_IPV6_START_ID_RMSK)
#define HWIO_STAT_FILTER_IPV6_START_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_FILTER_IPV6_START_ID_ADDR, m)
#define HWIO_STAT_FILTER_IPV6_START_ID_OUT(v)      \
        out_dword(HWIO_STAT_FILTER_IPV6_START_ID_ADDR,v)
#define HWIO_STAT_FILTER_IPV6_START_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_FILTER_IPV6_START_ID_ADDR,m,v,HWIO_STAT_FILTER_IPV6_START_ID_IN)
#define HWIO_STAT_FILTER_IPV6_START_ID_RULE_ID_BMSK                                                                    0x3ff
#define HWIO_STAT_FILTER_IPV6_START_ID_RULE_ID_SHFT                                                                      0x0

#define HWIO_STAT_ROUTER_IPV4_START_ID_ADDR                                                                       (IPA_CFG_REG_BASE      + 0x00000738)
#define HWIO_STAT_ROUTER_IPV4_START_ID_PHYS                                                                       (IPA_CFG_REG_BASE_PHYS + 0x00000738)
#define HWIO_STAT_ROUTER_IPV4_START_ID_OFFS                                                                       (IPA_CFG_REG_BASE_OFFS + 0x00000738)
#define HWIO_STAT_ROUTER_IPV4_START_ID_RMSK                                                                            0x3ff
#define HWIO_STAT_ROUTER_IPV4_START_ID_ATTR                                                                              0x3
#define HWIO_STAT_ROUTER_IPV4_START_ID_IN          \
        in_dword_masked(HWIO_STAT_ROUTER_IPV4_START_ID_ADDR, HWIO_STAT_ROUTER_IPV4_START_ID_RMSK)
#define HWIO_STAT_ROUTER_IPV4_START_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_ROUTER_IPV4_START_ID_ADDR, m)
#define HWIO_STAT_ROUTER_IPV4_START_ID_OUT(v)      \
        out_dword(HWIO_STAT_ROUTER_IPV4_START_ID_ADDR,v)
#define HWIO_STAT_ROUTER_IPV4_START_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_ROUTER_IPV4_START_ID_ADDR,m,v,HWIO_STAT_ROUTER_IPV4_START_ID_IN)
#define HWIO_STAT_ROUTER_IPV4_START_ID_RULE_ID_BMSK                                                                    0x3ff
#define HWIO_STAT_ROUTER_IPV4_START_ID_RULE_ID_SHFT                                                                      0x0

#define HWIO_STAT_ROUTER_IPV6_START_ID_ADDR                                                                       (IPA_CFG_REG_BASE      + 0x0000073c)
#define HWIO_STAT_ROUTER_IPV6_START_ID_PHYS                                                                       (IPA_CFG_REG_BASE_PHYS + 0x0000073c)
#define HWIO_STAT_ROUTER_IPV6_START_ID_OFFS                                                                       (IPA_CFG_REG_BASE_OFFS + 0x0000073c)
#define HWIO_STAT_ROUTER_IPV6_START_ID_RMSK                                                                            0x3ff
#define HWIO_STAT_ROUTER_IPV6_START_ID_ATTR                                                                              0x3
#define HWIO_STAT_ROUTER_IPV6_START_ID_IN          \
        in_dword_masked(HWIO_STAT_ROUTER_IPV6_START_ID_ADDR, HWIO_STAT_ROUTER_IPV6_START_ID_RMSK)
#define HWIO_STAT_ROUTER_IPV6_START_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_ROUTER_IPV6_START_ID_ADDR, m)
#define HWIO_STAT_ROUTER_IPV6_START_ID_OUT(v)      \
        out_dword(HWIO_STAT_ROUTER_IPV6_START_ID_ADDR,v)
#define HWIO_STAT_ROUTER_IPV6_START_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_ROUTER_IPV6_START_ID_ADDR,m,v,HWIO_STAT_ROUTER_IPV6_START_ID_IN)
#define HWIO_STAT_ROUTER_IPV6_START_ID_RULE_ID_BMSK                                                                    0x3ff
#define HWIO_STAT_ROUTER_IPV6_START_ID_RULE_ID_SHFT                                                                      0x0

#define HWIO_STAT_FILTER_IPV4_END_ID_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000740)
#define HWIO_STAT_FILTER_IPV4_END_ID_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000740)
#define HWIO_STAT_FILTER_IPV4_END_ID_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000740)
#define HWIO_STAT_FILTER_IPV4_END_ID_RMSK                                                                              0x3ff
#define HWIO_STAT_FILTER_IPV4_END_ID_ATTR                                                                                0x3
#define HWIO_STAT_FILTER_IPV4_END_ID_IN          \
        in_dword_masked(HWIO_STAT_FILTER_IPV4_END_ID_ADDR, HWIO_STAT_FILTER_IPV4_END_ID_RMSK)
#define HWIO_STAT_FILTER_IPV4_END_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_FILTER_IPV4_END_ID_ADDR, m)
#define HWIO_STAT_FILTER_IPV4_END_ID_OUT(v)      \
        out_dword(HWIO_STAT_FILTER_IPV4_END_ID_ADDR,v)
#define HWIO_STAT_FILTER_IPV4_END_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_FILTER_IPV4_END_ID_ADDR,m,v,HWIO_STAT_FILTER_IPV4_END_ID_IN)
#define HWIO_STAT_FILTER_IPV4_END_ID_RULE_ID_BMSK                                                                      0x3ff
#define HWIO_STAT_FILTER_IPV4_END_ID_RULE_ID_SHFT                                                                        0x0

#define HWIO_STAT_FILTER_IPV6_END_ID_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000744)
#define HWIO_STAT_FILTER_IPV6_END_ID_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000744)
#define HWIO_STAT_FILTER_IPV6_END_ID_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000744)
#define HWIO_STAT_FILTER_IPV6_END_ID_RMSK                                                                              0x3ff
#define HWIO_STAT_FILTER_IPV6_END_ID_ATTR                                                                                0x3
#define HWIO_STAT_FILTER_IPV6_END_ID_IN          \
        in_dword_masked(HWIO_STAT_FILTER_IPV6_END_ID_ADDR, HWIO_STAT_FILTER_IPV6_END_ID_RMSK)
#define HWIO_STAT_FILTER_IPV6_END_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_FILTER_IPV6_END_ID_ADDR, m)
#define HWIO_STAT_FILTER_IPV6_END_ID_OUT(v)      \
        out_dword(HWIO_STAT_FILTER_IPV6_END_ID_ADDR,v)
#define HWIO_STAT_FILTER_IPV6_END_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_FILTER_IPV6_END_ID_ADDR,m,v,HWIO_STAT_FILTER_IPV6_END_ID_IN)
#define HWIO_STAT_FILTER_IPV6_END_ID_RULE_ID_BMSK                                                                      0x3ff
#define HWIO_STAT_FILTER_IPV6_END_ID_RULE_ID_SHFT                                                                        0x0

#define HWIO_STAT_ROUTER_IPV4_END_ID_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x00000748)
#define HWIO_STAT_ROUTER_IPV4_END_ID_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000748)
#define HWIO_STAT_ROUTER_IPV4_END_ID_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000748)
#define HWIO_STAT_ROUTER_IPV4_END_ID_RMSK                                                                              0x3ff
#define HWIO_STAT_ROUTER_IPV4_END_ID_ATTR                                                                                0x3
#define HWIO_STAT_ROUTER_IPV4_END_ID_IN          \
        in_dword_masked(HWIO_STAT_ROUTER_IPV4_END_ID_ADDR, HWIO_STAT_ROUTER_IPV4_END_ID_RMSK)
#define HWIO_STAT_ROUTER_IPV4_END_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_ROUTER_IPV4_END_ID_ADDR, m)
#define HWIO_STAT_ROUTER_IPV4_END_ID_OUT(v)      \
        out_dword(HWIO_STAT_ROUTER_IPV4_END_ID_ADDR,v)
#define HWIO_STAT_ROUTER_IPV4_END_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_ROUTER_IPV4_END_ID_ADDR,m,v,HWIO_STAT_ROUTER_IPV4_END_ID_IN)
#define HWIO_STAT_ROUTER_IPV4_END_ID_RULE_ID_BMSK                                                                      0x3ff
#define HWIO_STAT_ROUTER_IPV4_END_ID_RULE_ID_SHFT                                                                        0x0

#define HWIO_STAT_ROUTER_IPV6_END_ID_ADDR                                                                         (IPA_CFG_REG_BASE      + 0x0000074c)
#define HWIO_STAT_ROUTER_IPV6_END_ID_PHYS                                                                         (IPA_CFG_REG_BASE_PHYS + 0x0000074c)
#define HWIO_STAT_ROUTER_IPV6_END_ID_OFFS                                                                         (IPA_CFG_REG_BASE_OFFS + 0x0000074c)
#define HWIO_STAT_ROUTER_IPV6_END_ID_RMSK                                                                              0x3ff
#define HWIO_STAT_ROUTER_IPV6_END_ID_ATTR                                                                                0x3
#define HWIO_STAT_ROUTER_IPV6_END_ID_IN          \
        in_dword_masked(HWIO_STAT_ROUTER_IPV6_END_ID_ADDR, HWIO_STAT_ROUTER_IPV6_END_ID_RMSK)
#define HWIO_STAT_ROUTER_IPV6_END_ID_INM(m)      \
        in_dword_masked(HWIO_STAT_ROUTER_IPV6_END_ID_ADDR, m)
#define HWIO_STAT_ROUTER_IPV6_END_ID_OUT(v)      \
        out_dword(HWIO_STAT_ROUTER_IPV6_END_ID_ADDR,v)
#define HWIO_STAT_ROUTER_IPV6_END_ID_OUTM(m,v) \
        out_dword_masked_ns(HWIO_STAT_ROUTER_IPV6_END_ID_ADDR,m,v,HWIO_STAT_ROUTER_IPV6_END_ID_IN)
#define HWIO_STAT_ROUTER_IPV6_END_ID_RULE_ID_BMSK                                                                      0x3ff
#define HWIO_STAT_ROUTER_IPV6_END_ID_RULE_ID_SHFT                                                                        0x0

#define HWIO_STAT_DROP_CNT_BASE_n_ADDR(n)                                                                         (IPA_CFG_REG_BASE      + 0x00000750 + 0x4 * (n))
#define HWIO_STAT_DROP_CNT_BASE_n_PHYS(n)                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000750 + 0x4 * (n))
#define HWIO_STAT_DROP_CNT_BASE_n_OFFS(n)                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000750 + 0x4 * (n))
#define HWIO_STAT_DROP_CNT_BASE_n_RMSK                                                                               0x7ffff
#define HWIO_STAT_DROP_CNT_BASE_n_MAXn                                                                                     1
#define HWIO_STAT_DROP_CNT_BASE_n_ATTR                                                                                   0x3
#define HWIO_STAT_DROP_CNT_BASE_n_INI(n)        \
        in_dword_masked(HWIO_STAT_DROP_CNT_BASE_n_ADDR(n), HWIO_STAT_DROP_CNT_BASE_n_RMSK)
#define HWIO_STAT_DROP_CNT_BASE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_STAT_DROP_CNT_BASE_n_ADDR(n), mask)
#define HWIO_STAT_DROP_CNT_BASE_n_OUTI(n,val)    \
        out_dword(HWIO_STAT_DROP_CNT_BASE_n_ADDR(n),val)
#define HWIO_STAT_DROP_CNT_BASE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_STAT_DROP_CNT_BASE_n_ADDR(n),mask,val,HWIO_STAT_DROP_CNT_BASE_n_INI(n))
#define HWIO_STAT_DROP_CNT_BASE_n_BASE_ADDR_BMSK                                                                     0x7fff8
#define HWIO_STAT_DROP_CNT_BASE_n_BASE_ADDR_SHFT                                                                         0x3
#define HWIO_STAT_DROP_CNT_BASE_n_BASE_ADDR_OFFSET_BMSK                                                                  0x7
#define HWIO_STAT_DROP_CNT_BASE_n_BASE_ADDR_OFFSET_SHFT                                                                  0x0

#define HWIO_STAT_DROP_CNT_MASK_n_ADDR(n)                                                                         (IPA_CFG_REG_BASE      + 0x00000758 + 0x4 * (n))
#define HWIO_STAT_DROP_CNT_MASK_n_PHYS(n)                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000758 + 0x4 * (n))
#define HWIO_STAT_DROP_CNT_MASK_n_OFFS(n)                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000758 + 0x4 * (n))
#define HWIO_STAT_DROP_CNT_MASK_n_RMSK                                                                            0xffffffff
#define HWIO_STAT_DROP_CNT_MASK_n_MAXn                                                                                     1
#define HWIO_STAT_DROP_CNT_MASK_n_ATTR                                                                                   0x3
#define HWIO_STAT_DROP_CNT_MASK_n_INI(n)        \
        in_dword_masked(HWIO_STAT_DROP_CNT_MASK_n_ADDR(n), HWIO_STAT_DROP_CNT_MASK_n_RMSK)
#define HWIO_STAT_DROP_CNT_MASK_n_INMI(n,mask)    \
        in_dword_masked(HWIO_STAT_DROP_CNT_MASK_n_ADDR(n), mask)
#define HWIO_STAT_DROP_CNT_MASK_n_OUTI(n,val)    \
        out_dword(HWIO_STAT_DROP_CNT_MASK_n_ADDR(n),val)
#define HWIO_STAT_DROP_CNT_MASK_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_STAT_DROP_CNT_MASK_n_ADDR(n),mask,val,HWIO_STAT_DROP_CNT_MASK_n_INI(n))
#define HWIO_STAT_DROP_CNT_MASK_n_PIPE_MASK_BMSK                                                                  0xffffffff
#define HWIO_STAT_DROP_CNT_MASK_n_PIPE_MASK_SHFT                                                                         0x0

#define HWIO_IPA_ENDP_INIT_CTRL_n_ADDR(n)                                                                         (IPA_CFG_REG_BASE      + 0x00000800 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_n_PHYS(n)                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000800 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_n_OFFS(n)                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000800 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_n_RMSK                                                                                   0x3
#define HWIO_IPA_ENDP_INIT_CTRL_n_MAXn                                                                                    16
#define HWIO_IPA_ENDP_INIT_CTRL_n_ATTR                                                                                   0x3
#define HWIO_IPA_ENDP_INIT_CTRL_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CTRL_n_ADDR(n), HWIO_IPA_ENDP_INIT_CTRL_n_RMSK)
#define HWIO_IPA_ENDP_INIT_CTRL_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CTRL_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_CTRL_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_CTRL_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_CTRL_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_CTRL_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_CTRL_n_INI(n))
#define HWIO_IPA_ENDP_INIT_CTRL_n_ENDP_DELAY_BMSK                                                                        0x2
#define HWIO_IPA_ENDP_INIT_CTRL_n_ENDP_DELAY_SHFT                                                                        0x1
#define HWIO_IPA_ENDP_INIT_CTRL_n_ENDP_SUSPEND_BMSK                                                                      0x1
#define HWIO_IPA_ENDP_INIT_CTRL_n_ENDP_SUSPEND_SHFT                                                                      0x0

#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ADDR(n)                                                                    (IPA_CFG_REG_BASE      + 0x00000804 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_PHYS(n)                                                                    (IPA_CFG_REG_BASE_PHYS + 0x00000804 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_OFFS(n)                                                                    (IPA_CFG_REG_BASE_OFFS + 0x00000804 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_RMSK                                                                              0x2
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_MAXn                                                                               16
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ATTR                                                                              0x3
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ADDR(n), HWIO_IPA_ENDP_INIT_CTRL_SCND_n_RMSK)
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_CTRL_SCND_n_INI(n))
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ENDP_DELAY_BMSK                                                                   0x2
#define HWIO_IPA_ENDP_INIT_CTRL_SCND_n_ENDP_DELAY_SHFT                                                                   0x1

#define HWIO_IPA_ENDP_INIT_CFG_n_ADDR(n)                                                                          (IPA_CFG_REG_BASE      + 0x00000808 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CFG_n_PHYS(n)                                                                          (IPA_CFG_REG_BASE_PHYS + 0x00000808 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CFG_n_OFFS(n)                                                                          (IPA_CFG_REG_BASE_OFFS + 0x00000808 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CFG_n_RMSK                                                                                  0x17f
#define HWIO_IPA_ENDP_INIT_CFG_n_MAXn                                                                                     16
#define HWIO_IPA_ENDP_INIT_CFG_n_ATTR                                                                                    0x3
#define HWIO_IPA_ENDP_INIT_CFG_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CFG_n_ADDR(n), HWIO_IPA_ENDP_INIT_CFG_n_RMSK)
#define HWIO_IPA_ENDP_INIT_CFG_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CFG_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_CFG_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_CFG_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_CFG_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_CFG_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_CFG_n_INI(n))
#define HWIO_IPA_ENDP_INIT_CFG_n_GEN_QMB_MASTER_SEL_BMSK                                                               0x100
#define HWIO_IPA_ENDP_INIT_CFG_n_GEN_QMB_MASTER_SEL_SHFT                                                                 0x8
#define HWIO_IPA_ENDP_INIT_CFG_n_CS_METADATA_HDR_OFFSET_BMSK                                                            0x78
#define HWIO_IPA_ENDP_INIT_CFG_n_CS_METADATA_HDR_OFFSET_SHFT                                                             0x3
#define HWIO_IPA_ENDP_INIT_CFG_n_CS_OFFLOAD_EN_BMSK                                                                      0x6
#define HWIO_IPA_ENDP_INIT_CFG_n_CS_OFFLOAD_EN_SHFT                                                                      0x1
#define HWIO_IPA_ENDP_INIT_CFG_n_FRAG_OFFLOAD_EN_BMSK                                                                    0x1
#define HWIO_IPA_ENDP_INIT_CFG_n_FRAG_OFFLOAD_EN_SHFT                                                                    0x0

#define HWIO_IPA_ENDP_INIT_NAT_n_ADDR(n)                                                                          (IPA_CFG_REG_BASE      + 0x0000080c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_NAT_n_PHYS(n)                                                                          (IPA_CFG_REG_BASE_PHYS + 0x0000080c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_NAT_n_OFFS(n)                                                                          (IPA_CFG_REG_BASE_OFFS + 0x0000080c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_NAT_n_RMSK                                                                                    0x3
#define HWIO_IPA_ENDP_INIT_NAT_n_MAXn                                                                                      7
#define HWIO_IPA_ENDP_INIT_NAT_n_ATTR                                                                                    0x3
#define HWIO_IPA_ENDP_INIT_NAT_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_NAT_n_ADDR(n), HWIO_IPA_ENDP_INIT_NAT_n_RMSK)
#define HWIO_IPA_ENDP_INIT_NAT_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_NAT_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_NAT_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_NAT_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_NAT_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_NAT_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_NAT_n_INI(n))
#define HWIO_IPA_ENDP_INIT_NAT_n_NAT_EN_BMSK                                                                             0x3
#define HWIO_IPA_ENDP_INIT_NAT_n_NAT_EN_SHFT                                                                             0x0

#define HWIO_IPA_ENDP_INIT_HDR_n_ADDR(n)                                                                          (IPA_CFG_REG_BASE      + 0x00000810 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_n_PHYS(n)                                                                          (IPA_CFG_REG_BASE_PHYS + 0x00000810 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_n_OFFS(n)                                                                          (IPA_CFG_REG_BASE_OFFS + 0x00000810 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_n_RMSK                                                                             0x1fffffff
#define HWIO_IPA_ENDP_INIT_HDR_n_MAXn                                                                                     16
#define HWIO_IPA_ENDP_INIT_HDR_n_ATTR                                                                                    0x3
#define HWIO_IPA_ENDP_INIT_HDR_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_n_ADDR(n), HWIO_IPA_ENDP_INIT_HDR_n_RMSK)
#define HWIO_IPA_ENDP_INIT_HDR_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_HDR_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_HDR_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_HDR_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_HDR_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_HDR_n_INI(n))
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_METADATA_REG_VALID_BMSK                                                      0x10000000
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_METADATA_REG_VALID_SHFT                                                            0x1c
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_LEN_INC_DEAGG_HDR_BMSK                                                        0x8000000
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_LEN_INC_DEAGG_HDR_SHFT                                                             0x1b
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_A5_MUX_BMSK                                                                   0x4000000
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_A5_MUX_SHFT                                                                        0x1a
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_PKT_SIZE_BMSK                                                            0x3f00000
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_PKT_SIZE_SHFT                                                                 0x14
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_PKT_SIZE_VALID_BMSK                                                        0x80000
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_PKT_SIZE_VALID_SHFT                                                           0x13
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_ADDITIONAL_CONST_LEN_BMSK                                                       0x7e000
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_ADDITIONAL_CONST_LEN_SHFT                                                           0xd
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_METADATA_BMSK                                                               0x1f80
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_METADATA_SHFT                                                                  0x7
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_METADATA_VALID_BMSK                                                           0x40
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_OFST_METADATA_VALID_SHFT                                                            0x6
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_LEN_BMSK                                                                           0x3f
#define HWIO_IPA_ENDP_INIT_HDR_n_HDR_LEN_SHFT                                                                            0x0

#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_ADDR(n)                                                                      (IPA_CFG_REG_BASE      + 0x00000814 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_PHYS(n)                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000814 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_OFFS(n)                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000814 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_RMSK                                                                             0x3fff
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_MAXn                                                                                 16
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_ATTR                                                                                0x3
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_EXT_n_ADDR(n), HWIO_IPA_ENDP_INIT_HDR_EXT_n_RMSK)
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_EXT_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_HDR_EXT_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_HDR_EXT_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_HDR_EXT_n_INI(n))
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_PAD_TO_ALIGNMENT_BMSK                                                        0x3c00
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_PAD_TO_ALIGNMENT_SHFT                                                           0xa
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_TOTAL_LEN_OR_PAD_OFFSET_BMSK                                                  0x3f0
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_TOTAL_LEN_OR_PAD_OFFSET_SHFT                                                    0x4
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_PAYLOAD_LEN_INC_PADDING_BMSK                                                    0x8
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_PAYLOAD_LEN_INC_PADDING_SHFT                                                    0x3
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_TOTAL_LEN_OR_PAD_BMSK                                                           0x4
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_TOTAL_LEN_OR_PAD_SHFT                                                           0x2
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_TOTAL_LEN_OR_PAD_VALID_BMSK                                                     0x2
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_TOTAL_LEN_OR_PAD_VALID_SHFT                                                     0x1
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_ENDIANESS_BMSK                                                                  0x1
#define HWIO_IPA_ENDP_INIT_HDR_EXT_n_HDR_ENDIANESS_SHFT                                                                  0x0

#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_ADDR(n)                                                            (IPA_CFG_REG_BASE      + 0x00000818 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_PHYS(n)                                                            (IPA_CFG_REG_BASE_PHYS + 0x00000818 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_OFFS(n)                                                            (IPA_CFG_REG_BASE_OFFS + 0x00000818 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_RMSK                                                               0xffffffff
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_MAXn                                                                       16
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_ATTR                                                                      0x3
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_ADDR(n), HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_RMSK)
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_INI(n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_METADATA_MASK_BMSK                                                 0xffffffff
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_MASK_n_METADATA_MASK_SHFT                                                        0x0

#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(n)                                                                 (IPA_CFG_REG_BASE      + 0x0000081c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_PHYS(n)                                                                 (IPA_CFG_REG_BASE_PHYS + 0x0000081c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_OFFS(n)                                                                 (IPA_CFG_REG_BASE_OFFS + 0x0000081c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_RMSK                                                                    0xffffffff
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_MAXn                                                                             7
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ATTR                                                                           0x3
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(n), HWIO_IPA_ENDP_INIT_HDR_METADATA_n_RMSK)
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_HDR_METADATA_n_INI(n))
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_METADATA_BMSK                                                           0xffffffff
#define HWIO_IPA_ENDP_INIT_HDR_METADATA_n_METADATA_SHFT                                                                  0x0

#define HWIO_IPA_ENDP_INIT_MODE_n_ADDR(n)                                                                         (IPA_CFG_REG_BASE      + 0x00000820 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_MODE_n_PHYS(n)                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000820 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_MODE_n_OFFS(n)                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000820 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_MODE_n_RMSK                                                                            0x7ffff1f7
#define HWIO_IPA_ENDP_INIT_MODE_n_MAXn                                                                                     7
#define HWIO_IPA_ENDP_INIT_MODE_n_ATTR                                                                                   0x3
#define HWIO_IPA_ENDP_INIT_MODE_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_MODE_n_ADDR(n), HWIO_IPA_ENDP_INIT_MODE_n_RMSK)
#define HWIO_IPA_ENDP_INIT_MODE_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_MODE_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_MODE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_MODE_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_MODE_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_MODE_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_MODE_n_INI(n))
#define HWIO_IPA_ENDP_INIT_MODE_n_HDR_FTCH_DISABLE_BMSK                                                           0x40000000
#define HWIO_IPA_ENDP_INIT_MODE_n_HDR_FTCH_DISABLE_SHFT                                                                 0x1e
#define HWIO_IPA_ENDP_INIT_MODE_n_PAD_EN_BMSK                                                                     0x20000000
#define HWIO_IPA_ENDP_INIT_MODE_n_PAD_EN_SHFT                                                                           0x1d
#define HWIO_IPA_ENDP_INIT_MODE_n_PIPE_REPLICATE_EN_BMSK                                                          0x10000000
#define HWIO_IPA_ENDP_INIT_MODE_n_PIPE_REPLICATE_EN_SHFT                                                                0x1c
#define HWIO_IPA_ENDP_INIT_MODE_n_BYTE_THRESHOLD_BMSK                                                              0xffff000
#define HWIO_IPA_ENDP_INIT_MODE_n_BYTE_THRESHOLD_SHFT                                                                    0xc
#define HWIO_IPA_ENDP_INIT_MODE_n_DEST_PIPE_INDEX_BMSK                                                                 0x1f0
#define HWIO_IPA_ENDP_INIT_MODE_n_DEST_PIPE_INDEX_SHFT                                                                   0x4
#define HWIO_IPA_ENDP_INIT_MODE_n_MODE_BMSK                                                                              0x7
#define HWIO_IPA_ENDP_INIT_MODE_n_MODE_SHFT                                                                              0x0

#define HWIO_IPA_ENDP_INIT_AGGR_n_ADDR(n)                                                                         (IPA_CFG_REG_BASE      + 0x00000824 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_AGGR_n_PHYS(n)                                                                         (IPA_CFG_REG_BASE_PHYS + 0x00000824 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_AGGR_n_OFFS(n)                                                                         (IPA_CFG_REG_BASE_OFFS + 0x00000824 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_AGGR_n_RMSK                                                                             0x17fffff
#define HWIO_IPA_ENDP_INIT_AGGR_n_MAXn                                                                                    16
#define HWIO_IPA_ENDP_INIT_AGGR_n_ATTR                                                                                   0x3
#define HWIO_IPA_ENDP_INIT_AGGR_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_AGGR_n_ADDR(n), HWIO_IPA_ENDP_INIT_AGGR_n_RMSK)
#define HWIO_IPA_ENDP_INIT_AGGR_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_AGGR_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_AGGR_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_AGGR_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_AGGR_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_AGGR_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_AGGR_n_INI(n))
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_HARD_BYTE_LIMIT_ENABLE_BMSK                                                 0x1000000
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_HARD_BYTE_LIMIT_ENABLE_SHFT                                                      0x18
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_FORCE_CLOSE_BMSK                                                             0x400000
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_FORCE_CLOSE_SHFT                                                                 0x16
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_SW_EOF_ACTIVE_BMSK                                                           0x200000
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_SW_EOF_ACTIVE_SHFT                                                               0x15
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_PKT_LIMIT_BMSK                                                               0x1f8000
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_PKT_LIMIT_SHFT                                                                    0xf
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_TIME_LIMIT_BMSK                                                                0x7c00
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_TIME_LIMIT_SHFT                                                                   0xa
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_BYTE_LIMIT_BMSK                                                                 0x3e0
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_BYTE_LIMIT_SHFT                                                                   0x5
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_TYPE_BMSK                                                                        0x1c
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_TYPE_SHFT                                                                         0x2
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_EN_BMSK                                                                           0x3
#define HWIO_IPA_ENDP_INIT_AGGR_n_AGGR_EN_SHFT                                                                           0x0

#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_ADDR(n)                                                                 (IPA_CFG_REG_BASE      + 0x0000082c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_PHYS(n)                                                                 (IPA_CFG_REG_BASE_PHYS + 0x0000082c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_OFFS(n)                                                                 (IPA_CFG_REG_BASE_OFFS + 0x0000082c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_RMSK                                                                           0x1
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_MAXn                                                                            16
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_ATTR                                                                           0x3
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_ADDR(n), HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_RMSK)
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_INI(n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_EN_BMSK                                                                        0x1
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_EN_n_EN_SHFT                                                                        0x0

#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_ADDR(n)                                                              (IPA_CFG_REG_BASE      + 0x00000830 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_PHYS(n)                                                              (IPA_CFG_REG_BASE_PHYS + 0x00000830 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_OFFS(n)                                                              (IPA_CFG_REG_BASE_OFFS + 0x00000830 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_RMSK                                                                     0x1f1f
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_MAXn                                                                         16
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_ATTR                                                                        0x3
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_ADDR(n), HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_RMSK)
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_INI(n))
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_SCALE_BMSK                                                               0x1f00
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_SCALE_SHFT                                                                  0x8
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_BASE_VALUE_BMSK                                                            0x1f
#define HWIO_IPA_ENDP_INIT_HOL_BLOCK_TIMER_n_BASE_VALUE_SHFT                                                             0x0

#define HWIO_IPA_ENDP_INIT_DEAGGR_n_ADDR(n)                                                                       (IPA_CFG_REG_BASE      + 0x00000834 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_PHYS(n)                                                                       (IPA_CFG_REG_BASE_PHYS + 0x00000834 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_OFFS(n)                                                                       (IPA_CFG_REG_BASE_OFFS + 0x00000834 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_RMSK                                                                          0xffff7fff
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_MAXn                                                                                   7
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_ATTR                                                                                 0x3
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_DEAGGR_n_ADDR(n), HWIO_IPA_ENDP_INIT_DEAGGR_n_RMSK)
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_DEAGGR_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_DEAGGR_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_DEAGGR_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_DEAGGR_n_INI(n))
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_MAX_PACKET_LEN_BMSK                                                           0xffff0000
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_MAX_PACKET_LEN_SHFT                                                                 0x10
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_IGNORE_MIN_PKT_ERR_BMSK                                                           0x4000
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_IGNORE_MIN_PKT_ERR_SHFT                                                              0xe
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_PACKET_OFFSET_LOCATION_BMSK                                                       0x3f00
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_PACKET_OFFSET_LOCATION_SHFT                                                          0x8
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_PACKET_OFFSET_VALID_BMSK                                                            0x80
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_PACKET_OFFSET_VALID_SHFT                                                             0x7
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_SYSPIPE_ERR_DETECTION_BMSK                                                          0x40
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_SYSPIPE_ERR_DETECTION_SHFT                                                           0x6
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_DEAGGR_HDR_LEN_BMSK                                                                 0x3f
#define HWIO_IPA_ENDP_INIT_DEAGGR_n_DEAGGR_HDR_LEN_SHFT                                                                  0x0

#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_ADDR(n)                                                                     (IPA_CFG_REG_BASE      + 0x00000838 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_PHYS(n)                                                                     (IPA_CFG_REG_BASE_PHYS + 0x00000838 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_OFFS(n)                                                                     (IPA_CFG_REG_BASE_OFFS + 0x00000838 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_RMSK                                                                               0x1
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_MAXn                                                                                16
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_ATTR                                                                               0x3
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_RSRC_GRP_n_ADDR(n), HWIO_IPA_ENDP_INIT_RSRC_GRP_n_RMSK)
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_RSRC_GRP_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_RSRC_GRP_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_RSRC_GRP_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_RSRC_GRP_n_INI(n))
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_RSRC_GRP_BMSK                                                                      0x1
#define HWIO_IPA_ENDP_INIT_RSRC_GRP_n_RSRC_GRP_SHFT                                                                      0x0

#define HWIO_IPA_ENDP_INIT_SEQ_n_ADDR(n)                                                                          (IPA_CFG_REG_BASE      + 0x0000083c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_SEQ_n_PHYS(n)                                                                          (IPA_CFG_REG_BASE_PHYS + 0x0000083c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_SEQ_n_OFFS(n)                                                                          (IPA_CFG_REG_BASE_OFFS + 0x0000083c + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_SEQ_n_RMSK                                                                                 0xffff
#define HWIO_IPA_ENDP_INIT_SEQ_n_MAXn                                                                                      7
#define HWIO_IPA_ENDP_INIT_SEQ_n_ATTR                                                                                    0x3
#define HWIO_IPA_ENDP_INIT_SEQ_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_SEQ_n_ADDR(n), HWIO_IPA_ENDP_INIT_SEQ_n_RMSK)
#define HWIO_IPA_ENDP_INIT_SEQ_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_SEQ_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_SEQ_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_SEQ_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_SEQ_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_SEQ_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_SEQ_n_INI(n))
#define HWIO_IPA_ENDP_INIT_SEQ_n_DPS_REP_SEQ_TYPE_BMSK                                                                0xf000
#define HWIO_IPA_ENDP_INIT_SEQ_n_DPS_REP_SEQ_TYPE_SHFT                                                                   0xc
#define HWIO_IPA_ENDP_INIT_SEQ_n_HPS_REP_SEQ_TYPE_BMSK                                                                 0xf00
#define HWIO_IPA_ENDP_INIT_SEQ_n_HPS_REP_SEQ_TYPE_SHFT                                                                   0x8
#define HWIO_IPA_ENDP_INIT_SEQ_n_DPS_SEQ_TYPE_BMSK                                                                      0xf0
#define HWIO_IPA_ENDP_INIT_SEQ_n_DPS_SEQ_TYPE_SHFT                                                                       0x4
#define HWIO_IPA_ENDP_INIT_SEQ_n_HPS_SEQ_TYPE_BMSK                                                                       0xf
#define HWIO_IPA_ENDP_INIT_SEQ_n_HPS_SEQ_TYPE_SHFT                                                                       0x0

#define HWIO_IPA_ENDP_STATUS_n_ADDR(n)                                                                            (IPA_CFG_REG_BASE      + 0x00000840 + 0x70 * (n))
#define HWIO_IPA_ENDP_STATUS_n_PHYS(n)                                                                            (IPA_CFG_REG_BASE_PHYS + 0x00000840 + 0x70 * (n))
#define HWIO_IPA_ENDP_STATUS_n_OFFS(n)                                                                            (IPA_CFG_REG_BASE_OFFS + 0x00000840 + 0x70 * (n))
#define HWIO_IPA_ENDP_STATUS_n_RMSK                                                                                    0x33f
#define HWIO_IPA_ENDP_STATUS_n_MAXn                                                                                       16
#define HWIO_IPA_ENDP_STATUS_n_ATTR                                                                                      0x3
#define HWIO_IPA_ENDP_STATUS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_STATUS_n_ADDR(n), HWIO_IPA_ENDP_STATUS_n_RMSK)
#define HWIO_IPA_ENDP_STATUS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_STATUS_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_STATUS_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_STATUS_n_ADDR(n),val)
#define HWIO_IPA_ENDP_STATUS_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_STATUS_n_ADDR(n),mask,val,HWIO_IPA_ENDP_STATUS_n_INI(n))
#define HWIO_IPA_ENDP_STATUS_n_STATUS_PKT_SUPRESS_BMSK                                                                 0x200
#define HWIO_IPA_ENDP_STATUS_n_STATUS_PKT_SUPRESS_SHFT                                                                   0x9
#define HWIO_IPA_ENDP_STATUS_n_STATUS_LOCATION_BMSK                                                                    0x100
#define HWIO_IPA_ENDP_STATUS_n_STATUS_LOCATION_SHFT                                                                      0x8
#define HWIO_IPA_ENDP_STATUS_n_STATUS_ENDP_BMSK                                                                         0x3e
#define HWIO_IPA_ENDP_STATUS_n_STATUS_ENDP_SHFT                                                                          0x1
#define HWIO_IPA_ENDP_STATUS_n_STATUS_EN_BMSK                                                                            0x1
#define HWIO_IPA_ENDP_STATUS_n_STATUS_EN_SHFT                                                                            0x0

#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_ADDR(n)                                                                      (IPA_CFG_REG_BASE      + 0x00000848 + 0x70 * (n))
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_PHYS(n)                                                                      (IPA_CFG_REG_BASE_PHYS + 0x00000848 + 0x70 * (n))
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_OFFS(n)                                                                      (IPA_CFG_REG_BASE_OFFS + 0x00000848 + 0x70 * (n))
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_RMSK                                                                               0xff
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_MAXn                                                                                  7
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_ATTR                                                                                0x2
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_SRC_ID_WRITE_n_ADDR(n),val)
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_SRC_ID_WRITE_VALUE_BMSK                                                            0xff
#define HWIO_IPA_ENDP_SRC_ID_WRITE_n_SRC_ID_WRITE_VALUE_SHFT                                                             0x0

#define HWIO_IPA_ENDP_SRC_ID_READ_n_ADDR(n)                                                                       (IPA_CFG_REG_BASE      + 0x0000084c + 0x70 * (n))
#define HWIO_IPA_ENDP_SRC_ID_READ_n_PHYS(n)                                                                       (IPA_CFG_REG_BASE_PHYS + 0x0000084c + 0x70 * (n))
#define HWIO_IPA_ENDP_SRC_ID_READ_n_OFFS(n)                                                                       (IPA_CFG_REG_BASE_OFFS + 0x0000084c + 0x70 * (n))
#define HWIO_IPA_ENDP_SRC_ID_READ_n_RMSK                                                                                0xff
#define HWIO_IPA_ENDP_SRC_ID_READ_n_MAXn                                                                                   7
#define HWIO_IPA_ENDP_SRC_ID_READ_n_ATTR                                                                                 0x1
#define HWIO_IPA_ENDP_SRC_ID_READ_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_SRC_ID_READ_n_ADDR(n), HWIO_IPA_ENDP_SRC_ID_READ_n_RMSK)
#define HWIO_IPA_ENDP_SRC_ID_READ_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_SRC_ID_READ_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_SRC_ID_READ_n_SRC_ID_READ_VALUE_BMSK                                                              0xff
#define HWIO_IPA_ENDP_SRC_ID_READ_n_SRC_ID_READ_VALUE_SHFT                                                               0x0

#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_ADDR(n)                                                                   (IPA_CFG_REG_BASE      + 0x00000850 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_PHYS(n)                                                                   (IPA_CFG_REG_BASE_PHYS + 0x00000850 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_OFFS(n)                                                                   (IPA_CFG_REG_BASE_OFFS + 0x00000850 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_RMSK                                                                             0x1
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_MAXn                                                                               7
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_ATTR                                                                             0x3
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CONN_TRACK_n_ADDR(n), HWIO_IPA_ENDP_INIT_CONN_TRACK_n_RMSK)
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CONN_TRACK_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_CONN_TRACK_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_CONN_TRACK_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_CONN_TRACK_n_INI(n))
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_CONN_TRACK_EN_BMSK                                                               0x1
#define HWIO_IPA_ENDP_INIT_CONN_TRACK_n_CONN_TRACK_EN_SHFT                                                               0x0

#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_ADDR(n)                                                             (IPA_CFG_REG_BASE      + 0x00000860 + 0x70 * (n))
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_PHYS(n)                                                             (IPA_CFG_REG_BASE_PHYS + 0x00000860 + 0x70 * (n))
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_OFFS(n)                                                             (IPA_CFG_REG_BASE_OFFS + 0x00000860 + 0x70 * (n))
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_RMSK                                                                0xfc00fc00
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_MAXn                                                                        16
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_ATTR                                                                       0x3
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_ADDR(n), HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_RMSK)
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_ADDR(n),val)
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_ADDR(n),mask,val,HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_INI(n))
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_IPA_RED_MARKER_CFG_BMSK                                             0xfc000000
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_IPA_RED_MARKER_CFG_SHFT                                                   0x1a
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_IPA_YELLOW_MARKER_CFG_BMSK                                              0xfc00
#define HWIO_IPA_ENDP_YELLOW_RED_MARKER_CFG_n_IPA_YELLOW_MARKER_CFG_SHFT                                                 0xa

#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ADDR(n)                                                                  (IPA_CFG_REG_BASE      + 0x00000864 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_PHYS(n)                                                                  (IPA_CFG_REG_BASE_PHYS + 0x00000864 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_OFFS(n)                                                                  (IPA_CFG_REG_BASE_OFFS + 0x00000864 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_RMSK                                                                            0x3
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_MAXn                                                                             16
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ATTR                                                                            0x1
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ADDR(n), HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_RMSK)
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ENDP_DELAY_STATUS_BMSK                                                          0x2
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ENDP_DELAY_STATUS_SHFT                                                          0x1
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ENDP_SUSPEND_STATUS_BMSK                                                        0x1
#define HWIO_IPA_ENDP_INIT_CTRL_STATUS_n_ENDP_SUSPEND_STATUS_SHFT                                                        0x0

#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_ADDR(n)                                                                     (IPA_CFG_REG_BASE      + 0x00000868 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_PHYS(n)                                                                     (IPA_CFG_REG_BASE_PHYS + 0x00000868 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_OFFS(n)                                                                     (IPA_CFG_REG_BASE_OFFS + 0x00000868 + 0x70 * (n))
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_RMSK                                                                               0x1
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_MAXn                                                                                16
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_ATTR                                                                               0x3
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_INI(n)        \
        in_dword_masked(HWIO_IPA_ENDP_INIT_PROD_CFG_n_ADDR(n), HWIO_IPA_ENDP_INIT_PROD_CFG_n_RMSK)
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_INMI(n,mask)    \
        in_dword_masked(HWIO_IPA_ENDP_INIT_PROD_CFG_n_ADDR(n), mask)
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_OUTI(n,val)    \
        out_dword(HWIO_IPA_ENDP_INIT_PROD_CFG_n_ADDR(n),val)
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_OUTMI(n,mask,val) \
        out_dword_masked_ns(HWIO_IPA_ENDP_INIT_PROD_CFG_n_ADDR(n),mask,val,HWIO_IPA_ENDP_INIT_PROD_CFG_n_INI(n))
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_TX_SEL_BMSK                                                                        0x1
#define HWIO_IPA_ENDP_INIT_PROD_CFG_n_TX_SEL_SHFT                                                                        0x0

#define HWIO_IPA_SNIFFER_QMB_SEL_ADDR                                                                             (IPA_CFG_REG_BASE      + 0x00001800)
#define HWIO_IPA_SNIFFER_QMB_SEL_PHYS                                                                             (IPA_CFG_REG_BASE_PHYS + 0x00001800)
#define HWIO_IPA_SNIFFER_QMB_SEL_OFFS                                                                             (IPA_CFG_REG_BASE_OFFS + 0x00001800)
#define HWIO_IPA_SNIFFER_QMB_SEL_RMSK                                                                                    0x1
#define HWIO_IPA_SNIFFER_QMB_SEL_ATTR                                                                                    0x3
#define HWIO_IPA_SNIFFER_QMB_SEL_IN          \
        in_dword_masked(HWIO_IPA_SNIFFER_QMB_SEL_ADDR, HWIO_IPA_SNIFFER_QMB_SEL_RMSK)
#define HWIO_IPA_SNIFFER_QMB_SEL_INM(m)      \
        in_dword_masked(HWIO_IPA_SNIFFER_QMB_SEL_ADDR, m)
#define HWIO_IPA_SNIFFER_QMB_SEL_OUT(v)      \
        out_dword(HWIO_IPA_SNIFFER_QMB_SEL_ADDR,v)
#define HWIO_IPA_SNIFFER_QMB_SEL_OUTM(m,v) \
        out_dword_masked_ns(HWIO_IPA_SNIFFER_QMB_SEL_ADDR,m,v,HWIO_IPA_SNIFFER_QMB_SEL_IN)
#define HWIO_IPA_SNIFFER_QMB_SEL_SNIF_QMB_SEL_BMSK                                                                       0x1
#define HWIO_IPA_SNIFFER_QMB_SEL_SNIF_QMB_SEL_SHFT                                                                       0x0

#endif /* __IPA_HWIO_H__ */
