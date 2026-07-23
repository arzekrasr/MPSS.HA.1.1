/*=========================================================================*//**
    @file  ipa.c

    @brief Implements the ipa core functions 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2017-19 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"
#include "ipa.h"
#include "services.h"
#include "nvic_drv.h"
#include "ipa_hw_interface_i.h"
#include "notif_mgr.h"
#include "cpu_comm.h"
#include "qmb.h"

extern gSharedAddress_s gSharedAddress_CMD12;
/* PPB RD registers for CLK Gate/Ungate*/
uint32_t ppb_pc_restore_rd;

/* Number of times power collapse is triggered */
PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t num_pc_start;

/* Number of times power collapse is revoked*/
PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t num_pc_restore;

//0xDEADDEAD indicates cold boot. 0xFADEFADE indicates IPA Power has been collapsed
 PRAGMA_PLACE_DATA_IN_PCDATA
 uint32_t ipa_power_collapse_marker = 0xDEADDEAD;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_cookie;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t reg_read_check_cookie;

PRAGMA_PLACE_DATA_IN_PCDATA
IpaHw_def_ipa_state_u ipa_state_chk;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t debug_bus_val;

PRAGMA_PLACE_DATA_IN_PCDATA
ipa_hwio_def_ipa_qsb_max_writes_u debug_qmb;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t ipa_state_rx_active;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t ipa_state_tx0;



//Macros for PC functionality
#define POWER_COLLAPSE_MAILBOX_ENABLE_VECTOR    0x00000001 //enable all mailbox 16
#define POWER_COLLAPSE_MAILBOX_CLEAR_VECTOR     0x00000001 //Clear all mailbox 16 interrupt

/******************************************************************************
******************************************************************************/
void IPA_Init(void)
{
  //Enable uC DAP port
  //HWIO_OUTM(IPA_DEBUG_DATA_SEL, HWIO_IPA_DEBUG_DATA_SEL_UC_DAP_EN_BMSK,(1<<HWIO_IPA_DEBUG_DATA_SEL_UC_DAP_EN_SHFT));

  HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 3, 0xF);
  NVIC_ClearIrq(NVIC_DRV_IPA_2_IRQ);
  
  HWIO_OUTI(IPA_UC_IPA_INT_EN_n, 3 , POWER_COLLAPSE_REQ_INT_VECTOR);
  NVIC_EnableIrq(NVIC_DRV_IPA_3_IRQ);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void  ipa_query_pc_restore_rd_reg()
{
  /* Save the PPB_PC_RD register. It is a read only reg*/
//Juan add to global struct (debug)
  ppb_pc_restore_rd  = in_dword(UC_PC_EXT_PPB_PC_RESTORE_RD);

}

/*
Function to process before asserting in powercollapse scenarios.
*/
void assert_hdl()
{
  ipa_state_rx_active = HWIO_IPA_STATE_RX_ACTIVE_IN;
  ipa_state_tx0 = HWIO_IPA_STATE_TX0_IN;

  if(gSharedAddress_CMD12.cmdParams_hi != 0xDEADDEAD && gSharedAddress_CMD12.cmdParams_lo != 0xDEADDEAD)
  {
    //writing 0xBADBAD to shared address
    uint32 value=0xBADBAD;
    HWIO_OUT(IPA_UC_QMB_SYS_ADDR_MSB, gSharedAddress_CMD12.cmdParams_hi);
    QMB_TransferBlocking(gSharedAddress_CMD12.cmdParams_lo,(uint32) &value,sizeof(uint32),QMB_OPERATION_WRITE);
  }
  

  DEBUG_SW_BREAK();
}
/******************************************************************************
******************************************************************************/
void ipa3Int_Handler(void) __irq

