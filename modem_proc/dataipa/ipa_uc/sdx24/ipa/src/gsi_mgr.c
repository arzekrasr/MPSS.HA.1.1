/*=========================================================================*//**
    @file  gsi_mgr.cpp

    @brief GSI manager code
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
#include "gsi.h"
#include "services.h"
#include "string.h"
GpiTransferRingElement_t TRElem;


typedef enum 
{
   GSI_IRAM_PTR_CH_CMD, 
   GSI_IRAM_PTR_EE_GENERIC_CMD, 
   GSI_IRAM_PTR_CH_DB, 
   GSI_IRAM_PTR_EV_DB, 
   GSI_IRAM_PTR_NEW_RE, 
   GSI_IRAM_PTR_CH_DIS_COMP, 
   GSI_IRAM_PTR_CH_EMPTY, 
   GSI_IRAM_PTR_EVENT_GEN_COMP, 
   GSI_IRAM_PTR_TIMER_EXPIRED, 
   GSI_IRAM_PTR_WRITE_ENG_COMP, 
   GSI_IRAM_PTR_READ_ENG_COMP, 
   GSI_IRAM_PTR_UC_GP_INT, 
   GSI_IRAM_PTR_INT_MOD_STOPED,
   GSI_IRAM_ISR_PTRS_COUNT,
}GSI_IRAM_ISR_PTRS;

uint32_t GSI_IRAM_ISR_REG_ADDR_ARRAY[GSI_IRAM_ISR_PTRS_COUNT] = 
{
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_CH_CMD), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_EE_GENERIC_CMD), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_CH_DB), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_EV_DB), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_NEW_RE), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_CH_DIS_COMP), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_CH_EMPTY), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_EVENT_GEN_COMP), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_TIMER_EXPIRED), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_WRITE_ENG_COMP), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_READ_ENG_COMP), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_UC_GP_INT), 
   HWIO_ADDR(IPA_GSI_TOP_GSI_IRAM_PTR_INT_MOD_STOPED),
};


uint16_t GSI_IRAM_ISR_PTRS_ARRAY[GSI_IRAM_ISR_PTRS_COUNT] = 
{
   0x0000, // GSI_IRAM_PTR_CH_CMD 
   0x0000, // GSI_IRAM_PTR_EE_GENERIC_CMD 
   0x0000, // GSI_IRAM_PTR_CH_DB 
   0x0000, // GSI_IRAM_PTR_EV_DB 
   0x0000, // GSI_IRAM_PTR_NEW_RE 
   0x0000, // GSI_IRAM_PTR_CH_DIS_COMP 
   0x0000, // GSI_IRAM_PTR_CH_EMPTY 
   0x0000, // GSI_IRAM_PTR_EVENT_GEN_COMP 
   0x0000, // GSI_IRAM_PTR_TIMER_EXPIRED 
   0x0000, // GSI_IRAM_PTR_WRITE_ENG_COMP 
   0x0000, // GSI_IRAM_PTR_READ_ENG_COMP 
   0x0000, // GSI_IRAM_PTR_UC_GP_INT 
   0x0000, // GSI_PTR_INT_MOD_STOPED
};

typedef enum 
{
   IC_DISABLE_CHNL_BCK_PRS_LSB,
   IC_DISABLE_CHNL_BCK_PRS_MSB,
   IC_GEN_EVNT_BCK_PRS_LSB,
   IC_GEN_EVNT_BCK_PRS_MSB,
   IC_GEN_INT_BCK_PRS_LSB,
   IC_GEN_INT_BCK_PRS_MSB,
   IC_STOP_INT_MOD_BCK_PRS_LSB,
   IC_STOP_INT_MOD_BCK_PRS_MSB,
   IC_PROCESS_DESC_BCK_PRS_LSB,
   IC_PROCESS_DESC_BCK_PRS_MSB,
   IC_TLV_STOP_BCK_PRS_LSB,
   IC_TLV_STOP_BCK_PRS_MSB,
   IC_TLV_RESET_BCK_PRS_LSB,
   IC_TLV_RESET_BCK_PRS_MSB,
   IC_RGSTR_TIMER_BCK_PRS_LSB,
   IC_RGSTR_TIMER_BCK_PRS_MSB,
   IC_READ_BCK_PRS_LSB,
   IC_READ_BCK_PRS_MSB,
   IC_WRITE_BCK_PRS_LSB,
   IC_WRITE_BCK_PRS_MSB,
   IC_UCONTROLLER_GPR_BCK_PRS_LSB,
   IC_UCONTROLLER_GPR_BCK_PRS_MSB,
   GSI_BACKPRESSURE_REGS_COUNT,
}GSI_BACKPRESSURE_REGS;

typedef enum GSI_IPA_ENDPOINT_t
{
   GSI_IPA_EP_ETH_CON      =  9,
   GSI_IPA_EP_ETH_PRO      =  22,
}GSI_IPA_ENDPOINT_t;

typedef enum GSI_VIR_CHID_t
{  
   GSI_VIR_CHID_ETH_CON   =  0,
   GSI_VIR_CHID_ETH_PRO    =  1,
}GSI_VIR_CHID_t;

typedef enum GSI_VIR_EVID_t
{  
   GSI_VIR_EVID_ETH  =  0,

}GSI_VIR_EVID_t;

uint32_t GSI_BACKPRESSURE_REGS_ADDR_ARRAY[GSI_BACKPRESSURE_REGS_COUNT] = 
{
   HWIO_ADDR(IPA_GSI_TOP_IC_DISABLE_CHNL_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_DISABLE_CHNL_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_GEN_EVNT_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_GEN_EVNT_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_GEN_INT_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_GEN_INT_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_STOP_INT_MOD_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_STOP_INT_MOD_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_PROCESS_DESC_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_PROCESS_DESC_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_TLV_STOP_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_TLV_STOP_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_TLV_RESET_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_TLV_RESET_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_RGSTR_TIMER_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_RGSTR_TIMER_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_READ_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_READ_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_WRITE_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_WRITE_BCK_PRS_MSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_UCONTROLLER_GPR_BCK_PRS_LSB),
   HWIO_ADDR(IPA_GSI_TOP_IC_UCONTROLLER_GPR_BCK_PRS_MSB),
};

uint32_t GSI_BACKPRESSURE_REGS_VALUE_ARRAY[GSI_BACKPRESSURE_REGS_COUNT] = 
{
   0x00000000, // IC_DISABLE_CHNL_BCK_PRS_LSB
   0x00000000, // IC_DISABLE_CHNL_BCK_PRS_MSB
   0x00000000, // IC_GEN_EVNT_BCK_PRS_LSB
   0x00000000, // IC_GEN_EVNT_BCK_PRS_MSB
   0x00000000, // IC_GEN_INT_BCK_PRS_LSB
   0x00000000, // IC_GEN_INT_BCK_PRS_MSB
   0x00000000, // IC_STOP_INT_MOD_BCK_PRS_LSB
   0x00000000, // IC_STOP_INT_MOD_BCK_PRS_MSB
   0x00000000, // IC_PROCESS_DESC_BCK_PRS_LSB
   0x00000000, // IC_PROCESS_DESC_BCK_PRS_MSB
   0x00000000, // IC_TLV_STOP_BCK_PRS_LSB
   0x00000000, // IC_TLV_STOP_BCK_PRS_MSB
   0x00000000, // IC_TLV_RESET_BCK_PRS_LSB
   0x00000000, // IC_TLV_RESET_BCK_PRS_MSB
   0x00000000, // IC_RGSTR_TIMER_BCK_PRS_LSB
   0x00000000, // IC_RGSTR_TIMER_BCK_PRS_MSB
   0x00000000, // IC_READ_BCK_PRS_LSB
   0x00000000, // IC_READ_BCK_PRS_MSB
   0x00000000, // IC_WRITE_BCK_PRS_LSB
   0x00000000, // IC_WRITE_BCK_PRS_MSB
   0x00000000, // IC_UCONTROLLER_GPR_BCK_PRS_LSB
   0x00000000, // IC_UCONTROLLER_GPR_BCK_PRS_MSB
};

//PRAGMA_PLACE_CODE_IN_DRAM //PRAGMA_PLACE_DATA_IN_PCDATA <- should be this, but for now leave as PRAGMA_PLACE_CODE_IN_DRAM
gGsiDb_t gGsiDb;

// Index using event ring id to find corresponding Virtual event ring id
uint8_t  gGsiERID2VirChId[GSI_NUM_OF_ER] =   {  GSI_VIR_EVID_ETH     // ETH Consumer and Producer
                                             };


// Index using event ring id to find corresponding Event Ring Base Addr
uint32_t gGsiEvRingAddrArray[GSI_NUM_OF_ER] =   {  GSI_ETH_ER_BASE_ADDR // ETH Consumer and Producer    
                                                };

// Index using transfer ring id (= vir_ch_id) to find corresponding Transfer Ring Base addr
uint32_t gGsiTrRingAddrArray[GSI_NUM_OF_TR] =   { GSI_ETH_TR_CON_BASE_ADDR, // Vir Ch ID 0 eth Consumer
                                                  GSI_ETH_TR_PRO_BASE_ADDR  // Vir Ch ID 1 pro   producer 
                                                };


// Index using vir_ch_id to find corresponding Event Ring ID
uint8_t gGsiVirCh2VirERLUT[GSI_NUM_OF_TR] =     { GSI_VIR_EVID_ETH,         // Vir Ch ID 0 eth Consumer  
                                                  GSI_VIR_EVID_ETH          // Vir Ch ID 1 eth  producer  
                                                 };

// Index using vir_ch_id to find corresponding ch direction (consumer/producer)
uint8_t gGsiVirCh2VirChDir[GSI_NUM_OF_TR] =     {  GSI_DIR_CONSUMER,          // Vir Ch ID 0 eth Consumer        
                                                   GSI_DIR_PRODUCER
                                                };


// Index using event ring id to find corresponding interrupt moderation count value
uint8_t gGsiIntModCntArray[GSI_NUM_OF_ER] =     {  GSI_INT_MODC_VALUE_ETH
                                                };

// Index using event ring id to find corresponding interrupt moderation timer value
uint16_t gGsiIntModTimerArray[GSI_NUM_OF_ER] =  {  GSI_INT_MODT_VALUE_ETH
                                                };
 
/*-----------------------------------------------------------------------------
   Channel Manager
-----------------------------------------------------------------------------*/
inline void GSI_ChannelMgr_Init(uint8_t vir_ch_id)
{
   GSI_ChannelMgr_t* pChannel = &gGsiDb.ChannelMgr[vir_ch_id];
   uint64_t bAddr = gGsiTrRingAddrArray[vir_ch_id];
   uint64_t ringElemSizeInBytes = GSI_TR_ELEMENT_SIZE_IN_EXPONENT;  
   uint64_t ringSizeInBytes = GSI_TR_SIZE_IN_BYTES;

   ring_init( &gGsiDb.ChannelMgr[vir_ch_id].transferRing,bAddr,
                                                   ringSizeInBytes,
                                                   ringElemSizeInBytes,
                                                   bAddr,
                                                   FALSE );

   pChannel->counter = 0;
}

