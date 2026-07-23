/*=========================================================================*//**
    @file  main.cpp

    @brief Implements the entry point for firmware
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
#include "global_defs.h"
#include "exceptions.h"
#include "notif_mgr.h"
#include "systick.h"
#include "nvic_drv.h"
#include "qmb.h"
#include "bam.h"
#include "ipa_if.h"
#include "doorbell.h"
#include "cpu_comm.h"
#include "msmhwioreg.h"
#include "gsi.h"

#ifdef UC_FEATURE_WDI
#include "wdi.h"
#include "wdi_cpu_comm.h"
#endif // UC_FEATURE_WDI

#ifdef UC_FEATURE_MHI
#include "channelSM.h"
#include "memcpy_mgr.h"
#endif // UC_FEATURE_MHI

#ifdef UC_FEATURE_WDI
#include "wdi_tx_sm.h"
#include "wdi_rx_sm.h"
#endif

#ifdef UC_FEATURE_XLAT
#include "ipa_ucp.h"
#endif // UC_FEATURE_XLAT

#include "ipa.h"
#include "debug_logging.h"

#ifdef UC_FEATURE_POWER_COLLAPSE
#include "ipa_power_collapse_uc.h"
extern uint32_t ipa_power_collapse_marker;
#endif /* UC_FEATURE_POWER_COLLAPSE */

#ifdef UC_FEATURE_ZIP
#include "zip_proc.h"
#endif /* UC_FEATURE_ZIP */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void initCode(void)
{
   SRAM_OVERRUN_CHECK((IPA_HW_SRAM_CPU_COMM_SIZE + sizeof(IpaHwEventLogInfoData_t) + sizeof(IpaHwStatsInfoData_t)
                       ) > SRAM_UC_MEM_PARTITION_SIZE);

   #ifdef UC_FEATURE_POWER_COLLAPSE
   //do this for every warm boot
   if(ipa_power_collapse_marker != 0xDEADDEAD)
   {
     out_dword(HWIO_IPA_UC_BASE_ADDR_ADDR, IPA_ACTUAL_WRAPPER_BASE);
   }
   #endif

   EXCEPTIONS_Init();

   SYSTICK_Init();

   NOTIF_Init();

   DOORBELL_Init();

   QMB_Init();

   IPA_Init();

#ifdef UC_FEATURE_MHI
   //Note: We can even move this to a later point when CPU sends MHI_INIT cmd.
   MHI_Init();

   //Init the Memcpy mgr module
   mcm_init();
#endif // UC_FEATURE_MHI

   // This needs to run on every boot (warm or cold) since the NVIC will be reset
   // upon a power collapse. 
   GSI_EveryBootConfig();

#ifdef UC_FEATURE_POWER_COLLAPSE
   if(ipa_power_collapse_marker == 0xDEADDEAD)
   {
#endif
     IPAIF_Init();

#ifdef UC_FEATURE_WDI
     WDI_CPU_COMM_Init();
     wdi_tx_sm_init();
     wdi_rx_sm_init();
#endif

#ifdef UC_FEATURE_POWER_COLLAPSE
   }
#endif

   CPU_COMM_Init(UC_FIRMWARE_VERSION);

#ifdef UC_FEATURE_POWER_COLLAPSE
   powerCollapse_Init();
#endif /* UC_FEATURE_POWER_COLLAPSE */

#ifdef UC_FEATURE_XLAT
   UCP_Init();
#endif // UC_FEATURE_XLAT

#ifdef UC_FEATURE_ZIP
   zip_init();
#endif /* UC_FEATURE_ZIP */

#ifdef UC_FEATURE_POWER_COLLAPSE
   if(ipa_power_collapse_marker != POWER_COLLAPSE_WAKEUP_IND_SIG) // Only send on cold boot
#endif /* UC_FEATURE_POWER_COLLAPSE */
   {
       //notify master initialization was completed
       CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_INIT_COMPLETED, 0);
   }

#ifdef UC_QDSS_ZIP_PROFILING
    //Set source of HW events to be monitored. ’0’ - IPA, ’1’ -BAM HW, ’2’ - uC, ’3’ - mixed uC/IPA events ([31:18] => uC,
    //[17:0] => IPA), ’4’ - BAM SW, rest - disabled.
   
   HWIO_OUTF(IPA_HW_EVENTS_CFG, HW_EVENTS_SELECT, 0x3);
#endif /* UC_QDSS_ZIP_PROFILING */

#ifdef UC_ENABLE_DEBUG_LOGGING
   //Debug_init will also send an event to CPU. 
   //So init it after the INIT_COMPLETED response is sent to CPUs above
   DEBUG_LogInit();
#endif /* UC_ENABLE_DEBUG_LOGGING */
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
int main()
{
   DBG_PRINT("IPA MHI firmware version %4.4X starting...\n", UC_FIRMWARE_VERSION);

	//Initialize drivers and SW modules
   initCode();

   //endless loop
   while(1)
   {
      NOTIF_Process(); //process all notifications in queue

      NVIC_DisableInterrupts();
      if(NOTIF_Peek() == NULL)
      {
         ASM_WAIT_FOR_INTTERUPT;
      }
      NVIC_EnableInterrupts();
   }
}
