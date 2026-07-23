/*=========================================================================*//**
    @file  notif_mgr.h

    @brief Declares the notif manager module interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef NOTIF_MGR_H
#define NOTIF_MGR_H

#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "fifo.h"

/**
 * @brief   The size of notification queue.
*/
#define NOTIF_QUEUE_DEPTH 32

#define DOORBELL_IRQ_FIRED                    1
#define DOORBELL_BAM_ACTIVE                   2
#define DOORBELL_UL_ACCM                      3
#define DOORBELL_RE_DETECTED                  4
#define LPM_REJECTED                          5 //Note: Donot reuse this value to define a new Doorbell Trigger reason

   // "Context" is the destined target of the notification. If the same
   // notification type could be processed by more than one module, 
   // then context is used by notif mgr to know which module processes
   // the notification

#ifdef UC_FEATURE_PC_ISSUE_DEBUG

typedef struct ipastate_t
{
   union{
      struct{
        uint32 rx_wait : 1;
        uint32 rx_idle : 1;
        uint32 tx_idle : 1;
        uint32 tx_wait : 1;
        uint32 bam_gsi_idle : 1;
        uint32 ipa_status_sniffer_idle : 1;
        uint32 ipa_noc_idle : 1;
        uint32 aggr_idle : 1;
        uint32 mbim_aggr_idle : 1;
        uint32 ipa_rsrc_mngr_db_empty : 1;
        uint32 ipa_rsrc_state_idle : 1;
        uint32 ipa_ackmngr_db_empty : 1;
        uint32 ipa_ackmngr_state_idle : 1;
        uint32 ipa_tx_ackq_full : 1;
        uint32 ipa_prod_ackmngr_db_empty : 1;
        uint32 ipa_prod_ackmngr_state_idle : 1;
        uint32 ipa_prod_bresp_idle : 1;
        uint32 reserved0 : 1;
        uint32 ipa_ntf_tx_empty : 1;
        uint32 ipa_tx_ackq_empty : 1;
        uint32 ipa_uc_ackq_empty : 1;
        uint32 ipa_rx_ackq_empty : 1;
        uint32 ipa_tx_commander_cmdq_empty : 1;
        uint32 ipa_rx_splt_cmdq_0_empty : 1;
        uint32 ipa_rx_splt_cmdq_1_empty : 1;
        uint32 ipa_rx_splt_cmdq_2_empty : 1;
        uint32 reserved1 : 2;
        uint32 ipa_rx_hps_empty : 1;
        uint32 ipa_hps_dps_empty : 1;
        uint32 ipa_dps_tx_empty : 1;
        uint32 ipa_uc_rx_hnd_cmdq_empty : 1;
      }bits;
      uint32_t word0;
   }w0;
}ipastate_t;

typedef struct ipastateacl_t
{
   union{
      struct{
        uint32 ipa_hps_h_dcph_empty : 1;
        uint32 ipa_hps_h_dcph_active : 1;
        uint32 ipa_hps_pkt_parser_empty : 1;
        uint32 ipa_hps_pkt_parser_active : 1;
        uint32 ipa_hps_filter_nat_empty : 1;
        uint32 ipa_hps_filter_nat_active : 1;
        uint32 ipa_hps_router_empty : 1;
        uint32 ipa_hps_router_active : 1;
        uint32 ipa_hps_hdri_empty : 1;
        uint32 ipa_hps_hdri_active : 1;
        uint32 ipa_hps_ucp_empty : 1;
        uint32 ipa_hps_ucp_active : 1;
        uint32 ipa_hps_enqueuer_empty : 1;
        uint32 ipa_hps_enqueuer_active : 1;
        uint32 ipa_dps_d_dcph_empty : 1;
        uint32 ipa_dps_d_dcph_active : 1;
        uint32 ipa_dps_dcmp_empty : 1;
        uint32 ipa_dps_dcmp_active : 1;
        uint32 ipa_dps_dispatcher_empty : 1;
        uint32 ipa_dps_dispatcher_active : 1;
        uint32 ipa_dps_d_dcph_2_empty : 1;
        uint32 ipa_dps_d_dcph_2_active : 1;
        uint32 reserved0 : 10;
      }bits;
      uint32_t word0;
   }w0;
}ipastateacl_t;

