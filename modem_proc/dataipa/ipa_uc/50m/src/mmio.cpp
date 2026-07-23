/*=========================================================================*//**
    @file  mmio.cpp

    @brief Implements the MMIO driver 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 - 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
#include "mmio.h"
#include "qmb.h"
#include "notif_mgr.h"
#include "services.h"
#include "string.h"

#ifdef UC_FEATURE_MHI

#include "ipa_hw_interface_i.h"

//global database for module
static struct
{
   uint64_t	ccabap;	         //64-bit pointer to the channel context array in the host memory space;
   uint64_t	ecabap;	         //64-bit pointer to the event context array in the host memory space;
   uint32_t	localChannelContextArrayBaseAddress; //in device space
   uint32_t	localEventContextArrayBaseAddress;   //in device space
}gMmioDb;

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static void mmio_TransferData(QMB_OPERATION op,
                              uint32_t localAddress,
                              uint32_t systemAddress,
                              uint32_t sizeOfTransfer,
                              const QmbNotifParams_t &qmbParam)
{
   if(IMPLICIT_CTXT == qmbParam.context)
   {
      //direct QMB operation
      QMB_TransferBlocking(systemAddress,
							   localAddress,
							   sizeOfTransfer,
							   op);
   }
   else
   {
      //async qmb read or write
      QMB_SendTransfer(systemAddress,
                       localAddress,
                       sizeOfTransfer,
                       op,
                       qmbParam);
   }
}



///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void  MMIO_Init(uint32_t mmioBaseAddress, MmioHostMemoryConfig_t* hostMemConfig)
{
#if defined(MDM9x45) || defined(MDM9x55)
   //MMIO address space is also in the 0x079XXXXX space. So to place the request
   //on S-Bus add the IPA_WRAPPER_MSK
   mmioBaseAddress |= IPA_WRAPPER_MSK;
#endif /* mdm9x45 || mdm9x55 */

   MhiMmioRegisterSet_t* pMmio = (MhiMmioRegisterSet_t*)mmioBaseAddress;
   MhiMmioRegisterSet_t mmioData;

   //if(IPA_HW_FLAG_WORK_OVER_DDR & gUserFlags)
   //{
	   //read mmio structure at once by blocking (QMB) read
	   QMB_TransferBlocking((uint32_t)pMmio,
								(uint32_t)&mmioData,
								sizeof(MhiMmioRegisterSet_t),
								QMB_OPERATION_READ);
   //}
   //else
   //{
	   //Memory Copy - not needed since direct copy was only for RUMI
   //}

   //store relevant information for later use
   gMmioDb.ccabap = mmioData.ccabap;
   gMmioDb.ecabap = mmioData.ecabap;

   //return address conversion information to user
   hostMemConfig->hostCtrlBaseAddress  = mmioData.mhiaddr.mhicrtlbase;
   hostMemConfig->hostCtrlLimitAddress = mmioData.mhiaddr.mhictrllimit;
   hostMemConfig->hostDataBaseAddress  = mmioData.mhiaddr.mhidatabase;
   hostMemConfig->hostDataLimitAddress = mmioData.mhiaddr.mhidatalimit;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void MMIO_UpdateAddresses(void)
{
   gMmioDb.localChannelContextArrayBaseAddress = SERVICES_ConvertHostToDeivceAddress(gMmioDb.ccabap, SERVICES_ADDRESS_TYPE_DESCRIPTOR, TRUE);
   gMmioDb.localEventContextArrayBaseAddress   = SERVICES_ConvertHostToDeivceAddress(gMmioDb.ecabap, SERVICES_ADDRESS_TYPE_DESCRIPTOR, TRUE);

   if((SERVICES_INVALID_ADDRESS == gMmioDb.localChannelContextArrayBaseAddress) ||
      (SERVICES_INVALID_ADDRESS == gMmioDb.localEventContextArrayBaseAddress))
   {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_INVALID_MMIO_ERROR, (uint32_t)gMmioDb.ccabap, TRUE);      
   }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void MMIO_GetContextArrayElement(MMIO_TYPE ringType, uint8_t nObject, void* context, const QmbNotifParams_t &qmbParam)
{
   uint32_t sizeOfElement;
   uint32_t systemAddress;

   if(MMIO_CHANNEL == ringType)
   {
      sizeOfElement = sizeof(MhiChannelContextArray_t);
      systemAddress = gMmioDb.localChannelContextArrayBaseAddress + (nObject*sizeof(MhiChannelContextArray_t));
   }
   else
   {
      sizeOfElement = sizeof(MhiEventContextArray_t);
      systemAddress = gMmioDb.localEventContextArrayBaseAddress + (nObject*sizeof(MhiEventContextArray_t));
   }

   mmio_TransferData(QMB_OPERATION_READ,
                    (uint32_t)context,
                    systemAddress,
                    sizeOfElement,
                    qmbParam);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void MMIO_SetRingReadPointer(MMIO_TYPE ringType, uint8_t nObject, uint64_t rp, const QmbNotifParams_t &qmbParam)
{
   uint32_t systemAddress;
   
   if(MMIO_CHANNEL == ringType)
   {
      systemAddress = (uint32_t)(&(((MhiChannelContextArray_t*)(gMmioDb.localChannelContextArrayBaseAddress))->rp))+(nObject*sizeof(MhiChannelContextArray_t));
   }
   else
   {
      systemAddress = (uint32_t)(&(((MhiEventContextArray_t*)(gMmioDb.localEventContextArrayBaseAddress))->rp))+(nObject*sizeof(MhiEventContextArray_t));
   }

   mmio_TransferData(QMB_OPERATION_WRITE,
                             (uint32_t)&rp,
                             systemAddress,
                             sizeof(uint32_t), //base on the assumption that 32 MSB of ring doesn't change
                             qmbParam);

#ifdef UC_SW_WA_PCIE_L1SS
   ipa_readPcieVendId();
#endif //UC_SW_WA_PCIE_L1SS
}

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void MMIO_GetRingWritePointer(uint8_t isChannel, uint8_t nObject, uint32_t *wp, const QmbNotifParams_t &qmbParam)
{
   //Note: Only reads from TR. Will need to update this to read from ER as well if required
   uint32_t systemAddress;

   if (isChannel)
   {
     systemAddress = (uint32_t)(&(((MhiChannelContextArray_t*)(gMmioDb.localChannelContextArrayBaseAddress))->wp)) + (nObject*sizeof(MhiChannelContextArray_t));
   }
   else
   {
     systemAddress = (uint32_t)(&(((MhiEventContextArray_t*)(gMmioDb.localEventContextArrayBaseAddress))->wp))+(nObject*sizeof(MhiEventContextArray_t));
   }
   
   mmio_TransferData(QMB_OPERATION_READ,
                     (uint32_t)wp,
                     systemAddress,
                     sizeof(uint32_t), //base on the assumption that 32 MSB of ring doesn't change
                     qmbParam);
}
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void MMIO_SetChannelState(uint8_t nChannel, uint8_t *newState, const QmbNotifParams_t &qmbParam)
{
   uint32_t systemAddress;

   systemAddress = (uint32_t)(&(((MhiChannelContextArray_t*)(gMmioDb.localChannelContextArrayBaseAddress))->chstate)) + (nChannel*sizeof(MhiChannelContextArray_t));
   
   mmio_TransferData(QMB_OPERATION_WRITE,
                             (uint32_t)newState,
                             systemAddress,
                             sizeof(uint8_t),
                             qmbParam);
}

#endif //#ifdef UC_FEATURE_MHI