void GSI_ChannelMgr_Alloc(uint8_t vir_ch_id, uint8_t notif_hdlr, uint8_t notif_data)
{
   GSI_ChannelMgr_t* pChannel = &gGsiDb.ChannelMgr[vir_ch_id];
   pChannel->notif_hdlr = notif_hdlr;
   pChannel->notif_data = notif_data;
   pChannel->vir_ch_id = vir_ch_id;
}
/*---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
   Completions Manager
-----------------------------------------------------------------------------*/
void GSI_CompletionMgr_Init(void)
{
   uint8_t EvRingIndex; 
   uint64_t EvBAddr;
   uint64_t EvWpAddr;
   GSI_CompletionsMgr_t *pCompMgr;

   uint64_t EvRingSizeInBytes = GSI_ER_SIZE_IN_BYTES;
  
   // For each Completions Mgr 
   for (EvRingIndex=0; EvRingIndex<GSI_NUM_OF_ER; EvRingIndex++)
   {
      pCompMgr = &gGsiDb.CompletionsMgr[EvRingIndex];
      EvBAddr = gGsiEvRingAddrArray[EvRingIndex];
      // Init the Event Ring
      EvWpAddr = EvBAddr + (EvRingSizeInBytes - GSI_ER_ELEMENT_SIZE_IN_BYTES); //Wp to point to last element of the ring
      ring_init(       &pCompMgr->EventRing, EvBAddr,
                                 EvRingSizeInBytes,
                                 GSI_ER_ELEMENT_SIZE_IN_EXPONENT,
                                 EvWpAddr, 
                                 FALSE
                                 );
   }
}

/*---------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
   GSI Functions
-----------------------------------------------------------------------------*/

