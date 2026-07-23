
/*
WARNING: This file is auto-generated.

Generated using: pa_autogen.exe
Generated from:  4.0.82 of RFDevice_PA.xlsm
*/

/*=============================================================================

          R F C     A U T O G E N    F I L E

GENERAL DESCRIPTION
  This file is auto-generated and it captures the configuration of the RF Card.

Copyright (c) 2009 - 2013 by Qualcomm Technologies, Inc.  All Rights Reserved.

$Header: //components/rel/rfdevice_pa.mpss/1.32/src/rfdevice_pa_qpa2625_data_ag.cpp#1 $ 


=============================================================================*/

/*=============================================================================
                           INCLUDE FILES
=============================================================================*/
#include "comdef.h"

#include "rfdevice_pa_qpa2625_data_ag.h"


#define RFDEVICE_PA_QPA2625_NUM_PORTS 4

#define RFDEVICE_PA_QPA2625_PA_WAKEUP_NUM_REGS 3
static uint8 rfdevice_pa_qpa2625_pa_wakeup_regs[RFDEVICE_PA_QPA2625_PA_WAKEUP_NUM_REGS] =  {0x00, 0x01, 0x1C, };
static int16 rfdevice_pa_qpa2625_pa_wakeup_data[RFDEVICE_PA_QPA2625_NUM_PORTS][RFDEVICE_PA_QPA2625_PA_WAKEUP_NUM_REGS] =
{
  { /* PORT NUM: 0 */
    0x60, 0x00, 0x07, 
  },
  { /* PORT NUM: 1 */
    0x60, 0x00, 0x07, 
  },
  { /* PORT NUM: 2 */
    0x6A, 0x00, 0x07, 
  },
  { /* PORT NUM: 3 */
    0x6A, 0x00, 0x07, 
  },
};


#define RFDEVICE_PA_QPA2625_PA_CONFIG_NUM_REGS 1
static uint8 rfdevice_pa_qpa2625_pa_config_regs[RFDEVICE_PA_QPA2625_PA_CONFIG_NUM_REGS] =  {0x00, };
static int16 rfdevice_pa_qpa2625_pa_config_data[RFDEVICE_PA_QPA2625_NUM_PORTS][RFDEVICE_PA_QPA2625_PA_CONFIG_NUM_REGS] =
{
  { /* PORT NUM: 0 */
    0x65, 
  },
  { /* PORT NUM: 1 */
    0x65, 
  },
  { /* PORT NUM: 2 */
    0x60, 
  },
  { /* PORT NUM: 3 */
    0x60, 
  },
};


#define RFDEVICE_PA_QPA2625_PA_SET_BIAS_NUM_REGS 2
static uint8 rfdevice_pa_qpa2625_pa_set_bias_regs[RFDEVICE_PA_QPA2625_PA_SET_BIAS_NUM_REGS] =  {0x04, 0X05, };
static int16 rfdevice_pa_qpa2625_pa_set_bias_data[RFDEVICE_PA_QPA2625_NUM_PORTS][2][RFDEVICE_PA_QPA2625_PA_SET_BIAS_NUM_REGS] =
{
  { /* PORT NUM: 0 */
    { 0x02, 0x05, },  /* PA Range: 0 */
    { 0x02, 0x08, },  /* PA Range: 1 */
  },
  { /* PORT NUM: 1 */
    { 0x04, 0x05, },  /* PA Range: 0 */
    { 0x02, 0x08, },  /* PA Range: 1 */
  },
  { /* PORT NUM: 2 */
    { 0x03, 0x04, },  /* PA Range: 0 */
    { 0x01, 0x0A, },  /* PA Range: 1 */
  },
  { /* PORT NUM: 3 */
    { 0x03, 0x07, },  /* PA Range: 0 */
    { 0x01, 0x05, },  /* PA Range: 1 */
  },
};


#define RFDEVICE_PA_QPA2625_PA_SET_BIAS_EDGE_NUM_REGS 2
static uint8 rfdevice_pa_qpa2625_pa_set_bias_edge_regs[RFDEVICE_PA_QPA2625_PA_SET_BIAS_EDGE_NUM_REGS] =  {0x04, 0x05, };
static int16 rfdevice_pa_qpa2625_pa_set_bias_edge_data[RFDEVICE_PA_QPA2625_NUM_PORTS][2][RFDEVICE_PA_QPA2625_PA_SET_BIAS_EDGE_NUM_REGS] =
{
  { /* PORT NUM: 0 */
    { 0x06, 0x0A, },  /* PA Range: 0 */
    { 0x06, 0x0E, },  /* PA Range: 1 */
  },
  { /* PORT NUM: 1 */
    { 0x06, 0x0A, },  /* PA Range: 0 */
    { 0x06, 0x0E, },  /* PA Range: 1 */
  },
  { /* PORT NUM: 2 */
    { 0x01, 0x07, },  /* PA Range: 0 */
    { 0x04, 0x06, },  /* PA Range: 1 */
  },
  { /* PORT NUM: 3 */
    { 0x03, 0x09, },  /* PA Range: 0 */
    { 0x04, 0x06, },  /* PA Range: 1 */
  },
};


