#!/usr/bin/env python

CC_CLOCK_FLAGS = {}

CLOCK_FLAGS = {
  'clk_bus_timeout':        ['SUPPRESSIBLE'],
  'clk_bus_uim0':           ['SUPPRESSIBLE'],
  'clk_bus_uim1':           ['SUPPRESSIBLE'],
  'clk_src_bus_mss_config': ['SUPPRESSIBLE'],
  'clk_src_q6':             ['SUPPRESSIBLE'],
  'clk_xo_rscc':            ['SUPPRESSIBLE'],
  'offline_pll':            ['SUPPORTS_SLEWING'],
  'qdsp6ss_pll':            ['SUPPORTS_SLEWING'],
  'gpll0':                  ['STUB_HW_RUMI'],
  'gpll1':                  ['STUB_HW_RUMI'],
  'gpll2':                  ['STUB_HW_RUMI'],
  'gpll3':                  ['STUB_HW_RUMI'],
  'gpll4':                  ['STUB_HW_RUMI'],
  'gpll5':                  ['STUB_HW_RUMI'],
}


PLL_CONFIG_FLAGS = {}


HAL_CONTROL = {}


DB_OVERRIDE = {
  'GCC': {
    'cbc': {
      'gcc_rx2_qlink_clkref_en': {
        'd_registers': {'cbcr_name': 'GCC_RX2_QLINK_CLKREF_EN'},
        'd_sw_owner':  {'MSS': 'RW'},
      },
    },
  },
  'MSS_CC': {
    'rcg': {
      'clk_src_q6': {'d_registers': {'cmd_rcgr_name': 'MSS_QDSP6SS_CORE_CMD_RCGR'}},
    }
  },

  'NAV_CC': {
    'pll': {
      'nav_cc_pll4_pll': {
        'volt_rail_core': 'VDD_MODEM',
        'volt_rail_clk_cell': 'VDD_MODEM',
      }
    }
  }
}


DEBUG_MUX_OVERRIDE = {}


NPA_RESOURCES = {
  '/clk/mss/config_bus': { 'clock': 'clk_bus_config', 'init_state': 150000},
}


CLOCKDRIVERGEN_CONFIG = {
  'target': 'sdx24',
  'filter_warning': 'sw',
  'db_override': DB_OVERRIDE,
  'debug_mux_override': DEBUG_MUX_OVERRIDE,
  'chip_release': {'chiron_1.0': 'chiron_v1.0_p2q1r52'},

  'generators': [{
    'type': 'dalclock',
    'output_dir': '..',

    'options': {
      'env': 'mss',
      'clock_flags': CLOCK_FLAGS,
      'cc_clock_flags': CC_CLOCK_FLAGS,
      'pll_config_flags': PLL_CONFIG_FLAGS,
      'hal_ctl_structs': HAL_CONTROL,
      'npa_resources': NPA_RESOURCES,
      'driver_flags': ['LOG_CLOCK_FREQ_CHANGE', 'LOG_SOURCE_STATE_CHANGE'],
      'rename': {
        'vdd_modem': 'vdd_mss',
      },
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

