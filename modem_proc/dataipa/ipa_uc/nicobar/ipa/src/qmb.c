/*!
  @file
  qmb.c

  @brief
  Implements the QMB (dma) driver

*/
/*===========================================================================

  Copyright (c) 2017 QUALCOMM Technologies Incorporated. All Rights Reserved

  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  QUALCOMM Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of QUALCOMM Technologies Incorporated.

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/src/qmb.c#1 $
==============================================================================*/
#include "global_defs.h"
#include "qmb.h"
#include "fifo.h"
#include "nvic_drv.h"
#include "notif_mgr.h"
#include "cpu_comm.h"
#include "services.h"

#define QMB_NUM_PENDING_TRANSFERS_IN_QUEUE            8     //number of pending for execution transfers per queue
#define QMB_MAX_ACTIVE_TRANSFERS_IN_LIST             16     //number of active transfers per list
#define QMB_NUM_QUEUES                                2      //read and write queue


//sanity checks - this way need need to use LUT for conversion of driver to HAL values
#if ((QMB_LOCAL_ADDRESS_UC != HAL_QMB_LOCAL_ADDRESS_UC)   ||   \
     (QMB_LOCAL_ADDRESS_IPA != HAL_QMB_LOCAL_ADDRESS_IPA) ||   \
     (QMB_OPERATION_READ != HAL_QMB_DIRECTION_READ)       ||   \
     (QMB_OPERATION_WRITE != HAL_QMB_DIRECTION_WRITE) )
#error "QMB sanity check failure"
#endif

//#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/


/**
 * @brief   Information for active transfer. The transfer is identified by the tid and carries user parameters.
*/
typedef struct
{
  QmbNotifParams_t param; /**< User parameters to be used to invoke notification once transfer is completed. */
  uint8_t tid; /**< The transfer id as returned by QMB HW */
}qmbActiveTransferInfo_t;

/**
 * @brief   Information for managing the active transfer list. 
*/
typedef struct qmbActiveTransfersList_t
{
  qmbActiveTransferInfo_t transfers[QMB_MAX_ACTIVE_TRANSFERS_IN_LIST]; /**< buffer for storing the active transfers */
  uint8_t activeCount;     /**< number of active transfers in list */
}qmbActiveTransfersList_t;

/**
 * @brief   global database for module. 
*/
typedef struct qmbTransfer_Elem_fifo_t
{
  qmbTransferElem_t  TransferElem_q[QMB_NUM_PENDING_TRANSFERS_IN_QUEUE];
  sfifo              queue_data;
}qmbTransfer_Elem_fifo_t;

typedef struct gQmbDb_t
{
  qmbActiveTransfersList_t activeList[QMB_NUM_QUEUES];
  //sfifo<qmbTransferElem_t, QMB_NUM_PENDING_TRANSFERS_IN_QUEUE> pendingQueue[QMB_NUM_QUEUES];
  qmbTransfer_Elem_fifo_t pendingQueue[QMB_NUM_QUEUES];
  uint32_t                numQMBMaxOsHit[QMB_NUM_QUEUES];
} gQmbDb_t;

gQmbDb_t gQmbDb;

uint32_t gReqdUCVmid;
uint32_t gVmidmtReadOut;

//#pragma pack(pop) /* Revert alignment to what it was previously*/

/******************************************************************************
******************************************************************************/
static uint32_t qmb_configTransfer(uint32_t systemAddress, uint16_t localAddress, uint8_t length, uint32_t ucQmbTrigerRegVal)
{
  uint32_t pendingTIDRead = 0;

  //configure the system (SNOC) address
  HWIO_OUT(IPA_UC_QMB_SYS_ADDR, systemAddress);

  //configure the local address in uC DRAM.
  // Note: Add the uC IRAM offset of 64K to the provided IRAM/DRAM local address
  HWIO_OUTF(IPA_UC_QMB_LOCAL_ADDR, ADDR, (IPA_UC_IRAM_OFFSET_INTERNAL | localAddress));

  //configure transfer size
  HWIO_OUT(IPA_UC_QMB_LENGTH, (length - 1));

  //trigger the transfer
  HWIO_OUT(IPA_UC_QMB_TRIGGER, ucQmbTrigerRegVal);

  // Due to QMB issue on IPAv3.0 TID reg must be read twice, the second read will be
  // considered the correct read. First read might contain stale TID.
  pendingTIDRead = HWIO_IN(IPA_UC_QMB_PENDING_TID); //Might contain stale TID.
  pendingTIDRead = HWIO_IN(IPA_UC_QMB_PENDING_TID); //Considered correct TID.

  //read IPA_UC_QMB_PENDING_TID register and return to caller for analysis
  return pendingTIDRead;
}