#define RFDEVICE_PA_QPA2625_PA_ON_NUM_REGS 1
static uint8 rfdevice_pa_qpa2625_pa_on_regs[RFDEVICE_PA_QPA2625_PA_ON_NUM_REGS] =  {0x01, };
static int16 rfdevice_pa_qpa2625_pa_on_data[RFDEVICE_PA_QPA2625_NUM_PORTS][RFDEVICE_PA_QPA2625_PA_ON_NUM_REGS] =
{
  { /* PORT NUM: 0 */
    0x80, 
  },
  { /* PORT NUM: 1 */
    0x80, 
  },
  { /* PORT NUM: 2 */
    0xC0, 
  },
  { /* PORT NUM: 3 */
    0xC0, 
  },
};


#define RFDEVICE_PA_QPA2625_PA_OFF_NUM_REGS 1
static uint8 rfdevice_pa_qpa2625_pa_off_regs[RFDEVICE_PA_QPA2625_PA_OFF_NUM_REGS] =  {0x01, };
static int16 rfdevice_pa_qpa2625_pa_off_data[RFDEVICE_PA_QPA2625_NUM_PORTS][RFDEVICE_PA_QPA2625_PA_OFF_NUM_REGS] =
{
  { /* PORT NUM: 0 */
    0x00, 
  },
  { /* PORT NUM: 1 */
    0x00, 
  },
  { /* PORT NUM: 2 */
    0x00, 
  },
  { /* PORT NUM: 3 */
    0x00, 
  },
};


#define RFDEVICE_PA_QPA2625_PA_TRIGGER_NUM_REGS 1
static uint8 rfdevice_pa_qpa2625_pa_trigger_regs[RFDEVICE_PA_QPA2625_PA_TRIGGER_NUM_REGS] =  {0x1C, };
static int16 rfdevice_pa_qpa2625_pa_trigger_data[RFDEVICE_PA_QPA2625_NUM_PORTS][RFDEVICE_PA_QPA2625_PA_TRIGGER_NUM_REGS] =
{
  { /* PORT NUM: 0 */
    0x07, 
  },
  { /* PORT NUM: 1 */
    0x07, 
  },
  { /* PORT NUM: 2 */
    0x07, 
  },
  { /* PORT NUM: 3 */
    0x07, 
  },
};


#define RFDEVICE_PA_QPA2625_PA_INIT_NUM_REGS 1
static uint8 rfdevice_pa_qpa2625_pa_init_regs[RFDEVICE_PA_QPA2625_PA_INIT_NUM_REGS] =  {0x02, };
static int16 rfdevice_pa_qpa2625_pa_init_data[RFDEVICE_PA_QPA2625_PA_INIT_NUM_REGS] =
{
0x00, 
};


#define RFDEVICE_PA_QPA2625_PA_SLEEP_NUM_REGS 1
static uint8 rfdevice_pa_qpa2625_pa_sleep_regs[RFDEVICE_PA_QPA2625_PA_SLEEP_NUM_REGS] =  {0x1C, };
static int16 rfdevice_pa_qpa2625_pa_sleep_data[RFDEVICE_PA_QPA2625_PA_SLEEP_NUM_REGS] =
{
0x80, 
};

/* singleton instance ptr */
rfdevice_pa_data *rfdevice_pa_qpa2625_data_ag::rfdevice_pa_qpa2625_data_ptr = NULL;

rfdevice_pa_data * rfdevice_pa_qpa2625_data_ag::get_instance()
{
  if (rfdevice_pa_qpa2625_data_ptr == NULL)
  {
    rfdevice_pa_qpa2625_data_ptr = (rfdevice_pa_data *)new rfdevice_pa_qpa2625_data_ag();
  }
  return( (rfdevice_pa_data *)rfdevice_pa_qpa2625_data_ptr);
}

//constructor
rfdevice_pa_qpa2625_data_ag::rfdevice_pa_qpa2625_data_ag()
  :rfdevice_pa_data()
{
}

//destructor
rfdevice_pa_qpa2625_data_ag::~rfdevice_pa_qpa2625_data_ag()
{
  rfdevice_pa_qpa2625_data_ptr = NULL;
}

