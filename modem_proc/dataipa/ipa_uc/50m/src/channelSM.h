/*=========================================================================*//**
    @file  channelSM.h

    @brief Interface for the channel state machine module
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef CHANNELSM_H_
#define CHANNELSM_H_

#include "notif_mgr.h"

/**
 * @brief   UL channel mode
*/
typedef enum
{
   ULCHANNEL_DB_MODE = 0,           
   ULCHANNEL_POLLING_MODE = 1
}ULCHANNEL_MODE;


/**
 * @brief   Initializes the MHI state machines 
 *
*/
void MHI_Init(void);

/**
 * @brief   Process notification by channel manager . 
 *
 * @param   curNotif The current notification. 
 * 
 * @note    This service retrieves hChannel from notification itself
*/
void      CHANNEL_ProcessNotification(const notif_t &curNotif);  

/**
 * @brief   Move all channels to error state
*/
void      CHANNEL_SetErrorToAllChannels(void);  


/**
 * @brief   Report channel state have changed. 
 *
 * @param   hChannel Channel handle. 
 * 
*/
void      CHANNEL_ReportStateChange(uint8_t hChannel, uint16_t additonalParams);  

/**
 * @brief   Get Ring WP value
 *
 * @param   nElement    The number of element (nChannel or 
 *                      nEvent).
 *  
 * @param   isChannel   TRUE for channel, FALSE for event ring 
 *  
*/
uint32_t mhi_getDoorBellValue(uint8_t nElement, uint8_t isChannel);

/**
 * @brief   Push a doorbell for a channel
 *
 * @param   hChannel    Index into the channel SM array
 * 
 *  Note: this is a wrapper around channel_pushDBNotif
*/
void channel_pushDBNotif_ext(uint8_t hChannel);

/**
 * @brief   Check if the Channel SM is in Waiting for Doorbell 
 *          state
 *
 * @param   hChannel    Index into the channel SM array
 * 
*/
boolean CHANNEL_isWaitingDb(uint8_t hChannel);

/**
 * @brief   Check if the Channel SM is in Waiting for room in 
 *          BAM pipe
 *
 * @param   hChannel    Index into the channel SM array
 * 
*/
boolean CHANNEL_isWaitingBAM(uint8_t hChannel);

/**
 * @brief   Sets the UL Channel in Doorbell Mode
 *
 * 
*/
void CHANNEL_setULInDoorbellMode(void);
#endif /* CHANNELSM_H_ */
