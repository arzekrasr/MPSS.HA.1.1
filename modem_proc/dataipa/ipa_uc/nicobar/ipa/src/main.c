/*!
  @file
  main.c

  @brief
  Image entry point

*/
/*===========================================================================

  Copyright (c) 2017 - 2018 QUALCOMM Technologies Incorporated. All Rights Reserved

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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/src/main.c#1 $
==============================================================================*/

/*==============================================================================

                                INCLUDE FILES

==============================================================================*/
#include "global_defs.h"
#include "notif_mgr.h"
#include "ipa_hw_interface_i.h"
#include "ipa.h"
#include "notif_mgr.h"
#include "qmb.h"
#include "cpu_comm.h"
#include "doorbell.h"

#ifdef FEATURE_UT
#include "ipa_hwp_unit_test.h"
#endif

#include "debug_logging.h"

uint32_t gIpaSramEventOpcode_Addr=0; 
/*===========================================================================

                              MACROS

===========================================================================*/
/*! Comment */
void initCode()
{
  SRAM_OVERRUN_CHECK((IPA_HW_SRAM_CPU_COMM_SIZE + sizeof(IpaHwEventLogInfoData_t) + sizeof(IpaHwStatsInfoData_t)
                      ) > SRAM_UC_MEM_PARTITION_SIZE);

  out_dword(HWIO_IPA_UC_BASE_ADDR_ADDR, IPA_ACTUAL_WRAPPER_BASE);

  gIpaSramEventOpcode_Addr =  (HWIO_ADDRI(IPA_SRAM_DIRECT_ACCESS_n, 0)+
                                 HWIO_INF(IPA_SHARED_MEM_SIZE, SHARED_MEM_BADDR) +
                                  OFFSETOF(IpaHwSharedMemeMapping_t,eventOp));  
  
  //Note: QMB needs to be inited before PC restore since uC needs to capture it's VMID that will be used to restore the
  //Registers
  QMB_Init();
   
  NOTIF_Init();
  
  CPU_COMM_Init();

  if(ipa_power_collapse_marker == 0xDEADDEAD)
  {
    CPU_COMM_SRAM_Init();
  }
  
  if(ipa_power_collapse_marker != POWER_COLLAPSE_WAKEUP_IND_SIG)
  {
    //notify master initialization was completed
    CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_INIT_COMPLETED, 0,1);
  }

  DOORBELL_Init();

  IPA_Init();

//Juan: check if we can avoid the function jump and check out here for warm boot
   //Debug_init will also send an event to CPU. 
   //So init it after the INIT_COMPLETED response is sent to CPUs above
   DEBUG_LogInit();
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

