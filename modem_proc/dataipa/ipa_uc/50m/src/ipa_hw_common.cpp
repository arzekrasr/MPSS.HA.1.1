/*=========================================================================*//**
    @file  ipa_hw_common.cpp

    @brief Implements the common functionalities for the entire IPA uC
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "ipa_hw_interface_i.h"
#include "qmb.h"
#include "systick.h"

#ifdef MDM9x45
#define PCIE_TYPE1_DEV_ID_VEND_ID_REG                0x7FFFE000
#else
#define PCIE_TYPE1_DEV_ID_VEND_ID_REG                0xBFFFE000
#endif

IpaHwConfigInfoData_t gIpaConfig;   /**< Config Information */

#ifdef UC_SW_WA_PCIE_L1SS
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void ipa_readPcieVendId(void)
{
   uint32_t vendorId;

   //WA to place some read transaction in the AXI space
   QMB_TransferBlocking(PCIE_TYPE1_DEV_ID_VEND_ID_REG,
                        (uint32_t)&vendorId,
                        sizeof(uint32_t),
                        QMB_OPERATION_READ);
    
}
#endif //UC_SW_WA_PCIE_L1SS

#ifdef UC_FEATURE_RPM_CLK_GATE
///////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////// 
#ifdef UC_FEATURE_PC_ISSUE_DEBUG

gDebugPCIssue_t gDebugPCIssue;

#define BEFORE_PC 1
#define AFTER_PC 2

void save_regs_pc(uint32_t state)
{
  if (state == BEFORE_PC)
  {   
    //Clear out completed section flag
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].CompletedSection = 0xDEAD;

    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_gsi_top_gsi_debug_busy_reg       = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_BUSY_REG);
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_gsi_top_gsi_debug_event_pending  = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_EVENT_PENDING);
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_gsi_top_gsi_debug_timer_pending  = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_TIMER_PENDING);
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_gsi_top_gsi_debug_rd_wr_pending  = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_RD_WR_PENDING); 
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_gsi_top_gsi_debug_sw_stall       = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_SW_STALL); 
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_gsi_top_gsi_debug_pc_for_debug   = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_PC_FOR_DEBUG); 
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_state.w0.word0                   = HWIO_IN(IPA_STATE);
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ipa_state_acl.w0.word0               = HWIO_IN(IPA_STATE_ACL);
    //gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].bam_gsi_idle                         = HWIO_IN(BAM_GSI_IDLE); 
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].gsi_periph_pending                   = HWIO_IN(IPA_GSI_TOP_GSI_PERIPH_PENDING); 

    // ee_n_gsi_ch_k_cntxt_2/4/5 for Q6 EE, CH 1
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ee_1_gsi_ch_1_cntxt_2                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_2, 1, 1);
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ee_1_gsi_ch_1_cntxt_4                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_4, 1, 1);
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ee_1_gsi_ch_1_cntxt_5                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_5, 1, 1);

    // ee_n_gsi_ch_k_cntxt_2 for A7 EE , CH8
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ee_0_gsi_ch_8_cntxt_2                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_2, 0, 8);

    //ee_n_ev_ch_k_cntxt_1 for A7 EE, EV0
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].ee_0_ev_ch_0_cntxt_1                 = HWIO_INI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_1, 0, 0);
  
    //Set completed section flag
    gDebugPCIssue.BeforePCFifo[gDebugPCIssue.BeforeWp].CompletedSection = 0xCAFE;

    //update pointer
    gDebugPCIssue.BeforeWp = (gDebugPCIssue.BeforeWp + 1) % DEBUG_FIFO_DEPTH;
  }
  else if (state == AFTER_PC)
  {
    //Clear out completed section flag
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].CompletedSection = 0xDEAD;

    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_gsi_top_gsi_debug_busy_reg       = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_BUSY_REG);
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_gsi_top_gsi_debug_event_pending  = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_EVENT_PENDING);
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_gsi_top_gsi_debug_timer_pending  = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_TIMER_PENDING);
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_gsi_top_gsi_debug_rd_wr_pending  = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_RD_WR_PENDING); 
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_gsi_top_gsi_debug_sw_stall       = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_SW_STALL); 
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_gsi_top_gsi_debug_pc_for_debug   = HWIO_IN(IPA_GSI_TOP_GSI_DEBUG_PC_FOR_DEBUG); 
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_state.w0.word0                   = HWIO_IN(IPA_STATE); 
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ipa_state_acl.w0.word0               = HWIO_IN(IPA_STATE_ACL);
    //gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].bam_gsi_idle                         = HWIO_IN(BAM_GSI_IDLE); 
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].gsi_periph_pending                   = HWIO_IN(IPA_GSI_TOP_GSI_PERIPH_PENDING); 

    // ee_n_gsi_ch_k_cntxt_2/4/5 for Q6 EE, CH 1
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ee_1_gsi_ch_1_cntxt_2                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_2, 1, 1);
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ee_1_gsi_ch_1_cntxt_4                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_4, 1, 1);
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ee_1_gsi_ch_1_cntxt_5                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_5, 1, 1);

    // ee_n_gsi_ch_k_cntxt_2 for A7 EE , CH8
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ee_0_gsi_ch_8_cntxt_2                = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_2, 0, 8);

    //ee_n_ev_ch_k_cntxt_1 for A7 EE, EV0
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].ee_0_ev_ch_0_cntxt_1                 = HWIO_INI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_1, 0, 0);
  
    //Set completed section flag
    gDebugPCIssue.AfterPCFifo[gDebugPCIssue.AfterWp].CompletedSection = 0xCAFE;

    //update pointer
    gDebugPCIssue.AfterWp = (gDebugPCIssue.AfterWp + 1) % DEBUG_FIFO_DEPTH;
  }
  else{
    //error
    DEBUG_SW_BREAK();
  }

  //Assert checks
  gDebugPCIssue.A7rBaseVal = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_2, 0, 8);
  gDebugPCIssue.Q6rBaseVal = HWIO_INI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_2, 1, 1);
  if (gDebugPCIssue.A7rBaseVal != 0)
  {
    gDebugPCIssue.A7_CH8_RBASE_FLAG = 1;
  }
  if (gDebugPCIssue.Q6rBaseVal != 0)
  {
    gDebugPCIssue.Q6_CH1_RBASE_FLAG = 1;
  }

  //A7 
  if((gDebugPCIssue.A7_CH8_RBASE_FLAG == 1) && (gDebugPCIssue.A7rBaseVal == 0))
  {
    gDebugPCIssue.A7Fault++;
  }

  //Q6
  if ((gDebugPCIssue.Q6_CH1_RBASE_FLAG == 1) && (gDebugPCIssue.Q6rBaseVal == 0))
  {
    gDebugPCIssue.Q6Fault++;   
  }
  
}
#endif //UC_FEATURE_PC_ISSUE_DEBUG