void GSI_Core_Init(void)
{
   // A hardware reset is assumed to have occurred before this sequence..

   // Configure the GSI_CFG register.
   // Enable isochronous clock double frequency to MCS.
   HWIO_OUTF(IPA_GSI_TOP_GSI_CFG, DOUBLE_MCS_CLK_FREQ,   1);
   // uC does NOT replace GSI Micro-Code-Sequencer
   HWIO_OUTF(IPA_GSI_TOP_GSI_CFG, UC_IS_MCS,             0);

   /** The registers below are left at their reset values */

   // Configure the GSI_MOQA_CFG register. This register holds the priority of
   // each MOQA client as well as out-of-order enable per a client.
   // Enables Out-Of-Order per MOQA (AXI master) client.
   //HWIO_OUTF(IPA_GSI_TOP_GSI_MOQA_CFG, CLIENT_OOWR,      0x00040000);
   // Enables Out-Of-Order per MOQA client.
   //HWIO_OUTF(IPA_GSI_TOP_GSI_MOQA_CFG, CLIENT_OORD,      0x00000300);
   // Sets inter-client arbitration priority. 
   //HWIO_OUTF(IPA_GSI_TOP_GSI_MOQA_CFG, CLIENT_REQ_PRIO,  0x00000019);

   // Configure the GSI_REE_CFG register. This register is responsible for 
   // the 2 prefetch modes of the RE Engine sub-core as well as its max_burst 
   // allowed size.
   //HWIO_OUTF(IPA_GSI_TOP_GSI_REE_CFG, MAX_BURST_SIZE,             0x80);   // 128 bytes
   //HWIO_OUTF(IPA_GSI_TOP_GSI_REE_CFG, MOVE_TO_ESC_CLR_MODE_TRSH,  0);      // Wait for 1 pre-fetch segments to be free 
                                                                           // before moving to 'prefetch clear-escape-buffer'
   
   // Optionally, Configure the GSI_CGC_CTRL register which has the control 
   // over clock gating to the different GSI sub blocks (Regions). SW will 
   // configure this register in order to disable clock-gating of any 
   // sub-block (region).
   // All enabled except REGION_5_HW_CGC_EN
   //HWIO_OUT(IPA_GSI_TOP_GSI_CGC_CTRL, 0x0000002F);

   // Configure the GSI_SHRAM_WR_WRR with the weights for Shared-RAM writes.
   //HWIO_OUT(IPA_GSI_TOP_GSI_SHRAM_WR_WRR,    0x0000FFFF);   // Weighted RR priority for SHRAM Write clients 

   // Configure the GSI_SHRAM_RD_WRR with the weights for Shared-RAM reads.
   //HWIO_OUT(IPA_GSI_TOP_GSI_SHRAM_RD_WRR,   0x00FFFFFF);   // Weighted RR priority for SHRAM Read clients

   // Optionally for debug with TestBus, 
   // Configure the GSI_TEST_BUS_SEL register.
   //HWIO_OUT(IPA_GSI_TOP_GSI_TEST_BUS_SEL, 0x00000000);

   return;
}

void GSI_IRAM_Init(void)
{
   // Load MCS uCode into IRAM
}

void GSI_BackPressure_Init(void)
{
   uint32_t i;
   // Configure IRAM pointers to ISR (Interrupt Service Routine). These are the pointers where each routine code resides.
   for (i=0; i < GSI_IRAM_ISR_PTRS_COUNT; i++) 
   {
      out_dword(GSI_IRAM_ISR_REG_ADDR_ARRAY[i], GSI_IRAM_ISR_PTRS_ARRAY[i]);
   }

   // Configure The Back-Pressure registers to block interrupts per a full routine. There are 2 such registers per each routine which does not hold the acknowledge to sequencer until its completion.
   for (i=0; i < GSI_BACKPRESSURE_REGS_COUNT; i++) 
   {
      out_dword(GSI_BACKPRESSURE_REGS_ADDR_ARRAY[i], GSI_BACKPRESSURE_REGS_VALUE_ARRAY[i]);
   }

   // Configure the following field in  GSI_CFG register.
   //    MCS_ENABLE <= 1
   HWIO_OUTF(IPA_GSI_TOP_GSI_MCS_CFG, MCS_ENABLE, 1);
}

GSI_RET_CODE_t GSI_PollForSuccessIndication(uint32_t RegAddrStatusIndication, uint32_t RegAddrStatusIndication_msk, uint32_t valueToCheckFor_SftMsk)
{
   uint8_t keepChecking = TRUE;
   uint32_t numTries=0;

   // Poll for successful indication
   while ((TRUE == keepChecking) && (numTries++ < GSI_EVNT_INTI_MAX_TRIES)) 
   {
      // Check register against successful indication
      if (valueToCheckFor_SftMsk == (in_dword(RegAddrStatusIndication) & RegAddrStatusIndication_msk))
      {
         // Received succesful indication
         keepChecking = FALSE;
      }
      // Delay a bit to allow cmd to complete
      uCBusySpin(GSI_NUM_BUSYSPIN_NOPS);
   }

   // Check for max tries reached
   if (numTries >= GSI_EVNT_INTI_MAX_TRIES)
   {
      // Max tries has been reached, now check to see if the last command opcode was a stop cmd
      if (valueToCheckFor_SftMsk == HWIO_FVAL(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, CHSTATE, GSI_CH_STATE_STOPPED))
      {
         // Report failure to move GSI channel to stop state
         return GSI_RET_CODE_FAILURE;
      }
      // Max tries has been reach on another cmd, assert
//#warning "implement assert_ex" 
      assert_ex(FALSE);
   }
   
   return GSI_RET_CODE_SUCCESS;
}

/******************************************************************************
QCTDD02263026: 
IPA I/F back pressure mechanism is broken, thus no more than 4 channel stop 
operations should take place concurrently (each one is processed sequentially) 
each EE / CPU needs to only stop one channel at a time. 
SW will need to ensure only one GSI cmd is outstanding at any given time. 
 
-- 
The above HW CR is not applicable here since IPA HWP is single threaded and 
we poll for command completions. 
******************************************************************************/
GSI_RET_CODE_t GSI_SendCntxtCmd(GSI_CNTXT_t cntxtCmdType, uint8_t chid, GSI_CMD_OPCODE_t gsiCntxtCmdOpCode, GSI_CH_STATE_t expectedChStateReturn)
{
   if (GSI_CNTXT_EVENT == cntxtCmdType) {
      // Set EV Context Command Opcode
      HWIO_OUTI(  IPA_GSI_TOP_EE_n_EV_CH_CMD, 
                  HAL_EE_GSI_UC, 
                  (HWIO_FVAL(IPA_GSI_TOP_EE_n_EV_CH_CMD, OPCODE, gsiCntxtCmdOpCode) | (HWIO_FVAL(IPA_GSI_TOP_EE_n_EV_CH_CMD, CHID, chid)))  ); 

      // Poll for opcode success indication
      return GSI_PollForSuccessIndication( HWIO_ADDRI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_0, HAL_EE_GSI_UC, chid), 
                                    HWIO_FMSK(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_0, CHSTATE),
                                    HWIO_FVAL(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_0, CHSTATE, expectedChStateReturn) );
   }
   else//  GSI_CNTXT_CMD_CHANNEL
   {
      // Set Channel Context Command Opcode
      HWIO_OUTI(  IPA_GSI_TOP_EE_n_GSI_CH_CMD, 
                  HAL_EE_GSI_UC, 
                  (HWIO_FVAL(IPA_GSI_TOP_EE_n_GSI_CH_CMD, OPCODE, gsiCntxtCmdOpCode) | (HWIO_FVAL(IPA_GSI_TOP_EE_n_GSI_CH_CMD, CHID, chid)))  ); 

      // Poll for opcode success indication
      return GSI_PollForSuccessIndication( HWIO_ADDRI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, HAL_EE_GSI_UC, chid),
                                    HWIO_FMSK(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, CHSTATE),
                                    HWIO_FVAL(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, CHSTATE, expectedChStateReturn)  );
   }
}

