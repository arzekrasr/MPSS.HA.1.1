/*=========================================================================*//**
    @file  eventSM.cpp

    @brief Implements the event ring state machine
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_MHI

#include "eventSM.h"
#include "channelSM.h"
#include "notif_mgr.h"
#include "mhi.h"
#include "fifo.h"
#include "ring.h"
#include "bam.h"
#include "qmb.h"
#include "mmio.h"
#include "cpu_comm.h"
#include "doorbell.h"
#include "systick.h"
#include "ipa.h"
#include "ipa_hw_interface_i.h"

#define EVENTSM_MAX_NUMBER_OF_ELEMENTS_IN_CACHE      8
#define EVENTSM_ACTIVE_FIFO_NUM_ENTRIES              8
// MetaData Q Size should match the Desc Fifo Size
#define EVENTSM_QUEUE_SIZE                           BAM_DESC_FIFO_SIZE_IN_ELEMENTS
#define EVENT_SM_OOB_MODERATION_TIMER                1
#define EVENT_SM_DL_MSI_TIMER                        1
#define EVENT_SM_CANCEL_OOB_MODERATION_TIMER(hChannel) sysTick_cancel(hChannel);\
                                                       gEventSmDb.channel[hChannel].OOBModerationTimerState = TIMER_UNINITIALIZED;

//Threshold packet count after which an MSI will be triggered to host
#define IN_CH_PENDING_EVT_THRESHOLD                         2

typedef enum EVENTSM_CHANNEL_SUB_STATES
{
   EVENTSM_CHANNEL_SUB_STATE_IDLE,           //state 1.0
   EVENTSM_CHANNEL_SUB_STATE_WAIT_FOR_QMB_I, //state 2.0
   EVENTSM_CHANNEL_SUB_STATE_SUSPENDED       //state 4.0
}EVENTSM_CHANNEL_SUB_STATES;

//#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

typedef struct EventsmActiveWrite_t
{
	uint16_t eventRingRpToReport; //the rp of event ring which which need to be reported
	uint8_t hChannel;
}EventsmActiveWrite_t;

typedef struct EventsmActiveWritesInfo_t
{
	EventsmActiveWrite_t enties[EVENTSM_ACTIVE_FIFO_NUM_ENTRIES];
	uint8_t wp;
	uint8_t rp;
	uint8_t count;
}EventsmActiveWritesInfo_t;

typedef struct EventsmRingInfo_t
{
   ring eventRing;
   EventsmActiveWritesInfo_t activeWrites; //information regarding active writes to event ring
   IpaHwConfigMhiEventInfoData_t* pEventCfg; //pointer to Config info pertaining to Event Ring
   uint8_t isInitilized;
#ifdef UC_FEATURE_INT_MODERATION
   uint8_t msiTimerRunning; //indication whether MSI interrupt is delayed and timer is already running
#endif
   uint8_t msiInterruptNeeded; //indication whether MSI interrupt is needed when the MSI timer callback is called
   uint8_t hChannel;
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   uint8_t numPendingEvents; //Number of events written to host for which MSI hasn't been triggered yet.
   uint8_t maxPendingEventThreshold; //Max outstanding events after which device will trigger MSI
   uint8_t dlMsiTimerRunning; //indication whether DL MSI timer is running
   uint32_t num_DLMSI_TimerExpired_consumr_empty;
   uint32_t num_DLMSI_TimerExpired_consumr_not_empty;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   uint32_t msi_time; 
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */

}EventsmRingInfo_t;

typedef struct EventsmChannelInfo_t
{
   sfifo<EventsmMatadataInfo_t,EVENTSM_QUEUE_SIZE> metadataQueue;//metadata elements queue
   MhiEventRingElement_t reCache[EVENTSM_MAX_NUMBER_OF_ELEMENTS_IN_CACHE];
   EventsmRingInfo_t* pEventRingInfo; //pointer for the associated event ring database
   ring* pTransferRing; //pointer for the transfer ring management
   uint16_t actualTransferRingReadPointer;//pointer for the next RE in transfer ring need to report for its completion
   EVENTSM_CHANNEL_SUB_STATES subState;
   uint8_t nEvent; //event ring identifier
   uint8_t nChannel; //channel identifier
   uint8_t nPipe;  //BAM pipe number
   uint8_t hPipe;  //index into the BAM pipe
   uint8_t numReInCache; //number of Event descriptors in cache and need to be sent in event ring
   uint8_t isOutChannel; //channel direction indication
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   uint8_t isBamActivePosted; //Flag to indicate if we have already posted BAM Active
#endif
   uint8_t msiInterruptPending; //indication whether MSI interrupt need to be sent after ED is written to event ring
   uint8_t suspendPending; //indication whether channel need to be suspended
#ifdef FEATURE_SENDOOB
   boolean      sendOOB;   
   uint32_t     numTREProcSinceOOB;   
   TIMER_STATES OOBModerationTimerState;
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   uint32_t oobTimerStartTime;
   uint32_t oobTimerEndTime;
   uint32_t threshold_oob_push_time;
   uint32_t timer_based_oob_push_time;
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
#endif /* FEATURE_SENDOOB */

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   uint32_t suspend_time;
   uint32_t resume_time;
   uint32_t oob_written_via_qmb;
   uint32_t db_mode_written_via_qmb;
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
}EventsmChannelInfo_t;

//global database for module
static struct
{
   EventsmChannelInfo_t channel[MHI_MAX_NUM_OF_CHANNELS];   //access by hChannel
   EventsmRingInfo_t    ring[MHI_MAX_NUM_OF_EVENT_RING];    //access by hEvent (Event - MHI_FIRST_IPA_EVENT_RING_NUM)
   IpaHwConfigMhiMsiInfoData_t*    pMhiMsiCfg;              //pointer to the config pertaining to MSI config */ 
   IpaHwConfigMhiCmnInfoData_t*    pMhiCmnCfg;              //pointer to the common MHI config
}gEventSmDb; //assuming all variables are initialized to zero thus state is disabled

//#pragma pack(pop) /* Revert alignment to what it was previously*/