void ipa_process_rpm_notif(uint8_t request_type)
{
   if (RPM_CLK_GATE_REQ == request_type)
   {
      //Disable Systick
      SCS.SysTick.Ctrl = 0;

      //disable Mbox 0 and 2 interrupt lines. Don't disable 1 since RPM uses it
      NVIC_DisableIrq(NVIC_DRV_MBOX_0_IRQ);
      NVIC_DisableIrq(NVIC_DRV_MBOX_2_IRQ);
     
      /* Post a self notification to drain out any pending notifications before we send a
         response to RPM. Necessary for Clock gating case since the expectation is uC will
         goto WFI after sending response to RPM
         Not needed for Clock ungate case. */
      notif_t newNotif = {IMPLICIT_CTXT, CLK_STATE_CHG,0,0};
      NOTIF_Push(newNotif, TRUE);

      gIpaStats.commonStats.NumClkGateReq++;
#ifdef UC_FEATURE_PC_ISSUE_DEBUG
      save_regs_pc(BEFORE_PC);
#endif //UC_FEATURE_PC_ISSUE_DEBUG
   }
   else if (RPM_CLK_UNGATE_REQ == request_type)
   {
      //Enable Systick
      SCS.SysTick.Ctrl = CLKSOURCE_SLOW_CLK|SYSTICK_INT_ENABLE|SYSTICK_COUNTER_ENABLE;

      //enable Mbox 0 and 2 interrupt lines.
      NVIC_EnableIrq(NVIC_DRV_MBOX_0_IRQ);
      NVIC_EnableIrq(NVIC_DRV_MBOX_2_IRQ);

      gIpaStats.commonStats.NumClkUngateReq++;
#ifdef UC_FEATURE_PC_ISSUE_DEBUG
      save_regs_pc(AFTER_PC);
#endif //UC_FEATURE_PC_ISSUE_DEBUG
   }
} /* ipa_process_rpm_notif */
#endif /* UC_FEATURE_RPM_CLK_GATE */