typedef struct gDebugPCIssueRegs_t
{
  uint32_t ipa_gsi_top_gsi_debug_busy_reg;
  uint32_t ipa_gsi_top_gsi_debug_event_pending;
  uint32_t ipa_gsi_top_gsi_debug_timer_pending;
  uint32_t ipa_gsi_top_gsi_debug_rd_wr_pending; 
  uint32_t ipa_gsi_top_gsi_debug_sw_stall; 
  uint32_t ipa_gsi_top_gsi_debug_pc_for_debug; 
  ipastate_t ipa_state; 
  ipastateacl_t ipa_state_acl;
  //uint32_t bam_gsi_idle; 
  uint32_t gsi_periph_pending; 

  // ee_n_gsi_ch_k_cntxt_2/4/5 for Q6 EE, CH 1
  uint32_t ee_1_gsi_ch_1_cntxt_2;
  uint32_t ee_1_gsi_ch_1_cntxt_4;
  uint32_t ee_1_gsi_ch_1_cntxt_5;

  // ee_n_gsi_ch_k_cntxt_2 for A7 EE , CH8
  uint32_t ee_0_gsi_ch_8_cntxt_2;

  //ee_n_ev_ch_k_cntxt_1 for A7 EE, EV0
  uint32_t ee_0_ev_ch_0_cntxt_1;

  uint32_t CompletedSection;

}gDebugPCIssueRegs_t;

#define DEBUG_FIFO_DEPTH 2
typedef struct gDebugPCIssue_t
{
  gDebugPCIssueRegs_t BeforePCFifo[DEBUG_FIFO_DEPTH];
  gDebugPCIssueRegs_t AfterPCFifo[DEBUG_FIFO_DEPTH];
  uint32_t BeforeWp;
  uint32_t AfterWp;
  uint32_t Q6_CH1_RBASE_FLAG; //consumer
  uint32_t A7_CH8_RBASE_FLAG; //consumer
  uint32_t A7rBaseVal;
  uint32_t Q6rBaseVal;
  uint32_t A7Fault;
  uint32_t Q6Fault;
}gDebugPCIssue_t;

#endif //UC_FEATURE_PC_ISSUE_DEBUG

typedef enum notifCtxt 
{
   IMPLICIT_CTXT = 0, //i.e Notif Mgr implicitly knows which module needs to processes this notif
   MHI_CHANNEL,
   PIPE,
   MHI_EVENT_RING,
   WDI_TX_SM,
   WDI_RX_SM,
   WDI_CE_RING_SM,
   MEMCPY_BUFF_MGR
}notifCtxt;

typedef enum notifType 
{  
   UNDEFINED = 0,
   SYSTICK,
   SYSTICK_ABS,
   MHI_DOORBELL,
   QMB_DONE,
   BAM_INT,
   CPU_COMM,
   OOO,
   STOP_EVENT_UPDATE,
   MHI_BAM_AVAIL,    /**< used to report to Channel SM that bam descriptor is available.  */
   CLK_STATE_CHG,
   MHI_BAM_ACTIVE, /**< used to indicate BAM activity in In Channel  */
   WDI_DOORBELL,
   WDI_BAM_AVAIL,
   POWER_COLLAPSE,
   RPM_CLK_REQ,
   ASYNC_MEMCPY_DOORBELL,
   ZIP_DOORBELL,
   ZIP_ACKQ_NON_EMPTY,
   ZIP_ENGINE_ERROR,
   ZIP_IRQ_COAL_TIMER_EXPIRED,
   IPA_IF_COMP_NOTIF,
   GSI_INT_NOTIF,
   GSI_MSI_NOTIF,
}notifType;

typedef struct notif {

   notifCtxt context;
   notifType type;
   uint8_t id;
   uint8_t payload;
} notif_t;

extern sfifo<notif_t,NOTIF_QUEUE_DEPTH> gNotifFifo;


/**
 * @brief   initialize notification manager.
*/
PRAGMA_PLACE_CODE_IN_DRAM
inline void NOTIF_Init(void)
{
	gNotifFifo.init();
}

/**
 * @brief   Push single notification to head of queue
 *
 * @param   newNotif          The new notification. 
 * @param   blockInterrupts   TRUE to block interrupts when pushing notification, FALSE - no need to disable interrupt (notification is sent from interrupt context)
*/
void NOTIF_Push(const notif_t &newNotif, uint32_t blockInterrupts);

/**
 * @brief   Peek at notification at the head of queue
 *
 * @return  NULL in case queue is empty, otherwise return 
 *          pointer for the oldest element in queue.
*/
inline notif_t* NOTIF_Peek()
{
   return gNotifFifo.peek();
}

/**
 * @brief   Pop and process notifications from queue. 
 *
 * @note function returns once notification queue is empty
*/
void NOTIF_Process(void); 

/**
 * @brief   Perform system error sequence. 
 *
 * @param   errorType      The error identifier. 
 * @param   errorAddress   The error address. In case no address is relevant to error user shall specify the value IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE
 * @param   isReadError    1 - error is related to read operation, 0 - error is related to write operation. In case no address is relevant to error user shall specify the value 0
*/
void NOTIF_HandleSystemError(uint8_t errorType, uint32_t errorAddress, uint32_t isReadError);

/**
 * @brief   IRQ Handler for Hard Fault
*/
void HardFault_Handler(void) __irq;

#endif /* NOTIF_MGR_H */
