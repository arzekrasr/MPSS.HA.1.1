
/*=========================================================================*//**
    @file  wdi_cpu_comm.h

    @brief WDI related communication with CPU
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef WDI_CPU_COMM_H
#define WDI_CPU_COMM_H

#include "notif_mgr.h"
#include "ipa_hw_interface_i.h"
#include "bam.h"
#include "gsi.h"

#define WDI_DIRECTION_TX   0
#define WDI_DIRECTION_RX   1

/**
 * @brief   Process WDI related CPU comm notification from CPU 
 *          comm module
 *
 * @param [in]   curNotif pointer to notification to processes. 
*/
void WDI_CPU_COMM_ProcessNotification(notif_t& curNotif);

/**
 * @brief   Set channel state in shared memory. 
 *  
 * @param channelDir The direction of the channel (Tx or Rx)
 * @param channelNum The channel identifier. 
 * @param state      The new state to set. 
 * @param ipa_pipe_num 
 *                   IPA pipe number if we encounter a Ch error
 * @param ch_error_info 
 *                   Information about the channel error that
 *                   occured
*/
void WDI_CPU_COMM_SetWDIChannelState
(
  uint8_t                   channelDir,
  uint8_t                   channelNum, 
  IPA_HW_WDI_CHANNEL_STATES state,
  uint8_t                   ipa_pipe_num = GSI_INVALID_VIRT_CH,
  IPA_HW_WDI_CH_ERRORS      ch_error_info = IPA_HW_WDI_CH_ERR_NONE
);

/**
 * @brief   Initialize the WDI_CPU_COMM module
 *  
 * @param None
 * @return None
*/
void WDI_CPU_COMM_Init(void);
#endif // WDI_CPU_COMM_H
