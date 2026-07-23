
/****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2016 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
 
    $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/sdx24/ipa/inc/common/ipa_hw_interface_offload.h#1 $
------------------------------------------------------------------------------*/

#ifndef IPA_HW_INTERFACE_OFFLOAD_H_
#define IPA_HW_INTERFACE_OFFLOAD_H_
#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "ipa_hw_interface_eth.h"



typedef union IpaHwSetUpCmd
{
  IpaHwEthSetUpCmdData_t             EthSetupCh_params;
}IpaHwSetUpCmd;

typedef struct IpaHwOffloadSetUpCmdData_t
{
    IPA_HW_FEATURES protocol ; /*<Enum that indicates how the below union needs to be interpreted>*/

    IpaHwSetUpCmd   SetupCh_params;

}IpaHwOffloadSetUpCmdData_t;

/**
 * @brief   Structure holding the parameters for 
 *          IPA_CPU_2_HW_CMD_OFFLOAD_TEAR_DOWN,
*/

typedef union IpaHwCommonChCmd
{
   IpaHwEthCommonChCmdData_t             EthCommonCh_params;
}IpaHwCommonChCmd;

typedef struct IpaHwOffloadCommonChCmdData_t
{
   IPA_HW_FEATURES protocol ; /*<Enum that indicates how the below union needs to be interpreted>*/
                              /* < 4 : ETH >*/
   IpaHwCommonChCmd CommonCh_params;
                              
}IpaHwOffloadCommonChCmdData_t;


typedef enum IPA_CPU_2_HW_OFFLOAD_COMMANDS
{
   IPA_CPU_2_HW_CMD_OFFLOAD_CHANNEL_SET_UP     = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD, 1),     /**< Command to set up Offload protocol's Tx/Rx Path        */
   IPA_CPU_2_HW_CMD_OFFLOAD_TEAR_DOWN          = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD, 2),     /**< Command to tear down Offload protocol's Tx/ Rx Path */
}IPA_CPU_2_HW_OFFLOAD_COMMANDS;


typedef enum
{
   IPA_HW_2_CPU_OFFLOAD_CMD_STATUS_SUCCESS            = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,0),
   IPA_HW_2_CPU_OFFLOAD_MAX_TX_CHANNELS               = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,1),
   IPA_HW_2_CPU_OFFLOAD_TX_RING_OVERRUN_POSSIBILITY   = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,2),
   IPA_HW_2_CPU_OFFLOAD_TX_RING_SET_UP_FAILURE        = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,3),
   IPA_HW_2_CPU_OFFLOAD_TX_RING_PARAMS_UNALIGNED      = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,4),
   IPA_HW_2_CPU_OFFLOAD_UNKNOWN_TX_CHANNEL            = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,5),
   IPA_HW_2_CPU_OFFLOAD_TX_INVALID_FSM_TRANSITION     = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,6),
   IPA_HW_2_CPU_OFFLOAD_TX_FSM_TRANSITION_ERROR       = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,7),
   IPA_HW_2_CPU_OFFLOAD_MAX_RX_CHANNELS               = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,8),
   IPA_HW_2_CPU_OFFLOAD_RX_RING_PARAMS_UNALIGNED      = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,9),
   IPA_HW_2_CPU_OFFLOAD_RX_RING_SET_UP_FAILURE        = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,10),
   IPA_HW_2_CPU_OFFLOAD_UNKNOWN_RX_CHANNEL            = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,11),
   IPA_HW_2_CPU_OFFLOAD_RX_INVALID_FSM_TRANSITION     = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,12),
   IPA_HW_2_CPU_OFFLOAD_RX_FSM_TRANSITION_ERROR       = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,13),
   IPA_HW_2_CPU_OFFLOAD_RX_RING_OVERRUN_POSSIBILITY   = FEATURE_ENUM_VAL(IPA_HW_FEATURE_OFFLOAD,14),
   
}IPA_HW_2_CPU_OFFLOAD_CMD_RESPONSE;

#define IPA_HW_OFFLOAD_MAX_CMD_SIZE                 sizeof(IpaHwOffloadSetUpCmdData_t)

#endif