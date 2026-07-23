/*=========================================================================*//**

    @brief Implements the channel state machine module
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_MHI

#include "channelSM.h"
#include "eventSM.h"
#include "notif_mgr.h"
#include "ring.h"
#include "mhi.h"
#include "bam.h"
#include "ipa_hw_interface.h"
#include "ipa_hw_interface_mhi.h"
#include "ipa_hw_interface_i.h"
#include "cpu_comm.h"
#include "qmb.h"
#include "mmio.h"
#include "doorbell.h"
#include "debug.h"
#include "debug_logging.h"
#include "mhi_cpu_comm.h"
#include "systick.h"

/**
 * @brief   The maximum number of transfer ring elements in cache. 
*/
#define CHANNELSM_MAX_NUMBER_OF_ELEMENTS_IN_CACHE     8 

//sanity checks - move this to be a run time check
//#if (RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS != CHANNELSM_MAX_NUMBER_OF_ELEMENTS_IN_CACHE)
//#error "break assumption regarding cache size"
//#endif

#if (MHI_MAX_NUM_OF_CHANNELS > BAM_NUM_OF_PIPES)
#error "Num pipes not enough for all channels"
#endif

/**
 * @brief   The channel sub state. 
*/
typedef enum
{
   CHANNELSM_SUB_STATE_NO_INITIALIZED = 0,            //state 0
// CHANNELSM_SUB_STATE_DISABLED_WAIT_FOR_QMB_I,       //state 2.0 - Deprecated
   CHANNELSM_SUB_STATE_DISABLED_WAIT_FOR_START_CMD,   //state 3.0
   CHANNELSM_SUB_STATE_ERROR_WAIT_FOR_RESET_CMD,      //state 4.0
// CHANNELSM_SUB_STATE_SUSPENDED_WAIT_FOR_QMB_I,      //state 5.0 - Deprecated
// CHANNELSM_SUB_STATE_SUSPENDED_WAIT_FOR_QMB_II,     //state 6.0 - Deprecated
   CHANNELSM_SUB_STATE_SUSPENDED_WAIT_FOR_CMD,        //state 7.0
// CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_QMB_I,        //state 8.0 - Deprecated
   CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_QMB_II,       //state 9.0
   CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_DOORBELL,     //state 10.0
   CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_BAM           //state 11.0
}CHANNELSM_SUB_STATES;

//#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

/**
 * @brief   Channel information. 
*/
typedef struct ChannelInfo_t
{
   ring transferRing;	/**< The transfer ring local database*/
   MhiTransferRingElement_t reCache[CHANNELSM_MAX_NUMBER_OF_ELEMENTS_IN_CACHE]; 	/**< The cache for ring elements */
   CHANNELSM_SUB_STATES subState; 	/**< The state of (of state machine) for the channel */
   IpaHwCfgMhiCnlInfoData_t*   pMhiCnlCfg;
   uint8_t mainState;	   /**< The mhi state of the channel */
   uint8_t numReInCache; 	/**< Number of ring elements currently stored in cache */
   uint8_t cacheProcessingIndex; 	/**< The next ring element in cache to process */
   uint8_t hPipe; /**< The handle of the pipe into Bam DB */
   uint8_t pendingRequestedState; /**< State the SM needs to transition to. Used for suspend/stop request */
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   uint32_t lastTREReadTime;
   uint32_t TRDeclaredEmptyTime;
   uint32_t ulAccmStartTime;
   uint32_t DB_mode_push_time;
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
}ChannelInfo_t;

/**
  * @brief   global database for module. 
*/
static struct
{
   ChannelInfo_t 			channel[MHI_MAX_NUM_OF_CHANNELS];
   IpaHwConfigMhiCmnInfoData_t*   pMhiCmnCfg;
   uint8_t       			nChannel2hChannelLut[MHI_MAX_NUM_OF_CHANNELS];  //conversion is done by : hcahnnel = LUT[nChannel - MHI_FIRST_IPA_CHANNEL_NUM]
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   TIMER_STATES                   ULAccmTimerState;
   uint8_t                        isDLactive;
   ULCHANNEL_MODE                 ULChannelMode; //Flag to determine whether UL Channel is in DB or Polling mode
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
}gChannelSmDb;

//#pragma pack(pop) /* Revert alignment to what it was previously*/