/******************************************************************************
******************************************************************************/
inline static uint8_t qmb_GetActiveListCount(qmbActiveTransfersList_t *list)
{
  return list->activeCount;
}

/******************************************************************************
******************************************************************************/
inline static void qmb_insertTransferToActiveList
(qmbActiveTransfersList_t *list,
 const QmbNotifParams_t param, uint8_t tid)
{
  //check if list is full
  if (QMB_MAX_ACTIVE_TRANSFERS_IN_LIST == list->activeCount)
  {
    NOTIF_HandleSystemError(IPA_HW_INVALID_QUEUE_OVERFLOW, (uint32_t) list , 0);
  }

  //store new transfer in the tail of the list
  list->transfers[list->activeCount].param.client = param.client;
  list->transfers[list->activeCount].param.id = param.id;
  list->transfers[list->activeCount].tid = tid;

  list->activeCount++; //increase element count in active list
}

/******************************************************************************
******************************************************************************/
inline static void qmb_removeTransferFromActiveList(qmbActiveTransfersList_t *list, uint8_t tid, QmbNotifParams_t *param)
{
  uint32_t i;
  uint8_t foundMatch = FALSE;

  //look for first matching tid and
  for (i = 0; i < list->activeCount; i++)
  {
    if (FALSE == foundMatch)
    {
      //Check for matching tid
      if (list->transfers[i].tid == tid)
      {
        foundMatch = TRUE;

        //Copy param from the list
        param->client = list->transfers[i].param.client;
        param->id      = list->transfers[i].param.id;
      }
    } else
    {
      //in case match was found compact the transfer list
      list->transfers[i - 1] = list->transfers[i];
    }
  }

  //check for FATAL error in logic
  if (FALSE == foundMatch)
  {
    NOTIF_HandleSystemError(IPA_HW_DMA_ERROR, (uint32_t) list , 0);
  }

//A#warning "reenable assert"
  assert_ex(TRUE == foundMatch);

  list->activeCount--; //decrease element count
}

/******************************************************************************
******************************************************************************/
static void qmb_processTransfersInQueue(QMB_OPERATION op)
{
  qmbTransfer_Elem_fifo_t *pendingQ;
  qmbTransferElem_t *pElem;
  uint32_t posting, ucQmbPendingTidRegVal;
  qmbActiveTransfersList_t *pActiveList;
  uint32_t ucQmbTrigerRegVal;

  pActiveList = &gQmbDb.activeList[op];
  pendingQ = &gQmbDb.pendingQueue[op];
  posting = HAL_QMB_POSTING_RESP_POSTED;

//   while(pElem = pendingQ->peek())
  while ((pElem = (qmbTransferElem_t *)fifo_pop_element(&pendingQ->queue_data, TRUE)))
  {
    //try to post a transfer
    ucQmbTrigerRegVal = ((posting << HWIO_SHFT(IPA_UC_QMB_TRIGGER, POSTING)) & HWIO_FMSK(IPA_UC_QMB_TRIGGER, POSTING)) |
          ((op << HWIO_SHFT(IPA_UC_QMB_TRIGGER, DIRECTION)) & HWIO_FMSK(IPA_UC_QMB_TRIGGER, DIRECTION));
    ucQmbPendingTidRegVal = qmb_configTransfer(pElem->systemAddress, pElem->localAddress, pElem->length, ucQmbTrigerRegVal);

    //check for fatal errors (before checking for non fatal)
    if (ucQmbPendingTidRegVal & HWIO_FMSK(IPA_UC_QMB_PENDING_TID, ERROR_SECURITY))
    {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, pElem->systemAddress, (QMB_OPERATION_READ == op));
    }

    //check for non fatal errors (HW busy indication)
    if (ucQmbPendingTidRegVal &
           (HWIO_FMSK(IPA_UC_QMB_PENDING_TID, ERROR_MAX_COMP) | HWIO_FMSK(IPA_UC_QMB_PENDING_TID, ERROR_MAX_OS)))
    {
      gQmbDb.numQMBMaxOsHit[op]++;

      //Since QMB is shared among all IPA masters, if we get MAX_OS/MAX_COMP, we need to wait for sometime.
      //If we have already programmed some transactions, then we can wait for the QMB irq to fire, if not spin
      //in a busy loop and retry.
      if (0 == qmb_GetActiveListCount(pActiveList))
      {
        uCBusySpin(1000);
        continue;
      } 
      else //Some active transaction programmed with QMB (wait for the QMB IRQ to fire)
      {
        return;
      }
    }

    //Since transfer succeed we can extract the tid and update DB
    qmb_insertTransferToActiveList(pActiveList, pElem->param, (ucQmbPendingTidRegVal & HWIO_FMSK(IPA_UC_QMB_PENDING_TID, TID) >> HWIO_SHFT(IPA_UC_QMB_PENDING_TID, TID)));

    //if managed to post transfer than need to take it out of queue and try to process new one
    (void)(fifo_pop_element(&pendingQ->queue_data, FALSE));
    //pendingQ->pop();
  }
}

