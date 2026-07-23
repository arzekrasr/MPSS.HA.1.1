#!/usr/bin/env python

CC_CLOCK_FLAGS = {
  'WCSS_CC': ['EXPLICIT_ACCESS_ONLY'],
}

CLOCK_FLAGS = {
  'clk_bus_timeout':        ['SUPPRESSIBLE'],
  'clk_bus_uim0':           ['SUPPRESSIBLE'],
  'clk_bus_uim1':           ['SUPPRESSIBLE'],
  'clk_src_bus_mss_config': ['SUPPRESSIBLE'],
  'clk_src_q6':             ['SUPPRESSIBLE'],
  'clk_xo_rscc':            ['SUPPRESSIBLE'],
  'gcc_wcss_ahb_s0_clk':    ['SUPPRESSIBLE'],
}


PLL_DISABLE_MODE = {
  'offline_pll': 'STANDBY',
}


HAL_CONTROL = {
  'clk_src_q6': 'HAL_clk_mMSSQ6ClockDomainControl',
  'gpll0':      'HAL_clk_GPLLStubPLLControl',
}


DB_OVERRIDE = {
  'GCC': {
    'cbc': {
      'gcc_rx2_qlink_clkref_en': { 'd_registers': {'cbcr_name': 'GCC_RX2_QLINK_CLKREF_EN'}, 'd_sw_owner': {'MSS': 'RW'} },
      'gcc_rx3_modem_clkref_en': { 'd_registers': {'cbcr_name': 'GCC_RX3_MODEM_CLKREF_EN'}, 'd_sw_owner': {'MSS': 'RW'} },
    },
  },

  'MSS_CC': {
    'rcg': {
      'clk_src_q6': {
        'volt_rail_core': 'VDD_MSS_Q6',
      },
    },
  },
}


DEBUG_MUX_OVERRIDE = {
  'MSS_CC_Q6': { 'inputs': {'clk_src_q6': 0x1} },
}


NPA_RESOURCES = {
  '/clk/mss/config_bus': { 'clock': 'clk_bus_config', 'init_state': 75000},
}


CLOCKDRIVERGEN_CONFIG = {
  'target': 'sdm855',
  'filter_warning': 'sw',
  'db_override': DB_OVERRIDE,
  'debug_mux_override': DEBUG_MUX_OVERRIDE,

  'generators': [{
    'type': 'dalclock',
    'output_dir': '..',

    'options': {
      'env': 'mss',
      'clock_flags': CLOCK_FLAGS,
      'cc_clock_flags': CC_CLOCK_FLAGS,
      'pll_disable_mode': PLL_DISABLE_MODE,
      'hal_ctl_structs': HAL_CONTROL,
      'npa_resources': NPA_RESOURCES,
      'rename': { 'vdd_modem': 'vdd_mss' },
      'driver_flags': ['LOG_CLOCK_FREQ_CHANGE', 'LOG_SOURCE_STATE_CHANGE'],
    },
  }],
}


if __name__ == "__main__":
  import sys, os
  from subprocess import call

  if os.name == 'nt':
    clockdrivergen_path = r'\\ben\corebsp_labdata_0001\sysdrv\clockdrivergen\bin\clockdrivergen.py'
  else:
    clockdrivergen_path = r'/net/ben/vol/eng_asw_labdata_0001/corebsp_labdata_0001/sysdrv/clockdrivergen/bin/clockdrivergen.py'

  call(['python', clockdrivergen_path, '--cfg', __file__] + sys.argv[1:])