{
  IpaHw_def_testbus_sel_u test_bus_sel = {{0}};
  ipa_hwio_def_ipa_qsb_max_writes_u qsb_max_writes = {{0}};
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

   uint32 powerStatus = 0x0;

   /* Handle power collapse and power restore requests */
   powerStatus = HWIO_INI(IPA_UC_IPA_INT_STTS_n, 3);

   /* Check if pc_req was asserted */
   if (HAL_IPA_PC_REQ_MASK == (powerStatus & HAL_IPA_PC_REQ_MASK))
   {
      num_pc_start++;
      ipa_power_collapse_marker = POWER_COLLAPSE_WAKEUP_IND_SIG;

      /* make sure that IPA HW state is idle before power collapse.*/
      ipa_state_chk.value = HWIO_IPA_STATE_IN;

      /* This testbus mux selection of ext:54, int:198 will get number of 
         packet contexts available for all resource groups. Since we only have 
         1 resource group and it an have a max of 3 contexts check it is indeed 
         the case.*/
      test_bus_sel.def.testbus_en = 1;
      test_bus_sel.def.pipe_select = 0;
      test_bus_sel.def.external_block_select = 54;
      test_bus_sel.def.internal_block_select = 198;

      HWIO_IPA_TESTBUS_SEL_OUT( test_bus_sel.value );
      debug_bus_val = HWIO_IPA_DEBUG_DATA_IN;

      debug_qmb.value = HWIO_IPA_QSB_MAX_WRITES_IN;

      if( !( ipa_state_chk.def.rx_idle && ipa_state_chk.def.tx_idle && 
             ipa_state_chk.def.ipa_rx_hps_empty &&
             ipa_state_chk.def.ipa_hps_dps_empty && 
             ipa_state_chk.def.ipa_dps_tx_empty && 
             ipa_state_chk.def.bam_gsi_idle && ipa_state_chk.def.ipa_noc_idle && 
             ipa_state_chk.def.ipa_rsrc_mngr_db_empty &&
             ipa_state_chk.def.ipa_ackmngr_db_empty
          ) ||
          ( debug_bus_val != 3 ) || 
          ( debug_qmb.def.gen_qmb_1_max_writes != 0x7 )
        )
      {
        //assert_hdl();
      }

     /* Signal power-collapse acknowledge (pc_ack) */
     out_dword(UC_PC_EXT_PPB_PC_RESTORE_WR, SET_IPA_PC_ACK_MASK);
     ipa_query_pc_restore_rd_reg();       
   }
   else if (HAL_IPA_RESTORE_REQ_MASK == (powerStatus & HAL_IPA_RESTORE_REQ_MASK))
   {
     /* Signal restore acknowledge  */     
     out_dword(UC_PC_EXT_PPB_PC_RESTORE_WR, SET_IPA_RESTORE_ACK_MASK);
     ipa_query_pc_restore_rd_reg();

     //writing 7 to GEN_QMB_1_MAX_WRITES while restoring
     qsb_max_writes.value=HWIO_IPA_QSB_MAX_WRITES_IN;
     qsb_max_writes.def.gen_qmb_1_max_writes = 0x7;

     HWIO_IPA_QSB_MAX_WRITES_OUT(qsb_max_writes.value);

     ipa_power_collapse_marker = PC_RESTORE_CONTEXT_STATUS_SUCCESS;
     num_pc_restore++;

      
    /* This testbus mux selection of ext:54, int:198 will get number of 
       packet contexts available for all resource groups. Since we only have 
       1 resource group and it an have a max of 3 contexts check it is indeed 
       the case.*/
     test_bus_sel.def.testbus_en = 1;
     test_bus_sel.def.pipe_select = 0;
     test_bus_sel.def.external_block_select = 54;
     test_bus_sel.def.internal_block_select = 198;
     
     HWIO_IPA_TESTBUS_SEL_OUT( test_bus_sel.value );
     debug_bus_val = HWIO_IPA_DEBUG_DATA_IN;

     if( debug_bus_val != 3 )
     {   
       //assert_hdl();  
     }
   }
   /* Clear status bits */
   HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 3, powerStatus);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

}
