/*=========================================================================*//**
    @file  debug_logging.h

    @brief Declares of debug logging infrastructures
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef DEBUG_LOGGING_H_
#define DEBUG_LOGGING_H_
#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "ipa_hw_interface_mhi.h"
#include "ipa_hw_interface_i.h"
#include "ipa_uc_mem_layout.h"
#include "ipa_power_collapse_uc.h"


#ifdef UC_ENABLE_DEBUG_LOGGING

#define IPA_HW_DBG_EVT_PAYLOAD_SIZE_BYTES  (sizeof(IpaHwEventLogInfoData_t))
#define IPA_HW_STATS_INFO_SIZE_BYTES       (sizeof(IpaHwStatsInfoData_t))

extern uint32_t ipa_power_collapse_marker;  /**< Used to indicate if a cold or warm boot has occured. */

/**
 * @brief   Wrapper function to send uC event to CPU.
 *
*/
void DEBUG_SendDbgEvent(void);

/**
 * @brief   Initialize debug module and send event to CPU.
 *
*/
//PRAGMA_PLACE_CODE_IN_DRAM
inline void DEBUG_LogInit(void)
{
   uint32_t statsBaseAddr;
   uint32_t configBaseAddr;


   /* Clear out the location for the payload of the Debug event and the location of statistics structure */
   MemClear(IPA_HW_SRAM_DEBUG_EVENT_ADDR, IPA_HW_DBG_EVT_PAYLOAD_SIZE_BYTES + IPA_HW_STATS_INFO_SIZE_BYTES);

   /*Update the gDbgEvtLog structure and send and event to CPU */
   gDbgEvtLog.featureMask =  (
                                 IPA_HW_FEATURE_BMASK_COMMON
#ifdef UC_FEATURE_MHI
                               | IPA_HW_FEATURE_BMASK_MHI
#endif // UC_FEATURE_MHI

#ifdef UC_FEATURE_WDI
                               | IPA_HW_FEATURE_BMASK_WDI
#endif // UC_FEATURE_WDI
                             );

   /*--------------------------------------------------------------------------
                Populate Statistics related information
   --------------------------------------------------------------------------*/
   statsBaseAddr  = (uint32_t)&gIpaStats;

   /* Compute the base address offset location */
   //gDbgEvtLog.statsInfo.baseAddrOffset = IPA_UC_DRAM_OFFSET + (statsBaseAddr - IPA_UC_DRAM_START_ADDR);
   gDbgEvtLog.statsInfo.baseAddrOffset = statsBaseAddr - IPA_WRAPPER_BASE;

   /* Fill up the Common Stats info in featureInfo array */
   gDbgEvtLog.statsInfo.featureInfo[IPA_HW_FEATURE_COMMON].params.offset = (((uint32_t)&gIpaStats.commonStats) - statsBaseAddr);
   gDbgEvtLog.statsInfo.featureInfo[IPA_HW_FEATURE_COMMON].params.size   = sizeof(IpaHwStatsCommonInfoData_t);

#ifdef UC_FEATURE_MHI
   /* Fill up the MHI Stats info in featureInfo array */
   gDbgEvtLog.statsInfo.featureInfo[IPA_HW_FEATURE_MHI].params.offset = (((uint32_t)&gIpaStats.mhiStats) - statsBaseAddr);
   gDbgEvtLog.statsInfo.featureInfo[IPA_HW_FEATURE_MHI].params.size   = sizeof(IpaHwStatsMhiInfoData_t);
#endif // UC_FEATURE_MHI

#ifdef UC_FEATURE_WDI
   /* Fill up the WDI Stats info in featureInfo array */
   gDbgEvtLog.statsInfo.featureInfo[IPA_HW_FEATURE_WDI].params.offset = (((uint32_t)&gIpaStats.wdiStats) - statsBaseAddr);
   gDbgEvtLog.statsInfo.featureInfo[IPA_HW_FEATURE_WDI].params.size   = sizeof(IpaHwStatsWDIInfoData_t);
#endif // UC_FEATURE_WDI

   /*--------------------------------------------------------------------------
                Populate Config related information
   --------------------------------------------------------------------------*/
   configBaseAddr = (uint32_t)&gIpaConfig;

   /* Compute the base address offset location */
   //gDbgEvtLog.configInfo.baseAddrOffset = IPA_UC_DRAM_OFFSET + (configBaseAddr - IPA_UC_DRAM_START_ADDR);
   gDbgEvtLog.configInfo.baseAddrOffset = IPA_UC_IRAM_OFFSET + configBaseAddr ;

   /* Fill up the MHI config info in featureInfo array */
   gDbgEvtLog.configInfo.featureInfo[IPA_HW_FEATURE_MHI].params.offset = ((uint32_t)&gIpaConfig.mhiConfig - configBaseAddr);
   gDbgEvtLog.configInfo.featureInfo[IPA_HW_FEATURE_MHI].params.size   = sizeof(gIpaConfig.mhiConfig);

   /*--------------------------------------------------------------------------
               ToDo: Populate circular buffer (ulog) information
   --------------------------------------------------------------------------*/

   /*--------------------------------------------------------------------------
                          Send uC event to CPU on cold boot
   --------------------------------------------------------------------------*/
#ifdef UC_FEATURE_POWER_COLLAPSE
   if(ipa_power_collapse_marker != POWER_COLLAPSE_WAKEUP_IND_SIG) // Only send on cold boot
#endif /* UC_FEATURE_POWER_COLLAPSE */
   {
       DEBUG_SendDbgEvent(); 
   }


}

#endif /* UC_ENABLE_DEBUG_LOGGING */


#endif /* DEBUG_LOGGING_H_ */