//Forward declaration
void channel_ulAccmTimerCallback(uint32_t param);
void channel_tryToReadReToCache(uint8_t hChannel, ChannelInfo_t* pChannel, uint8_t callerData);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM 
void MHI_Init(void)
{
  uint8_t i;

  //Add reference to the global MHI config location
  gChannelSmDb.pMhiCmnCfg = &(gIpaConfig.mhiConfig.mhiCmnCfg);

  //Add references to the global Channel config location
  for (i =0 ; i<MHI_MAX_NUM_OF_CHANNELS; i++)
  {
     gChannelSmDb.channel[i].pMhiCnlCfg = (IpaHwCfgMhiCnlInfoData_t*)&(gIpaConfig.mhiConfig.mhiCnlCfg[i]);
  }

  //Init the Event State Machine
  EVENT_Init();
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 9.2
PRAGMA_PLACE_CODE_IN_DRAM 
void channel_performErrorSeqeunce(uint8_t hChannel, ChannelInfo_t* pChannel, uint32_t sendEvent)
{
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0};
   IpaHwMhiChannelErrorEventData_t eventParams;
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

   //Update main state
   pChannel->mainState = IPA_HW_MHI_CHANNEL_STATE_ERROR;

   //Set CHSTATE to error (by directQMB)
   MMIO_SetChannelState(pMhiCnlCfg->nChannel, &pChannel->mainState, qmbParam);

   //set channel state to CPU interface
   MHI_CPU_COMM_SetMHIChannelState(hChannel, IPA_HW_MHI_CHANNEL_STATE_ERROR);

   if(sendEvent)
   {
      eventParams.params.errorType = IPA_HW_CHANNEL_INVALID_RE_ERROR;//currently only this error can be reported in event
      eventParams.params.channelHandle = hChannel;

      CPU_COMM_WriteEvent((uint8_t)IPA_HW_2_CPU_EVENT_MHI_CHANNEL_ERROR, eventParams.raw32b);
   }

   pChannel->subState = CHANNELSM_SUB_STATE_ERROR_WAIT_FOR_RESET_CMD;

}

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
PRAGMA_PLACE_CODE_IN_DRAM
void channel_cancelUlAccmTimer(ChannelInfo_t* pChannel)
{
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

   if (pMhiCnlCfg->isOutChannel)
   {
     sysTick_cancel((uint32_t)pChannel);
     gChannelSmDb.ULAccmTimerState= TIMER_UNINITIALIZED;
     DOORBELL_EnableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)((pMhiCnlCfg->nChannel - gFirstChannelId) << 1));
   }
}
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 0.2
PRAGMA_PLACE_CODE_IN_DRAM
void  channel_performDisableSequence(uint8_t hChannel, ChannelInfo_t* pChannel)
{
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0};
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   channel_cancelUlAccmTimer(pChannel);
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

   //update main state
   pChannel->mainState = IPA_HW_MHI_CHANNEL_STATE_DISABLE;

   //Set CHSTATE to Disabled (by directQMB)
   MMIO_SetChannelState(pMhiCnlCfg->nChannel, &pChannel->mainState, qmbParam);

   pChannel->subState = CHANNELSM_SUB_STATE_DISABLED_WAIT_FOR_START_CMD;

   CHANNEL_ReportStateChange(hChannel, 0);  
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 1.1
PRAGMA_PLACE_CODE_IN_DRAM
void channel_performSuspendSequence(uint8_t hChannel, ChannelInfo_t* pChannel)
{
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0};
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;
 
   //store main state (other states would use this information to distinguish between stop/suspend states)
   pChannel->mainState = pChannel->pendingRequestedState;
   pChannel->pendingRequestedState = IPA_HW_MHI_CHANNEL_STATE_INVALID;

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   channel_cancelUlAccmTimer(pChannel);

   //we have to ensure that we multiply the hchannel by 2 since we use 2 registers per channel / event ring
   DOORBELL_DisableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)((pMhiCnlCfg->nChannel - gFirstChannelId) << 1));