void GSI_Channel_TriggerDoorbell(uint8_t vir_ch_id)
{
   GSI_ChannelMgr_t* pChannel;
   uint64_t writePtr;
   pChannel = &gGsiDb.ChannelMgr[vir_ch_id];
   writePtr = ring_getWp(&pChannel->transferRing);

   // Update WRITE_PTR_LSB, this write will trigger a DB 
   HWIO_OUTI2(IPA_GSI_TOP_EE_n_GSI_CH_k_DOORBELL_0, HAL_EE_GSI_UC, vir_ch_id, ((uint32_t)writePtr)& (~IPA_WRAPPER_MSK));
}

void GSI_Event_TriggerDoorbell(uint8_t vir_er_id)
{
   GSI_CompletionsMgr_t* pCompMgr;
   uint64_t writePtr;

   pCompMgr = &gGsiDb.CompletionsMgr[vir_er_id];
   writePtr = ring_getWp(&pCompMgr->EventRing);

   // Update WRITE_PTR_LSB, this write will trigger a DB 
   HWIO_OUTI2(IPA_GSI_TOP_EE_n_EV_CH_k_DOORBELL_0, HAL_EE_GSI_UC, vir_er_id, ((uint32_t)writePtr)& (~IPA_WRAPPER_MSK));
}


void GSI_EventCntxt_Init()
{
   uint8_t k;
   uint32_t baseAddr;
   uint8_t  vir_ev_id;   
   
   // Configure the Event Context
   // 5.1.4 Event-Ring init-----------------------------
   for (k=0; k<GSI_NUM_OF_ER; k++)
   {

   // Configure EE_n_EV_CH_k_CNTXT_0 per each EE per each invoked channel. 
   // This register is responsible for allocating an event-ring  with its 
   // channel number, EE number, channel-type (GPI), its interrupt type 
   // (MSI, IRQ) and its element size.
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, ELEMENT_SIZE, GSI_ER_ELEMENT_SIZE_IN_BYTES);
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, INTYPE, GSI_INT_TYPE_IRQ); 
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, CHTYPE, GSI_INTERFACE_GPI);

   // Configure EE_n_EV_CH_k_CNTXT_1 per each EE per each invoked channel. 
   // This register stores the ring-length of this event-ring.
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_1, HAL_EE_GSI_UC, k, R_LENGTH, GSI_ER_SIZE_IN_BYTES);

   // Configure EE_n_EV_CH_k_CNTXT_2 and EE_n_EV_CH_k_CNTXT_3 per each EE 
   // per each invoked channel. These registers store the ring base address 
   // (LSB and MSB) of this event-ring.
   // Not setting MSB
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_3, HAL_EE_GSI_UC, k, R_BASE_ADDR_MSBS, 0);
   baseAddr = (gGsiEvRingAddrArray[k]) & (~IPA_WRAPPER_MSK);
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_2, HAL_EE_GSI_UC, k, R_BASE_ADDR_LSBS, baseAddr);

   // Configure EE_N_EV_CH_K_CNTXT_8 per each EE per each invoked channel. 
   // This register configures the interrupt-moderation of this event-ring.
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_8, HAL_EE_GSI_UC, k, INT_MODC, gGsiIntModCntArray[k]); 
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_8, HAL_EE_GSI_UC, k, INT_MODT, gGsiIntModTimerArray[k]); 
   
   // Configure EE_n_EV_CH_k_CNTXT_12.RP_UPDATE_ADDR_LSB per each EE per each invoked channel.
   // To disable feature write 0
   HWIO_OUTI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_12, HAL_EE_GSI_UC, k, 0); 

   // Configure EE_n_EV_CH_k_CNTXT_13.RP_UPDATE_ADDR_LSB per each EE per each invoked channel.
   // To disable feature write 0
   HWIO_OUTI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_13, HAL_EE_GSI_UC, k, 0); 
   
   vir_ev_id = gGsiERID2VirChId[k];
   // Ring Event Doorbell
   GSI_Event_TriggerDoorbell(vir_ev_id);
   
   } // For each k

   return;
}

void GSI_ConfigIRQs(void)
{
   // Configure EE registers per each invoked EE--------------------------------
   // Look at section 5.1.3 EE init

   // Disable the context type IRQs we are NOT interested in, the rest should be enabled by default 
   // We don't configure INTER_EE_N_SRC_GSI_CH_IRQ_MSK and INTER_EE_N_SRC_EV_CH_IRQ_MSK because we are not interested in 'inter' interrupts
   HWIO_OUTFI(IPA_GSI_TOP_EE_n_CNTXT_TYPE_IRQ_MSK, HAL_EE_GSI_UC, INTER_EE_EV_CTRL, 0x0);
   HWIO_OUTFI(IPA_GSI_TOP_EE_n_CNTXT_TYPE_IRQ_MSK, HAL_EE_GSI_UC, INTER_EE_CH_CTRL, 0x0);
   
   // Configure EE_N_CNTXT_SRC_IEOB_IRQ_MSK per each EE to Mask/Unmask ieob interrupt per each active EE per a channel
   // Mask event interrupt register
   HWIO_OUTI(IPA_GSI_TOP_EE_n_CNTXT_SRC_IEOB_IRQ_MSK, HAL_EE_GSI_UC, GSI_IEOB_IRQ_MSK); // Setting for the first 3 event contexts

   // Configure EE_N_CNTXT_SRC_GSI_CH_IRQ_MSK per each EE to Mask/Unmask gsi interrupt per each active EE per a channel 
   // Mask channel control interrupt register
   HWIO_OUTI(IPA_GSI_TOP_EE_n_CNTXT_SRC_GSI_CH_IRQ_MSK, HAL_EE_GSI_UC, 0x0);   // We will be polling channel state change

   // Configure EE_N_CNTXT_SRC_EV_CH_IRQ_MSK per each EE to Mask/Unmask event interrupt per each active EE per a channel.
   // Mask event control interrupt register
   HWIO_OUTI(IPA_GSI_TOP_EE_n_CNTXT_SRC_EV_CH_IRQ_MSK, HAL_EE_GSI_UC, 0x0);    // We will be polling for event context state change

   // Configure EE_N_CNTXT_GLOB_IRQ_EN per each EE to Mask/Unmask global interrupts.
   // EE specific Global - Enable bit register
   HWIO_OUTFI(IPA_GSI_TOP_EE_n_CNTXT_GLOB_IRQ_EN, HAL_EE_GSI_UC, ERROR_INT, 0x1);

   // Configure EE_N_CNTXT_INTSET per each EE to define MSI or IRQ type.
   HWIO_OUTFI(IPA_GSI_TOP_EE_n_CNTXT_INTSET, HAL_EE_GSI_UC, INTYPE, GSI_INT_TYPE_IRQ);

   // Configre GSI_MANAGER_EE_QOS with the maximal channels/events
   //HWIO_OUTFI(IPA_GSI_TOP_GSI_MANAGER_EE_QOS_n, HAL_EE_GSI_UC, MAX_CH_ALLOC, (GSI_MAX_CH-1)); 
   //HWIO_OUTFI(IPA_GSI_TOP_GSI_MANAGER_EE_QOS_n, HAL_EE_GSI_UC, MAX_EV_ALLOC, (GSI_MAX_EV-1));

   return;
}

