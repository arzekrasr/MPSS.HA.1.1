/*=========================================================================*//**
    @file  memcpy_mgr.h

    @brief Processing related to the MCM State Machine
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef MCM_H
#define MCM_H

#include "notif_mgr.h"

/**
 * @brief   Initialize MCM module
 *
*/
void mcm_init(void);

/**
 * @brief   Process MCM related notifications
 *
 * @param   [in] curNotif The current notification to process.
*/
void  mcm_process_notification(const notif_t &curNotif);


#endif // MCM_H