#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

   //Set CHSTATE to suspend/stop (by directQMB)
   MMIO_SetChannelState(pMhiCnlCfg->nChannel, &pChannel->mainState, qmbParam);

   pChannel->subState = CHANNELSM_SUB_STATE_SUSPENDED_WAIT_FOR_CMD;
   CHANNEL_ReportStateChange(hChannel, 0); 
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 7.1
PRAGMA_PLACE_CODE_IN_DRAM
void channel_performPreRunSequence(uint8_t hChannel, ChannelInfo_t* pChannel, uint8_t lpmRejected)
{
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0};
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

   pChannel->mainState = IPA_HW_MHI_CHANNEL_STATE_RUN;

   CHANNEL_ReportStateChange(hChannel, 0);

   //Set CHSTATE to running (by directQMB)
   MMIO_SetChannelState(pMhiCnlCfg->nChannel, &pChannel->mainState, qmbParam);
   
   //For In Channel always try to ReadReToCache
   //For Out Channel depending on the ULChannel mode and lpmrejection
   //ReadReToCache or enable DB
   if ((FALSE == pMhiCnlCfg->isOutChannel) || 
       ((gChannelSmDb.ULChannelMode == ULCHANNEL_POLLING_MODE) && 
        (TRUE == lpmRejected))
      )
   {
      //move to state 8.1
      channel_tryToReadReToCache(hChannel, pChannel, ((TRUE == lpmRejected)? LPM_REJECTED : 0));
   }
   else
   {
      DOORBELL_EnableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)((pMhiCnlCfg->nChannel - gFirstChannelId) << 1), FALSE);
      pChannel->subState = CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_DOORBELL;
      gChannelSmDb.ULChannelMode = ULCHANNEL_DB_MODE;
   } 
  
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 3.1
PRAGMA_PLACE_CODE_IN_DRAM
void channel_performResumeSequence(uint8_t hChannel, ChannelInfo_t* pChannel)
{
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, hChannel};
   MhiChannelContextArray channelContext;
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

   //we are reading the channel context into reCache since at this time we don't serve the ring and can utilize this memory
   MMIO_GetContextArrayElement(MMIO_CHANNEL, pMhiCnlCfg->nChannel, &channelContext, qmbParam);

   pMhiCnlCfg->isOutChannel = (MhiChannelContextArray::CHTYPE::OUTBOUND == channelContext.chtype);
   pChannel->pendingRequestedState = IPA_HW_MHI_CHANNEL_STATE_INVALID;

   GSI_Channel_Start(pChannel->hPipe, (pMhiCnlCfg->isOutChannel?IPAIF_DIR_CONSUMER:IPAIF_DIR_PRODUCER));

   //at this point channel context array is valid and we need to initialize Event Ring. Update local variables (RP, WP, base address, size...)
   if(FALSE == pChannel->transferRing.init(channelContext.rbase, 
                                           channelContext.rlen, 
                                           MHI_RING_ELEMENT_SIZE_IN_EXPONENT, 
                                           channelContext.wp, 
                                           TRUE))
   {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_INVALID_CHANNEL_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);      
   }

   //Store Ring size and associated Event ring in the global config
   pMhiCnlCfg->transferRingSize = pChannel->transferRing.getRingSize();
   pMhiCnlCfg->eventRingIndex = (uint8_t)channelContext.erindex;

   //initialize first write pointer address
   DOORBELL_SetValue(MHI_CHANNEL_MBOX_GROUP, 
                     (hChannel<<1), 
                     (uint32_t)channelContext.wp);

   //It's possible that the channel was moved to disabled/error state 
   //while the DB was disabled and it was doing some activity
   DOORBELL_EnableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)((pMhiCnlCfg->nChannel - gFirstChannelId) << 1));

   if (TRUE == pMhiCnlCfg->isOutChannel)
   {
      gChannelSmDb.ULChannelMode = ULCHANNEL_DB_MODE;
   }

   EVENT_Attach(hChannel,
                pMhiCnlCfg->nChannel,
                pMhiCnlCfg->nPipe,
                pChannel->hPipe,
                (uint8_t)channelContext.erindex,
                pMhiCnlCfg->isOutChannel,
                &pChannel->transferRing);

   //Send Debug Event to CPU to update the config info
   DEBUG_SendDbgEvent();

   channel_performPreRunSequence(hChannel, pChannel, FALSE);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 0.1 
PRAGMA_PLACE_CODE_IN_DRAM
void channel_initializeChannel(void)
{
	 IpaHwMhiInitChannelCmdData_t* pParams = (IpaHwMhiInitChannelCmdData_t*)CPU_COMM_GetLastCmdParams();
	 uint8_t hChannel = pParams->params.channelHandle;
	 ChannelInfo_t* pChannel = &gChannelSmDb.channel[hChannel];
     IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

	 if(CHANNELSM_SUB_STATE_NO_INITIALIZED == pChannel->subState)
	 {
		//--->Initialize channel
		//store channel parameters in DB
		pMhiCnlCfg->nPipe = pParams->params.bamPipeId;
		pMhiCnlCfg->nChannel = pParams->params.contexArrayIndex;
		gChannelSmDb.nChannel2hChannelLut[pMhiCnlCfg->nChannel - gFirstChannelId] = hChannel;
		//initialize BAM and get the handle to the pipe
                pChannel->hPipe = GSI_Channel_Init(pMhiCnlCfg->nPipe, (uint8_t)MHI_EVENT_RING, hChannel);

		//--->Perform enable sequence (move to state 3.1)
		channel_performResumeSequence(hChannel, pChannel);
	 }
	 else
	 {
		CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_CPU_REQUEST_WARN); //do not respond - let CPU timeout
	 }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
