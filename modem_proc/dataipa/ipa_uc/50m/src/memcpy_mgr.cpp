/*=========================================================================*//**
    @file  memcpy_mgr.cpp

    @brief This module handles the async memcpy requests from CPU
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"
#include "ipa_hw_interface_i.h"
#include "cpu_comm.h"
#include "qmb.h"
#include "doorbell.h"
#include "bam.h"
#include "notif_mgr.h"

#ifdef UC_FEATURE_MHI
/*------------------------------------------------------------------------------
                               Macro Definitions
------------------------------------------------------------------------------*/
#define MEMCPY_NUM_OF_BUFFERS 6        // The number of bounce buffers available
#define MEMCPY_NUM_OF_MAX_READ_BUFF 3  // The number of bounce buffers available for use as a read buffer

/*------------------------------------------------------------------------------
  Enumeration for the buffer manager return codes
------------------------------------------------------------------------------*/
typedef enum
{
  BUFF_PROG_FAIL       = 0x0,    // Found a free buffer to use
  BUFF_PROG_SUCCESS    = 0x1,    // Error detected
  NO_BUFF_AVAIL        = 0x2     // No buffers are available
}buff_prog_return_type_e;

/*------------------------------------------------------------------------------
  Enumeration for the different states of MEM_CPY_MGR (MCM) SM
------------------------------------------------------------------------------*/
typedef enum
{
  MCM_IDLE                    = 0x0,
  MCM_WAIT_FOR_BUFF           = 0x1,
  MCM_WAIT_DMA_COMPLETE       = 0x2,
  MCM_STATE_INVALID           = 0xFF
} mcm_sm_state_type_e;

/*------------------------------------------------------------------------------
                            Structure Definitions
------------------------------------------------------------------------------*/

/*
  Structure that defines the MCM State machine
*/
typedef struct
{
  IpaHwMemCopyData_t*  async_fifo_base;    // Base address of the Async DMA Request fifo
  uint32_t             ri;                 // Async Fifo Read Index
  uint32_t             wi;                 // Async Fifo Write Index
  uint16_t             async_fifo_size;    // Async fifo Size in elements
  IpaHwMemCopyData_t*  curr_async_dma_req; // Current DMA request that uC is programming
  uint32_t             completed_bytes;    // Num bytes that have been programmed to QMB so far
  uint8_t              num_programmed_req; // Num async qmb req programmed
  uint8_t              numRdBuffers;       // Num of bounce buffers used for reads
  mcm_sm_state_type_e  mcm_sm_state;       // state of MCM state machine 
 } mcm_sm_type_s;

/*
  Global Data structure for MCM SM
*/
static mcm_sm_type_s mcm_sm;

typedef struct 
{
   uint32_t destination_addr; 
   uint32_t source_addr;
   uint32_t length;        // If length is zero, this indicates the buffer is free
   uint8_t  buffer[QMB_MAX_NON_ALIGN_TRANSFER_SIZE];
} BuffMgrMetaData_t;

typedef struct
{
   uint32_t rejectedBuffMgrReadReq;    // The number of times MemCpy Mgr tries to sent to a bounce buffer and is rejected (no free bounce buffers)
   uint32_t totalMemCpyCmdsCompleted;  // The number of IPA DMA commands completed
   uint32_t totalBuffMgrCmdsCompleted; // The number of buffer manager commands completed 
   uint32_t totalTimeMemCpyCmds;       // The total running time for IPA DMA commands to complete
} MemCpyStats_t;

/*
  Global Data structure for BUFF MGR
*/
BuffMgrMetaData_t BufferList[MEMCPY_NUM_OF_BUFFERS];

/*============================================================================== 
                             Function Definition
==============================================================================*/
void mcm_transfer_complete(uint8_t isWriteComplete);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void mcm_init(void)
{
   //Set the DMA Req DB DRAM Alias location to 0
   DOORBELL_SetValue(MBOX_GROUP_0, IPA_HWP_ASYNC_DMA_REQ_MBOX_n, 0);
   DOORBELL_SetValue(MBOX_GROUP_0, IPA_HWP_ASYNC_DMA_RSP_MBOX_n, 0);

   mcm_sm.async_fifo_base = (IpaHwMemCopyData_t*)SRAM_MEMCPY_FIFO_START;
   mcm_sm.async_fifo_size = 30;     //Upto 30 DMA requests can be queued

   // Init Stats
   gIpaStats.commonStats.MinPayloadSize = 0xFFFFFFFF;
}

