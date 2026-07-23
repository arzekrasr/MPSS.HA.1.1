/*=========================================================================*//**
    @file  bam.cpp

    @brief Implements the bam class
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
#include "bam.h"
#include "hal.h"
#include "notif_mgr.h"

#ifndef UC_FEATURE_BAM_APIS_DISABLE

#define BAM_P_CTRLn_OFFSET             0x0
#define BAM_P_RSTn_OFFSET              0x4
#define BAM_P_IRQ_ENn_OFFSET           0x18
#define BAM_P_TRUST_REGn_OFFSET        0x30
#define BAM_P_DESC_FIFO_ADDRn_OFFSET   0x81c
#define BAM_P_FIFO_SIZESn_OFFSET       0x820


//#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

#ifdef UC_EOT_COAL_DEBUG
typedef struct BamDbgPipe_t
{
   uint8_t evRegIdx;
   uint8_t swOfstIdx;
}BamDbgPipe_t;

typedef struct BamDbgIdx_t
{
   BamDbgPipe_t bamDbgPipe[BAM_NUM_OF_PIPES];
   uint8_t pipesMask;
   uint32_t timetick;
}BamDbgIdx_t;

typedef struct BamDbg_t
{
  BamDbgIdx_t BamDbgIdx[100];
  uint8_t wi;
}BamDbg_t;

BamDbg_t gbamDbg;
#endif //UC_EOT_COAL_DEBUG

//global database for module
#ifdef UC_FEATURE_POWER_COLLAPSE
PRAGMA_PLACE_DATA_IN_PCDATA
#endif
BamDb_t gBamDb;

//#pragma pack(pop) /* Revert alignment to what it was previously*/

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void bamNdpInt_Handler(void) __irq
{
   static notif_t newNotif = {IMPLICIT_CTXT,BAM_INT,0,0};
   uint32_t pipesMask, enabledPipesMask;
   uint32_t pipeToServe;

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

   //read BAM interrupt bitmask for pipes
   pipesMask = HWIO_INFI(BAM_IRQ_SRCS_EEn, HAL_EE_UC, P_IRQ);

   enabledPipesMask = HWIO_INI(BAM_IRQ_SRCS_MSK_EEn, HAL_EE_UC);

   //Service only for pipes for which uC has enabled IRQ
   pipesMask &= enabledPipesMask;

   if(pipesMask)
   {
      pipeToServe = SERVICES_RoundRobinArbiter(pipesMask, gBamDb.nextPipeToServe);

      //send notification
      newNotif.id =  pipeToServe; //provide user nPipe as id 

      NOTIF_Push(newNotif, FALSE);

      gBamDb.nextPipeToServe = pipeToServe + 1; //no need to take care for wrap around - in worst case next interrupt will lead to case B

      //Disable Int for this pipe. It'll be enabled by EventSM when needed
      BAM_DisableInt(pipeToServe);

   }

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

}

#ifdef UC_ENABLE_EOT_COAL
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void ipa3Int_Handler(void) __irq
{
   static notif_t newNotif = {IMPLICIT_CTXT,BAM_INT,0,0};
   uint32_t pipesMask;
   uint8_t i;

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

#ifdef UC_EOT_COAL_DEBUG
   BamDbgIdx_t* bamDbgIdx = &(gbamDbg.BamDbgIdx[gbamDbg.wi]);
   gbamDbg.wi = (gbamDbg.wi + 1)%100;
#endif //UC_EOT_COAL_DEBUG

   //read EOT interrupt bitmask for pipes
   pipesMask = HWIO_INFI(IPA_IRQ_SRCS_EE_n, HAL_EE_UC, IPA_IRQ_SRCS);

      
   //clear the EOT Coal IRQ
   HWIO_OUTI(IPA_IRQ_CLR_EE_n, HAL_EE_UC, 
             (1 << HWIO_SHFT(IPA_IRQ_CLR_EE_n, EOT_COAL_IRQ_CLR)));

   //clear interrupt
   HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, HAL_EE_UC ,2);

   //re-read the EOT interrupt bitmask for pipes since there could be a race condition
   pipesMask |= HWIO_INFI(IPA_IRQ_SRCS_EE_n, HAL_EE_UC, IPA_IRQ_SRCS);