static void channel_pushDBNotif(ChannelInfo_t* pChannel, uint8_t payload = 0)
{
   notif_t newNotif = {MHI_CHANNEL,MHI_DOORBELL,
                       (uint8_t)((pChannel->pMhiCnlCfg->nChannel - gFirstChannelId) << 1), //Notif ID points to Mbox Number
                       payload};

   //we have to ensure that we multiply the hchannel by 2 since we use 2 registers per channel / event ring
   DOORBELL_DisableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)((pChannel->pMhiCnlCfg->nChannel - gFirstChannelId) << 1));

   //Post notification to self (as if doorbell irq fired)
   NOTIF_Push(newNotif, TRUE);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void channel_pushDBNotif_ext(uint8_t hChannel)
{
   channel_pushDBNotif(&(gChannelSmDb.channel[hChannel]), DOORBELL_RE_DETECTED);
}

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
static void channel_ulAccmTimerCallback(uint32_t param)
{
   ChannelInfo_t* pChannel = (ChannelInfo_t*)param;

   gChannelSmDb.ULAccmTimerState= TIMER_EXPIRED;

   //Post notification to self
   channel_pushDBNotif(pChannel, DOORBELL_UL_ACCM);

   gIpaStats.mhiStats.mhiCmnStats.numULTimerExpired++;

}
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t mhi_getDoorBellValue(uint8_t nElement, uint8_t isChannel)
{
   // Get WP value from Ctxt Array if UL DL Sync is enabled
   // Else get it from Doorbell register 

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   uint32_t wp;
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0};

   if (gChannelSmDb.pMhiCmnCfg->isDlUlSyncEnabled)
   {
      MMIO_GetRingWritePointer(isChannel, nElement, &wp, qmbParam);
      gIpaStats.mhiStats.mhiCmnStats.numChEvCtxWpRead++;
      return wp;
   }
   else
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
   { 
      if (isChannel)
      {
         //nElement is nothing but nChannel
         return (DOORBELL_GetValue(MHI_CHANNEL_MBOX_GROUP, ((nElement - gFirstChannelId) << 1)));
      }
      else
      {
         //nElement is nothing but nEvent
         return (DOORBELL_GetValue(MHI_EVENT_MBOX_GROUP, ((nElement - gFirstEventRIngId) << 1)));
         
      }
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static uint8_t channel_getNumResToRead(ChannelInfo_t* pChannel, boolean recheck = FALSE)
{
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

   //Calculate the amount of RE to read (up to 8, 1K boundary,end of ring)
   //This only uses the WP from the local ring.
   uint32_t num_elements = pChannel->transferRing.getNumConsecutivePendElem();

   if (num_elements == 0 && recheck == TRUE)
   {
      //get new ring WP from doorbell register or channel context and set it to ring
      if(0 > pChannel->transferRing.setWiLsb(mhi_getDoorBellValue(pMhiCnlCfg->nChannel, TRUE)))
      {
         NOTIF_HandleSystemError(IPA_HW_INVALID_DOORBELL_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
      }

      //Compute the number of ring elements available using the latest WP.
      num_elements = pChannel->transferRing.getNumConsecutivePendElem();
   }

   return (uint8_t)num_elements;
}

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#if 0
PRAGMA_PLACE_CODE_IN_DRAM
static boolean channel_isNumAvailResBelowThreshold(ChannelInfo_t* pChannel)
{
   if (!(pChannel->pMhiCnlCfg->isOutChannel))
   {
      if (pChannel->transferRing.getNumPendElem() < gChannelSmDb.pMhiCmnCfg->dlMsiEventThreshold)
      {
         return TRUE;
      }
   }

   return FALSE;
}
#endif
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 8.2
PRAGMA_PLACE_CODE_IN_DRAM
static boolean channel_enableDoorbellInterrupt(ChannelInfo_t* pChannel)
{
   //DB disabled in IRQ ctxt and enabled in Main thread ctxt
   //This is ok since we only disable in IRQ ctxt and the worst case
   //due to race condition is we inadvertenly enable DB for 
   //a channel that was disabled in IRQ ctxt

   //we have to ensure that we multiply the hchannel by 2 since we use 2 registers per channel / event ring
   DOORBELL_EnableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)((pChannel->pMhiCnlCfg->nChannel - gFirstChannelId) << 1));

   //There could be a case where DB got updated since we last checked.
   //So recheck the DB value 
   if (0 != channel_getNumResToRead(pChannel, TRUE))
   {
      //Post notification to self
      channel_pushDBNotif(pChannel, DOORBELL_RE_DETECTED);
      return FALSE;
   }

   return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 8.1
static void channel_tryToReadReToCache(uint8_t hChannel, ChannelInfo_t* pChannel, uint8_t callerData)
{
   QmbNotifParams_t qmbParam = {MHI_CHANNEL, hChannel};
   IPAIF_DESC_FIFO_STATE descFifoState;
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;
   boolean isDbEnabled = FALSE;

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   boolean isTRempty = TRUE;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

   pChannel->numReInCache = channel_getNumResToRead(pChannel);

   if(0 == pChannel->numReInCache)
   {
       //RP==WP in local ring (i.e TR Empty)

       descFifoState = GetDescFifoState(pChannel->hPipe);
       
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
       if (!gChannelSmDb.pMhiCmnCfg->isDlUlSyncEnabled)
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
       {
          //We need to consider four possible cases depending on the Channel direction
          if ((!pMhiCnlCfg->isOutChannel && (IPAIF_DESC_FIFO_FULL != descFifoState)) ||
              (pMhiCnlCfg->isOutChannel  && (IPAIF_DESC_FIFO_EMPTY == descFifoState))
             )
          {
             //Wait for doorbell if
             //  1. In Channel : TR Empty and Bam not full
             //  2. Out Channel: TR Empty and BAM Empty

             //move to state 10.0
             pChannel->subState = CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_DOORBELL;
             if(channel_enableDoorbellInterrupt(pChannel) == TRUE)
             {
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
                pChannel->TRDeclaredEmptyTime = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
             }
          }
          else 
          {   
             //Wait for BAM if
             //  3. In Channel : TR Empty and BAM full
             //  4. Out Channel: TR Empty and BAM not Empty 
          
             //move to state 11.0
     	       pChannel->subState = CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_BAM;
          }      
       }
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
       //DL UL sync is enabled
       else
       {                 
          if (IPAIF_DESC_FIFO_EMPTY == descFifoState)
          {
             //move to state 10.0
             pChannel->subState = CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_DOORBELL;

             //If IN Channel, enable doorbell
             //If OUT channel, enable doorbell if timer is not running
             if (
                 (!pMhiCnlCfg->isOutChannel) || 
                 ((pMhiCnlCfg->isOutChannel) && (gChannelSmDb.ULAccmTimerState != TIMER_RUNNING))
                )
             {
                isDbEnabled = channel_enableDoorbellInterrupt(pChannel);

                if (isDbEnabled)
                {
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
                   pChannel->TRDeclaredEmptyTime = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
                }
             }

             //If DB is enabled and timer is expired. Send event only if not supressed
             if (
                 (pMhiCnlCfg->isOutChannel)                      &&
                 (!(gUserFlags & IPA_HW_FLAG_NO_REPORT_DB_MODE)) &&
                 (isDbEnabled)                                   && 
                 (gChannelSmDb.ULAccmTimerState == TIMER_EXPIRED)
                )
             {
               EventsmMatadataInfo_t metadata = {0};
               notif_t newNotif = {IMPLICIT_CTXT,OOO,hChannel,0};

               gChannelSmDb.ULAccmTimerState= TIMER_UNINITIALIZED;

               //Send event to Host indicating UL is going to DB mode
               metadata.type = EventsmMatadataInfo_t::TYPE::DEV_IN_DB_MODE;
               metadata.ieob = 1;
   
               //send notif to event manager
               NOTIF_Push(newNotif, TRUE);
    
               //put the metadata in queue
               EVENT_PushMetadata(hChannel, metadata);

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
               pChannel->DB_mode_push_time = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */                            
             }
          }
          else
          {
             //move to state 11.0
     	       pChannel->subState = CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_BAM;
          }
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
       }
       
   }
   else
   {
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
      pChannel->lastTREReadTime = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */

      //move to state 8.0
      //Send read transfer to QMB (read RE to cache)
      QMB_SendTransfer(pChannel->transferRing.getRp(),
                      (uint32_t)&pChannel->reCache[0],
                      pChannel->numReInCache*sizeof(MhiTransferRingElement_t),
                      QMB_OPERATION_READ,
                      qmbParam);

      pChannel->cacheProcessingIndex = 0;

      pChannel->subState = CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_QMB_II;

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
      isTRempty = FALSE;

#ifdef UC_ENABLE_DEBUG_LOGGING
      //If we are moving UL data due to DL activity note it down.
      if (pMhiCnlCfg->isOutChannel)
      {
         gIpaStats.mhiStats.mhiCmnStats.numULDLSync += gChannelSmDb.isDLactive;
      }
   
#endif
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
   }

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   /* Case 1: DB IRQ fired and  device figures out that TR is empty (either because host
      rang DB twice for the same wp (or) even before host rang DB, device polled
      and processed all the REs. In this case, we still need to start the
      ulaccmtimer and send DEV_IN_DB_MODE event upon timer expiry. Else host
      will think device is in polling mode since it doesn't get
      a DEV_IN_DB_MODE event after it rung the db.
    
      Case 2: UL Accm timer is running and channel gets suspended. On channel suspend
      uC cancels the timer and remains in polling mode. A7 then detects that IPA UL pipe
      is non empty and resumes the channel mentioning LPM is rejected. On Channel resume
      since channel is still in polling mode and lpm is rejected, uC polls for new data
      in TR and if doesn't detect any data, it should start the UL accm timer.
   */ 
   if (pMhiCnlCfg->isOutChannel && 
       ((gChannelSmDb.ULAccmTimerState == TIMER_RUNNING) || (isTRempty == FALSE) || 
        (callerData == DOORBELL_IRQ_FIRED) || (callerData == LPM_REJECTED))
      )
   {
      //Start/Restart the UL Aggregation timer
      sysTick_cancel((uint32_t)pChannel);
      sysTick_schedule(gChannelSmDb.pMhiCmnCfg->UlAccmVal, channel_ulAccmTimerCallback, 
                       scheduleType::ONCE, (uint32_t)pChannel);
      gChannelSmDb.ULAccmTimerState= TIMER_RUNNING;
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
                pChannel->ulAccmStartTime = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
   }
      
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
}



///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 9.1
static void channel_processREsInCache(uint8_t hChannel, ChannelInfo_t* pChannel)
{
   notif_t newNotif;
   uint32_t numReToProcess, i;
   MhiTransferRingElement_t* pRe;
   uint8_t invalidRe;
   uint32_t deviceAddress;
   uint8_t  bamFlags;
   EventsmMatadataInfo_t metadata;
   uint8_t isDescriptorSentToBam;
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg = pChannel->pMhiCnlCfg;

   while(pChannel->numReInCache)
   {
	  isDescriptorSentToBam = FALSE;
      numReToProcess = GSI_ChannelGetNumAvailableDescriptors(pChannel->hPipe);
      numReToProcess = MIN(numReToProcess, pChannel->numReInCache);
      
      if(0 == numReToProcess)
      {
         //move to state 11.0
         //no room in BAM
    	   pChannel->subState = CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_BAM;
         return;
      }

      for(i = 0; i < numReToProcess; i++)
      {
         invalidRe = FALSE;
         metadata.raw8b = 0;

         //process cached RE
         pRe = &pChannel->reCache[i + pChannel->cacheProcessingIndex];

         if(MHI_RING_ELEMENT_TRANSFER == pRe->type)
         {
            //Convert address to device space
            deviceAddress = SERVICES_ConvertHostToDeivceAddress(pRe->ptr, SERVICES_ADDRESS_TYPE_DATA, TRUE);

            //todo - check that top address is also within range

            //calculate the required BAM flag
            bamFlags = (uint8_t)IPAIF_DESC_FLAG_NONE;
            if((pMhiCnlCfg->isOutChannel) && (0 == pRe->word_C.bits.chain))
            {
               bamFlags = (bamFlags | (uint8_t)IPAIF_DESC_FLAG_EOT);
            }

            if(i == (numReToProcess - 1))
            {
               //the last transfer should generate interrupt
               bamFlags = (bamFlags | (uint8_t)IPAIF_DESC_FLAG_INT);
            }

            //prepare BAM user parameters
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
            //Ignore BEI set by host if DL UL Sync is enabled
            //Set BEI = 1 so device can decide when it wants to trigger int
            if (gChannelSmDb.pMhiCmnCfg->isDlUlSyncEnabled)
            {
              metadata.bei = 1;
            }
            else
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
            {
              metadata.bei = pRe->word_C.bits.bei;
            }
            metadata.chain = pRe->word_C.bits.chain;
            metadata.ieob = pRe->word_C.bits.ieob;
            metadata.ieot = pRe->word_C.bits.ieot;
            metadata.type = EventsmMatadataInfo_t::TYPE::TRANSFER;

            if((SERVICES_INVALID_ADDRESS == deviceAddress) || (0 == pRe->len))
            {
               invalidRe = TRUE;
            }
            else
            {
               GSI_ChannelQueueTransfer(pChannel->hPipe,
                                                        pRe->len,
                                                        deviceAddress,
                                                        bamFlags);
               if (0 == pRe->word_C.bits.chain)
               {
                  //submit to BAM only if Chain = 0 bit is set
                  BAM_PipeStart(pChannel->hPipe);
                  isDescriptorSentToBam = TRUE;
               }
            }
         }
         else
         {
            //other opcodes are not supported
            invalidRe = TRUE;
         }

         if(TRUE == invalidRe)
         {
             metadata.type = EventsmMatadataInfo_t::TYPE::INVALID_RE;
             metadata.ieob = 1;

            //send notif to event manager
            newNotif.type = OOO;
            newNotif.id = hChannel;
            NOTIF_Push(newNotif, TRUE);
         }

         //put the metadata in queue
         EVENT_PushMetadata(hChannel, metadata); 

         if(TRUE == invalidRe)
         {
        	   //Invalid ring element
            channel_performErrorSeqeunce(hChannel, pChannel, (!(IPA_HW_FLAG_NO_REPORT_MHI_CHANNEL_ERORR & gUserFlags)));

            //For now, on channel error halt CPU execution
            DEBUG_SW_BREAK();
            //return;
         }
      }
      
      if(isDescriptorSentToBam)
      {
#ifdef UC_ENABLE_DEBUG_LOGGING
          GSI_LogFifoState(pChannel->hPipe, &(gIpaStats.mhiStats.mhiCnlStats[hChannel].bamStats));

          gIpaStats.mhiStats.mhiCnlStats[hChannel].reProccesed += numReToProcess;
#endif //UC_ENABLE_DEBUG_LOGGING
      }
      //update cache state
      pChannel->cacheProcessingIndex += (uint8_t)numReToProcess;
      pChannel->numReInCache -= (uint8_t)numReToProcess;
      //Advance ring RP
      pChannel->transferRing.advanceRi(numReToProcess);
   }

   //move to state 8.1
   //No more RE in cache. Try to read more RE
   channel_tryToReadReToCache(hChannel, pChannel, 0);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM //todo - this should not be in slow code
void  CHANNEL_ProcessNotification(const notif_t &curNotif)
{
   uint8_t hChannel;
   ChannelInfo_t* pChannel;
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   IpaHwCfgMhiCnlInfoData_t* pMhiCnlCfg;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

#ifdef UC_ENABLE_DEBUG_LOGGING
   IpaHwStatsMhiCnlInfoData_t* pDebug;
#endif

   //if_else is ordered according to frequentness

   //channel SM process the following notifications: cpu interface, qmb, bam, doorbell
   if(MHI_BAM_AVAIL == curNotif.type)
   {
      hChannel = curNotif.id; //hChannel is the same as hPipe
      pChannel = &gChannelSmDb.channel[hChannel];

      if(CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_BAM == pChannel->subState)
      {
         //move to state 9.1
         channel_processREsInCache(hChannel, pChannel);
      }
   }
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   else if (MHI_BAM_ACTIVE == curNotif.type)
   {  
     //Simulate DB notification for out channel pipes if UL accm timer is running
     if (gChannelSmDb.ULAccmTimerState == TIMER_RUNNING)
     {
        for (uint8_t i =0 ; i<MHI_MAX_NUM_OF_CHANNELS; i++)
        {
           if (gChannelSmDb.channel[i].pMhiCnlCfg->isOutChannel)
           {
              channel_pushDBNotif(&gChannelSmDb.channel[i], DOORBELL_BAM_ACTIVE);
           }
        }
        gChannelSmDb.isDLactive = 1;
     }
   }
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
   else if(QMB_DONE == curNotif.type)
   {
      //at this point we can assume previous transfer successfully finished

      hChannel = curNotif.id; //id carries hChannel
      pChannel = &gChannelSmDb.channel[hChannel];
      
      //If suspend/stop request is pending, continue with the suspend sequence
      if (pChannel->pendingRequestedState == IPA_HW_MHI_CHANNEL_STATE_SUSPEND ||
          pChannel->pendingRequestedState == IPA_HW_MHI_CHANNEL_STATE_STOP )
      {
          channel_performSuspendSequence(hChannel, pChannel);
      }
      else
      {
        switch(pChannel->subState) //switch/case is ordered according to frequentness
        {
        case CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_QMB_II:
           {
              //move to state 9.1
              //Process REs in cache
              channel_processREsInCache(hChannel, pChannel);
           }
           break;

        case CHANNELSM_SUB_STATE_DISABLED_WAIT_FOR_START_CMD:
           {
              //                     Do Nothing
              //The channel might have gotten a disable/err cmd while it was
              //bringing in REs via async QMB. Ignore the QMB completion
              //since we should not process the new REs
           }
           break;

        default:
           CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_CH_TRANSITION_WARN);
           break;
        }
      }
   }
   else if (MHI_DOORBELL == curNotif.type)
   {
      hChannel = gChannelSmDb.nChannel2hChannelLut[curNotif.id >> 1];//convert mBoxNum to hChannel
      pChannel = &gChannelSmDb.channel[hChannel];


      if (curNotif.payload == DOORBELL_IRQ_FIRED)
      {
         if (pChannel->pMhiCnlCfg->isOutChannel)
         {
            gChannelSmDb.ULChannelMode = ULCHANNEL_POLLING_MODE;
         }

#ifdef UC_ENABLE_DEBUG_LOGGING
         gIpaStats.mhiStats.mhiCnlStats[hChannel].doorbellInt++;
#endif
      }

      if(CHANNELSM_SUB_STATE_NO_INITIALIZED != pChannel->subState)
      {

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
         if (curNotif.payload != DOORBELL_RE_DETECTED)
         {
           //Get the WP only if the payload indicates that RE has not been detected already
           pMhiCnlCfg = pChannel->pMhiCnlCfg;              

           //get new ring WP from doorbell register or channel context and set it to ring
           if(0 > pChannel->transferRing.setWiLsb(mhi_getDoorBellValue(pMhiCnlCfg->nChannel, TRUE)))
           {          
             NOTIF_HandleSystemError(IPA_HW_INVALID_DOORBELL_ERROR, mhi_getDoorBellValue(pMhiCnlCfg->nChannel, TRUE), 0);
           }
         }
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

         //in case we were pending for doorbell need to go on for the next state
	 if(CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_DOORBELL == pChannel->subState)
         {
            //move to state 8.1
            channel_tryToReadReToCache(hChannel, pChannel, curNotif.payload);
         }
      }
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
      gChannelSmDb.isDLactive = 0;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
   }
   else if(CPU_COMM == curNotif.type)
   {
      if(IPA_CPU_2_HW_CMD_MHI_INIT_CHANNEL == curNotif.payload)
      {
         //move to state 0.1
         channel_initializeChannel();
      }
      else if(IPA_CPU_2_HW_CMD_MHI_CHANGE_CHANNEL_STATE == curNotif.payload)
      {
         uint8_t isInvalidRequest = FALSE;
         IpaHwMhiChangeChannelStateCmdData_t* pParams = (IpaHwMhiChangeChannelStateCmdData_t*)CPU_COMM_GetLastCmdParams();
         hChannel = pParams->params.channelHandle;
         pChannel = &gChannelSmDb.channel[hChannel];
#ifdef UC_ENABLE_DEBUG_LOGGING
         pDebug = &(gIpaStats.mhiStats.mhiCnlStats[hChannel]);
#endif
         //check if we can perform this state transaction

         switch(pParams->params.requestedState)
         {
         case IPA_HW_MHI_CHANNEL_STATE_DISABLE: //reset command
            
            //moving to disable state (reset) is allowed from all states
            channel_performDisableSequence(hChannel, pChannel);
            break;

         case IPA_HW_MHI_CHANNEL_STATE_RUN: //resume/start command
            
            //moving to running state is allowed from specific states
            if(CHANNELSM_SUB_STATE_SUSPENDED_WAIT_FOR_CMD == pChannel->subState)
            {
               EVENT_Resume(hChannel);
            }

            if((CHANNELSM_SUB_STATE_DISABLED_WAIT_FOR_START_CMD == pChannel->subState) ||
               (IPA_HW_MHI_CHANNEL_STATE_STOP == pChannel->mainState))
            {
               channel_performResumeSequence(hChannel, pChannel);
            }
            else if(IPA_HW_MHI_CHANNEL_STATE_SUSPEND == pChannel->mainState)
            {
#ifdef UC_ENABLE_DEBUG_LOGGING
               pDebug->numResume++;
#endif
               channel_performPreRunSequence(hChannel, pChannel, 
                                             pParams->params.LPTransitionRejected);
            }
            else
            {
               isInvalidRequest = TRUE;//Invalid Channel state change
            }
            break;

         case IPA_HW_MHI_CHANNEL_STATE_SUSPEND: //suspend command
#ifdef UC_ENABLE_DEBUG_LOGGING
            pDebug->numSuspend++;
#endif
            //Fall Through
         case IPA_HW_MHI_CHANNEL_STATE_STOP: //suspend command
            
            //Note: Since action done in Phase 1.1 and 7.2 are same, club it under a 
            //single if check. Split this in future if necessary
            //moving to suspend state is allowed from running states
            if(IPA_HW_MHI_CHANNEL_STATE_RUN == pChannel->mainState || 
               CHANNELSM_SUB_STATE_SUSPENDED_WAIT_FOR_CMD == pChannel->subState)
            {
               pChannel->pendingRequestedState = pParams->params.requestedState;
               
               // Suspend immediately only when Channel SM is not waiting on QMB
               if (CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_QMB_II != pChannel->subState )
               {
                  channel_performSuspendSequence(hChannel, pChannel);
               }
            }
            else 
            {
               isInvalidRequest = TRUE;//Invalid Channel state change
            }
            break;

         default:   
            isInvalidRequest = TRUE; //invalid command
            break;
         }

         if(isInvalidRequest)
         {
            IpaHwMhiChangeChannelStateResponseData_t responseParams;
            responseParams.params.channelHandle = hChannel; 
            responseParams.params.state = IPA_HW_MHI_CHANNEL_STATE_ERROR;

            CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_MHI_CHANGE_CHANNEL_STATE, responseParams.raw32b);

            CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_CPU_REQUEST_WARN);            
         }
      }
      else
      {
         assert_ex(FALSE && "invalid opcode for channel"); // that should never happen
      }
   }
   else
   {
	   assert_ex(FALSE && "invalid notification"); //that should never happen
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM 
void CHANNEL_SetErrorToAllChannels(void)
{
   ChannelInfo_t* pChannel;
   uint32_t i;
   
   for(i = 0 ; i < MHI_MAX_NUM_OF_CHANNELS; i++)
   {
      pChannel = &gChannelSmDb.channel[i];
      if(CHANNELSM_SUB_STATE_NO_INITIALIZED != pChannel->subState)
      {
         channel_performErrorSeqeunce((uint8_t)i, pChannel,FALSE);
      }
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM 
void CHANNEL_ReportStateChange(uint8_t hChannel, uint16_t additonalParams)
{
   ChannelInfo_t* pChannel = &gChannelSmDb.channel[hChannel];
   IpaHwMhiChangeChannelStateResponseData_t responseParams;

   responseParams.params.channelHandle = hChannel;
   responseParams.params.state = pChannel->mainState;
   responseParams.params.additonalParams = additonalParams;

   //Send suspend response (channel state changed) to CPU
   MHI_CPU_COMM_SetMHIChannelState(hChannel, (IPA_HW_MHI_CHANNEL_STATES)pChannel->mainState);
   CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_MHI_CHANGE_CHANNEL_STATE, responseParams.raw32b);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
boolean CHANNEL_isWaitingDb(uint8_t hChannel)
{
   return (gChannelSmDb.channel[hChannel].subState == 
                                 CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_DOORBELL);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
boolean CHANNEL_isWaitingBAM(uint8_t hChannel)
{
   return (gChannelSmDb.channel[hChannel].subState == 
                                 CHANNELSM_SUB_STATE_RUNNING_WAIT_FOR_BAM);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void CHANNEL_setULInDoorbellMode(void)
{
   gChannelSmDb.ULChannelMode = ULCHANNEL_DB_MODE;
}
#endif //UC_FEATURE_MHI
