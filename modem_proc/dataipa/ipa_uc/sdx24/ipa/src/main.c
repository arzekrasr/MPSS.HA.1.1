/*!
  @file
  main.c

  @brief
  Image entry point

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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/sdx24/ipa/src/main.c#1 $
==============================================================================*/

/*==============================================================================

                                INCLUDE FILES

==============================================================================*/
#include "global_defs.h"
#include "notif_mgr.h"
#include "ipa_hw_interface_i.h"
#include "ipa.h"
#include "systick.h"
#include "notif_mgr.h"
#include "qmb.h"
#include "gsi.h"
#include "cpu_comm.h"

#ifdef UC_FEATURE_XLAT
#include "ipa_ucp.h"
#endif 

#ifdef FEATURE_UT
#include "ipa_hwp_unit_test.h"
#endif

#ifdef UC_FEATURE_ETH
#include "eth_ipa_to_eth_ring_sm.h"
#endif 
#ifdef UC_ENABLE_DEBUG_LOGGING
#include "debug_logging.h"
#endif

#ifdef UC_FEATURE_POWER_COLLAPSE
#include "ipa_power_collapse_uc.h"
extern uint32_t ipa_power_collapse_marker;
#endif /* UC_FEATURE_POWER_COLLAPSE */


/*===========================================================================

                              MACROS

===========================================================================*/
/*! Comment */


void initCode()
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
   
  //EXCEPTIONS_Init();
  
  SYSTICK_Init();
  
  NOTIF_Init();
  
  //DOORBELL_Init();
  
  QMB_Init();

  IPA_Init();

  // This needs to run on every boot (warm or cold) since the NVIC will be reset
  // upon a power collapse. 
  GSI_EveryBootConfig();

#ifdef UC_FEATURE_POWER_COLLAPSE
   if(ipa_power_collapse_marker == 0xDEADDEAD)
   {
#endif  

  GSI_Init();

#ifdef UC_FEATURE_ETH
  eth_ipa_to_ring_sm_init();
#endif 

#ifdef UC_FEATURE_POWER_COLLAPSE
   }
#endif

CPU_COMM_Init(UC_FIRMWARE_VERSION);

 
#ifdef UC_FEATURE_POWER_COLLAPSE
   //powerCollapse_Init();
#endif /* UC_FEATURE_POWER_COLLAPSE */ 
  
#ifdef UC_FEATURE_XLAT
   UCP_Init();
#endif // UC_FEATURE_XLAT

#ifdef UC_FEATURE_POWER_COLLAPSE
   if(ipa_power_collapse_marker != POWER_COLLAPSE_WAKEUP_IND_SIG) // Only send on cold boot
#endif /* UC_FEATURE_POWER_COLLAPSE */
{
//notify master initialization was completed
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_INIT_COMPLETED, 0,1);
}

#ifdef FEATURE_UT
  DOORBELL_ut_Init();
#endif 

#ifdef UC_ENABLE_DEBUG_LOGGING
   //Debug_init will also send an event to CPU. 
   //So init it after the INIT_COMPLETED response is sent to CPUs above
   DEBUG_LogInit();
#endif /* UC_ENABLE_DEBUG_LOGGING */


}


/*==============================================================================

  FUNCTION:  main

==============================================================================*/
/*!
  @brief

  @param


  @retval

  @note
  
*/
/*============================================================================*/
int main()
{
  //Initialize drivers and SW modules
    initCode();

  //endless loop
  while(1)
  {
    //process all notifications in queue
    NOTIF_Process(); 

    //Put the core to sleep state (Wait for Interrupt) 
    //if there are no notifs to process
    NOTIF_Wait();

  }
}

