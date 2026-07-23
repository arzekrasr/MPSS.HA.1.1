/*=========================================================================*//**
    @file  mhi_cpu_comm.h

    @brief MHI related communication with CPU
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef MHI_CPU_COMM_H
#define MHI_CPU_COMM_H

#include "notif_mgr.h"

extern uint32_t gFirstChannelId;
extern uint32_t gFirstEventRIngId;

/**
 * @brief   Process MHI related CPU comm notification from CPU 
 *          comm module
 *
 * @param [in]   curNotif pointer to notification to processes. 
*/
void MHI_CPU_COMM_ProcessNotification(notif_t& curNotif);

/**
 * @brief   Set channel state in shared memory. 
 *
 * @param   hChannel The channel identifier. 
 * @param   state    The new state to set. 
*/
void MHI_CPU_COMM_SetMHIChannelState(uint8_t hChannel, IPA_HW_MHI_CHANNEL_STATES state);

#endif // MHI_CPU_COMM_H