void GSI_EveryBootConfig(void)
{
   // Disable GSI Break Point Interrupt
   HWIO_OUTFI(IPA_GSI_TOP_EE_n_CNTXT_GSI_IRQ_EN, HAL_EE_GSI_UC, GSI_BREAK_POINT, 0);

   // Clear GSI Error Log. Introduced requirement in 9x65 (GSI 1.2)
   // If this register is not cleared, GSI will not write error values to this register
   HWIO_OUTI(IPA_GSI_TOP_EE_n_ERROR_LOG, HAL_EE_GSI_UC, 0);

   // Clear NVIC GSI Interrupt
   NVIC_ClearIrq(NVIC_DRV_GSI_IRQ);
   
   // Enable NVIC GSI Interrupt
   NVIC_EnableIrq(NVIC_DRV_GSI_IRQ);
}

void  GSI_Init(void)
{
   uint32_t numTries = 0; 
   uint8_t vir_ch_id;

   // Mem Clear Transfer Ring and Event Ring region
   MemClear(IPA_HW_RAM_GSI_RING_ADDR_START, IPA_HW_RAM_GSI_RING_SIZE_BYTES);
   
   // Initialize the Completion Manager
   GSI_CompletionMgr_Init();

   // Each GSI client EE must wait for GSI_STATE to be set to Running before it 
   // can start using it, i.e., configure its channels/events and start data transferring.
   while (  (HWIO_INFI(IPA_GSI_TOP_EE_n_GSI_STATUS, HAL_EE_GSI_UC, ENABLED) != 0x1) && 
            (numTries++ < GSI_INIT_MAX_TRIES) )
   {
      // Busy Spin until GSI core is read for operation or we max out on number of tries
      uCBusySpin(GSI_NUM_BUSYSPIN_NOPS);
   }
   // Check for max tries reached
   assert_ex(numTries < GSI_INIT_MAX_TRIES);

   // Config GSI Interrupts and Interrupt Masks
   GSI_ConfigIRQs();

   // Allocate GSI Event Context
   GSI_SendCntxtCmd(GSI_CNTXT_EVENT, GSI_ETH_ER_ID, GSI_CMD_OPCODE_ALLOCATE, GSI_CH_STATE_ALLOCATED); 
   
   // Configure GSI Event Context
   GSI_EventCntxt_Init();

   // Mark a virtual channel as unused
   for(vir_ch_id =0; vir_ch_id < GSI_NUM_OF_CH; vir_ch_id++) 
   {
      gGsiDb.ChannelMgr[vir_ch_id].vir_ch_id = GSI_INVALID_VIRT_CH;
   }

   return;
}

void GSI_ChannelCntxt_Init(uint8_t vir_ch_id, GSI_DIR dir)
{
   uint8_t k = vir_ch_id;
   GSI_ChannelMgr_t* pChannel = &gGsiDb.ChannelMgr[vir_ch_id];
   uint8_t eventRingID = gGsiVirCh2VirERLUT[vir_ch_id];
   uint32_t baseAddr;

   // Configure EE_n_GSI_CH_k_CNTXT_0 per each EE per each invoked channel. This 
   // register is responsible for allocating a channel with its  EE number, 
   // channel-type (MHI,XHCI) and its element size.
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, ELEMENT_SIZE, GSI_TR_ELEMENT_SIZE_IN_BYTES);
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, ERINDEX, eventRingID);       // Note: Event ring index where the device inserts 
                                                                                             //completion events associated with the channel 
                                                                                             //transfers. Should not be set to 0 (primary 
                                                                                             //event ring is handled by CPU)
   if (GSI_DIR_PRODUCER == dir) // In channel 
   {
      HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, CHTYPE_DIR, GSI_CH_DIR_INBOUND); //Note: Verify correct convention is followed.
   }
   else // Consumer - Out Channel
   {
      HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, CHTYPE_DIR, GSI_CH_DIR_OUTBOUND);
   }
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, HAL_EE_GSI_UC, k, CHTYPE_PROTOCOL, GSI_INTERFACE_GPI);

   // Configure EE_n_GSI_CH_k_CNTXT_1 per each EE per each invoked channel. This 
   // register stores the read-length of this channel.
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_1, HAL_EE_GSI_UC, k, R_LENGTH, GSI_TR_SIZE_IN_BYTES);

   // Configure EE_n_GSI_CH_k_CNTXT_2  and EE_n_GSI_CH_k_CNTXT_3 per each EE per 
   // each invoked channel. These registers store the read base address (LSB and 
   // MSB) of this channel.
   // Only setting LSB
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_3, HAL_EE_GSI_UC, k, R_BASE_ADDR_MSBS, 0);
   baseAddr = (pChannel->transferRing.baseAddress) & (~IPA_WRAPPER_MSK);
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_2, HAL_EE_GSI_UC, k, R_BASE_ADDR_LSBS, baseAddr);

   // Configure  EE_n_GSI_CH_k_QOS per each EE per each invoked channel.
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_QOS, HAL_EE_GSI_UC, k, USE_DB_ENG, GSI_USE_DB_ENG_DIRECT_MODE);
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_QOS, HAL_EE_GSI_UC, k, MAX_PREFETCH, GSI_MAX_PREFETCH_TWO_PF_SEG);
   HWIO_OUTFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_QOS, HAL_EE_GSI_UC, k, WRR_WEIGHT, GSI_WRR_WEIGHT_LO_HI);

   /** MHI or XDCI, not for GPI. MHI: Need only in ul/dl mode. XDCI: Always. */
   // Configure EE_n_GSI_CH_k_SCRATCH_0 per each EE per each invoked channel.
   // Configure EE_n_GSI_CH_k_SCRATCH_1 per each EE per each invoked channel.
   // Configure EE_n_GSI_CH_k_SCRATCH_2 per each EE per each invoked channel.
   // Configure EE_n_GSI_CH_k_SCRATCH_3 per each EE per each invoked channel.

   return;
}

