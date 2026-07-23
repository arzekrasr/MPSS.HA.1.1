#!/usr/bin/env python

CC_CLOCK_FLAGS = {
}

CLOCK_FLAGS = {
  'gpll0'                 : ['READ_ONLY'],
  'gpll6'                 : ['READ_ONLY'],
  'offline_pll'           : ['SUPPORTS_SLEWING'],
  'qdsp6ss_pll'           : ['SUPPORTS_SLEWING'],
  'clk_src_q6'            : ['SUPPRESSIBLE'],
  'clk_src_bus_mss_config': ['SUPPRESSIBLE'],
  'clk_rbcpr_ref'         : ['SUPPRESSIBLE'],
  'gcc_wcss_ahb_s0_clk'   : ['SUPPRESSIBLE'],
  'clk_bus_uim0'          : ['SUPPRESSIBLE'],
  'clk_bus_uim1'          : ['SUPPRESSIBLE'],
  'clk_bus_uim2'          : ['SUPPRESSIBLE'],
  'clk_bus_uim3'          : ['SUPPRESSIBLE'],
  'clk_bus_rbcpr'         : ['SUPPRESSIBLE'],
  'clk_bus_slave_timeout' : ['SUPPRESSIBLE'],
  'clk_xo_rscc'           : ['SUPPRESSIBLE'],
}

PLL_CONFIG_FLAGS = {
  'offline_pll' : ['EARLY_OUTPUT_ENABLE'], # Output not used internally, but used by modem team.
  'gpll6'       : ['AUX_OUTPUT_ENABLE'],   # Output not used internally, but used by modem team.
  'nav_pll4_pll': ['AUX_OUTPUT_ENABLE'],   # Output not used internally, but used by modem team.
}

PLL_DISABLE_MODE = {
  'offline_pll' : 'STANDBY',
  'nav_pll4_pll': 'NORMAL',
}


HAL_CONTROL = {
  'clk_src_q6'             : 'HAL_clk_mMSSQ6ClockDomainControl',
  'clk_src_uim0_mnd'       : 'HAL_clk_mMSSUIMClockDomainControl',
  'clk_src_uim1_mnd'       : 'HAL_clk_mMSSUIMClockDomainControl',
  'clk_src_uim2_mnd'       : 'HAL_clk_mMSSUIMClockDomainControl',
  'clk_src_uim3_mnd'       : 'HAL_clk_mMSSUIMClockDomainControl',
  'gpll0'                  : 'HAL_clk_GPLLStubPLLControl',
  'gcc_rx4_qlink_clkref_en': 'HAL_clk_mQlinkClkRefControl',
}