/* Forward Declaration */
void event_tryToPrepareEDs(uint8_t hChannel, EventsmChannelInfo_t* pChannel);

#ifdef FEATURE_SENDOOB 
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
boolean EventSM_performOOBHandling(uint8_t hChannel);//, boolean isTREmpty);
#endif
#endif
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
static void event_sendMSI(EventsmRingInfo_t* pEvent, boolean isDelayedMSI)
{
   IpaHwConfigMhiMsiInfoData_t*  pMhiMsiCfg = gEventSmDb.pMhiMsiCfg;
   uint32_t msiValue = 0;

   pEvent->msiInterruptNeeded = FALSE;

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   pEvent->numPendingEvents = 0;
   if (pEvent->dlMsiTimerRunning == TRUE) 
   {
      pEvent->dlMsiTimerRunning = FALSE;
      sysTick_cancel_abs(); //cancel the systick abs timer before sending msi
   }
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
 
   msiValue = (pMhiMsiCfg->msiData & ~(pMhiMsiCfg->msiMask)) | (pEvent->pEventCfg->msiVec & pMhiMsiCfg->msiMask);
 
   //trigger event by QMB blocking write to PCIe (address is in device space)
   QMB_TransferBlocking(pMhiMsiCfg->msiAddress_low,
                        (uint32_t)&msiValue,
                        sizeof(uint32_t),
                        QMB_OPERATION_WRITE);

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   pEvent->msi_time = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */

#ifdef UC_SW_WA_PCIE_L1SS
    ipa_readPcieVendId();
#endif //UC_SW_WA_PCIE_L1SS

#ifdef UC_ENABLE_DEBUG_LOGGING
    if (TRUE == isDelayedMSI)
    {
       gIpaStats.mhiStats.mhiCnlStats[pEvent->hChannel].delayedMsi++;
    }
    else
    {
       gIpaStats.mhiStats.mhiCnlStats[pEvent->hChannel].immediateMsi++;
    }
#endif //UC_ENABLE_DEBUG_LOGGING

}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static void event_insertToActiveList(EventsmActiveWritesInfo_t* list, uint8_t hChannel, uint16_t eventRingRpToReport)
{
   if(EVENTSM_ACTIVE_FIFO_NUM_ENTRIES <= list->count)
   {
      CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_QUEUE_OVERFLOW_WARN);      
   }

   list->enties[list->wp].hChannel = hChannel;
   list->enties[list->wp].eventRingRpToReport = eventRingRpToReport;

   list->wp = (list->wp + 1) % EVENTSM_ACTIVE_FIFO_NUM_ENTRIES;
   list->count++;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static EventsmActiveWrite_t* event_markEntryInActiveList(EventsmActiveWritesInfo_t* list, uint8_t hChannel)
{
   uint8_t numScannedEntries = 0;
   uint8_t currentEntryIndex, prevEntryIndex;
   //assuming there is at least one entry in list
   assert_ex(list->count >= 1);

   while(numScannedEntries < list->count)
   {
      currentEntryIndex = (numScannedEntries + list->rp) % EVENTSM_ACTIVE_FIFO_NUM_ENTRIES;

      if(list->enties[currentEntryIndex].hChannel == hChannel)
      {
         list->enties[currentEntryIndex].hChannel = MHI_MAX_NUM_OF_CHANNELS;

         if(numScannedEntries)
         {
            //found entry is not the last one - so no need to report about it (only mark it as finished);
            return NULL; //return invalid channel id
         }

         //else
         break;
      }

      numScannedEntries++;
   }

   //if we reached here we found the matching entry to be the last one
   //so at the beginning numScannedEntries is 0 and currentEntryIndex is equal to rp
   assert_ex(numScannedEntries == 0);

   prevEntryIndex = currentEntryIndex;

   do
   {
      if(MHI_MAX_NUM_OF_CHANNELS != list->enties[currentEntryIndex].hChannel)
      {
         break;
      }

      prevEntryIndex = currentEntryIndex;
      currentEntryIndex = (currentEntryIndex + 1) % EVENTSM_ACTIVE_FIFO_NUM_ENTRIES;

      numScannedEntries++;
   }while(numScannedEntries < list->count);

   list->rp = (list->rp + numScannedEntries) % EVENTSM_ACTIVE_FIFO_NUM_ENTRIES;
   list->count -= numScannedEntries;

   return &list->enties[prevEntryIndex];
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void EVENT_Attach(uint8_t hChannel, uint8_t nChannel, uint8_t nPipe, uint8_t hPipe, uint8_t nEvent, uint8_t isOutChannel, ring* transferRing)
{
   EventsmChannelInfo_t* pChannel = &gEventSmDb.channel[hChannel];
   EventsmRingInfo_t* pRing;
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0};
   MhiEventContextArray_t eventRingContext;
   IpaHwConfigMhiEventInfoData_t* pEventCfg;
   uint8_t hEvent = nEvent - gFirstEventRIngId;
   
   pChannel->subState = EVENTSM_CHANNEL_SUB_STATE_IDLE;
   pChannel->suspendPending = FALSE;
   pChannel->isOutChannel = isOutChannel;
   pChannel->nChannel = nChannel;
   pChannel->nPipe = nPipe;
   pChannel->hPipe = hPipe;
   pChannel->pTransferRing = transferRing;
   pChannel->nEvent = nEvent;
   pChannel->actualTransferRingReadPointer = transferRing->ri;
   // initialize metadata queue
   pChannel->metadataQueue.init();
   pRing = &gEventSmDb.ring[hEvent];
   pRing->hChannel = hChannel;
   pChannel->pEventRingInfo = pRing;
   pEventCfg = pRing->pEventCfg; 
   
   if(FALSE == pRing->isInitilized)
   {
      //this is the first time the event ring is attached to channel - need to initialize the event ring

      //read event ring context array in direct read (thus read can not fail)
      MMIO_GetContextArrayElement(MMIO_EVENT_RING, nEvent, &eventRingContext, qmbParam);

      //initialize local ring
      if(FALSE == pRing->eventRing.init(eventRingContext.rbase, 
                                        eventRingContext.rlen,
                                        MHI_RING_ELEMENT_SIZE_IN_EXPONENT,
                                        eventRingContext.wp, 
                                        TRUE))
      {
         NOTIF_HandleSystemError((uint8_t)IPA_HW_INVALID_EVENT_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);         
      }

      //initialize first write pointer address
      DOORBELL_SetValue(MHI_EVENT_MBOX_GROUP, (hEvent<<1), (uint32_t)eventRingContext.wp);

      pEventCfg->msiVec = eventRingContext.msivec;
      pEventCfg->intmodtValue = eventRingContext.intmodt;
      pEventCfg->eventRingIndex = nEvent;
      pEventCfg->eventRingSize = pRing->eventRing.getRingSize();
      
      pRing->isInitilized = TRUE;

#ifdef UC_FEATURE_INT_MODERATION
      pRing->msiTimerRunning = FALSE;
#endif /* UC_FEATURE_INT_MODERATION*/

      pRing->msiInterruptNeeded = FALSE;
      pRing->activeWrites.count = pRing->activeWrites.rp = pRing->activeWrites.wp = 0;

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
      pRing->maxPendingEventThreshold = pChannel->isOutChannel ? gEventSmDb.pMhiCmnCfg->ulMsiEventThreshold : gEventSmDb.pMhiCmnCfg->dlMsiEventThreshold;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void   EVENT_Resume(uint8_t hChannel)
{
   EventsmChannelInfo_t* pChannel = &gEventSmDb.channel[hChannel];
   pChannel->suspendPending = FALSE;
   if(EVENTSM_CHANNEL_SUB_STATE_SUSPENDED == pChannel->subState)
   {
      pChannel->subState = EVENTSM_CHANNEL_SUB_STATE_IDLE;
      
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
      pChannel->resume_time = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
      
      event_tryToPrepareEDs(hChannel, pChannel);
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 3.2
PRAGMA_PLACE_CODE_IN_DRAM
void event_performSuspendSequence(EventsmChannelInfo_t* pChannel, uint8_t hChannel)
{
   //move to state 4.0
   IpaHwMhiStopEventUpdateData_t stopEventResp;
   EventsmRingInfo_t* pEventRingInfo = pChannel->pEventRingInfo;
   QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0}; 

   // Set the local value of the transfer ring read pointer into the channel context 
   // Use blocking QMB transfer
   MMIO_SetRingReadPointer(MMIO_CHANNEL,
     pChannel->nChannel,
     pChannel->pTransferRing->convertIndexToPointer(pChannel->actualTransferRingReadPointer),
     qmbParam);

#ifdef UC_FEATURE_INT_MODERATION
   //Cancel Intmodt
   if(pEventRingInfo->msiTimerRunning)
   {
      pEventRingInfo->msiTimerRunning = FALSE;
      sysTick_cancel((uint32_t)pEventRingInfo);
   }
#endif /* UC_FEATURE_INT_MODERATION */

#ifdef FEATURE_SENDOOB
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   if ((!pChannel->isOutChannel) && (pChannel->OOBModerationTimerState == TIMER_RUNNING))
   {
     EVENT_SM_CANCEL_OOB_MODERATION_TIMER(hChannel);
     
     DOORBELL_EnableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)((pChannel->nChannel - gFirstChannelId) << 1));
   }
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
#endif /* FEATURE_SENDOOB */

   //Sendmsi if needed - Note that we are not clubbing this with the above check since threshold based 
   //moderation might be happening
   if (pEventRingInfo->msiInterruptNeeded)
   {
      event_sendMSI(pEventRingInfo, FALSE);
   }

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   //reset the flag indicating BAM_Notif has been posted
   pChannel->isBamActivePosted = FALSE;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */ 

   //set event ring state
   pChannel->subState = EVENTSM_CHANNEL_SUB_STATE_SUSPENDED;

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   pChannel->suspend_time = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */

   stopEventResp.params.channelHandle = hChannel;
   CPU_COMM_WriteResponse(IPA_CPU_2_HW_CMD_MHI_STOP_EVENT_UPDATE, stopEventResp.raw32b);

}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
static boolean event_enableBAMInterrupt(uint8_t hChannel, EventsmChannelInfo_t* pChannel)
{
   notif_t newNotif = {IMPLICIT_CTXT,BAM_INT,pChannel->nPipe,0};
   
   //BAM IRQ disabled in IRQ ctxt and enabled in Main thread ctxt
   //This is ok since we only disable in IRQ ctxt and the worst case
   //due to race condition is we inadvertenly enable BAM IRQ for 
   //a pipe that was disabled in IRQ ctxt
   BAM_EnableInt(pChannel->nPipe);

   //There could be a case where BAM moved some data since we last checked.
   //So recheck for pending descriptors 
   if (0 != BAM_PipeGetNumOfPendingDescriptors(pChannel->hPipe))
   {
      BAM_DisableInt(pChannel->nPipe);

      //Post notification to self (as if BAM irq fired)
      NOTIF_Push(newNotif, TRUE);

      return FALSE;
   }

   return TRUE;
}

//////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
PRAGMA_PLACE_CODE_IN_DRAM
static void event_dlMSIExpiryCallback(uint32_t param)
{
   EventsmRingInfo_t* pEvent = (EventsmRingInfo_t*)param;
   pEvent->dlMsiTimerRunning = FALSE;

   //send delayed MSI interrupt
   if((TRUE == pEvent->msiInterruptNeeded))  
   {
      event_sendMSI(pEvent, TRUE);
      if ((BAM_IsPipeEmpty(IPA_DL_CONSUMER_PIPE_ID) == TRUE)) 
      {
         pEvent->num_DLMSI_TimerExpired_consumr_empty++;
      }
      else
      {
         pEvent->num_DLMSI_TimerExpired_consumr_not_empty++;
      }
   }
}
#endif
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//state 1.2
static void event_tryToPrepareEDs(uint8_t hChannel, EventsmChannelInfo_t* pChannel)
{
   uint32_t bamPendDescCnt;
   uint32_t ringNumConsecutivePendElem;
   EventsmMatadataInfo_t* pMetadata;
   IPAIF_Desc_t* pBamDesc;
   uint32_t availableEds, origAvailableEds;
   uint32_t numBamDescProcessed = 0;
   
   pChannel->numReInCache = 0;
   pChannel->msiInterruptPending = FALSE;

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
   boolean isBAMInterruptEnabled = FALSE;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

   EventsmRingInfo_t* pEventRingInfo = pChannel->pEventRingInfo;

   //get BAM PI and number of pending descriptors
   bamPendDescCnt = GSI_ChannelGetNumPendingDescriptors(pChannel->hPipe);

   //Get the number of event ring elements available
   ringNumConsecutivePendElem = pEventRingInfo->eventRing.getNumConsecutivePendElem();

   if(0 == ringNumConsecutivePendElem)
   {
      //Get doorbell data and set it to ring
      if(0 > pEventRingInfo->eventRing.setWiLsb(mhi_getDoorBellValue(pChannel->nEvent, FALSE)))
      {  
         NOTIF_HandleSystemError((uint8_t)IPA_HW_INVALID_DOORBELL_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
      }

      //Recompute with new WP
      ringNumConsecutivePendElem = pEventRingInfo->eventRing.getNumConsecutivePendElem();
   }
         
   //get number of available EDs to utilize
   origAvailableEds = MIN(EVENTSM_MAX_NUMBER_OF_ELEMENTS_IN_CACHE ,ringNumConsecutivePendElem);

   //MHI spec ensure that always there are enough EDs in event ring to report all required event
   //If case this is not the case we need to check:
   // 1. if num of available ED is zero but we don't have nothing to report than this is not a problem
   // 2. if num of available ED is zero than this is error
   // 3. if num of available ED is more than zero but not enough, than send as much as you can in this round. Probably later we will encounter in case 2 and fail.
   if(0 == origAvailableEds)
   {
      //if there are no available EDs it is potential a problem
      availableEds = EVENTSM_MAX_NUMBER_OF_ELEMENTS_IN_CACHE; //fake the number of available EDs in order to evaluate if EDs need to be sent
   }
   else
   {
      availableEds = origAvailableEds;
   }

   //iterate over BAM descriptors and OOO elements
   while((pMetadata = pChannel->metadataQueue.peek()) && (pChannel->numReInCache < availableEds))
   {
      uint32_t sendEot = 0;
      uint32_t sendEd;
      MhiEventRingElement_t* pEd;

      if(EventsmMatadataInfo_t::TYPE::TRANSFER == pMetadata->type)
      {
    	  //transfer element
    	  if(bamPendDescCnt)
    	  {
            //we have transfer element to report process BAM descriptor 

            //get next BAM descriptor
            pBamDesc = GSI_ChannelGetNextCompletionInfo(pChannel->hPipe);
            numBamDescProcessed++;

            //check if need to send EOT
            if(pChannel->isOutChannel)
            {
               //out channel - EOT marked by chain = 0
               sendEot = (!pMetadata->chain);
            }
            else
            {
               sendEot = (pBamDesc->flags & IPAIF_DESC_FLAG_EOT);
            }

            bamPendDescCnt--;           
         }
         else
         {
            //break the loop we don't have BAM descriptor or OOO elements
            break;
         }
      }

      //we have metadata to process - convert element to ED if needed

      pEd = &pChannel->reCache[pChannel->numReInCache];
     
      //For Inbound channel, device should send overflow completion event if EOT is not set on the consumed TRB
      //Overflow completion code is necessary only if TD boundary is crossed. Since for hw accl inchannel, 
      //1 TRB = 1 TD, any time device crosses a TRB without EOT, it's safe to generate a overflow completion code.
      sendEd = pMetadata->ieob || (sendEot && pMetadata->ieot) || (!pChannel->isOutChannel && sendEot != IPAIF_DESC_FLAG_EOT); 

      if(sendEd)
      {
         switch(pMetadata->type)
         {
         case EventsmMatadataInfo_t::TYPE::INVALID_RE:
            pEd->dword_8.bits.code = MHI_COMPLETION_CODE_RING_ELEM_ERR;
            pEd->dword_8.bits.len = 0;
            assert_ex(pMetadata->ieob); //we assume channel raised this flag
            break;

#ifdef FEATURE_SENDOOB
         case EventsmMatadataInfo_t::TYPE::OUT_OF_BUFFER:
            pEd->dword_8.bits.code = MHI_COMPLETION_CODE_OOB;
            pEd->dword_8.bits.len = 0;
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
            pChannel->oob_written_via_qmb = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
            break;
#endif /* FEATURE_SENDOOB */

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
         case EventsmMatadataInfo_t::TYPE::DEV_IN_DB_MODE:
            gIpaStats.mhiStats.mhiCnlStats[hChannel].num_db_mode_evt++;
            pEd->dword_8.bits.code = MHI_COMPLETION_CODE_DB_MODE;
            pEd->dword_8.bits.len = 0; 
            
            CHANNEL_setULInDoorbellMode();          
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
            pChannel->db_mode_written_via_qmb = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
            break;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

         default: //transfer
        	assert_ex(pMetadata->type == EventsmMatadataInfo_t::TYPE::TRANSFER);
            //Completion code precedence order: EOT or Overflow (inchannel only) > EOB 
            //(i.e For In Channel, if host sets EOB and overflow is also detected, 
            // device will send Overflow completion code)
            pEd->dword_8.bits.code = (sendEot ? MHI_COMPLETION_CODE_EOT : 
                                                (!pChannel->isOutChannel ? MHI_COMPLETION_CODE_OVERFLOW : MHI_COMPLETION_CODE_EOB));
            pEd->dword_8.bits.len = pBamDesc->size;
            break;
         }

         pEd->chid = pChannel->nChannel;
         pEd->type = MHI_RING_ELEMENT_TRANSFER_EVENT;
         pEd->ptr = pChannel->pTransferRing->convertIndexToPointer(pChannel->actualTransferRingReadPointer);

         pChannel->msiInterruptPending |= (!pMetadata->bei);

         pChannel->numReInCache++;
      }

      //take element out of queue
      pChannel->metadataQueue.pop();

      //advance index only for Invalid RE and Transfer type events
      if (pMetadata->type != EventsmMatadataInfo_t::TYPE::OUT_OF_BUFFER 
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
          && pMetadata->type != EventsmMatadataInfo_t::TYPE::DEV_IN_DB_MODE
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
         )
      {
        pChannel->actualTransferRingReadPointer = pChannel->pTransferRing->getNextIndex(pChannel->actualTransferRingReadPointer);
     }
   }

   if(pChannel->numReInCache > origAvailableEds)
   {
      pChannel->numReInCache = 0;
      NOTIF_HandleSystemError((uint8_t)IPA_HW_NO_ED_IN_RING_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
   }

   if(numBamDescProcessed)
   {
      if(CHANNEL_isWaitingBAM(hChannel))
      {
         // notify channel manager, bam descriptors are available
         notif_t newNotif = {IMPLICIT_CTXT,MHI_BAM_AVAIL,hChannel,0};
         NOTIF_Push(newNotif, TRUE);
      }

#ifdef UC_ENABLE_DEBUG_LOGGING
      GSI_LogFifoState(pChannel->hPipe, &(gIpaStats.mhiStats.mhiCnlStats[hChannel].bamStats));
#endif //UC_ENABLE_DEBUG_LOGGING
   }

   if(0 == pChannel->numReInCache)
   { 
     /* 
     If there are no Re in Cache, there are two possibilities: 
     1. There were no pending bam desc when we entered this function (or) 
     2. There were pending bam desc but no completions were requested. In that case 
        we'll empty out bam 
     */
     isBAMInterruptEnabled = event_enableBAMInterrupt(hChannel, pChannel);

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
      //If both Consumer and Producer pipes for DL are empty, fire an MSI
      //Caveat: Though consumer and producer pipes are empty, 
      //if there are packets sitting inside IPA Proc, then we'll end up
      //firing MSI more than once - Revisit if necessary

      EventsmRingInfo_t* pEventRingInfo = pChannel->pEventRingInfo;

      if (isBAMInterruptEnabled &&
          pEventRingInfo->msiInterruptNeeded &&
          !pChannel->isOutChannel) 
      {   
         if (BAM_IsPipeEmpty(IPA_DL_CONSUMER_PIPE_ID) == TRUE)
         {      
          event_sendMSI(pEventRingInfo, FALSE);
         }
         else
         {
           sysTick_schedule_abs(EVENT_SM_DL_MSI_TIMER, event_dlMSIExpiryCallback, (uint32_t)pEventRingInfo);
           pEventRingInfo->dlMsiTimerRunning = TRUE;
         }

          //Reset the flag that indicates that BamActive  notification has been posted
          pChannel->isBamActivePosted = FALSE;
      }
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

      if(pChannel->suspendPending)
      {
         //move to state 3.2
         event_performSuspendSequence(pChannel, hChannel);
      }
      else
      {
         pChannel->subState = EVENTSM_CHANNEL_SUB_STATE_IDLE;
      }
   }
   else
   {
      //send EDs to event ring
      static QmbNotifParams_t qmbParam = {MHI_EVENT_RING, 0};
      qmbParam.id = hChannel;

      //Send write transfer to QMB (of up to 8 EDs)
      QMB_SendTransfer(pEventRingInfo->eventRing.getRp(),
                       (uint32_t)pChannel->reCache,
                        pChannel->numReInCache*sizeof(MhiEventRingElement_t),
                        QMB_OPERATION_WRITE,
                        qmbParam);

      //update ring local read pointer
      event_insertToActiveList(&pEventRingInfo->activeWrites, hChannel, pEventRingInfo->eventRing.advanceRi(pChannel->numReInCache));

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
      pChannel->pEventRingInfo->numPendingEvents += pChannel->numReInCache;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

      pChannel->subState = EVENTSM_CHANNEL_SUB_STATE_WAIT_FOR_QMB_I;
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#ifdef UC_FEATURE_INT_MODERATION
PRAGMA_PLACE_CODE_IN_DRAM
static void event_sysTickCallback(uint32_t param)
{
   EventsmRingInfo_t* pEvent = (EventsmRingInfo_t*)param;
   
   //send delayed MSI interrupt
   if(TRUE == pEvent->msiInterruptNeeded)
   {
      event_sendMSI(pEvent, TRUE);
   }
   else
   {
      pEvent->msiTimerRunning = FALSE;
      sysTick_cancel(param);
   }
}
#endif /* UC_FEATURE_INT_MODERATION */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
static void EVENT_ChkTransferRingState(uint8_t hChannel, boolean* isTREmpty)
{
   EventsmChannelInfo_t* pChannel = &gEventSmDb.channel[hChannel];
#ifdef UC_ENABLE_DEBUG_LOGGING
   IpaHwRingStats_t* pDebug = &(gIpaStats.mhiStats.mhiCnlStats[hChannel].ringStats);
#endif //UC_ENABLE_DEBUG_LOGGING

   uint16_t currentUsage;   
   uint16_t rp = pChannel->actualTransferRingReadPointer;
   uint16_t wp = pChannel->pTransferRing->getWi();
   uint16_t size = pChannel->pTransferRing->getRingSize();

   currentUsage = (wp >= rp)? (wp-rp):(size - rp + wp);

   if((0 == currentUsage) && !(pChannel->isOutChannel))
   {
     //Find actual current usage. This is an optimization to avoid reading Channel context everytime
     pChannel->pTransferRing->setWiLsb(mhi_getDoorBellValue(pChannel->nChannel, TRUE));        
     wp = pChannel->pTransferRing->getWi();

     currentUsage = (wp >= rp)? (wp-rp):(size - rp + wp);
   }

   pDebug->RingUtilCount++;

   if (0 == currentUsage)
   {
     *isTREmpty = TRUE;

#ifdef UC_ENABLE_DEBUG_LOGGING
     pDebug->ringEmpty++;
#endif //UC_ENABLE_DEBUG_LOGGING
   }

#ifdef UC_ENABLE_DEBUG_LOGGING
   else if (size == (currentUsage + 1) )
   {
      pDebug->ringFull++;
   }
   else if (currentUsage > (( size * 3) / 4))
   {
      pDebug->ringUsageHigh++;
   }
   else if (currentUsage < (size / 4))
   {
      pDebug->ringUsageLow++;
   }
#endif //UC_ENABLE_DEBUG_LOGGING
}

#ifdef FEATURE_SENDOOB
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
static void eventSM_OOBModerationTimerCallback(uint32_t param)
{
   uint8_t hChannel = (uint8_t)param;
   boolean isTREmpty = FALSE;

   EventsmChannelInfo_t* pChannel = &gEventSmDb.channel[hChannel];

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   pChannel->oobTimerEndTime = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */

   //Set timer state as expired
   pChannel->OOBModerationTimerState = TIMER_EXPIRED;

   EVENT_ChkTransferRingState(hChannel, &isTREmpty);

   if(isTREmpty)
   {
      if(EventSM_performOOBHandling(hChannel))//,isTREmpty);
      {
        notif_t newNotif = {IMPLICIT_CTXT,OOO,hChannel,0};

        //send notif to event manager
        NOTIF_Push(newNotif, TRUE);
      }
   }
   else
   {
      //Push a doorbell notification to ensure that Channel SM picks up the RE
      //The host may not ring doorbell
      channel_pushDBNotif_ext(hChannel);
   }
}
#endif /* FEATURE_SENDOOB */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#ifdef FEATURE_SENDOOB //Commented out for now, since device ends up sending too many OOBs
#ifdef UC_ENABLE_MHI_DL_UL_SYNC //This is not really related to DLUL Sync, but keep it under that check for now.
PRAGMA_PLACE_CODE_IN_DRAM
boolean EventSM_performOOBHandling(uint8_t hChannel)//, boolean isTREmpty)
{
  boolean retVal = FALSE;
  EventsmChannelInfo_t* pChannel = &gEventSmDb.channel[hChannel];

  IpaHwConfigMhiCmnInfoData_t* pMhiCmnCfg = gEventSmDb.pMhiCmnCfg;

  if (pMhiCmnCfg->isDlUlSyncEnabled)
  {
    /* 
      Send Out of Buffer event if Inbound TR is empty. However to minimize the number
      of events sent to host, we need to do the following:
     
      1. Check the number of Ring elements (NRe) we processed since the last OOB
      2. If NRe > threshold or OOBModerationTimer has expired, we can send OOB event
      3. If NRe < threshold, start timer. On timer expiry
      This is the scheme to defer the OOB event. The threshold is 75% of Transfer ring size
     
      Also this event is sent only if the flags indicate that they should not be supressed
    */
    if (
        (!(gUserFlags & IPA_HW_FLAG_NO_REPORT_OOB)) //&&
        //(isTREmpty)                                 && 
        //(!pChannel->isOutChannel)
       )
    {
       if(
          (pChannel->numTREProcSinceOOB >= ((pChannel->pTransferRing->getRingSize()*3)/4)) ||
          (pChannel->OOBModerationTimerState == TIMER_EXPIRED)
         )
       {
          EventsmMatadataInfo_t metadata = {0};

          metadata.type = EventsmMatadataInfo_t::TYPE::OUT_OF_BUFFER;
          metadata.ieob = 1; //Need to set this so the event is written to ER

          //Note that we are leaving BEI as 0 since we want the MSI
          //to fire as soon as this event is written to host.

          //put the metadata in queue. We dont need to reserve space in the meta data
          //Q for OOB events since when we push this to the Q, the Q should already
          //be empty
          EVENT_PushMetadata(hChannel, metadata);

          //Set the return value indicating we pushed OOB event to metadata Q
          retVal = TRUE;

          //Note that we have just sent an OOB. We will get a QMB done for sending
          //this event and we should not act on it
          pChannel->sendOOB = TRUE;

          if(pChannel->OOBModerationTimerState == TIMER_RUNNING)
          {
            //Cancel running timer and set timer state to uninitialized
            EVENT_SM_CANCEL_OOB_MODERATION_TIMER(hChannel);
          }

          //Count stats
          if(pChannel->OOBModerationTimerState == TIMER_EXPIRED)
          {
            gIpaStats.mhiStats.mhiCnlStats[hChannel].num_OOB_timer_expiry++;
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
            pChannel->timer_based_oob_push_time = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
          }
          else
          {
            gIpaStats.mhiStats.mhiCnlStats[hChannel].num_OOB++;
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
            pChannel->threshold_oob_push_time = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
          }
          //clear the numTREProcSinceOOB
          pChannel->numTREProcSinceOOB = 0;

          //Clear the timer state to uninitialized
          pChannel->OOBModerationTimerState = TIMER_UNINITIALIZED;
       } //threshold hit or timer expired
       else
       {
         //Threshold not hit, timer not expired. If timer not running, start it
          if(
             (pChannel->OOBModerationTimerState == TIMER_UNINITIALIZED) &&
             (!(gUserFlags & IPA_HW_FLAG_NO_START_OOB_TIMER))
            )
          {            
            sysTick_schedule(EVENT_SM_OOB_MODERATION_TIMER,
                             eventSM_OOBModerationTimerCallback, 
                             scheduleType::ONCE,
                             hChannel);

            pChannel->OOBModerationTimerState = TIMER_RUNNING;

#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
            pChannel->oobTimerStartTime = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */

            //Keep count of the number of times we start OOB moderation timer
            gIpaStats.mhiStats.mhiCnlStats[hChannel].num_OOB_moderation_timer_start++;
          }
       }
    } //OOB can be sent, IN Channel TR is empty
  }

  return retVal;
}
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
#endif /* FEATURE_SENDOOB */


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void EVENT_ProcessNotification(const notif_t &curNotif)
{
   uint8_t hChannel = curNotif.id;
   EventsmChannelInfo_t* pChannel = &gEventSmDb.channel[hChannel];
   IpaHwConfigMhiCmnInfoData_t* pMhiCmnCfg = gEventSmDb.pMhiCmnCfg;

#ifdef UC_ENABLE_DEBUG_LOGGING
   IpaHwStatsMhiCnlInfoData_t* pDebug = &(gIpaStats.mhiStats.mhiCnlStats[hChannel]);
#endif //UC_ENABLE_DEBUG_LOGGING

   //Event SM process the following notifications: qmb, bam, suspend, invalid_re, no_op
   switch(curNotif.type) //switch/case is ordered according to frequentness
   {

   case BAM_INT:
#ifdef UC_ENABLE_DEBUG_LOGGING
      pDebug->bamInt++;

#ifdef UC_EOT_COAL_DEBUG
      pDebug->pipeInfo[pDebug->wi].swOfstIdx = curNotif.payload;
      pDebug->pipeInfo[pDebug->wi].PI = BAM_pipeGetPI(pChannel->hPipe);
      pDebug->pipeInfo[pDebug->wi].eventSMstate = (uint8_t) pChannel->subState;
      pDebug->wi = (pDebug->wi + 1)%100;
#endif //UC_EOT_COAL_DEBUG

#endif //UC_ENABLE_DEBUG_LOGGING

      if(EVENTSM_CHANNEL_SUB_STATE_SUSPENDED == pChannel->subState)
      {
         /*This is a rare case since A7 suspends the producer pipe before suspending uC channels
           However if there are inflight data inside IPA, the suspend is applied only after the data
           is moved. So there is a remote possibility that uC might get this interrupt in suspend state
           When the channel is resumed, device will poll the bam state and send completion events          
         */
         
         //move to state 4.1 and go back to 4.0
         if(!(IPA_HW_FLAG_NO_REPORT_MHI_CHANNEL_WAKE_UP & gUserFlags))
         {
            //trigger wake up event if needed
            IpaHwMhiChannelWakeupEventData_t eventParams;

            eventParams.params.channelHandle = hChannel;
            CPU_COMM_WriteEvent((uint8_t)IPA_HW_2_CPU_EVENT_MHI_CHANNEL_WAKE_UP_REQUEST, eventParams.raw32b);
         }
      }
      else if(EVENTSM_CHANNEL_SUB_STATE_IDLE == pChannel->subState)
      {
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
         //Post notification to ChannelSM indicating BAM is active. 
         //We need to post this notification so UL data can be pulled by uC
         //when device is moving DL (in channel) data to host         

         if ((!pChannel->isOutChannel))
         {
            if (pChannel->pEventRingInfo->dlMsiTimerRunning == TRUE) 
            {
               pChannel->pEventRingInfo->dlMsiTimerRunning = FALSE;
               sysTick_cancel_abs(); //cancel the systick abs timer before sending msi
            }
            if((!pChannel->isBamActivePosted))
            {
              // notify channel manager, bam descriptors are available
              notif_t newNotif = {IMPLICIT_CTXT,MHI_BAM_ACTIVE,hChannel,0};
              NOTIF_Push(newNotif, TRUE);

              //Mark that BAMActive notification has been posted
              pChannel->isBamActivePosted = TRUE;

              //Sample the DL transfer ring to get the updated WP
              pChannel->pTransferRing->setWiLsb(mhi_getDoorBellValue(pChannel->nChannel, TRUE));            
            }
          }

#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

         //move to state 1.2
         return event_tryToPrepareEDs(hChannel, pChannel);
      }
      
      break;
   
   case QMB_DONE:
      if(EVENTSM_CHANNEL_SUB_STATE_WAIT_FOR_QMB_I == pChannel->subState)
      {
         boolean  isTREmpty = FALSE;
    	 EventsmActiveWrite_t* activeWrite;
         QmbNotifParams_t qmbParam = {IMPLICIT_CTXT, 0};
         EventsmRingInfo_t* pEventRingInfo = pChannel->pEventRingInfo;

#ifdef UC_FEATURE_INT_MODERATION
         IpaHwConfigMhiEventInfoData_t* pEventCfg = pEventRingInfo->pEventCfg;        
#endif /* UC_FEATURE_INT_MODERATION */

         activeWrite = event_markEntryInActiveList(&pEventRingInfo->activeWrites, hChannel);

         if(NULL == activeWrite)
         {
            pChannel->msiInterruptPending = FALSE;
         }
         else
         {
            //Update Event Ring Context RP
            MMIO_SetRingReadPointer(MMIO_EVENT_RING,
                                     pChannel->nEvent,
                                     pEventRingInfo->eventRing.convertIndexToPointer(activeWrite->eventRingRpToReport),
                                     qmbParam);

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
            //Get the new Event threshold value. This is to account for any configuration change
            //Note that this will have to be revisited when we have a single event ring for UL and DL
            pEventRingInfo->maxPendingEventThreshold = pChannel->isOutChannel ? 
               gEventSmDb.pMhiCmnCfg->ulMsiEventThreshold : gEventSmDb.pMhiCmnCfg->dlMsiEventThreshold;
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

            //move to state 3.1
            //Send MSI interrupt (if needed)
            if((TRUE == pChannel->msiInterruptPending )
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
               //Fire MSI, if event writes reached a threshold
               || ((pMhiCmnCfg->isDlUlSyncEnabled) && (pEventRingInfo->numPendingEvents > pEventRingInfo->maxPendingEventThreshold))
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
               )
            {
              
              pChannel->msiInterruptPending = FALSE;
              
              event_sendMSI(pEventRingInfo, FALSE);

              //Reset the flag that indicates that BamActive  notification has been posted
              pChannel->isBamActivePosted = FALSE;

#ifdef UC_ENABLE_DEBUG_LOGGING
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
               if (pMhiCmnCfg->isDlUlSyncEnabled) 
               {
                  //Note that threshold MSI will be less than number of immediateMsi.
                  pDebug->thresholdMsi++;
               }
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
#endif //UC_ENABLE_DEBUG_LOGGING

#ifdef UC_FEATURE_INT_MODERATION
              //if MSI interrupt timer is running, then reschedule the timer
              if(TRUE == pEventRingInfo->msiTimerRunning)
              {
                 sysTick_cancel((uint32_t)pEventRingInfo);
                 sysTick_schedule(pEventCfg->intmodtValue, event_sysTickCallback, scheduleType::REPEAT, (uint32_t)pEventRingInfo);
              }
#endif /* UC_FEATURE_INT_MODERATION */
            }
            else
            {
#ifdef UC_ENABLE_MHI_DL_UL_SYNC //For DL UL Sync case, device doesnt run int modt but interrupt needed needs to be set to true
              if (pMhiCmnCfg->isDlUlSyncEnabled)
              {
                pEventRingInfo->msiInterruptNeeded = TRUE;
              }
              else 
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
              {
#ifdef UC_FEATURE_INT_MODERATION //this is a complement of UC_ENABLE_MHI_DL_UL_SYNC

               //if there is no MSI timer running then need to start it
               //If int mod is disabled and host has set BEI = 1 on all TRBs, 
               //then we don't interrupt host until it queues a TRB with BEI = 0
               if (0 != pEventCfg->intmodtValue)
               {
                 pEventRingInfo->msiInterruptNeeded = TRUE;
                 if(FALSE == pEventRingInfo->msiTimerRunning)
                 {
                    pEventRingInfo->msiTimerRunning = TRUE;
                    sysTick_schedule(pEventCfg->intmodtValue, event_sysTickCallback, scheduleType::REPEAT, (uint32_t)pEventRingInfo);
                 }
               }
#endif /* UC_FEATURE_INT_MODERATION */
              }
            }

#ifdef FEATURE_SENDOOB
           if (pChannel->sendOOB == TRUE)
           {
              //We sent an OOB notification just now. No need to check again.
              //Else we'll end up in an infinite OOB posting loop 
              //(check TR empty -> post OOB -> Once it's posted check TR is empty -> post OOB -> and so on...)
              pChannel->sendOOB = FALSE;
           }
           else
#endif /* FEATURE_SENDOOB */
           {
             EVENT_ChkTransferRingState(hChannel, &isTREmpty);
#ifdef FEATURE_SENDOOB
             if(!pChannel->isOutChannel)
             {
                if(isTREmpty)
                {
                   (void)EventSM_performOOBHandling(hChannel);//,isTREmpty);
                }
                else
                {
                   if(CHANNEL_isWaitingDb(hChannel))
                   {
                     //Push a doorbell notification to ensure that Channel SM picks up the RE
                     //The host may not ring doorbell
                     channel_pushDBNotif_ext(hChannel);                
                   }
                }
             }
#endif /* FEATURE_SENDOOB */
           } // Check if OOB needs to be sent
         }

         //Check if need to suspend - in such case report CPU about state change
         //If OOB is pending finish posting it to host before suspending
         if(pChannel->suspendPending 
#ifdef FEATURE_SENDOOB
            && !pChannel->sendOOB
#endif /* FEATURE_SENDOOB */
           )
         {
            //move to state 3.2
            event_performSuspendSequence(pChannel, hChannel);
         }
         else
         {
            //move to state 1.2 
            return event_tryToPrepareEDs(hChannel, pChannel); 
         }
      }
      else
      {
    	  //this potential can happen in case channel manager report about channel error to CPU which reset the channel before ED was sent to Host
    	  //but this is not expected scenario
         CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_EV_TRANSITION_WARN);
      }
      
      break;

   case OOO:
      
      if(EVENTSM_CHANNEL_SUB_STATE_IDLE == pChannel->subState)
      {
         //move to state 1.2
         return event_tryToPrepareEDs(hChannel, pChannel);
      }
      break;

   case STOP_EVENT_UPDATE:
   
      pChannel->suspendPending = TRUE;

      if(EVENTSM_CHANNEL_SUB_STATE_IDLE == pChannel->subState)
      {
         //move to state 1.2 
         return event_tryToPrepareEDs(hChannel, pChannel);
      }
      else if (EVENTSM_CHANNEL_SUB_STATE_SUSPENDED == pChannel->subState)
      {
         // Channel is already suspended, just send the response now
         IpaHwMhiStopEventUpdateData_t stopEventResp;
         stopEventResp.params.channelHandle = hChannel;
         CPU_COMM_WriteResponse(IPA_CPU_2_HW_CMD_MHI_STOP_EVENT_UPDATE, stopEventResp.raw32b);
      }
      break;
   
   default:
      assert_ex(FALSE && "invalid state machine transaction"); // that should never happen
      break;
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void EVENT_PushMetadata(uint8_t hChannel, EventsmMatadataInfo_t elem)
{
   if(gEventSmDb.channel[hChannel].metadataQueue.push(elem))
   {
      CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_QUEUE_OVERFLOW_WARN);
   }

   /*---------------------------------------------------------------------------
     Count the number of Transfer Ring elements processed since the last
     OOB event. This is used to defer sending the OOB thereby reducing the
     number of MSIs to the host.
    
     In Channel SM, there will not be any check for a threshold to be hit
     for pulling in Transfer ring elements
   ---------------------------------------------------------------------------*/
   if (elem.type == EventsmMatadataInfo_t::TYPE::TRANSFER) 
   {
     gEventSmDb.channel[hChannel].numTREProcSinceOOB++;
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void EVENT_SetMsiInfo(IpaHwConfigMhiMsiInfoData_t* mhiMsiCfg)
{
	*(gEventSmDb.pMhiMsiCfg) = *mhiMsiCfg;    
}

PRAGMA_PLACE_CODE_IN_DRAM
void EVENT_Init(void)
{
    uint8_t i;

    //Add reference to the global MSI config location
    gEventSmDb.pMhiMsiCfg = &(gIpaConfig.mhiConfig.mhiMsiCfg);

    //Add reference to the global MHI config location
    gEventSmDb.pMhiCmnCfg = &(gIpaConfig.mhiConfig.mhiCmnCfg);

    //Add references to the global ER config location
    for (i=0 ; i< MHI_MAX_NUM_OF_EVENT_RING; i++)
    {
      gEventSmDb.ring[i].pEventCfg = &(gIpaConfig.mhiConfig.mhiEvtCfg[i]);
    }
}

#endif // UC_FEATURE_MHI
