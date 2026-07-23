/*=========================================================================*//**
    @file  target_defs.h

    @brief Defines the target specific features
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef TARGET_DEFS_H_
#define TARGET_DEFS_H_

/**
 * @brief Features enabled based on the target
*/
#ifdef MDM9x35
   #define UC_FEATURE_MHI 

#elif MSM8994
   #define UC_FEATURE_WDI
   #define UC_FEATURE_POWER_COLLAPSE

#elif MSM8996
   #define UC_FEATURE_WDI
   #define UC_FEATURE_POWER_COLLAPSE
   #define UC_FEATURE_XLAT

#elif MDM9x45
   #define UC_FEATURE_XLAT
   #define UC_FEATURE_WDI
   #define UC_FEATURE_MHI
   #define UC_ENABLE_MHI_DL_UL_SYNC //Enable MHI DL UL Synchronization
   #define FEATURE_SENDOOB //Enable Send Out of Buffer Feature

   #ifndef UC_ENABLE_MHI_DL_UL_SYNC
     #define UC_FEATURE_INT_MODERATION //Enable Int Mod only if ULDL Sync is disabled
   #endif

#elif MDM9x55
   #define UC_FEATURE_XLAT
   #define UC_FEATURE_WDI
   #define UC_FEATURE_ZIP
   #define UC_FEATURE_ZIP_TX_WA
   #define UC_FEATURE_REG_WRITE_WA //WA to write to registers on A7's behalf
   #ifndef UC_FEATURE_POWER_COLLAPSE
      #define UC_FEATURE_RPM_CLK_GATE
   #endif
   #define UC_QDSS_ZIP_PROFILING
   #define UC_ZIP_LOGGING
   #define UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED //Need to disable since zip uses uc_timer_3
   #define UC_FEATURE_BAM_APIS_DISABLE //Disable BAM APIs (turning on reduces code size)

#elif MDM9x65
   #define UC_FEATURE_XLAT
   #define UC_FEATURE_WDI
   //#define UC_FEATURE_ZIP
   //#define UC_FEATURE_ZIP_TX_WA
   //#define UC_FEATURE_REG_WRITE_WA //WA to write to registers on A7's behalf
   #ifndef UC_FEATURE_POWER_COLLAPSE
      #define UC_FEATURE_RPM_CLK_GATE
   #endif
   //#define UC_QDSS_ZIP_PROFILING
   //#define UC_ZIP_LOGGING
   //#define UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED //Need to disable since zip uses uc_timer_3
   #define UC_FEATURE_BAM_APIS_DISABLE //Disable BAM APIs (turning on reduces code size)
   #define GSI_MSI_WA
   #define UC_FEATURE_PC_ISSUE_DEBUG

#elif SDX50
   #define UC_FEATURE_XLAT
   #define UC_FEATURE_WDI
   #define UC_FEATURE_RPM_CLK_GATE
   #define UC_FEATURE_BAM_APIS_DISABLE //Disable BAM APIs (turning on reduces code size)
   #define GSI_MSI_WA
#endif

#endif /* TARGET_DEFS_H_ */