uint8_t GSI_IpaEpToVChID(uint8_t ipa_ep_id)
{
   switch (ipa_ep_id) 
   {

      case GSI_IPA_EP_ETH_CON:
         return GSI_VIR_CHID_ETH_CON;


      case GSI_IPA_EP_ETH_PRO:
         return GSI_VIR_CHID_ETH_PRO;

      default:
         assert_ex(FALSE);
   }

   // Should never reach here
   return GSI_INVALID_VIRT_CH;
}

uint8_t  GSI_Channel_Init(uint8_t ipa_ep_id, uint8_t notif_hdlr, 
                              uint8_t notif_data, GSI_DIR dir)
{
   uint8_t vir_ch_id;

   // Convert ipa_ep_id to Virtual Channel ID.
   vir_ch_id = GSI_IpaEpToVChID(ipa_ep_id);

   // Allocate the Channel Manager
   GSI_ChannelMgr_Alloc(vir_ch_id, notif_hdlr, notif_data);

   // Allocate Channel
   GSI_SendCntxtCmd(GSI_CNTXT_CHANNEL, vir_ch_id, GSI_CMD_OPCODE_ALLOCATE, GSI_CH_STATE_ALLOCATED); 

   // Initalize the Channel Manager
   GSI_ChannelMgr_Init(vir_ch_id);

   // Initalize the Channel Context
   GSI_ChannelCntxt_Init(vir_ch_id, dir);

   return vir_ch_id;
}

void GSI_Channel_Reset(uint8_t vir_ch_id)
{
   //CR QCTDD02231100: In case IPA producer has 64KB or more of credits, GSI channel needs to be reset twice
   if (gGsiVirCh2VirChDir[vir_ch_id] == GSI_DIR_PRODUCER)
   {
      GSI_SendCntxtCmd(GSI_CNTXT_CHANNEL, vir_ch_id, GSI_CMD_OPCODE_RESET, GSI_CH_STATE_ALLOCATED);
   }

   // Reset GSI Channel
   GSI_SendCntxtCmd(GSI_CNTXT_CHANNEL, vir_ch_id, GSI_CMD_OPCODE_RESET, GSI_CH_STATE_ALLOCATED);
}

void GSI_Channel_Start(uint8_t vir_ch_id, GSI_DIR dir)
{

   // Start GSI Channel
   GSI_SendCntxtCmd(GSI_CNTXT_CHANNEL, vir_ch_id, GSI_CMD_OPCODE_START, GSI_CH_STATE_STARTED);

   return;
}   

void GSI_Channel_Deinit(uint8_t vir_ch_id)
{
   // Mark a virtual channel as unused
   gGsiDb.ChannelMgr[vir_ch_id].vir_ch_id = GSI_INVALID_VIRT_CH;
   
   // Deallocate GSI channel context
   GSI_SendCntxtCmd(GSI_CNTXT_CHANNEL, vir_ch_id, GSI_CMD_OPCODE_DEALLOCATE, GSI_CH_STATE_NOT_ALLOCATED);

   return;
}

GSI_RET_CODE_t GSI_Channel_Stop(uint8_t vir_ch_id)
{
   // 'Stop in Progress' case is not handled differently.
   // Assumption is channel would stop before timeout occurs.
   return (GSI_RET_CODE_t)GSI_SendCntxtCmd(GSI_CNTXT_CHANNEL, vir_ch_id, GSI_CMD_OPCODE_STOP, GSI_CH_STATE_STOPPED);
}

uint32_t GSI_ChannelGetNumAvailableDescriptors(uint8_t vir_ch_id)
{
   GSI_ChannelMgr_t* pChannel = &gGsiDb.ChannelMgr[vir_ch_id];

   // If WI == PI then ring is empty

   if (ring_getWi(&pChannel->transferRing) >= ring_getPi(&pChannel->transferRing))
   {
      //in order to avoid double meaning for case wp==rp the max number of elements in fifo is limited to fifo size minus one
      return ((ring_getRingSize(&pChannel->transferRing) - 1) - ring_getWi(&pChannel->transferRing) 
                                                             + ring_getPi(&pChannel->transferRing));
   }
   else // pChannel->transferRing.getPi() > pChannel->transferRing.getWi()
   {
      // in case PI = WI + 1 fifo is full
      return (ring_getPi(&pChannel->transferRing) - ring_getWi(&pChannel->transferRing) - 1);
   }  
}

uint32_t GSI_ChannelGetNumPendingDescriptors(uint8_t vir_ch_id)
{
   GSI_ChannelMgr_t* pChannel = &gGsiDb.ChannelMgr[vir_ch_id];
   uint32_t readIndex =  ring_getRi(&pChannel->transferRing);

   //in case RI == PI there are no pending descriptors
   if(readIndex >= ring_getPi(&pChannel->transferRing))
   {
      return (readIndex - ring_getPi(&pChannel->transferRing));
   }
   else //pChannel->transferRing.getPi() > readIndex
   {
      return (ring_getRingSize(&pChannel->transferRing) - ring_getPi(&pChannel->transferRing) + readIndex);
   }
}