/******************************************************************************
******************************************************************************/

void qmbReadInt_Handler(void) __irq
{
   notif_t newNotif = { IMPLICIT_CLNT, QMB_DONE, QMB_OPERATION_READ, 0 };
  uint32_t completedRegVal;

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
  SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

  do
  {
    //pop completed queue
    completedRegVal = HWIO_IN(IPA_UC_QMB_COMPLETED_RD_FIFO);

    if (0 == (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_RD_FIFO, VALID)))
    {
      break;
    }

    if (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_RD_FIFO, ERROR))
    {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, completedRegVal, 1);
    }

    newNotif.client = IMPLICIT_CLNT;
    newNotif.type = QMB_DONE;
    newNotif.id = QMB_OPERATION_READ;
    newNotif.payload = 0;

    //When IRQ is fired, Reg Val must be valid. No need for extra validity check
    newNotif.payload = (uint8_t)completedRegVal;

    NOTIF_Push(&newNotif, FALSE);

  }
  while (1);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
  SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

}


/******************************************************************************
******************************************************************************/
void qmbWriteInt_Handler(void)  __irq
{
   notif_t newNotif = { IMPLICIT_CLNT, QMB_DONE, QMB_OPERATION_WRITE, 0 };
  uint32_t completedRegVal;

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
  SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

  do
  {
    //pop completed queue
    completedRegVal = HWIO_IN(IPA_UC_QMB_COMPLETED_WR_FIFO);

    if (0 == (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_WR_FIFO, VALID)))
    {
      break;
    }

    if (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_WR_FIFO, ERROR))
    {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, completedRegVal, 0);
    }

    //When IRQ is fired, Reg Val must be valid. No need for extra validity check
    newNotif.payload = (uint8_t)completedRegVal;

    NOTIF_Push(&newNotif, FALSE);

  }
  while (1);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
  SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

}

/******************************************************************************
******************************************************************************/
void QMB_ProcessNotification(notif_t  *curNotif)
{
  uint32_t completedRegVal;
  uint32_t tid;
  QmbNotifParams_t params;
  qmbActiveTransfersList_t *pActiveTransferList;

  completedRegVal = curNotif->payload;

  if (QMB_OPERATION_READ == curNotif->id)
  {
    //extract tid
    tid = (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_RD_FIFO, TID) >> HWIO_SHFT(IPA_UC_QMB_COMPLETED_RD_FIFO, TID));
    //check for transfer error
    if (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_RD_FIFO, ERROR))
    {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
    }
  } else
  {
    //extract tid
    tid = (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_WR_FIFO, TID) >> HWIO_SHFT(IPA_UC_QMB_COMPLETED_WR_FIFO, TID));
    //check for transfer error
    if (completedRegVal & HWIO_FMSK(IPA_UC_QMB_COMPLETED_WR_FIFO, ERROR))
    {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
    }
  }

  pActiveTransferList = &gQmbDb.activeList[curNotif->id];

  //take parameters from the active list
  qmb_removeTransferFromActiveList(pActiveTransferList, (uint8_t)tid, &params);

  //now we can try to trigger new transfers
  qmb_processTransfersInQueue((QMB_OPERATION)(curNotif->id));

  //manipulate notification
  curNotif->client = params.client;
  curNotif->payload = curNotif->id;
  curNotif->id = params.id;
}

