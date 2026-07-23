/*=========================================================================*//**
    @file  bam.h

    @brief Interface of  the bamDRIVER
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef BAM_H_
#define BAM_H_
#ifndef UC_FEATURE_BAM_APIS_DISABLE
#include "global_defs.h"
#include "nvic_drv.h"
#include "ipa.h"
#include <string.h>
#include "ipa_hw_interface_i.h"
#include "ipa_if.h"
#include "notif_mgr.h"

#ifdef UC_SW_WA_AHB_ARBITER
#include "qmb.h"
#endif
#endif /* UC_FEATURE_BAM_APIS_DISABLE */
#define BAM_DESC_FIFO_SIZE_IN_ELEMENTS      96     //number of descriptors in fifo for consumer/producer pipe
#define BAM_NUM_OF_PIPES                    3      //number of BAM pipes can be allocated
#define BAM_PIPE_INVALID                    0xFF   //Invalid pipe number
#define BAM_DESC_SIZE_IN_BYTES               sizeof(IPAIF_Desc_t)
#define BAM_DESC_FIFO_SIZE_IN_BYTES                (BAM_DESC_FIFO_SIZE_IN_ELEMENTS*BAM_DESC_SIZE_IN_BYTES)

#ifndef UC_FEATURE_BAM_APIS_DISABLE

//sanity checks
#if (((BAM_DESC_FIFO_SIZE_IN_ELEMENTS * BAM_NUM_OF_PIPES) * 8) >=  \
      (HAL_UC_MEM_ADDR_LAST - HAL_UC_MEM_ADDR_FIRST))
#error "BAM Fifo sanity check failure"
#endif


//#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

/**
 * @brief   BAM pipe information. 
*/
typedef struct BamPipeInfo_t
{
   IPAIF_Desc_t*   pDescFifo;
   uint8_t         descFifoSizeInElements;
   uint8_t         processingIndex;
   uint8_t         writeIndex;
   uint8_t         nPipe;
   uint8_t         notif_hdlr; // used to identify the module that has to handle the notification
   uint8_t         notif_data; // user data that has to be passed to the notification handler
}BamPipeInfo_t;

/**
 * @brief   global database for BAM driver. 
*/
typedef struct BamDb_t
{
   BamPipeInfo_t pipe[BAM_NUM_OF_PIPES];
   uint32_t      nextPipeToServe;
   uint8_t       nPipe2hPipeLut[HAL_IPAIF_NUM_OF_PIPES];
}BamDb_t;

//#pragma pack(pop) /* Revert alignment to what it was previously*/


extern BamDb_t gBamDb;	/**< The bam database */

/**
 * @brief   IRQ Handler for BAM Interrupt 
*/
void bamNdpInt_Handler(void) __irq;


/**
 * @brief   Polls continuously until BAM pipe becomes empty .
*/
PRAGMA_PLACE_CODE_IN_DRAM
inline void BAM_WaitOnPipeEmpty(uint8_t hPipe)
{
  BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
  uint32_t readIndex = (HWIO_INFI(BAM_P_SW_OFSTSn, pPipe->nPipe, SW_DESC_OFST)/BAM_DESC_SIZE_IN_BYTES);

  while(readIndex != pPipe->writeIndex)
  {
    readIndex = (HWIO_INFI(BAM_P_SW_OFSTSn, pPipe->nPipe, SW_DESC_OFST)/BAM_DESC_SIZE_IN_BYTES);
  }
}

/**
 * @brief   initialize BAM driver .
*/
PRAGMA_PLACE_CODE_IN_DRAM
inline void     BAM_Init(void)
{
   gBamDb.nextPipeToServe = 0;

   //Initialize BAM Desc Fifo
   MemClear(HAL_UC_MEM_ADDR_FIRST, 
            ((BAM_DESC_FIFO_SIZE_IN_ELEMENTS * BAM_NUM_OF_PIPES) * BAM_DESC_SIZE_IN_BYTES));

   //Set the pipe number as invalid in all the entries in gBamDb
   for(int index = 0; index < BAM_NUM_OF_PIPES; index++)
   {
      gBamDb.pipe[index].nPipe = BAM_PIPE_INVALID;
   }
}