#ifdef UC_EOT_COAL_DEBUG
   bamDbgIdx->pipesMask = (uint8_t)pipesMask;
   bamDbgIdx->timetick = HWIO_IN(IPA_TAG_TIMER);
#endif //UC_EOT_COAL_DEBUG

   for (i = 0 ; i < BAM_NUM_OF_PIPES ; i++ )
   {
#ifdef UC_EOT_COAL_DEBUG
      bamDbgIdx->bamDbgPipe[i].evRegIdx = HWIO_INFI(BAM_P_EVNT_REGn, gBamDb.pipe[i].nPipe, P_DESC_FIFO_PEER_OFST)/BAM_DESC_SIZE_IN_BYTES;
      bamDbgIdx->bamDbgPipe[i].swOfstIdx = HWIO_INFI(BAM_P_SW_OFSTSn, gBamDb.pipe[i].nPipe, SW_DESC_OFST)/BAM_DESC_SIZE_IN_BYTES;
#endif //UC_EOT_COAL_DEBUG

      //For now commenting out the below pipesmask check since the below scenario will result in missing interrupt for a particular pipe
      // 1.   uC reads IRQ SRCS Mask Value : 10
      // 1.5  IPA updates the IRQ SRCS Mask: 11
      // 2    uC clears the EOT Coal IRQ and IRQ Srcs Mask is: 00
      // 3    Now uC misses the IRQ set for 0th pipe
      //if (pipesMask & (1 << gBamDb.pipe[i].nPipe))
      {
         //send notification
         newNotif.id = gBamDb.pipe[i].nPipe; //provide nPipe as id in notif

#ifdef UC_EOT_COAL_DEBUG
         newNotif.payload = bamDbgIdx->bamDbgPipe[i].swOfstIdx; //provide swofstidx as payload
#endif //UC_EOT_COAL_DEBUG

         NOTIF_Push(newNotif, FALSE);
      }
   }

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

}
#endif //UC_ENABLE_EOT_COAL

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void BAM_PipeReset(uint8_t hPipe, IPAIF_DIR dir)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
   uint32_t pipeBaseAddrr = HWIO_ADDRI(BAM_P_CTRLn, pPipe->nPipe);

   pPipe->processingIndex = 0;
   pPipe->writeIndex = 0;

   pPipe->pDescFifo = (IPAIF_Desc_t* )(HAL_UC_MEM_ADDR_FIRST + 
                                    (hPipe*BAM_DESC_FIFO_SIZE_IN_BYTES));

   pPipe->descFifoSizeInElements = BAM_DESC_FIFO_SIZE_IN_ELEMENTS;

   //Reset BAM pipe
   BAM_PipeCoreReset(pPipe->nPipe, dir);

   if ((FALSE == gIsEOTCoalEnabled) && (IPAIF_DIR_CONSUMER == dir))
   {
     //If EOT Coal is disabled, for Consumer enable only INT IRQ
     out_dword(pipeBaseAddrr + BAM_P_IRQ_ENn_OFFSET, HWIO_FMSK(BAM_P_IRQ_ENn, P_PRCSD_DESC_EN));
   }
   else
   {
     //For EOT Coal case, enable EOT IRQ for both consumer and producer
     //If EOT Coal is disabled, enable only for Producer
     out_dword(pipeBaseAddrr + BAM_P_IRQ_ENn_OFFSET, HWIO_FMSK(BAM_P_IRQ_ENn, P_TRNSFR_END_EN));
   }

   //Unmask pipe interrupt statuses
   out_dword(pipeBaseAddrr + BAM_P_IRQ_ENn_OFFSET, HWIO_FMSK(BAM_P_IRQ_ENn, P_PRCSD_DESC_EN) | HWIO_FMSK(BAM_P_IRQ_ENn, P_TRNSFR_END_EN));

   //configure descriptor fifo - Remove the IPA wrapper mask before storing the fifo addr in the register
