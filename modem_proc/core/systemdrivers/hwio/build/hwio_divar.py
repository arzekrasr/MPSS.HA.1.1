#!/usr/bin/env python
#===========================================================================
#
#  @file hwio_nicobar.py
#  @brief HWIO config file for the HWIO generation scripts for Nicobar.
#
#  This file can be invoked by calling:
#
#    HWIOGen.py --cfg=hwio_sd.py --flat=..\..\..\api\systemdrivers\hwio\nicobar\ARM_ADDRESS_FILE.FLAT
#
#  ===========================================================================
#
#  Copyright (c) 2018 Qualcomm Technologies Incorporated.
#  All Rights Reserved.
#  QUALCOMM Proprietary and Confidential.
#
#  ===========================================================================
#
#  $Header: //components/rel/core.mpss/10.0/systemdrivers/hwio/build/hwio_divar.py#1 $
#  $DateTime: 2021/04/07 23:52:28 $
#  $Author: pwbldsvc $
#
#  ===========================================================================
CHIPSET = 'divar'

# ============================================================================
# HWIO_BASE_FILES
# ============================================================================

bases = [
  'RPM_SS_MSG_RAM_START_ADDRESS',
  'RPM',
  'BOOT_ROM',
  'CLK_CTL',
  'CORE_TOP_CSR',
  'CRYPTO0_CRYPTO_TOP',
  'DDR_SS',
  'IPA_0_IPA_WRAPPER',
  'MSS_TOP',
  'MSS_L2_CFG',
  'OCIMEM_WRAPPER_CSR',
  'PERIPH_SS_SDC1_SDCC5_TOP',
  'PRNG_CFG_PRNG_TOP',
  'QC_DCC_KAMORTA_12KB4LL',
  'QDSS_SOC_DBG',
  'QM_MPU_CFG_QM_MPU_WRAPPER',
  'QUPV3_0_QUPV3_ID_3',
  'SECURITY_CONTROL',
  #'SPDM_WRAPPER_TOP', moved inside QDSS_SOC_DBG 
  'SYSTEM_NOC',
  'CONFIG_NOC',
  'TLMM',
  'UFS_MEM_UFS_2LANE_G3_REGS',
  'WCSS_WRAPPER',
  'RAMBLUR_PIMEM',
  'MAPSS',
  'PMIC_ARB',
  'CNOC_SNOC_MS_MPU_CFG',
  'CNOC_MS_MPU_CFG',
  'SNOC_A2NOC_MS_MPU_CFG', 
  'SNOC_BOOTIMEM_SS_MPU_CFG',
  'SNOC_MSSNAV_MS_MPU_CFG',
  'SNOC_BOOTIMEM_SS_MPU_CFG',
  'MDSP_MPU_CFG_MPU32Q2N7S1V0_16_CL36M35L12_AHB', 
] 

base_resize = {
  'RPM_SS_MSG_RAM_START_ADDRESS':        0x7000,
  'MSS_TOP':                             0x580000,  
  'OCIMEM_WRAPPER_CSR':                  0x6000,
  'QUPV3_0_QUPV3_ID_3':                  0xC7000,
  'PMIC_ARB':                            0x23A0000,
}

# Define the base files.  This is complicated by the fact that the MODEM and
# MODEM_TOP regions are manually mapped in the cust_config.xml file due to more
# complex virtual memory requirements.  We still need to allow getting the base
# addresses via the HWIO DAL and msmhwiobase.h, so we use fixed virtual
# addresses in msmhwiobase.h and remove them from the msmhwioplat.xml file.
HWIO_BASE_FILES = [
  {
    'filename': '../../../api/systemdrivers/hwio/' + CHIPSET + '/msmhwiobase.h',
    'bases': bases,
    'map-type': 'qurt-opt',
    'virtual-address-start': 0xA0000000,
    'virtual-address-end':   0xAFFFFFFF,
    'resize': base_resize,
    'qurt-memsection-filename': '../../../api/systemdrivers/hwio/' + CHIPSET + '/msmhwioplat.xml',
    'qurt-memsection-attributes': {
                                    'RPM':          'user_mode="true"',
                                    'CLK_CTL':      'tlb_lock="boot" glob="1"',
                                    'CORE_TOP_CSR': 'user_mode="true"',
                                    'PERIPH_SS':    'tlb_lock="boot" glob="1"',
                                    'WCSS_WRAPPER': 'user_mode="true"',
                                    'MAPSS' : 'user_mode="true"',
                                  },
    'default-cache-policy': 'device',
    'devcfg-filename': '../../../settings/systemdrivers/hwio/config/' + CHIPSET + '/HWIOBaseMap.c',
    'check-sizes': True,
    'check-for-overlaps': True,

    'fixed-virtual-address': { 'MSS_TOP': 0xEC000000 },
    'skip-memsection': ['MSS_TOP'],
    'cache-policy': {'MSS_L2_CFG': 'uncached'},
  }
]

HWIO_EXTRA_BASES = [
  ['MSS_L2_CFG_BASE', 0x65a0000, 0x1000],
  # ['HWKM_MASTER_CFG_KEYMANAGER_MASTER_REGS_BASE', 0x4440000, 0x20000], 
  # ['PKA_WRAPPER_BASE',0x01980000, 0x71280], 
  # ['QPIC_QPIC_XPU3_BASE',0x04840000,0x40000], 
  #['SNOC_MSS_NAV_CE_MPU_CFG_MPU32Q2N7S1V0_8_CL36M35L12_AHB_BASE', 0x0C000000, 0x1400],
  #['SNOC_BOOT_IMEM_SS_MPU_CFG_MPU32Q2N7S1V0_4_CL36M26L12_AHB_BASE', 0x0C006000, 0x1200],
]


# ============================================================================
# HWIO_T32VIEW_FILES
# ============================================================================

HWIO_T32VIEW_FILES = [
  {
    'symbol-filename': '../scripts/' + CHIPSET + '/hwio.cmm',
    'limit-array-size': [ 10, 4 ],
    'per-filename': '../scripts/' + CHIPSET + '/hwioreg',
    'filter-exclude': ['RESERVED', 'DUMMY']
  },
]

# ============================================================================
# Main
#
# Entry point when invoking this directly.
# ============================================================================

if __name__ == "__main__":
  import sys, os
  from subprocess import call

  flat_path = '../../../api/systemdrivers/hwio/{}/ARM_ADDRESS_FILE.FLAT'.format(CHIPSET)
  if os.name == 'nt':
    hwio_path = r'\\ben\corebsp_labdata_0001\sysdrv\hwio\HWIOGen.py'
  else:
    hwio_path = r'/net/ben/vol/eng_asw_labdata_0001/corebsp_labdata_0001/sysdrv/hwio/HWIOGen.py'

  call(['python', hwio_path, '--cfg', __file__, '--flat', flat_path] + sys.argv[1:])