/**
 * @brief   initialize BAM pipe.
 *
 * @param   nPipe      The number of pipe. 
 * @param   notif_hdlr used to identify the module that has to 
 *                     handle the notification protocol_data
 *          notif_data user data that has to be passed to the
 *                     notification handler
 *  
 * @return  handle of the pipe (index into the gBamDb.pipes)
*/
inline uint8_t     BAM_PipeInit(uint8_t nPipe, uint8_t notif_hdlr, uint8_t notif_data, IPAIF_DIR dir)
{
   uint8_t index = 0;

   //Find an unused pipe
   for(index = 0; index < BAM_NUM_OF_PIPES; index++)
   {
      if(gBamDb.pipe[index].nPipe == BAM_PIPE_INVALID)
      {
         break;
      }
   }
   if(index >= BAM_NUM_OF_PIPES)
   {
      DEBUG_SW_BREAK();
   }

   BamPipeInfo_t* pPipe = &gBamDb.pipe[index];
   uint32_t val;

   pPipe->nPipe = nPipe;
   pPipe->notif_hdlr = notif_hdlr;
   pPipe->notif_data = notif_data;

   //The lookup table is used to find the index into the array of pipes in gBamDb.pipe
   gBamDb.nPipe2hPipeLut[nPipe] = index;

#ifdef UC_ENABLE_EOT_COAL
   if (TRUE == gIsEOTCoalEnabled)
   {
      IPA_EnableEOTCoal(nPipe);
   }
   else
#endif //UC_ENABLE_EOT_COAL
   {
      //enable irq for uC EE in BAM  level
      val = HWIO_INI(BAM_IRQ_SRCS_MSK_EEn, HAL_EE_UC);
      HWIO_OUTI(BAM_IRQ_SRCS_MSK_EEn, HAL_EE_UC, (val | (1u<<nPipe)));
   }


   //assuming BAM_PipeReset would be called before pipe is being used

   return index;
}

/**
 * @brief   De-initialize BAM pipe.
 *
 * @param   pipe_hdl      Handle to the pipe. 
 *   
 * @return  None
*/
inline void BAM_PipeDeInit(uint8_t pipe_hdl)
{
   if(pipe_hdl < BAM_NUM_OF_PIPES)
   {
      //Mark pipe as unused
      gBamDb.pipe[pipe_hdl].nPipe = BAM_PIPE_INVALID;
   }
}

/**
 * @brief   Reset BAM pipe.
 *
 * @param   hPipe The identifier of pipe. 
 * @param   dir   The direction of pipe.
 *
 * @note    Pipe need to be reset before first usage
*/
void     BAM_PipeReset(uint8_t hPipe, IPAIF_DIR dir);

/**
 * @brief   Get the number of free elements (not in use by HW or SW) in pipe's descriptors fifo. 
 *
 * @param   hPipe The identifier of pipe. 
 *
 * @return  The number of free elements in descriptors fifo. 
 *
 * @note    Free descriptors resides between write index and processing index
*/
uint32_t BAM_PipeGetNumOfAvailableDescriptors(uint8_t hPipe);

/**
 * @brief   Get the number of elements pending for SW processing in pipe's descriptors fifo (descriptor were handled by HW and waiting for SW). 
 *
 * @param   hPipe The identifier of pipe. 
 *
 * @return  The number of pending elements in descriptors fifo. 
 *
 * @note    Pending descriptors resides between read index and processing index
*/
inline uint32_t BAM_PipeGetNumOfPendingDescriptors(uint8_t hPipe)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
   uint32_t readIndex = (HWIO_INFI(BAM_P_SW_OFSTSn, pPipe->nPipe, SW_DESC_OFST)/BAM_DESC_SIZE_IN_BYTES);

   //in case RI == PI there are no pending descriptors
   if(readIndex >= pPipe->processingIndex)
   {
	   return (readIndex - pPipe->processingIndex);
   }
   else //pPipe->processingIndex > pPipe->writeIndex
   {
	   return (pPipe->descFifoSizeInElements - pPipe->processingIndex + readIndex);
   }
}

/**
 * @brief   Send descriptor for HW processing
 *
 * @param   hPipe The identifier of pipe. 
 * @param   bufferSize     Size of the buffer in bytes. 
 * @param   bufferAddress  The buffer address. 
 * @param   flags          The BAM flags.
 *
 * @note    Processing is not started until BAM_PipeStart is called
*/
inline void     BAM_PipeQueueDescriptor(uint8_t hPipe,
                                        uint16_t bufferSize,
                                        uint64_t bufferAddress,
                                        IPAIF_DescFlag_t  flags)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
   IPAIF_Desc_t* desc = pPipe->pDescFifo + pPipe->writeIndex;

   //we assume user know what he does (and don't queue descriptors while there is no room in pipe)