void GSI_ChannelQueueTransfer(   uint8_t vir_ch_id,
                                 uint16_t bufferSize,
                                 uint64_t bufferAddress,
                                 GSI_DescFlag_t  flags)
{
   GSI_ChannelMgr_t* pChannel =  &gGsiDb.ChannelMgr[vir_ch_id];

   GpiTransferRingElement_t* pRingElem = (GpiTransferRingElement_t*)ring_getWp(&pChannel->transferRing);
   GpiTransferRingElement_t  ringElem ;

   //we assume user know what he does (and don't queue descriptors while there is no room in pipe)
   ringElem.ptr = bufferAddress;
   ringElem.len= bufferSize;

 
   //Zero out flags and type
   ringElem.word_C.word = 0;

   ringElem.type = 0;

   
   // Need to set BEI to 1 to have Int Mod kick in
   ringElem.word_C.bits.bei = 1;

   // If IMM bit is set, ensure that it is set in TRE
   if ((flags & GSI_DESC_FLAG_IMM_CMD) == GSI_DESC_FLAG_IMM_CMD) 
   {
     ringElem.type = GPI_RING_ELEMENT_IMM_CMD;
   }
   else
   {
     ringElem.type = GPI_RING_ELEMENT_TRANSFER;
   }

   // Logic to ask for IEOT -> consumer ask every n RE. For producer, ask every RE
   if (gGsiVirCh2VirChDir[vir_ch_id] == GSI_DIR_PRODUCER) 
   {
      ringElem.word_C.bits.ieot = 1;
      // To detect the case were an overflow happens
      ringElem.word_C.bits.ieob = 1;
   }
   else  //vir_ch_id is a GSI_DIR_CONSUMER
   {
      pChannel->counter++;
      // check if we need to ask for IEOT
      // Checking for a condition where counter would increment past GSI_NUM_RE_PER_EV_REQ to be safe
      if (pChannel->counter >= GSI_NUM_RE_PER_EV_REQ) 
      {
         ringElem.word_C.bits.ieot = 1;
         pChannel->counter = 0; // reset IEOT counter
      }

      // If EOT not set in flags, set chain bit, else ensure chain is 0
      if ((flags & GSI_DESC_FLAG_EOT) != GSI_DESC_FLAG_EOT) 
      {
         ringElem.word_C.bits.chain = 1;
         ringElem.word_C.bits.ieob = 1;         
      }
   }

   if(bufferSize == 0)//no support for ZLT
   {
      assert_ex(0);
   }

   MemWcopy((uint32_t*)&ringElem,(uint32_t*)pRingElem,sizeof(GpiTransferRingElement_t));
   
   //Advance write index
   ring_advanceWi(&pChannel->transferRing,1);

}

GSI_Desc_t* GSI_ChannelGetNextCompletionInfo(uint8_t vir_ch_id)
{
   GSI_ChannelMgr_t* pChannel = &gGsiDb.ChannelMgr[vir_ch_id];
   GpiTransferRingElement_t* pRingElem = (GpiTransferRingElement_t*)ring_getPp(&pChannel->transferRing);
   GpiTransferRingElement_t  RingElem;

   
   MemWcopy((uint32_t*)pRingElem,(uint32_t*)&RingElem,sizeof(GpiTransferRingElement_t));
   
   pChannel->desc.ptr = (uint32_t)RingElem.ptr;
   pChannel->desc.size = RingElem.len;
   pChannel->desc.flags = GSI_DESC_FLAG_NONE;

   // If chain bit not set, set eot bit
   if (RingElem.word_C.bits.chain == 0)
   {
      pChannel->desc.flags |= GSI_DESC_FLAG_EOT;
   }
   // If imm cmd was set, set imm cmd
   if (RingElem.type == GPI_RING_ELEMENT_IMM_CMD)
   {  
      pChannel->desc.flags |= GSI_DESC_FLAG_IMM_CMD;
   }

   ring_advancePi(&pChannel->transferRing,1);

   return &(pChannel->desc);
}

void GSI_Int_Hdlr(void) //__irq
{
   notif_t newNotif = {IMPLICIT_CLNT, GSI_INT_NOTIF, 0, 0};
   uint32_t evIntBitMap;
   uint32_t evRingToServe;
   uint32_t gsi_break_point_msk = HWIO_FVAL(IPA_GSI_TOP_EE_n_CNTXT_GSI_IRQ_STTS, GSI_BREAK_POINT, 0x1);

   // Check if non-event interrupt triggered IRQ (Error Interrupt)
   if (HWIO_INFI(IPA_GSI_TOP_EE_n_CNTXT_TYPE_IRQ, HAL_EE_GSI_UC, GLOB_EE) == 0x1 || 
       (HWIO_INFI(IPA_GSI_TOP_EE_n_CNTXT_TYPE_IRQ, HAL_EE_GSI_UC, GENERAL) == 0x1))
   {
      //Global or General Interrupt was raised
      //Check if error interrupt is present (Global or otherwise)
      if (HWIO_INFI(IPA_GSI_TOP_EE_n_CNTXT_GLOB_IRQ_STTS, HAL_EE_GSI_UC, ERROR_INT) == 0x1 ||
          //Ignore the GSI_BREAK_POINT IRQ by masking it out
          ((~gsi_break_point_msk)& HWIO_INI(IPA_GSI_TOP_EE_n_CNTXT_GSI_IRQ_STTS, HAL_EE_GSI_UC)) != 0) 
      {
        //uC will assert for the following GSI ERRORS:
        //GSI_TOP_EE_n_CNTXT_GLOB_IRQ_STTS.ERROR_INT
        //GSI_TOP_EE_n_CNTXT_GSI_IRQ_STTS.GSI_MCS_STACK_OVRFLOW
        //GSI_TOP_EE_n_CNTXT_GSI_IRQ_STTS.GSI_CMD_FIFO_OVRFLOW
        //GSI_TOP_EE_n_CNTXT_GSI_IRQ_STTS.GSI_BUS_ERROR
//#warning "implement assert_ex"     
         assert_ex(FALSE);
      }

   }

   // Read bit map of Event interrupts
   evIntBitMap = HWIO_INI(IPA_GSI_TOP_EE_n_CNTXT_SRC_IEOB_IRQ, HAL_EE_GSI_UC);

   // Identify the Event ring to service
   // Mask to ensure only the event rings we care about are captured
   evIntBitMap = evIntBitMap & GSI_IEOB_IRQ_MSK;

   // Ensure there are interrupts to serve
   if (evIntBitMap) {
      evRingToServe = SERVICES_RoundRobinArbiter(evIntBitMap, gGsiDb.nextERToServe);

      // Posts GSI_INT_NOTIF with event ring index
      newNotif.id = (uint8_t)((evRingToServe)); //Pass the ER ID in the notification

      NOTIF_Push(newNotif, FALSE);

      gGsiDb.nextERToServe = evRingToServe + 1 ;

      //clear ER interrupt bit 
      HWIO_OUTI(IPA_GSI_TOP_EE_n_CNTXT_SRC_IEOB_IRQ_CLR, HAL_EE_GSI_UC, 1 << evRingToServe);
      // Clear GSI Interrupt
      HWIO_OUTFI(IPA_IRQ_CLR_EE_n, HAL_EE_UC, GSI_EE_IRQ_CLR, 1);
   }
}