boolean rfdevice_pa_qpa2625_data_ag::settings_data_get( rfdevice_pa_cfg_params_type *cfg, 
                                                          rfdevice_pa_reg_settings_type *settings)
{
  boolean ret_val = FALSE;

  if (NULL == settings || NULL == cfg)
  {
    return FALSE;
  }

  if (cfg->port >= RFDEVICE_PA_QPA2625_NUM_PORTS )
  {
    settings->addr = NULL;
    settings->data = NULL;
    settings->num_regs = 0;
    return FALSE;
  }

  if ( cfg->req == RFDEVICE_PA_WAKEUP_DATA )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_wakeup_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_wakeup_data[cfg->port][0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_WAKEUP_NUM_REGS;
    ret_val = TRUE;
  }

  if ( cfg->req == RFDEVICE_PA_CONFIG_DATA )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_config_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_config_data[cfg->port][0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_CONFIG_NUM_REGS;
    ret_val = TRUE;
  }

  if ( (cfg->req == RFDEVICE_PA_SET_BIAS_DATA) && (cfg->pa_range < 2) )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_set_bias_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_set_bias_data[cfg->port][cfg->pa_range][0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_SET_BIAS_NUM_REGS;
    settings->bias_reg_idx = 1;
    ret_val = TRUE;
  }

  if ( (cfg->req == RFDEVICE_PA_SET_BIAS_EDGE_DATA) && (cfg->pa_range < 2) )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_set_bias_edge_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_set_bias_edge_data[cfg->port][cfg->pa_range][0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_SET_BIAS_EDGE_NUM_REGS;
    settings->bias_reg_idx = 1;
    ret_val = TRUE;
  }

  if ( cfg->req == RFDEVICE_PA_ON_DATA )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_on_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_on_data[cfg->port][0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_ON_NUM_REGS;
    ret_val = TRUE;
  }

  if ( cfg->req == RFDEVICE_PA_OFF_DATA )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_off_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_off_data[cfg->port][0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_OFF_NUM_REGS;
    ret_val = TRUE;
  }

  if ( cfg->req == RFDEVICE_PA_TRIGGER_DATA )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_trigger_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_trigger_data[cfg->port][0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_TRIGGER_NUM_REGS;
    ret_val = TRUE;
  }

  if ( cfg->req == RFDEVICE_PA_INIT_DATA )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_init_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_init_data[0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_INIT_NUM_REGS;
    ret_val = TRUE;
  }

  if ( cfg->req == RFDEVICE_PA_SLEEP_DATA )
  {
    settings->addr = &(rfdevice_pa_qpa2625_pa_sleep_regs[0]);
    settings->data = &(rfdevice_pa_qpa2625_pa_sleep_data[0]);
    settings->num_regs = RFDEVICE_PA_QPA2625_PA_SLEEP_NUM_REGS;
    ret_val = TRUE;
  }

  return ret_val;
}

boolean rfdevice_pa_qpa2625_data_ag::sequence_data_get( rfdevice_pa_cfg_params_type *cfg, 
                                                          rfdevice_pa_cmd_seq_type *cmd_seq)
{
  boolean ret_val = FALSE;

  if (NULL == cmd_seq || NULL == cfg)
  {
    return FALSE;
  }

  else if (RFDEVICE_PA_RESET_DATA == cfg->req)
  {
    cmd_seq->cmds = NULL;
    cmd_seq->num_cmds = 0;
    ret_val = TRUE;
  }
  else if (RFDEVICE_PA_THERM_ON_DATA == cfg->req)
  {
    cmd_seq->cmds = NULL;
    cmd_seq->num_cmds = 0;
    ret_val = TRUE;
  }
  else if (RFDEVICE_PA_THERM_READ_DATA == cfg->req)
  {
    cmd_seq->cmds = NULL;
    cmd_seq->num_cmds = 0;
    ret_val = TRUE;
  }
  else if (RFDEVICE_PA_THERM_OFF_DATA == cfg->req)
  {
    cmd_seq->cmds = NULL;
    cmd_seq->num_cmds = 0;
    ret_val = TRUE;
  }
  else
  {
    cmd_seq->cmds = NULL;
    cmd_seq->num_cmds = 0;
  }

  return ret_val;
}

boolean rfdevice_pa_qpa2625_data_ag::device_info_get( rfdevice_pa_info_type *pa_info )
{
  boolean ret_val = FALSE;

  if ( NULL == pa_info )
  {
    return FALSE;
  }
  else
  {
    pa_info->mfg_id = 0x217;
    pa_info->prd_id = 0x14F;
    pa_info->prd_rev = 1;
    pa_info->num_ports = RFDEVICE_PA_QPA2625_NUM_PORTS;
    pa_info->num_pa_ranges = 2;
    pa_info->rffev20_usid_p3 = FALSE;
    ret_val = TRUE;
  }
  return ret_val;
}

boolean rfdevice_pa_qpa2625_data_ag::get_temperature_lut(int16 **lut_addr, uint8 *lut_size)
{
   boolean ret_val = FALSE;   

   if (lut_addr != NULL)  
   {
      *lut_addr = NULL; 
      *lut_size = -1;
      ret_val = TRUE;
   }

   else 
   {
      ret_val = FALSE;
   }

   return ret_val;
}

uint32 rfdevice_pa_qpa2625_data_ag::get_max_bw_supported()
{
   return 20000;
}

