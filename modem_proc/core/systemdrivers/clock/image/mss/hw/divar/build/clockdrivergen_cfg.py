#!/usr/bin/env python
CC_CLOCK_FLAGS = {
}

CLOCK_FLAGS = {
  'gpll2'                 : ['READ_ONLY'],
  'q6_core_clk_src'       : ['SUPPRESSIBLE'],
  'mss_cc_bus_pre_mux_clk_src': ['SUPPRESSIBLE'],
  'mss_cc_modem_bus_clk_src': ['SUPPRESSIBLE'],
  'gcc_wcss_ahb_s0_clk'   : ['SUPPRESSIBLE'],
  'mss_cc_uim0_mnd_clk_src':        ['DOMAIN_WAIT_FOR_ROOT_OFF'],
  'mss_cc_uim1_mnd_clk_src':        ['DOMAIN_WAIT_FOR_ROOT_OFF'],
  'mss_cc_bit_coxm_clk_src':        ['DOMAIN_WAIT_FOR_ROOT_OFF'],
  'mss_cc_bit_coxm_clk_src':        ['DOMAIN_WAIT_FOR_ROOT_OFF'],
  'mss_cc_xo_clk_src':        ['DOMAIN_WAIT_FOR_ROOT_OFF'],
}

PLL_CONFIG_FLAGS = {
  # All PLL outputs except mpll1 are remapped by clockdrivergen changes , so not needed here.
  'mpll1' : ['EARLY_OUTPUT_ENABLE','AUX_OUTPUT_ENABLE'],   # Output not used internally, but used by modem team.

}

HAL_CONTROL = {
  "clk_silver"        : 'HAL_clk_MSSSilverClockControl',
  'nav_ss_gdsc'       : 'HAL_clk_NavPowerDomainControl',
}

DB_OVERRIDE= {
  'MSS_CC': {
  
    'cbc': {
      'clk_q6': {'l_master':['q6_core_clk_src']},
      'clk_silver': {'l_master':['mss_cc_silver_clk_src'] , 'd_registers': {'cbcr_name': 'MSS_QDSP6SS_VPE_VU_CBCR'}},
      'mss_cc_mpll1_out_early_div2_clk': {'d_registers': {'cbcr_name': 'MSS_CC_MSS_MPLL1_EARLY_DIV2_CBCR'}},
      'mss_cc_mpll1_out_early_div3_clk': {'d_registers': {'cbcr_name': 'MSS_CC_MSS_MPLL1_EARLY_DIV3_CBCR'}},
      'mss_cc_mpll1_out_early_div5_clk': {'d_registers': {'cbcr_name': 'MSS_CC_MSS_MPLL1_EARLY_DIV5_CBCR'}},
      },
    'rcg': {
      'q6_core_clk_src': {
        #TODO: Get this updated in the HW database.
        'd_registers': {
          'cmd_rcgr_name': 'MSS_QDSP6SS_CORE_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_QDSP6SS_CORE_CFG_RCGR',
        },
      },
      'mss_cc_silver_clk_src': {
        #TODO: Get this updated in the HW database.
        'd_registers': {
          'cmd_rcgr_name': 'MSS_CC_SILVER_CMD_RCGR',
          'cfg_rcgr_name': 'MSS_CC_SILVER_CFG_RCGR',
        },
      },
        },
   'pll': {
       'mpll0': {
        #TODO: Get this updated in the HW database.
        'd_registers': {
          'mode_name': 'MODEM_PLL_MODE',
        },
      },
       'mpll2': {
        #TODO: Get this updated in the HW database.
        'd_registers': {
          'mode_name': 'MSS_QDSP6SS_PLL_MODE',
        },
      },
    },
  }
}
DEBUG_MUX_OVERRIDE = {
  'GCC': { 'div': 4 },
  'MSS_CC_Q6': { 'inputs': {'clk_q6': 0x1} },
} 

PLL_DISABLE_MODE = {
  'mpll0' : 'NORMAL',
  'mpll1': 'NORMAL',
  'mpll3': 'STANDBY',
}

NPA_RESOURCES = {
  '/clk/mss/config_bus': { 'clock': 'mss_cc_bridge_bus_clk', 'init_state': 72000},
  '/xo/cxo': {'init_state': 1}
}


CLOCKDRIVERGEN_CONFIG = {
  'target': 'divar',
  'filter_warning': 'sw',
  'db_override': DB_OVERRIDE,
  'debug_mux_override': DEBUG_MUX_OVERRIDE,
  'include_HALclkPLLSettings.h': True, 
  'chip_aliases': ['divar_1.0'],
  'generators': [{
      'type': 'dalclock',
      'output_dir': '..',
      'options': {
      'env': 'mss',
      'include_HALclkPLLSettings.h': True,
      'include_divider': {'mss_cc_uim_div_clk_src': 'MSS_CC_UIM_DIV_CDIVR'},
      'npa_rename':{'/pmic/client/xo': '/xo/cxo'},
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
    clockdrivergen_path = r'D:\clockdrivergen-master\bin\clockdrivergen.py'
  else:
    clockdrivergen_path = r'\\harv-vasavit\Builds\Nicobar\clockdrivergen\bin\clockdrivergen.py'

  call(['python', clockdrivergen_path, '--cfg', __file__] + sys.argv[1:])