//multiple consumers or producers on a single event ring will not work
//with the current implementation of this API. Only a single protocol's Pro 
//and Con can be on a single event ring
void GSI_HandleInterruptNotification(notif_t *curNotif)
{
   notif_t newNotif = {IMPLICIT_CLNT, GSI_COMP_NOTIF, 0, 0};
   // curNotif.id holds the ER id to serve
   uint8_t vir_er_id = curNotif->id;
   GSI_CompletionsMgr_t* pCompMgr = &gGsiDb.CompletionsMgr[vir_er_id];
   GpiEventRingElement_t* pERElem;
   GpiEventRingElement_t ERElem; 
   uint32_t ri_lsb;
   uint8_t sendNotif2ConTR = FALSE;
   uint8_t consumerChId = 0;
   uint8_t sendNotif2ProTR = FALSE;
   uint8_t producerChId = 0;
   GpiTransferRingElement_t* pTRElem;
   uint32_t baseAddr;
   uint32_t transRingindex;
   uint8_t chain = 0;
   // Grab read ptr from event context and convert to read index
   baseAddr = pCompMgr->EventRing.baseAddress & (~IPA_WRAPPER_MSK);
   ri_lsb = (HWIO_INFI2(IPA_GSI_TOP_EE_n_EV_CH_k_CNTXT_4, HAL_EE_GSI_UC, vir_er_id, READ_PTR_LSB) - baseAddr) / GSI_ER_ELEMENT_SIZE_IN_BYTES;
   ring_setRi(&pCompMgr->EventRing,ri_lsb); 


   while(ring_getPi(&pCompMgr->EventRing) != ring_getRi(&pCompMgr->EventRing)) 
   {
      // Parse events - compute index to where information has to be updated.
      pERElem = (GpiEventRingElement_t*)ring_getPp(&pCompMgr->EventRing);

      MemWcopy((uint32_t*)pERElem,(uint32_t*)&ERElem,sizeof(GpiEventRingElement_t));

      // Inspect the completion code
      switch (ERElem.dword_8.bits.code)
      {
         /* Acceptable completion codes */
         case GPI_COMPLETION_CODE_SUCCESS:
         case GPI_COMPLETION_CODE_EOT:
            break;

         case GPI_COMPLETION_CODE_EOB:
         case GPI_COMPLETION_CODE_OVERFLOW:
            chain = 1;
            break;

         /* Any other completion code is a cause to assert */
         default:
            assert_ex(FALSE);
            break;
      }

      // Flag who should receive completion notif
      // This code will not work accurately if 2 consumers share the same ER. 
      // Only one (the last to be processed by the logic below) will get the IPA IF notification
      if(gGsiVirCh2VirChDir[ERElem.chid] == GSI_DIR_CONSUMER)
      {
         sendNotif2ConTR = TRUE;
         consumerChId = ERElem.chid;
      }
      else      	//== GSI_DIR_PRODUCER
      {
        // This code will not work accurately if 2 producers share the same ER. 
        // Only one (the last to be processed by the logic below) will get the IPA IF notification
         sendNotif2ProTR = TRUE;
         producerChId = ERElem.chid;
         // Update length
         pTRElem = (GpiTransferRingElement_t*)(((uint32)ERElem.ptr) | (IPA_WRAPPER_MSK));
       
         //memcpy(&pTRElem->len,((uint8_t)&TRElem+sizeof(uint64_t)),sizeof(GpiTransferRingElement_t)-sizeof(uint64_t));
         (*(uint64_t*)(((uint8_t*)&TRElem+sizeof(uint64_t)))) = 
                         *(uint64_t*)((uint8_t*)pTRElem+sizeof(uint64_t));

         TRElem.word_C.bits.chain = chain;
         TRElem.len = ERElem.dword_8.bits.len;  

         *(uint64_t*)((uint8_t*)pTRElem+sizeof(uint64_t)) = 
         	         	          *(uint64_t*)((uint8_t*)&TRElem+sizeof(uint64_t));
         
         //MemWcopy(((uint8_t*)&TRElem+sizeof(uint64_t)),((uint8_t*)&pTRElem+sizeof(uint64_t)),sizeof(GpiTransferRingElement_t)-sizeof(uint64_t));

      }

      // Update Read Index of the TR from the event we just processed 
      // Convert ptr to index
      transRingindex = (((uint32)ERElem.ptr) - (gGsiDb.ChannelMgr[ERElem.chid].transferRing.baseAddress & (~IPA_WRAPPER_MSK)))/GSI_TR_ELEMENT_SIZE_IN_BYTES;
      // Update the Channel Mgr read index for the event we just processed
      ring_setRi(&gGsiDb.ChannelMgr[ERElem.chid].transferRing,
            (transRingindex + 1) % ring_getRingSize(&gGsiDb.ChannelMgr[ERElem.chid].transferRing));

      // Update pi
      ring_advancePi(&pCompMgr->EventRing,1);

      // Trigger Event DB
      ring_advanceWi(&pCompMgr->EventRing,1);
      GSI_Event_TriggerDoorbell(vir_er_id);
   }// end while

   // For each transfer ring that has completions, post IPA_IF_COMP_NOTIF with channel handle
   if (TRUE == sendNotif2ConTR)  // Consumer TR
   {
      // Store vir channel id as id field in current notif
      newNotif.id = consumerChId;
      NOTIF_Push(newNotif, TRUE); 
   }

   if (TRUE == sendNotif2ProTR)  // Producer TR
   {
      // Store vir channel id as id field in current notif
      newNotif.id = producerChId;
      NOTIF_Push(newNotif, TRUE); 
   }
}

void GSI_ProcessCompletionNotification(notif_t *curNotif)
{
   /* 
     The channel number on which the interrup happened is present in the id of the
     notification
    
     From the channel number on which the interrupt happened, get the index into
     gChanneDb. From this, find the protocol and the protocol data.
     Update the "context" in the notification with protocol.
     Update the "id" in the notification with the protocol data.
   */

   //Change the notif params so that the target is updated with the client that has to receive this
   curNotif->client = (notifClient)gGsiDb.ChannelMgr[curNotif->id].notif_hdlr;
   curNotif->id = gGsiDb.ChannelMgr[curNotif->id].notif_data;
}

void GSI_LogFifoState(uint8_t vir_ch_id, IpaHwGsiStats_t* phwDebug)
{
   uint32_t numDescAvail = GSI_ChannelGetNumAvailableDescriptors(vir_ch_id);
   uint32_t currentUsage = GSI_NUM_OF_TR_ELEMENTS - numDescAvail - 1;

   phwDebug->gsiUtilCount++;

   if (0 == numDescAvail)
   {
      phwDebug->gsiFifoFull++;
   }
   else if (GSI_NUM_OF_TR_ELEMENTS == (numDescAvail+1) )
   {
      phwDebug->gsiFifoEmpty++;
   }
   else if (currentUsage > (( GSI_NUM_OF_TR_ELEMENTS * 3) / 4))
   {
      phwDebug->gsiFifoUsageHigh++;
   }
   else if (currentUsage < (GSI_NUM_OF_TR_ELEMENTS / 4))
   {
      phwDebug->gsiFifoUsageLow++;
   }
}
GSI_CH_STATE_t GSI_GetChState(uint8_t vir_ch_id)
{ 
  return (GSI_CH_STATE_t)(HWIO_INFI2(IPA_GSI_TOP_EE_n_GSI_CH_k_CNTXT_0, HAL_EE_GSI_UC, vir_ch_id, CHSTATE));
}