DB_OVERRIDE = {
  'GCC': {
    'cbc': {
      'gcc_rx4_qlink_clkref_en': { 'd_registers': {'cbcr_name': 'GCC_RX4_QLINK_CLKREF_EN'}, 'd_sw_owner': {'MSS': 'RW'} },
    },
  },

  'NAV_CC': {
    'pll': {
      'nav_pll4_pll': {
        'volt_rail_clk_cell': 'VDD_CX',
        'volt_rail_core': 'VDD_CX',
      },
    },
  },

  'MSS_CC': {
    'pll': {
      'offline_pll': {
        'volt_rail_clk_cell': 'VDD_MX',
        'volt_rail_core': 'VDD_MX',
        'd_registers': {
          'mode_name': 'MSS_OFFLINE_PLL_MODE',
        },
      },
      'qdsp6ss_pll': {
        'd_registers': {
          'mode_name': 'MSS_QDSP6SS_PLL_MODE',
        },
      },
    },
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
        'd_registers': {
          'cmd_rcgr_name': 'MSS_QDSP6SS_CORE_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_QDSP6SS_CORE_CFG_RCGR',
        },
      },
      'clk_src_bit_coxm_mnd': {
        'd_registers': {
          'cmd_rcgr_name': 'MSS_BIT_COXM_MND_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_BIT_COXM_MND_CFG_RCGR',
        },
      },
      'clk_src_uim0_mnd': {
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM0_MND_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM0_MND_CFG_RCGR',
        },
      },
      'clk_src_uim1_mnd': {
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM1_MND_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM1_MND_CFG_RCGR',
        },
      },
      'clk_src_uim2_mnd': {
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM2_MND_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM2_MND_CFG_RCGR',
        },
      },
      'clk_src_uim3_mnd': {
        'd_registers': {
          'cmd_rcgr_name': 'MSS_UIM3_MND_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_UIM3_MND_CFG_RCGR',
        },
      },
      'clk_src_rffe_tp': {
        'd_registers': {
          'cmd_rcgr_name': 'MSS_RFFE_TP_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_RFFE_TP_CFG_RCGR',
        },
      },
      'clk_src_rbcpr_ref': {
        'd_registers': {
          'cmd_rcgr_name': 'MSS_RBCPR_REF_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_RBCPR_REF_CFG_RCGR',
        },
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
      'clk_xo_mdm': {
        'd_registers': {
          'cbcr_name': 'MSS_XO_MDM_CBCR',
        },
      },
      'clk_xo_nav': {
        'd_registers': {
          'cbcr_name': 'MSS_XO_NAV_CBCR',
        },
      },
      'clk_xo_rscc': {
        'd_registers': {
          'cbcr_name': 'MSS_XO_RSCC_CBCR',
        },
      },
      'clk_card_src_uim0': {
        'd_registers': {
          'cbcr_name': 'MSS_CARD_SRC_UIM0_CBCR',
        },
      },
      'clk_card_src_uim1': {
        'd_registers': {
          'cbcr_name': 'MSS_CARD_SRC_UIM1_CBCR',
        },
      },
      'clk_card_src_uim2': {
        'd_registers': {
          'cbcr_name': 'MSS_CARD_SRC_UIM2_CBCR',
        },
      },
      'clk_card_src_uim3': {
        'd_registers': {
          'cbcr_name': 'MSS_CARD_SRC_UIM3_CBCR',
        },
      },
      'clk_mss_rffe_tp': {
        'd_registers': {
          'cbcr_name': 'MSS_RFFE_TP_CBCR',
        },
      },
      'clk_uart_bit_uim0': {
        'd_registers': {
          'cbcr_name': 'MSS_UART_BIT_UIM0_CBCR',
        },
      },
      'clk_uart_bit_uim1': {
        'd_registers': {
          'cbcr_name': 'MSS_UART_BIT_UIM1_CBCR',
        },
      },
      'clk_uart_bit_uim2': {
        'd_registers': {
          'cbcr_name': 'MSS_UART_BIT_UIM2_CBCR',
        },
      },
      'clk_uart_bit_uim3': {
        'd_registers': {
          'cbcr_name': 'MSS_UART_BIT_UIM3_CBCR',
        },
      },
      'clk_rbcpr_ref': {
        'd_registers': {
          'cbcr_name': 'MSS_RBCPR_REF_CBCR',
        },
      },
      'clk_bus_uim0': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_UIM0_CBCR',
        },
      },
      'clk_bus_uim1': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_UIM1_CBCR',
        },
      },
      'clk_bus_uim2': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_UIM2_CBCR',
        },
      },
      'clk_bus_uim3': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_UIM3_CBCR',
        },
      },
      'clk_bus_stmr': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_STMR_CBCR',
        },
      },
      'clk_bus_slave_timeout': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_SLAVE_TIMEOUT_CBCR',
        },
      },
      'clk_bus_rscc': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_RSCC_CBCR',
        },
      },
      'clk_bus_rfc': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_RFC_CBCR',
        },
      },
      'clk_bus_rbcpr': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_RBCPR_CBCR',
        },
      },
      'clk_bus_q6': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_Q6SS_CBCR',
        },
      },
      'clk_bus_nav': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_NAV_CBCR',
        },
      },
      'clk_bus_mgpi': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_MGPI_CBCR',
        },
      },
      'clk_bus_crypto': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_CRYPTO_CBCR',
        },
      },
      'clk_bus_coxm': {
        'd_registers': {
          'cbcr_name': 'MSS_BUS_COXM_CBCR',
        },
      },
      'clk_bit_coxm': {
        'd_registers': {
          'cbcr_name': 'MSS_BIT_COXM_CBCR',
        },
      },
      'clk_axi_mnoc': {
        'd_registers': {
          'cbcr_name': 'MSS_AXI_MNOC_CBCR',
        },
      },
      'clk_axi_nav_sample': {
        'd_registers': {
          'cbcr_name': 'MSS_AXI_NAV_SAMPLE_CBCR',
        },
      },
      'clk_axi_nav': {
        'd_registers': {
          'cbcr_name': 'MSS_AXI_NAV_CBCR',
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
  'GCC': { 'div': 4 },
  'MSS_CC_Q6': { 'inputs': {'clk_q6': 0x1} },
}

NPA_RESOURCES = {
  '/clk/mss/config_bus': { 'clock': 'clk_bus_config', 'init_state': 75000},
}

CLOCKDRIVERGEN_CONFIG = {
  'target': 'sm6150',
  'filter_warning': 'sw',
  'db_override': DB_OVERRIDE,
  'debug_mux_override': DEBUG_MUX_OVERRIDE,
  'chip_aliases': ['talos_1.0'],
  'generators': [{
    'type': 'dalclock',
    'output_dir': '.',

    'options': {
      'env': 'mss',
      'include_HALclkPLLSettings.h': True,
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

  dir_path = os.path.dirname(os.path.realpath(__file__))

  if os.name == 'nt':
    clockdrivergen_path = dir_path + '\clockdrivergen.py'
  else:
    clockdrivergen_path = dir_path + '\clockdrivergen.py'

  call(['python', clockdrivergen_path, '--cfg', __file__] + sys.argv[1:])
