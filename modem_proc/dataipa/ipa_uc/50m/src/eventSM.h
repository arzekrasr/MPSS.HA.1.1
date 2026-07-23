/*=========================================================================*//**
    @file  eventSM.h

    @brief Declares the event state machine interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef EVENTSM_H_
#define EVENTSM_H_

#include "notif_mgr.h"
#include "ring.h"
#include "mhi.h"
#include "ipa_hw_interface_mhi.h"

/**
 * @brief   Metadata information for transfer ring element
 * .
*/
#pragma anon_unions //Required for the anon struct declared for RE flags below
typedef union EventsmMatadataInfo_t
{
   /**
    * @brief   Type of ring element.
   */
   struct TYPE 
   {
	   enum e 
      {
		   TRANSFER=0,
		   INVALID_RE=1,
		   OUT_OF_BUFFER=2,
		   DEV_IN_DB_MODE=3
	   };
   };

   /**
    * @brief   Ring element flags. 
   */
   struct
   {
      uint8_t chain     : 1;
      uint8_t ieob      : 1;
      uint8_t ieot      : 1;
      uint8_t bei       : 1;
	   
      uint8_t type      : 2;
      uint8_t reserved  : 2;
   };
   uint8_t raw8b;
} EventsmMatadataInfo_t;


/**
 * @brief   Attach event ring to a channel 
 *
 * @param   hChannel                The channel identifier. 
 * @param   nChannel                The index of channel. 
 * @param   nPipe                   The Bam Pipe associated with 
 *                                  this event SM
 * @param   hPipe                   The index into gBamDb 
 * @param   nEvent                  The index of event ring. 
 * @param   isOutChannel            TRUE for out channel, FLASE for IN channel. 
 * @param [in,out]   transferRing   Pointer for the transfer ring class associated to the channel.
*/
void EVENT_Attach(uint8_t hChannel, uint8_t nChannel, uint8_t nPipe, uint8_t hPipe, uint8_t nEvent, uint8_t isOutChannel, ring* transferRing);

/**
 * @brief   Resume suspended channel. 
 *
 * @param   hChannel The channel identifier. 
*/

void EVENT_Resume(uint8_t hChannel);

/**
 * @brief   Process notification by event ring manager 
 *
 * @param   curNotif The current notification to process.
*/
void EVENT_ProcessNotification(const notif_t &curNotif);  

/**
 * @brief   Push metadata element to the queue
 *
 * @param   hChannel     The channel identifier. 
 * @param   elem         The metadata element to push. 
*/
void EVENT_PushMetadata(uint8_t hChannel, EventsmMatadataInfo_t elem);

/**
 * @brief   Set MSI Info.
 *
 * @param   mhiMsiCfg pointer to the MSI config information
*/
void EVENT_SetMsiInfo(IpaHwConfigMhiMsiInfoData_t* mhiMsiCfg);

/**
 * @brief   Initializes the event state machine database
 *
*/
void EVENT_Init(void);


#ifdef UC_ENABLE_DEBUG_LOGGING
/**
 * @brief   Set MSI base address.
 *
 * @param   msiBaseAddress The address of MSI vector in device address space
*/
void EVENT_LogRingState(uint8_t hChannel);
#endif //UC_ENABLE_DEBUG_LOGGING

#endif /* EVENTSM_H_ */