#ifdef UC_SW_WA_AHB_ARBITER

   //SW WA to write the BAM desc in IPA SRAM indirectly via QMB instead of direct write
   IPAIF_Desc_t temp_desc = {0};

   temp_desc.ptr = (uint32_t)bufferAddress;
   temp_desc.size = bufferSize;
   temp_desc.flags = flags;

   QMB_TransferBlocking((uint32_t)desc,
                        (uint32_t)&temp_desc,
                        sizeof(IPAIF_Desc_t),
                        QMB_OPERATION_WRITE);
#else
   

   desc->ptr = (uint32_t)bufferAddress;
   desc->size = bufferSize;
   desc->flags = flags;
#endif /* UC_SW_WA_AHB_ARBITER */

   if(bufferSize == 0)//no support for ZLT
   {
      DEBUG_SW_BREAK();
   }

   //Advance write index
   pPipe->writeIndex = ((pPipe->writeIndex + 1) %  pPipe->descFifoSizeInElements);
}

/**
 * @brief   Starts processing of descriptors in pipe by HW. 
 *
 * @param   hPipe The identifier of pipe. 
*/
inline void     BAM_PipeStart(uint8_t hPipe)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
   //trigger transfer. register is write-only, so no read-modify-write.
   HWIO_OUTI(BAM_P_EVNT_REGn, pPipe->nPipe, (pPipe->writeIndex*BAM_DESC_SIZE_IN_BYTES));
}


/**
 * @brief   Get Next transfer information (descriptor and data queued by user) and advance processing index
 *
 * @param   hPipe The identifier of pipe. 
 *
 * @return  The next descriptor of transfer.
*/
inline IPAIF_Desc_t* BAM_pipeGetNextTransferInfo(uint8_t hPipe)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
   IPAIF_Desc_t* desc = &pPipe->pDescFifo[pPipe->processingIndex];

   pPipe->processingIndex = ((pPipe->processingIndex + 1) % pPipe->descFifoSizeInElements);

   return desc;
}

/**
 * @brief   Gets the Pipe Descriptor Fifo State
 *
 * @param   hPipe The identifier of pipe. 
 *
 * @return  Returns the state of Fifo (Empty/Not Empty/Full)
*/
IPAIF_DESC_FIFO_STATE BAM_pipeGetDescFifoState(uint8_t hPipe);

/**
 * @brief   Utility function to check if a specific pipe is 
 *          empty
 *
 * @param   nPipe   Pipe Number
*/
boolean BAM_IsPipeEmpty(uint8_t nPipe);

/**
 * @brief   Enables the BAM interrupt for the specified pipe 
 *
 * @param   nPipe   Pipe Number
*/
void BAM_EnableInt(uint8_t nPipe);

/**
 * @brief   Disables the BAM interrupt for the specified pipe 
 *
 * @param   nPipe   Pipe Number
*/
void BAM_DisableInt(uint8_t nPipe);

#ifdef UC_EOT_COAL_DEBUG
inline uint8_t BAM_pipeGetPI(uint8_t hPipe)
{
   BamPipeInfo_t* pPipe = &gBamDb.pipe[hPipe];
   return pPipe->processingIndex;
}
#endif //UC_EOT_COAL_DEBUG

#ifdef UC_ENABLE_DEBUG_LOGGING
/**
 * @brief   Checks for Bam fifo Empty/Full etc. 
 * 
 * @param   hPipe       The identifier of pipe. 
 * @param   pbamDebug   Pointer to the BAM Stats Structure 
*/
void BAM_LogFifoState(uint8_t hPipe, IpaHwBamStats_t* pbamDebug);
#endif // UC_ENABLE_DEBUG_LOGGING

/**
 * @brief   Process notification by BAM driver
 *
 * @param   curNotif The current notification to process.
*/
void BAM_ProcessNotification(notif_t &curNotif);  

/**
 * @brief   Reset a pipe following the sequence as suggested by 
 *          HW. This is a SW WA for a HW fix
 *
 * @param   pipe_num Pipe that has to be reset 
 * @param   pipe_dir Pipe direction 
*/
void BAM_PipeCoreReset(uint8_t pipe_num, IPAIF_DIR pipe_dir);
#endif /* UC_FEATURE_BAM_APIS_DISABLE */
#endif /* BAM_H_ */
