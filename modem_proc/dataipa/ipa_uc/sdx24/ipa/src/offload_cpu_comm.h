
/*=========================================================================*//**
    @file  ofload_cpu_comm.h

    @brief OFFLOAD related communication with CPU
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2016 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef OFFLOAD_CPU_COMM_H
#define OFFLOAD_CPU_COMM_H

#include "notif_mgr.h"
#include "ipa_hw_interface_i.h"
#include "ipa_hw_interface_eth.h"
#include "comdef.h"


extern uint32_t lastCmdData[IPA_HW_MAX_CMD_SIZE/sizeof(uint32_t)];

/**
 * @brief   Process ETH related CPU comm notification from CPU 
 *          comm module
 *
 * @param [in]   curNotif pointer to notification to processes. 
*/
void OFFLOAD_CPU_COMM_ProcessNotification(notif_t *curNotif);


#endif // OFFLOAD_CPU_COMM_H
