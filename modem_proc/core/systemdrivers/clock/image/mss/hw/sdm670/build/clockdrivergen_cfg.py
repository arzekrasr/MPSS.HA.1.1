#!/usr/bin/env python

CC_CLOCK_FLAGS = {

}

CLOCK_FLAGS = {
  'clk_bus_rbcpr':          ['SUPPRESSIBLE'],
  'clk_bus_slave_timeout':  ['SUPPRESSIBLE'],
  'clk_bus_uim0':           ['SUPPRESSIBLE'],
  'clk_bus_uim1':           ['SUPPRESSIBLE'],
  'clk_bus_uim2':           ['SUPPRESSIBLE'],
  'clk_bus_uim3':           ['SUPPRESSIBLE'],
  'clk_rbcpr_ref':          ['SUPPRESSIBLE'],
  'clk_src_bus_mss_config': ['SUPPRESSIBLE'],
  'clk_src_q6':             ['SUPPRESSIBLE'],
  'clk_xo_rscc':            ['SUPPRESSIBLE'],
  'gcc_wcss_ahb_s0_clk':    ['SUPPRESSIBLE'],
}


PLL_DISABLE_MODE = {
  'offline_pll': 'STANDBY',
}


PLL_CONFIG_FLAGS = {
  'gpll6': ['EVEN_OUTPUT_ENABLE'], # Output not used internally, but used by modem team.
}


HAL_CONTROL = {
  'clk_src_q6':       'HAL_clk_mMSSQ6ClockDomainControl',
  'clk_src_uim0_mnd': 'HAL_clk_mMSSUIMClockDomainControl',
  'clk_src_uim1_mnd': 'HAL_clk_mMSSUIMClockDomainControl',
  'clk_src_uim2_mnd': 'HAL_clk_mMSSUIMClockDomainControl',
  'clk_src_uim3_mnd': 'HAL_clk_mMSSUIMClockDomainControl',
  'gpll0':            'HAL_clk_GPLLStubPLLControl',
}


DB_OVERRIDE = {
  'GCC': {
    'cbc': {
      'gcc_rx2_qlink_clkref_en': { 'd_registers': {'cbcr_name': 'GCC_RX2_QLINK_CLKREF_EN'}, 'd_sw_owner': {'MSS': 'RW'} },
      'gcc_rx3_modem_clkref_en': { 'd_registers': {'cbcr_name': 'GCC_RX3_MODEM_CLKREF_EN'}, 'd_sw_owner': {'MSS': 'RW'} },
    },
  },

  'MSS_CC': {
    'mux': {
      'clk_src_bus_mss_config': { 
        '__clockdrivergen_list_category': 'rcg',
        'd_registers': {
          'cmd_rcgr_name': 'MSS_BUS_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_BUS_CFG_RCGR',
        },
      },

      'clk_q6': {
        '__clockdrivergen_list_category': 'cbc',
      },
    },

    'rcg': {
      'clk_src_q6': {
        #TODO: Get this updated in the HW database.
        'volt_rail_core': 'VDD_MSS_Q6',
      },
    },

    'cdiv': {
      'clk_src_uim_card0_prediv': {
        '__clockdrivergen_list_category': 'rcg',
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM0_SRC_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM0_SRC_CFG_RCGR',
        },
      },
      'clk_src_uim_card1_prediv': {
        '__clockdrivergen_list_category': 'rcg',
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM1_SRC_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM1_SRC_CFG_RCGR',
        },
      },
      'clk_src_uim_card2_prediv': {
        '__clockdrivergen_list_category': 'rcg',
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM2_SRC_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM2_SRC_CFG_RCGR',
        },
      },
      'clk_src_uim_card3_prediv': {
        '__clockdrivergen_list_category': 'rcg',
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM3_SRC_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM3_SRC_CFG_RCGR',
        },
      },
    },

    'cbc': {
      'clk_axi_dma': {
        'l_master': ['gcc_mss_nav_ce_axi_clk_src'],
        'dbg_mux_sel': '0x280',
        'd_registers': {
          'cbcr_name': 'MSS_AXI_DMA_CBCR',
        },
      },
    },

    'ext': {
      'clk_axi_crypto': {
        '__clockdrivergen_list_category': 'cbc',
        'l_master': ['gcc_mss_nav_ce_axi_clk_src'],
        'd_registers': {
          'cbcr_name': 'MSS_AXI_CRYPTO_CBCR',
        },
      },
    },
  },
}


DEBUG_MUX_OVERRIDE = {
  'MSS_CC_Q6': { 'inputs': {'clk_q6': 0x1} },
}


NPA_RESOURCES = {
  '/clk/mss/config_bus': { 'clock': 'clk_bus_config', 'init_state': 75000},
}


CLOCKDRIVERGEN_CONFIG = {
  'target': 'sdm845',
  'filter_warning': 'sw',
  'db_override': DB_OVERRIDE,
  'debug_mux_override': DEBUG_MUX_OVERRIDE,
  'chip_aliases': ['napaliq_1.0'],
   'chip_release': {
   'napaliq_1.0': 'napaliq_v1.0_p3q2r103_MTO_INCR',
 },
  'generators': [{
    'type': 'dalclock',
    'output_dir': '.',

    'options': {
      'env': 'mss',
      'clock_flags': CLOCK_FLAGS,
      'cc_clock_flags': CC_CLOCK_FLAGS,
      'pll_config_flags': PLL_CONFIG_FLAGS,
      'pll_disable_mode': PLL_DISABLE_MODE,
      'hal_ctl_structs': HAL_CONTROL,
      'npa_resources': NPA_RESOURCES,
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

