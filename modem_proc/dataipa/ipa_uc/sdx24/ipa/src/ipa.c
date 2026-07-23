/*=========================================================================*//**
    @file  ipa.c

    @brief Implements the ipa core functions 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2017 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"
#include "ipa.h"
#include "services.h"
#include "notif_mgr.h"
#include "nvic_drv.h"
#include "eth.h"

/******************************************************************************
******************************************************************************/
void IPA_Init(void)
{

  //Enable uC DAP port
  HWIO_OUTM(IPA_DEBUG_DATA_SEL, HWIO_IPA_DEBUG_DATA_SEL_UC_DAP_EN_BMSK,(1<<HWIO_IPA_DEBUG_DATA_SEL_UC_DAP_EN_SHFT));

  #ifdef UC_FEATURE_ETH
  
  //Clear IPA_Int1 and IPA_Int2 for all interrupts
  HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 1, 0xF);
  NVIC_ClearIrq(NVIC_DRV_IPA_1_IRQ);
  NVIC_EnableIrq(NVIC_DRV_IPA_1_IRQ);
  
  HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 2, 0xF);
  NVIC_ClearIrq(NVIC_DRV_IPA_2_IRQ);
  NVIC_EnableIrq(NVIC_DRV_IPA_2_IRQ);

  #endif //UC_FEATURE_ETH
}




/******************************************************************************
******************************************************************************/
void ipa1Int_Handler(void)
{
#warning "We can use a single int handler for both IPA 1 and 2 and pass the Int line (1 or 2) as param to the int handler" 

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   /*payload = ETH_TX_INDEX= 0 defines the index into th TX state machine. If multiple 
   TX channels are supported in the future, this payload will need to be updated */

   static notif_t newNotif = {IMPLICIT_CLNT,ETH_INT,ETH_IPA_TX, ETH_TX_INDEX};

   //clear interrupt
   HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 1 ,ETH_INT_VECTOR);


   //send notification
   NOTIF_Push(newNotif, FALSE);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}


/******************************************************************************
******************************************************************************/
void ipa2Int_Handler(void)
{
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

   /*payload = ETH_RX_INDEX= 0 defines the index into th RX state machine. If multiple 
   RX channels are supported in the future, this payload will need to be updated */
   
   static notif_t newNotif = {IMPLICIT_CLNT,ETH_INT,ETH_IPA_RX,ETH_RX_INDEX};

   //clear interrupt
   HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 2 ,ETH_INT_VECTOR);

   //send notification
   NOTIF_Push(newNotif, FALSE);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}
