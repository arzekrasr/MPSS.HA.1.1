/*=========================================================================*//**
    @file  mhi_cpu_comm.cpp

    @brief Implements CPU communication interface with IPA driver implementing
           the interface with MHI device driver.
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

boolean  gIsEOTCoalEnabled = TRUE; //By Default EOT Coal is enabled

#ifdef UC_FEATURE_MHI
#include "cpu_comm.h"
#include "mhi_cpu_comm.h"
#include "ipa_hw_interface_i.h"
#include "mmio.h"
#include "qmb.h"
#include "channelSM.h"
#include "eventSM.h"
#include "ipa.h"

uint32_t gFirstChannelId;
uint32_t gFirstEventRIngId;

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void MHI_CPU_COMM_HandleNonChannelCpuCommand(IPA_CPU_2_HW_MHI_COMMANDS op)
{
   uint32_t* params = CPU_COMM_GetLastCmdParams();
   IpaHwCpuCmdCompletedResponseData_t response={0};
   MmioHostMemoryConfig_t mmioMemConfig;
   ServicesAddressInfo_t* range_data = NULL;
   ServicesAddressInfo_t* range_desc = NULL;

   response.params.status = IPA_HW_ERROR_NONE;
   response.params.originalCmdOp = op;

   if(IPA_CPU_2_HW_CMD_MHI_INIT == op)
   {
	   IpaHwMhiInitCmdData_t* mhiInitCmdParams = (IpaHwMhiInitCmdData_t*)params;

	   gFirstChannelId = mhiInitCmdParams->firstChannelIndex;
	   gFirstEventRIngId = mhiInitCmdParams->firstEventRingIndex;

	   //fetch MMIO registers
	   MMIO_Init(mhiInitCmdParams->mmioBaseAddress, &mmioMemConfig);

	   range_data = SERVICES_GetDB(SERVICES_ADDRESS_TYPE_DATA);
	   range_data->pciDeviceBaseAddress = mhiInitCmdParams->deviceMhiDataBaseAddress;
	   range_data->pciHostBaseAddress = mmioMemConfig.hostDataBaseAddress;
	   range_data->pciRangeInBytes = (uint32_t)(mmioMemConfig.hostDataLimitAddress - mmioMemConfig.hostDataBaseAddress);

	   range_desc = SERVICES_GetDB(SERVICES_ADDRESS_TYPE_DESCRIPTOR);
	   range_desc->pciDeviceBaseAddress = mhiInitCmdParams->deviceMhiCtrlBaseAddress;
	   range_desc->pciHostBaseAddress = mmioMemConfig.hostCtrlBaseAddress;
	   range_desc->pciRangeInBytes = (uint32_t)(mmioMemConfig.hostCtrlLimitAddress - mmioMemConfig.hostCtrlBaseAddress);

	   //now let MMIO convert addresses to device internal address space
	   MMIO_UpdateAddresses();

	   //By default EOT Coal is enabled. For MHI we switch off EOT Coal and enable BAM Int
	   IPA_DeinitEOTCoal();
   }
   else if (IPA_CPU_2_HW_CMD_MHI_UPDATE_MSI == op)
   {
           EVENT_SetMsiInfo((IpaHwConfigMhiMsiInfoData_t*)params);
   }
   else if (IPA_CPU_2_HW_CMD_MHI_DL_UL_SYNC_INFO == op)
   {
#ifdef UC_ENABLE_MHI_DL_UL_SYNC
       IpaHwMhiDlUlSyncCmdData_t* DlUlCmdParams = (IpaHwMhiDlUlSyncCmdData_t*)params;
       gIpaConfig.mhiConfig.mhiCmnCfg.isDlUlSyncEnabled = DlUlCmdParams->params.isDlUlSyncEnabled;
       gIpaConfig.mhiConfig.mhiCmnCfg.UlAccmVal = DlUlCmdParams->params.UlAccmVal;
       gIpaConfig.mhiConfig.mhiCmnCfg.ulMsiEventThreshold = DlUlCmdParams->params.ulMsiEventThreshold;
       gIpaConfig.mhiConfig.mhiCmnCfg.dlMsiEventThreshold = DlUlCmdParams->params.dlMsiEventThreshold;
       //We just store the information here. This will go in effect only when the packets start flowing
       //Also, we will not check if the new values should trigger anything in the data path.
       // Example: If num events generated is greater than new threshold, we will not trigger an MSI
       // due to config change
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */
   }
   else
   {
	   CPU_COMM_UpdateUcWarn(IPA_HW_INVALID_CPU_REQUEST_WARN);
	   response.params.status = IPA_HW_INVALID_OPCODE;
       DEBUG_SW_BREAK();
   }

   CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void MHI_CPU_COMM_ProcessNotification(notif_t& curNotif)
{
    uint8_t cmdOp = curNotif.payload;

	//Command params are present in the shared memory (if needed in more than
	//once place in this function)
	
    //uint32_t cmdParams = gCpuCommDb.pSharedMem->cmdParams;

	//Fetch the command paramters
    if(IPA_CPU_2_HW_CMD_MHI_INIT == cmdOp || IPA_CPU_2_HW_CMD_MHI_UPDATE_MSI == cmdOp)
	{
	   /* 
		 Note that the command params in the shared memory is intact and is pointing
	     to the system address where the parameters are stored.
	   
	     read init parameters at once by blocking (PCIe) read
         Note: MHI Init cmd data size is bigger than update MSI cmd. 
	     So to avoid extra check, bringing in the maximum size always
	   */

	   QMB_TransferBlocking(gCpuCommDb.pSharedMem->cmdParams_lo,
				            (uint32_t)&gCpuCommDb.lastCmdData[0],
				            IPA_HW_MAX_CMD_SIZE,
			                QMB_OPERATION_READ);
	}
	else
	{
	  //Copy the immediate parameters into the first index of command data array.
	  gCpuCommDb.lastCmdData[0] = gCpuCommDb.pSharedMem->cmdParams_lo;
	}

	/* 
	  Handle the command based on whether it is channel specific or
	  non channel specific
	*/
	if((IPA_CPU_2_HW_CMD_MHI_INIT_CHANNEL         == cmdOp) ||
	   (IPA_CPU_2_HW_CMD_MHI_CHANGE_CHANNEL_STATE == cmdOp)   )
	{
		//handle channel commands
	   CHANNEL_ProcessNotification(curNotif);
	}
        else if (IPA_CPU_2_HW_CMD_MHI_STOP_EVENT_UPDATE == cmdOp) 
	{
           IpaHwMhiStopEventUpdateData_t* pParams = (IpaHwMhiStopEventUpdateData_t*)&gCpuCommDb.lastCmdData[0];
           uint8_t hChannel = pParams->params.channelHandle;
           notif_t newNotif = {IMPLICIT_CTXT,STOP_EVENT_UPDATE, hChannel,0};

           //Send "STOP_EVENT_UPDATE" notification to event manager
           NOTIF_Push(newNotif, TRUE);
        }
	else
	{
	   //handle non channel commands
		MHI_CPU_COMM_HandleNonChannelCpuCommand((IPA_CPU_2_HW_MHI_COMMANDS)curNotif.payload);
	}

}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void MHI_CPU_COMM_SetMHIChannelState(uint8_t hChannel, IPA_HW_MHI_CHANNEL_STATES state)
{
   uint8_t* pState = &gCpuCommDb.pSharedMem->mhiCnl0State + hChannel;

   *pState = (uint8_t)state;
}
#endif // UC_FEATURE_MHI