buff_prog_return_type_e buff_mgr_copy(uint32_t srcAddress, uint32_t destAddress, uint32_t length)
{
   uint8_t index;
   uint8_t foundFreeBuff = FALSE;
   QmbNotifParams_t qmbParam = {MEMCPY_BUFF_MGR, 0};

   if (length == 0) 
   {
      // Error
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
      return BUFF_PROG_FAIL;
   }

   if (mcm_sm.numRdBuffers < MEMCPY_NUM_OF_MAX_READ_BUFF) // Check if we have free "read" buffers
   {
      // Search for an available (free) buffer by checking for zero length
      for (index=0; index < MEMCPY_NUM_OF_BUFFERS; index++) 
      {
         if (BufferList[index].length == 0) 
         {
            foundFreeBuff = TRUE;
            break;
         }
      }
   }

   if (FALSE == foundFreeBuff) 
   {
      // Update Stats
      gIpaStats.commonStats.NumRejectedCpyToBuff++;

      // No Free buffers were found
      return NO_BUFF_AVAIL;
   }

   // One free read buffer was found, update count
   mcm_sm.numRdBuffers++;

   // populate the meta data
   BufferList[index].source_addr = srcAddress; 
   BufferList[index].destination_addr = destAddress;
   BufferList[index].length = length;

   // Update index
   qmbParam.id = index;

   // Program QMB to Read into free bounce buffer
   QMB_SendTransfer(srcAddress, (uint32_t)BufferList[index].buffer, length, QMB_OPERATION_READ, qmbParam);

   return BUFF_PROG_SUCCESS;
   
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void mcm_program_dma_req(void)
{
   buff_prog_return_type_e ret_val = BUFF_PROG_SUCCESS;
   uint32_t bytes_to_copy;
   uint32_t bytes_to_copy_dest;
   uint32_t total_length = mcm_sm.curr_async_dma_req->source_buffer_size;

   while (1)
   {
      bytes_to_copy = QMB_ADDRESS_BOUNDARY_LIMIT_IN_BYTES - 
                            ((mcm_sm.curr_async_dma_req->source_addr + mcm_sm.completed_bytes) & 
                              QMB_ADDRESS_BOUNDARY_LIMIT_BYTE_MASK); //calculate the distance from 1K QMB boundary limit on SRC Addr

      bytes_to_copy_dest = QMB_ADDRESS_BOUNDARY_LIMIT_IN_BYTES - 
                            ((mcm_sm.curr_async_dma_req->destination_addr + mcm_sm.completed_bytes) & 
                              QMB_ADDRESS_BOUNDARY_LIMIT_BYTE_MASK); //calculate the distance from 1K QMB boundary limit on DEST Addr

      bytes_to_copy = MIN(bytes_to_copy, bytes_to_copy_dest);

      bytes_to_copy = MIN(bytes_to_copy, QMB_MAX_NON_ALIGN_TRANSFER_SIZE); //truncate to maximum allowed read size

      bytes_to_copy = MIN(bytes_to_copy, (total_length - mcm_sm.completed_bytes)); //read the rest of transfer

      ret_val = buff_mgr_copy(mcm_sm.curr_async_dma_req->source_addr + mcm_sm.completed_bytes,
                              mcm_sm.curr_async_dma_req->destination_addr + mcm_sm.completed_bytes,
                              bytes_to_copy);

      if (BUFF_PROG_SUCCESS == ret_val)
      {
         // Capture every time we under utilize a bounce buffer because of 1k QMB alignment but don't count "tail left overs" under 120bytes
         if ( (bytes_to_copy < QMB_MAX_NON_ALIGN_TRANSFER_SIZE) && ((bytes_to_copy + mcm_sm.completed_bytes) < total_length ) )
         {
            gIpaStats.commonStats.NumUnderUsedBounceBuff++;
         }

         mcm_sm.completed_bytes += bytes_to_copy;
         mcm_sm.num_programmed_req++;

         if (mcm_sm.completed_bytes == total_length)
         {
           //Requests are programmed, wait for completions
           mcm_sm.mcm_sm_state = MCM_WAIT_DMA_COMPLETE;
           break;
         }
      }
      else if (NO_BUFF_AVAIL == ret_val)
      {
         //Move to wait for buffer state
         mcm_sm.mcm_sm_state = MCM_WAIT_FOR_BUFF;
         break;
      }
      else
      {
         //For now using the existing error code. See if it warrants to have seperate err codes
         NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, 
                              IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);      
      }
      
   }
} /* mcm_program_dma_req */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
boolean mcm_check_for_dma_req(void)
{
   mcm_sm.wi = DOORBELL_GetValue(MBOX_GROUP_0, IPA_HWP_ASYNC_DMA_REQ_MBOX_n);

   if (mcm_sm.wi != mcm_sm.ri)
   {
      return TRUE;
   }
   else
   {
      return FALSE;
   }
} /* mcm_check_for_dma_req */


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void mcm_initiate_dma_req(void)
{
   notif_t newNotif = {IMPLICIT_CTXT,ASYNC_MEMCPY_DOORBELL,0,0};
   uint32_t total_length;
   
   if (TRUE == mcm_check_for_dma_req())
   {
      // Capture start time for IPA DMA profiling 
      //HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_START_VAL);
      gIpaStats.commonStats.TimeStartDMAReq = HWIO_IN(IPA_TAG_TIMER);

      mcm_sm.curr_async_dma_req = mcm_sm.async_fifo_base + mcm_sm.ri;

      total_length = mcm_sm.curr_async_dma_req->source_buffer_size;

      // Update stats
      if (total_length > gIpaStats.commonStats.MaxPayloadSize)
      {
         gIpaStats.commonStats.MaxPayloadSize = total_length;
      }
      if (total_length < gIpaStats.commonStats.MinPayloadSize)
      {
         gIpaStats.commonStats.MinPayloadSize = total_length;
      }
      gIpaStats.commonStats.TotPayloadSize += total_length; 

      mcm_program_dma_req();

      gIpaStats.commonStats.NumProgAsyncDMAReq++;
   }
   else
   {
     //No more requests to program
     mcm_sm.mcm_sm_state = MCM_IDLE;

     //Enable DMA Doorbell
     DOORBELL_EnableInt(MBOX_GROUP_0, IPA_HWP_ASYNC_DMA_REQ_MBOX_n);

     //There could be a case where DB got updated since we last checked.
     if (TRUE == mcm_check_for_dma_req())
     {
        DOORBELL_DisableInt(MBOX_GROUP_0, IPA_HWP_ASYNC_DMA_REQ_MBOX_n);

        //Post notification to self (as if doorbell irq fired).
        newNotif.id = IPA_HWP_ASYNC_DMA_REQ_MBOX_n;
        NOTIF_Push(newNotif, TRUE);
     }

   }
  
} /* mcm_initiate_dma_req */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void mcm_process_notification(const notif_t &curNotif)
{
   uint8_t index;
   QMB_OPERATION op;

   op = (QMB_OPERATION)curNotif.payload;
   index = curNotif.id;
   QmbNotifParams_t qmbParam = {MEMCPY_BUFF_MGR, index};

   switch (curNotif.type) 
   {
      case ASYNC_MEMCPY_DOORBELL:
         if (MCM_IDLE == mcm_sm.mcm_sm_state )
         {
            mcm_initiate_dma_req();
         }
         break;

      case QMB_DONE: /* Contex will be MEMCPY_BUFF_MGR */
         if ( (index > MEMCPY_NUM_OF_BUFFERS) || (BufferList[index].length == 0) ) 
         {
            // Error
            NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
         }

         // If we got a qmb completion for a read operation, advance buffer to Writing "state"
         if (op == QMB_OPERATION_READ) 
         {

            // Perform qmb Write on this bounce buffer
            QMB_SendTransfer(
                BufferList[index].destination_addr, 
                (uint32_t)BufferList[index].buffer, 
                BufferList[index].length, 
                QMB_OPERATION_WRITE, 
                qmbParam); 

            // We have one read buffer available now, update count
            mcm_sm.numRdBuffers--;

            // Send indication to memcpy mgr
            mcm_transfer_complete(FALSE);
         }
         else  // op == QMB_OPERATION_WRITE
         {
            // This bounce buffer has completed its round trip
            
            // Free the buffer
            BufferList[index].length = 0;

            // Update stats
            gIpaStats.commonStats.NumBuffCpyCompleted++;

            // Send indication to memcpy mgr
            mcm_transfer_complete(TRUE);
         }         
         break;

      default:
         NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
   } /* switch (curNotif.type) */
} /* mcm_process_notification */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t  gUC_TIMER3_REM_COUNT_MAX_REACHED;
void  mcm_transfer_complete(uint8_t isWriteComplete)
{
   //uint16_t uc_timer3_rem_count;
   uint32_t timeTaken;

   if (TRUE == isWriteComplete)
   {
      mcm_sm.num_programmed_req--; 
   }

   switch (mcm_sm.mcm_sm_state)
   {
     case MCM_WAIT_FOR_BUFF:
     {
        mcm_program_dma_req();
        break;
     }

     case MCM_WAIT_DMA_COMPLETE:
     {
        //Check if all the programmed transfers are complete
        if (0 == mcm_sm.num_programmed_req)
        {

#ifdef UC_ENABLE_DEBUG_LOGGING
           gIpaStats.commonStats.NumCompAsyncDMAReq++;
#endif /* UC_ENABLE_DEBUG_LOGGING */

           mcm_sm.ri = (mcm_sm.ri + 1) % mcm_sm.async_fifo_size;

           //Update the RI in DB and trigger IRQ to CPU (if requested)
           DOORBELL_SetValue(MBOX_GROUP_0, IPA_HWP_ASYNC_DMA_RSP_MBOX_n, mcm_sm.ri);

           if (mcm_sm.curr_async_dma_req->flags & IPA_HWP_DMA_IOC_FLAG)
           { 
              //clear out the stale UC_IRQ_2 from our uC EE. This will help track
              //if uC does send a DMA response IRQ.
              HWIO_OUTI(IPA_IRQ_CLR_EE_n, HAL_EE_UC, 
                        (1 << HWIO_SHFT(IPA_IRQ_CLR_EE_n, UC_IRQ_2_CLR))); //DMA Irq

              //trigger interrupt
              HWIO_OUT(IPA_SET_UC_IRQ_ALL_EES, 1 << HWIO_SHFT(IPA_SET_UC_IRQ_ALL_EES, SET_UC_IRQ_2));
           }

           //Reset the Current DMA info
           mcm_sm.curr_async_dma_req = NULL;
           mcm_sm.completed_bytes    = 0;

           // Update time stats
           gIpaStats.commonStats.TimeStopDMAReq = HWIO_IN(IPA_TAG_TIMER);

           timeTaken = (gIpaStats.commonStats.TimeStopDMAReq - gIpaStats.commonStats.TimeStartDMAReq);
           gIpaStats.commonStats.TotTimeTakenDMAReq += timeTaken;

           if (gIpaStats.commonStats.MaxTimeTakenDMAReq < (timeTaken))
           {
              gIpaStats.commonStats.MaxTimeTakenDMAReq = timeTaken;
           }

           gIpaStats.commonStats.TimeStartDMAReq = 0;
           gIpaStats.commonStats.TimeStopDMAReq = 0;

           //Check if there is more requests to process
           mcm_initiate_dma_req();
        }

        break;
     }

     default:
     {
        NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, 
                                IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
        break;
     }

   } /* switch (mcm state)*/
} /* mcm_transfer_complete */

#endif //UC_FEATURE_MHI