#if defined MDM9x45 || defined MSM8996 || defined MDM9x55
   out_dword(pipeBaseAddrr + BAM_P_DESC_FIFO_ADDRn_OFFSET , (uint32_t)(((uint32_t)pPipe->pDescFifo & (~IPA_WRAPPER_MSK))));
#else
   out_dword(pipeBaseAddrr + BAM_P_DESC_FIFO_ADDRn_OFFSET , (uint32_t)(pPipe->pDescFifo));
#endif
   out_dword(pipeBaseAddrr + BAM_P_FIFO_SIZESn_OFFSET , (pPipe->descFifoSizeInElements*BAM_DESC_SIZE_IN_BYTES));

   //configure pipe mode and direction and enable it
   out_dword(pipeBaseAddrr + BAM_P_CTRLn_OFFSET, HAL_BAM_PIPE_MODE_SYSTEM | dir | HAL_BAM_PIPE_ENABLE);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t BAM_PipeGetNumOfAvailableDescriptors(uint8_t hPipe)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];

   //in case WI == PI fifo is empty

   if(pPipe->writeIndex >= pPipe->processingIndex)
   {
	   //in order to avoid double meaning for case wp==rp the max number of elements in fifo is limited to fifo size minus one
	   return ((pPipe->descFifoSizeInElements - 1) - pPipe->writeIndex + pPipe->processingIndex);
   }
   else //pPipe->processingIndex > pPipe->writeIndex
   {
	   //in case PI = WI + 1 fifo is full
	   return (pPipe->processingIndex - pPipe->writeIndex - 1);
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
IPAIF_DESC_FIFO_STATE BAM_pipeGetDescFifoState(uint8_t hPipe)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
   uint8_t numDescAvailable = BAM_PipeGetNumOfAvailableDescriptors(hPipe);

   if (0 == numDescAvailable)
   {
      return IPAIF_DESC_FIFO_FULL;
   }
   else if (0 == (pPipe->descFifoSizeInElements - numDescAvailable - 1))
   {
      return IPAIF_DESC_FIFO_EMPTY;
   }
   else
   {
      return IPAIF_DESC_FIFO_NOT_EMPTY;
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
boolean BAM_IsPipeEmpty(uint8_t nPipe)
{
  uint32_t readIndex, writeIndex;

  readIndex = HWIO_INFI(BAM_P_SW_OFSTSn, nPipe, SW_DESC_OFST);
  writeIndex = HWIO_INFI(BAM_P_EVNT_REGn, nPipe, P_DESC_FIFO_PEER_OFST);

  return ((readIndex == writeIndex)? TRUE : FALSE );
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void BAM_EnableInt(uint8_t nPipe)
{
   uint32_t val;

   //clear all interrupt from pipe
   HWIO_OUTI(BAM_P_IRQ_CLRn, nPipe, 0xFFFFFFFF);

   //Enable Interrupt
   val = HWIO_INI(BAM_IRQ_SRCS_MSK_EEn, HAL_EE_UC);
   HWIO_OUTI(BAM_IRQ_SRCS_MSK_EEn, HAL_EE_UC, (val | (1 << nPipe)));
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void BAM_DisableInt(uint8_t nPipe)
{
   uint32_t val;

   //Disable Interrupt
   val = HWIO_INI(BAM_IRQ_SRCS_MSK_EEn, HAL_EE_UC);
   HWIO_OUTI(BAM_IRQ_SRCS_MSK_EEn, HAL_EE_UC, (val & ~(1 << nPipe)));

   //clear all interrupt from pipe
   HWIO_OUTI(BAM_P_IRQ_CLRn, nPipe, 0xFFFFFFFF);
}

#ifdef UC_ENABLE_DEBUG_LOGGING
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void BAM_LogFifoState(uint8_t hPipe, IpaHwBamStats_t* pbamDebug)
{
   BamPipeInfo_t* pPipe  = &gBamDb.pipe[hPipe];

   uint32_t numDescAvail = BAM_PipeGetNumOfAvailableDescriptors(hPipe);
   uint32_t currentUsage = pPipe->descFifoSizeInElements - numDescAvail - 1;

   pbamDebug->bamUtilCount++;

   if (0 == numDescAvail)
   {
      pbamDebug->bamFifoFull++;
   }
   else if (pPipe->descFifoSizeInElements == (numDescAvail+1) )
   {
      pbamDebug->bamFifoEmpty++;
   }
   else if (currentUsage > (( pPipe->descFifoSizeInElements * 3) / 4))
   {
      pbamDebug->bamFifoUsageHigh++;
   }
   else if (currentUsage < (pPipe->descFifoSizeInElements / 4))
   {
      pbamDebug->bamFifoUsageLow++;
   }

}
#endif // UC_ENABLE_DEBUG_LOGGING

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void BAM_ProcessNotification(notif_t& curNotif)
{
   
   /* 
     The pipe number on which the interrup happened is present in the id of the
     notification
    
     From the pipe number on which the interrupt happened, get the index into
     gBamDb . From this, find the protocol and the protocol data.
     Update the "context" in the notification with protocol.
     Update the "id" in the notification with the protocol data.
   */
   uint8_t index = gBamDb.nPipe2hPipeLut[curNotif.id];

  // if (index >= BAM_NUM_OF_PIPES)
  // {
  //    DEBUG_SW_BREAK();
  // }

   curNotif.context = (notifCtxt)gBamDb.pipe[index].notif_hdlr;
   curNotif.id = gBamDb.pipe[index].notif_data;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void BAM_PipeCoreReset(uint8_t pipe_num, IPAIF_DIR pipe_dir)
{

#ifdef UC_FEATURE_PIPE_RESET_WA
  uint8_t ipa_debug_bus_data = 0xFF;

  //Do the workaround if this is a producer pipe
  if (pipe_dir == IPAIF_DIR_PRODUCER)
  {
     // Enable Step Mode Breakpoint on TX start (TX command processing)
     HWIO_OUTF(IPA_STEP_MODE_BREAKPOINTS, HW_EN, 0x10000);


     //Select the debug bus configuration to examine the state of the debug bus
     HWIO_OUTF(IPA_DEBUG_DATA_SEL, PIPE_SELECT, 0);
     HWIO_OUTF(IPA_DEBUG_DATA_SEL, INTERNAL_BLOCK_SELECT, 2);
     HWIO_OUTF(IPA_DEBUG_DATA_SEL, EXTERNAL_BLOCK_SELECT, 1);

     //Ensure bits 7:0 of IPA_DEBUG_DATA is 0
     while( (ipa_debug_bus_data = (HWIO_IN(IPA_DEBUG_DATA) & 0xFF)) != 0 );  

  }
#endif //UC_FEATURE_PIPE_RESET_WA

  //if pipe not disabled
  if (HWIO_INFI(BAM_P_CTRLn, pipe_num, P_EN) != 0)
  {
     //Disable pipe
     HWIO_OUTFI(BAM_P_CTRLn, pipe_num, P_EN, 0);
  }

  //Assert reset for the BAM pipe
  HWIO_OUTI(BAM_P_RSTn, pipe_num, 1);

  //Deassert reset
  HWIO_OUTI(BAM_P_RSTn, pipe_num, 0);

#ifdef UC_FEATURE_PIPE_RESET_WA
  //Do the workaround if this is a producer pipe
  if (pipe_dir == IPAIF_DIR_PRODUCER)
  {
     // Disable Step Mode Breakpoint on TX start (TX command processing)
     HWIO_OUTF(IPA_STEP_MODE_BREAKPOINTS, HW_EN, 0x0);
  }
#endif //UC_FEATURE_PIPE_RESET_WA

}

#endif //UC_FEATURE_BAM_APIS_DISABLE