/******************************************************************************
******************************************************************************/
void QMB_Init(void)
{
  uint32_t i;

  //Capture VMID for uC: Writing 0x29 (Pipe 41) as ID for UC IPA accesses and bit[8] needs to be 1
  HWIO_IPA_UC_QMB_MISC_OUTM(HWIO_IPA_UC_QMB_MISC_USER_BMSK, 0x129);
  QMB_TransferBlocking(0x0, (uint32_t) & gVmidmtReadOut, sizeof(gVmidmtReadOut), QMB_OPERATION_READ);
  gReqdUCVmid = (gVmidmtReadOut >> 8) & 0x1F;

  //Set VMID for QMB: Writing 0x28 (Pipe 40) as SID for QMB accesses and bit[8] needs to be 0
  HWIO_IPA_UC_QMB_MISC_OUTM(HWIO_IPA_UC_QMB_MISC_USER_BMSK, QMB_SID);

  //Disable IRQ
  NVIC_DisableIrq(NVIC_DRV_QMB_READ_IRQ);
  NVIC_DisableIrq(NVIC_DRV_QMB_WRITE_IRQ);

  //Clear Interrupts
  NVIC_ClearIrq(NVIC_DRV_QMB_READ_IRQ);
  NVIC_ClearIrq(NVIC_DRV_QMB_WRITE_IRQ);

  //initialize queues
  for (i = 0; i < QMB_NUM_QUEUES; i++)
  {

    fifo_init(&gQmbDb.pendingQueue[i].queue_data,
              sizeof(qmbTransferElem_t),
              QMB_NUM_PENDING_TRANSFERS_IN_QUEUE,
              (void *)&gQmbDb.pendingQueue[i].TransferElem_q);
    gQmbDb.activeList[i].activeCount = 0;
  }

  //Enable IRQs
  NVIC_EnableIrq(NVIC_DRV_QMB_READ_IRQ);
  NVIC_EnableIrq(NVIC_DRV_QMB_WRITE_IRQ);
}

/******************************************************************************
******************************************************************************/
void QMB_TransferBlocking(uint32_t systemAddress,
                          uint32_t localAddress,
                          uint32_t length,
                          QMB_OPERATION operation)
{
  uint32_t ucQmbPendingTidRegVal;
  uint32_t ucQmbTrigerRegVal;
  uint32_t currentOffset = 0;
  uint32_t currentLength;


  //post transfer
  ucQmbTrigerRegVal = ((HAL_QMB_POSTING_RESP_COMPLETE << HWIO_SHFT(IPA_UC_QMB_TRIGGER, POSTING)) & HWIO_FMSK(IPA_UC_QMB_TRIGGER, POSTING)) | ((operation << HWIO_SHFT(IPA_UC_QMB_TRIGGER, DIRECTION)) & HWIO_FMSK(IPA_UC_QMB_TRIGGER, DIRECTION));

  while (currentOffset < length)
  {
    //calculate size to read in current round
    currentLength = QMB_ADDRESS_BOUNDARY_LIMIT_IN_BYTES - ((systemAddress + currentOffset) & QMB_ADDRESS_BOUNDARY_LIMIT_BYTE_MASK); //calculate the distance from 1K QMB boundary limit
    currentLength = IU_R_minu_RR(currentLength, QMB_MAX_NON_ALIGN_TRANSFER_SIZE); //truncate to maximum allowed read size
    currentLength = IU_R_minu_RR(currentLength, (length - currentOffset)); //read the rest of transfer

    ucQmbPendingTidRegVal = qmb_configTransfer(systemAddress + currentOffset, (uint16_t)(localAddress + currentOffset), (uint8_t)currentLength, ucQmbTrigerRegVal);

    //check for fatal errors (before checking for non fatal)
    if (ucQmbPendingTidRegVal & (HWIO_FMSK(IPA_UC_QMB_PENDING_TID, ERROR_BUS) | HWIO_FMSK(IPA_UC_QMB_PENDING_TID, ERROR_SECURITY)))
    {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, systemAddress, TRUE);
    }

    currentOffset += currentLength;
  }
}


/******************************************************************************
******************************************************************************/
/*void QMB_SendTransfer(uint32_t systemAddress,
                      uint32_t localAddress,
                      uint32_t length,
                      QMB_OPERATION operation,
                      const QmbNotifParams_t param)
{
  qmbTransfer_Elem_fifo_t *pendingQ;
  qmbTransferElem_t elem;

  pendingQ = &gQmbDb.pendingQueue[operation];

  //store user parameters in queue
  elem.systemAddress = systemAddress;
  elem.localAddress = (uint16_t)localAddress;
  elem.length = (uint8_t)length;
  elem.param = param;

  // first put command in queue.
  // This part can be optimized (in term of speed. We can first send all transfers in queue and then try
  // to send the command only if can't send it we can put it in queue current implementation reduce the code size.

  //put the element in queue
  //if(pendingQ->push(elem))
  if (!fifo_push_element(&pendingQ->queue_data, (uint8_t *)&elem))
  {
    NOTIF_HandleSystemError(IPA_HW_INVALID_QUEUE_OVERFLOW, (uint32_t) pendingQ , 0);
  }


  //now processes all pending transfers in queue
  qmb_processTransfersInQueue(operation);
}
*/

