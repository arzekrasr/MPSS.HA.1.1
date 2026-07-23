
#include "ipa_hwp_unit_test.h"
#include "global_defs.h"
#include "cpu_comm.h"
#include "notif_mgr.h"
#include "doorbell.h"
#include "qmb.h"
#ifdef FEATURE_UT
uint32_t read_val=0,timer=220;
IpaHwp_UnitTestParams_t memCopyCmdParams;

/**
 * @brief   global database for module. 
*/
#define DOORBELL_STATS_ARRAY_SIZE                              3

uint8_t gsi_prod_pipe_handle;
uint8_t gsi_cons_pipe_handle;
uint8_t temp_stop_in_progress= 0;

/*
  Register Write Immediate command structure.
*/
typedef struct 
{
  uint32 reserved_sw        : 11;
  uint32 offset_high        :4;
  uint32 reserved_0         :1;
  uint32 offset              : 16;
  
  uint32 value               : 32;//reg[0]:32:63
  
  uint32 mask                : 32;//reg[1]:0:31
  
  uint32 reserved_1           :2;
  uint32 reserved_2           : 30;
} ipa_hwp_ut_imm_cmd_reg_write_type;

#define IPA_REG_BASE  (IPA_IPA_WRAPPER_BASE      + 0x00040000)
#define IPA_UT_ENDP_INIT_HDR_METADATA_07_OFFST (HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(7)-IPA_REG_BASE) //
#define IPA_UT_ENDP_INIT_HDR_METADATA_08_OFFST (HWIO_IPA_ENDP_INIT_HDR_METADATA_n_ADDR(8)-IPA_REG_BASE) //

#define IPA_UC_UT_IRAM_START_PHYS (HWIO_IPA_UC_IRAM_START_ADDR & (~IPA_WRAPPER_MSK))
#define IPA_UT_IMM_CMD_REG_WRITE_OPCODE        12

ipa_hwp_ut_imm_cmd_reg_write_type ic_cmd_local;

#define   IPA_EP_WDI_PRO              22
#define   IPA_EP_WDI_CON              9

#define DMA_MODE              0x3
uint32_t qmb_value;
uint32_t qmb_value_2[256];

uint8_t stage=0;
static struct 
{
   uint32_t nextMailboxToServe[MBOX_MAX_GROUPS];
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   uint32_t Mbox0DoorbellTime[DOORBELL_STATS_ARRAY_SIZE];   
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
}ut_gDoorbellDb = {{0}};

void ut_DOORBELL_DisableInt(uint8_t mboxGroup, uint32_t mailboxToDisable)
{
   uint32_t val;

   val = HWIO_INI(IPA_UC_MBOX_INT_EN_n, mboxGroup);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, mboxGroup, (val & ~(1 << mailboxToDisable)));

}

void ut_DOORBELL_EnableInt(uint8_t mboxGroup, uint32_t mailboxToEnable, uint8_t clrDb)
{
   uint32_t val;

   if (TRUE == clrDb)
   {
     //clear doorbell bit 
     HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, mboxGroup, 1 << mailboxToEnable);
   }

   //Enable Interrupt
   val = HWIO_INI(IPA_UC_MBOX_INT_EN_n, mboxGroup);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, mboxGroup, (val | (1 << mailboxToEnable)));
}

void ipa_hwp_handle_timer_expiry()
{
  IpaHwCpuCmdCompletedResponseData_t response={{0}};

  if (memCopyCmdParams.testcase_n >= TIMER_TEST_0 && 
  	   memCopyCmdParams.testcase_n <= TIMER_TEST_6 )
  {
    response.params.status = IPA_HW_ERROR_NONE;
    response.params.originalCmdOp = IPA_CPU_2_HW_CMD_UNIT_TEST;
  
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_TIMER_COMPLETED, response.raw32b, FALSE);
 	}
}
uint32_t ipa_hwp_run_db_test_1()
{
//27B7 2000
//  read_val = HWIO_IPA_UC_MAILBOX_m_n_INI2(0,5);//read from DB:
  
  read_val = DOORBELL_GetValue(0,5);//read from DB:
 // HWIO_IPA_UC_MAILBOX_m_n_OUTI2(0,6,read_val);  
  DOORBELL_SetValue(0,6,read_val);
  //WRITE that value read from DB to DB+1 location
  return 1;
}

uint32_t ipa_hwp_run_db_test_2()
{

  //  read_val = HWIO_IPA_UC_MAILBOX_m_n_INI2(0,24);//read from DB:


  read_val = DOORBELL_GetValue(1,8);//read from DB:
  //HWIO_IPA_UC_MAILBOX_m_n_OUTI2(0,25,read_val);
  
  DOORBELL_SetValue(1,9,read_val);
  //WRITE that value read from DB to DB+1 location
  return 1;
}

uint32_t ipa_hwp_run_db_test_3()
{

  //  read_val = HWIO_IPA_UC_MAILBOX_m_n_INI2(1,0);//read from DB:

  read_val = DOORBELL_GetValue(2, 0);//read from DB:

  //HWIO_IPA_UC_MAILBOX_m_n_OUTI2(1,1,read_val);
  
  DOORBELL_SetValue(2,1,read_val);
  //WRITE that value read from DB to DB+1 location
    return 1;

}

uint32_t ipa_hwp_run_db_test_4()
{

//  HWIO_IPA_UC_MAILBOX_m_n_INI2(1,24);

  read_val = DOORBELL_GetValue(3,8);//read from DB:

  //HWIO_IPA_UC_MAILBOX_m_n_OUTI2(1, 25,read_val);
  
  DOORBELL_SetValue(3,9,read_val);
  //WRITE that value read from DB to DB+1 location
  return 1;
}
uint32_t ipa_hwp_run_qmb_test_1()
{
  return 1;

}
void ipa_hwp_teardown_pipes()
{

 if( GSI_RET_CODE_FAILURE == GSI_Channel_Stop(gsi_cons_pipe_handle))
 	{
    assert_ex(0);
 	}
//alloc
//start

//stop
//reset
//dealloc

 switch (GSI_GetChState(gsi_cons_pipe_handle))
 {
   case GSI_CH_STATE_STOPPED:
      GSI_Channel_Reset(gsi_cons_pipe_handle);
      
 
     // Fall through case
   case GSI_CH_STATE_ALLOCATED:
      GSI_Channel_Deinit(gsi_cons_pipe_handle);
      break;

 
   default:
     assert_ex(FALSE);
 }


 //GSI_Channel_Deinit(gsi_cons_pipe_handle);
 
 if (GSI_GetChState(gsi_prod_pipe_handle) == GSI_CH_STATE_STARTED)
 	{
    
    if( GSI_RET_CODE_FAILURE == GSI_Channel_Stop(gsi_prod_pipe_handle))
     {
       assert_ex(0);
     }
 	}
 switch (GSI_GetChState(gsi_prod_pipe_handle))
 {
   case GSI_CH_STATE_STOPPED:
      GSI_Channel_Reset(gsi_prod_pipe_handle);
 
     // Fall through case
   case GSI_CH_STATE_ALLOCATED:
      GSI_Channel_Deinit(gsi_prod_pipe_handle);
      break;
 
   default:
     assert_ex(FALSE);
 } 
}

void  ut_rx_handle_gsi_int(uint8_t id)
{

  uint32_t                           ipa_comp_cfg = 0;
  IpaHwCpuCmdCompletedResponseData_t response={{0}};
  
  response.params.status        = IPA_HW_ERROR_NONE;
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_UNIT_TEST;

  ipa_comp_cfg = HWIO_IN(IPA_COMP_CFG);
  ipa_comp_cfg = ipa_comp_cfg & ~(0x2000);
  HWIO_OUT(IPA_COMP_CFG,ipa_comp_cfg);

  if(memCopyCmdParams.testcase_n == IC_VERIFY_TEST_1) 
  {

    ipa_hwp_teardown_pipes();
    
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_IC_VERIFY_COMPLETED, response.raw32b, FALSE);

  }

  return;
}
void  ut_tx_handle_gsi_int(uint8_t id)
{
  IpaHwCpuCmdCompletedResponseData_t response={{0}};
  
  response.params.status = IPA_HW_ERROR_NONE;
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_UNIT_TEST;
  CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_GSI_DATA_PATH_COMPLETED, response.raw32b, FALSE);

  ipa_hwp_teardown_pipes();

}
void ipa_hwp_setup_cons_pipe()
{
  // 9 has chid 0 consumer 
   gsi_cons_pipe_handle = GSI_Channel_Init(IPA_EP_WDI_CON, 
                                             (uint8_t)UT_RX_SM,
                                             0, 
                                         (GSI_DIR_CONSUMER));
   HWIO_OUTFI(IPA_ENDP_INIT_MODE_n, IPA_EP_WDI_CON,
                 MODE,DMA_MODE);
   HWIO_OUTFI(IPA_ENDP_INIT_MODE_n, IPA_EP_WDI_CON,
                 DEST_PIPE_INDEX,IPA_EP_WDI_PRO);
   
   HWIO_OUTFI(IPA_ENDP_INIT_CTRL_n, IPA_EP_WDI_CON, ENDP_DELAY, 0);
   
   GSI_Channel_Start(gsi_cons_pipe_handle, GSI_DIR_CONSUMER);   
} 



void ipa_hwp_setup_pipes()
{
  //22 has chid 1
  gsi_prod_pipe_handle = GSI_Channel_Init(IPA_EP_WDI_PRO, 
                                             (uint8_t)UT_TX_SM,
                                             0, 
                                             (GSI_DIR_PRODUCER));
// 6 has chid 0 consumer 
   gsi_cons_pipe_handle = GSI_Channel_Init(IPA_EP_WDI_CON, 
                                             (uint8_t)UT_RX_SM,
                                             0, 
                                         (GSI_DIR_CONSUMER));
   HWIO_OUTFI(IPA_ENDP_INIT_MODE_n, IPA_EP_WDI_CON,
                 MODE,DMA_MODE);
   HWIO_OUTFI(IPA_ENDP_INIT_MODE_n, IPA_EP_WDI_CON,
                 DEST_PIPE_INDEX,IPA_EP_WDI_PRO);
   
   HWIO_OUTFI(IPA_ENDP_INIT_CTRL_n, IPA_EP_WDI_PRO, ENDP_SUSPEND, 0);
   
   HWIO_OUTFI(IPA_ENDP_INIT_CTRL_n, IPA_EP_WDI_CON, ENDP_DELAY, 0);
   
   GSI_Channel_Start(gsi_cons_pipe_handle, GSI_DIR_CONSUMER);   

   

}



void ipa_hwp_run_gsi_test_1()
{ 
  GSI_Channel_Start(gsi_prod_pipe_handle, GSI_DIR_PRODUCER);

   //place an empty buffer to Tx GSI pipe
  GSI_ChannelQueueTransfer(gsi_prod_pipe_handle, // 1
                              256,
                              (uint64_t)memCopyCmdParams.params.gsi_params_def.tx_buffer,
                              (uint8_t)GSI_DESC_FLAG_NONE);

  GSI_Channel_TriggerDoorbell(gsi_prod_pipe_handle);

  GSI_Channel_Start(gsi_cons_pipe_handle, GSI_DIR_CONSUMER);

  //send a pkt to Rx fifo
  GSI_ChannelQueueTransfer(gsi_cons_pipe_handle,
                             100,
                             (uint64_t)memCopyCmdParams.params.gsi_params_def.rx_buffer,
                             (uint8_t)GSI_DESC_FLAG_EOT);
  
  GSI_Channel_TriggerDoorbell(gsi_cons_pipe_handle);
}
void ipa_hwp_run_gsi_test_2()
{
  ipa_hwp_ut_imm_cmd_reg_write_type      *ic_cmd=NULL;
  uint32_t                               offset=0;
  
  GSI_CH_STATE_t                         ch_state;
  IpaHwCpuCmdCompletedResponseData_t     response={{0}};

  response.params.status = IPA_HW_ERROR_NONE;
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_UNIT_TEST;

  GSI_Channel_Start(gsi_cons_pipe_handle, GSI_DIR_CONSUMER); 
 
  //send a pkt to Rx fifo
  ic_cmd = IPA_RAM_UC_MEM_ADDR_FIRST ;
  offset = (uint32_t)(IPA_UT_ENDP_INIT_HDR_METADATA_07_OFFST);
  offset  = offset<<16;
  out_dword(ic_cmd,offset);
  ic_cmd->value = 0xdeadbeef;
  ic_cmd->mask = 0xFFFFFFFF;

  #if 0 //Immed cmd via HW DESCRIPTOR RAM addr
    GSI_ChannelQueueTransfer(gsi_cons_pipe_handle,
                             (uint16_t)IPA_UT_IMM_CMD_REG_WRITE_OPCODE,
                             ((uint32_t)(ic_cmd) & (~IPA_WRAPPER_MSK)),
                             (uint8_t)GSI_DESC_FLAG_IMM_CMD);
  
    GSI_Channel_TriggerDoorbell(gsi_cons_pipe_handle);
  #endif 

  HWIO_OUTFI(IPA_ENDP_INIT_CTRL_n, IPA_EP_WDI_CON, ENDP_DELAY, 1);

  GSI_ChannelQueueTransfer(gsi_cons_pipe_handle,
                             (uint16_t)IPA_UT_IMM_CMD_REG_WRITE_OPCODE,
                             ((uint32_t)(ic_cmd) & (~IPA_WRAPPER_MSK)),
                             (uint8_t)GSI_DESC_FLAG_IMM_CMD | GSI_DESC_FLAG_EOT);
  
  GSI_Channel_TriggerDoorbell(gsi_cons_pipe_handle);

  uCBusySpin(5000);
  
  GSI_Channel_Stop(gsi_cons_pipe_handle);

  ch_state = GSI_GetChState(gsi_cons_pipe_handle);

  if(ch_state == GSI_CH_STATE_STOP_IN_PROC)
  {
    temp_stop_in_progress = 1;
    HWIO_OUTFI(IPA_ENDP_INIT_CTRL_n, IPA_EP_WDI_CON, ENDP_DELAY, 0);

    if( GSI_RET_CODE_FAILURE == GSI_Channel_Stop(gsi_cons_pipe_handle) )
    {
      temp_stop_in_progress =2;
      GSI_Channel_Stop(gsi_cons_pipe_handle);      
    }

    switch (GSI_GetChState(gsi_cons_pipe_handle))
    {
      case GSI_CH_STATE_STOPPED:
           GSI_Channel_Reset(gsi_cons_pipe_handle);
          
       // Fall through case
      case GSI_CH_STATE_ALLOCATED:
          GSI_Channel_Deinit(gsi_cons_pipe_handle);
          break;

         case GSI_CH_STATE_NOT_ALLOCATED:
          	break;

      default:
         assert_ex(FALSE);
     }
     assert_ex(GSI_GetChState(gsi_cons_pipe_handle) == GSI_CH_STATE_NOT_ALLOCATED);    	
    
   }
   else
   {
     assert_ex(0);
   }
   
   CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_GSI_STOP_IN_PROG_COMPLETED, 
   	                        response.raw32b, FALSE);
}
void ipa_hwp_run_gsi_test_3()
{
  uint8_t i;
  IpaHwCpuCmdCompletedResponseData_t     response={{0}};

  response.params.status = IPA_HW_ERROR_NONE;
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_UNIT_TEST;

  GSI_Channel_Start(gsi_prod_pipe_handle, GSI_DIR_PRODUCER);
  
   //place an empty buffer to Tx GSI pipe.
  for(i= 0; i< 15;i++)
  {
    GSI_ChannelQueueTransfer(gsi_prod_pipe_handle, // 1
                             256,
                             (uint64_t)memCopyCmdParams.params.gsi_params_def.tx_buffer,
                             (uint8_t)GSI_DESC_FLAG_NONE);
  }
  GSI_Channel_TriggerDoorbell(gsi_prod_pipe_handle);

  GSI_Channel_Start(gsi_cons_pipe_handle, GSI_DIR_CONSUMER);
  
  for(i= 0; i< 15;i++)
  {
    //send a pkt to Rx fifo
    GSI_ChannelQueueTransfer(gsi_cons_pipe_handle,
                               100,
                               (uint64_t)memCopyCmdParams.params.gsi_params_def.rx_buffer,
                               (uint8_t)GSI_DESC_FLAG_EOT);
  } 
  GSI_Channel_TriggerDoorbell(gsi_cons_pipe_handle);
   
  GSI_Channel_Stop(gsi_prod_pipe_handle);

  if(GSI_GetChState(gsi_prod_pipe_handle) == GSI_CH_STATE_STOP_IN_PROC)
  {
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_GSI_STOP_IN_PROG_COMPLETED, 
                            response.raw32b, FALSE);
   }
   else
   {
     assert_ex(0);
   }
}
void ipa_hwp_run_ic_test_1()
{
//  IpaHwCpuCmdCompletedResponseData_t response={{0}};
  uint64_t inline_cmd_value_offset_low = 0;
  uint16_t opcode_offset_high=0;
  uint32_t offset=0;
  uint32_t ipa_comp_cfg;
  ipa_hwp_ut_imm_cmd_reg_write_type      *ic_cmd=NULL;

  volatile uint32_t icaddr; 

  
  /* Update maximal allocated channels/events */
  // Configre GSI_MANAGER_EE_QOS with the maximal channels/events
//  HWIO_OUTFI(IPA_GSI_TOP_GSI_MANAGER_EE_QOS_n, HAL_EE_GSI_UC, MAX_CH_ALLOC, 0x10); 
  //HWIO_OUTFI(IPA_GSI_TOP_GSI_MANAGER_EE_QOS_n, HAL_EE_GSI_UC, MAX_EV_ALLOC, 0xB);
  
  GSI_Channel_Start(gsi_cons_pipe_handle, GSI_DIR_CONSUMER);


 // ic_cmd.reserved = 0;
  //ic_cmd.skip_pipeline_clear = 0;
  ic_cmd = IPA_RAM_UC_MEM_ADDR_FIRST ;
  offset = (uint32_t)(IPA_UT_ENDP_INIT_HDR_METADATA_07_OFFST);
  offset  = offset<<16;
  out_dword(ic_cmd,offset);
  ic_cmd->value = 0xdeadbeef;
  ic_cmd->mask = 0xFFFFFFFF;

  //send a pkt to Rx fifo
  //Inline Immed cmd
  // value = 0x0001 0000 : this is embedded in 0:31 (32 bit)
  // offset  = 0x0303  = 0x0c0c %4 byte words = 0x0303 
  // msb offset - 0x03 - this goes in to 15:8 bits of TRE  length  field.
  // lsb offset - 0x03 - this goes in to 39:32 bits of TRE ptr field
  // opcode = 140 = 0x8C is packed in 0:8 bits of TRE length field. 
  
  inline_cmd_value_offset_low = 0x0300010000;
  opcode_offset_high = 0x038C;
  GSI_ChannelQueueTransfer(gsi_cons_pipe_handle,
                              (uint16_t)opcode_offset_high,
                              inline_cmd_value_offset_low,
                              (uint8_t)GSI_DESC_FLAG_IMM_CMD|GSI_DESC_FLAG_EOT);
  
  GSI_Channel_TriggerDoorbell(gsi_cons_pipe_handle);

  //send a pkt to Rx fifo
  //Immed cmd via HW DESCRIPTOR RAM addr
  GSI_ChannelQueueTransfer(gsi_cons_pipe_handle,
                              (uint16_t)IPA_UT_IMM_CMD_REG_WRITE_OPCODE,
                              ((uint32_t)(ic_cmd) & (~IPA_WRAPPER_MSK)),
                              (uint8_t)GSI_DESC_FLAG_IMM_CMD|GSI_DESC_FLAG_EOT);
  
  GSI_Channel_TriggerDoorbell(gsi_cons_pipe_handle);


  ic_cmd = &ic_cmd_local ;
  icaddr  = (uint32_t) ic_cmd;
  offset = (uint32_t)(IPA_UT_ENDP_INIT_HDR_METADATA_08_OFFST);
  offset  = offset<<16;
  out_dword(ic_cmd,offset);
  ic_cmd->value = 0xfadefade;
  ic_cmd->mask = 0xFFFFFFFF;

  ipa_comp_cfg = HWIO_IN(IPA_COMP_CFG);
  	ipa_comp_cfg = ipa_comp_cfg | 0x2000;
  	HWIO_OUT(IPA_COMP_CFG,ipa_comp_cfg);
  	
  //Immed cmd via local DRAM after disabling the loopback protection
  GSI_ChannelQueueTransfer(gsi_cons_pipe_handle,
                              (uint16_t)IPA_UT_IMM_CMD_REG_WRITE_OPCODE,
                              (icaddr + IPA_UC_UT_IRAM_START_PHYS),
                              (uint8_t)GSI_DESC_FLAG_IMM_CMD|GSI_DESC_FLAG_EOT);
  
  GSI_Channel_TriggerDoorbell(gsi_cons_pipe_handle);

  

}
void ipa_hwp_handle_qmb_op(uint8_t id)
{
  IpaHwCpuCmdCompletedResponseData_t response={{0}};
  response.params.status = IPA_HW_ERROR_NONE;
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_UNIT_TEST;
  uint32_t location_2 ;
  uint8_t length,i;
  if(id == 1)
  { 
    /*QMB_ASYNC_READ operation. Write the value read in to mailbox where A7UT would be polling on*/
    HWIO_IPA_UC_MAILBOX_m_n_OUTI2(0,7,qmb_value);
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_READ_COMPLETED, response.raw32b, FALSE);
  }
  else if (id == 3 || id == 5 || id == 7 || id == 9 
  	         || id == 11 || id == 12)
  {
        
  }
  else if(id == 4)
  { 
    length     = memCopyCmdParams.params.qmb_params_def.length;
    location_2 = memCopyCmdParams.params.qmb_params_def.location_2;
    QMB_TransferBlocking(location_2 ,
    	                      (uint32_t)&qmb_value_2 ,
    	                      length,QMB_OPERATION_WRITE);
    
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_MULTI_DMA_READ_COMPLETED, 
    	                        response.raw32b, FALSE);
    
  }
  else if(id == 6)
  { 
   
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_MULTI_DMA_WRITE_COMPLETED, 
    	                        response.raw32b, FALSE);
    
  }
  else if(id == 8)
  { 
   
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_MAX_DMA_READ_COMPLETED, 
    	                        response.raw32b, FALSE);
    
  }
  else if(id == 10)
  { 
   
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_MAX_DMA_WRITE_COMPLETED, 
    	                        response.raw32b, FALSE);
    
  }  
  else
  {
    CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_WRITE_COMPLETED, response.raw32b, FALSE);
 	}
}
uint32_t ipa_hwp_run_unit_test()
{
  uint32_t location,location_2,uc_timer0_rem_count;
  uint32_t value;
  uint8_t length,i;
  
  IpaHwCpuCmdCompletedResponseData_t response={{0}};
  response.params.status = IPA_HW_ERROR_NONE;
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_UNIT_TEST;
  QmbNotifParams_t qmbParam = {UT_QMB_OP, 0};

  switch (memCopyCmdParams.testcase_n)
 	{
     
    case QMB_TEST_1:
    	
         location = memCopyCmdParams.params.qmb_params_def.location;
         QMB_TransferBlocking(location,(uint32_t)&value,4,QMB_OPERATION_READ);
         HWIO_IPA_UC_MAILBOX_m_n_OUTI2(0,7,value);
         CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_READ_COMPLETED, response.raw32b, FALSE);
         #if 0
         /* for NTN HW DB address */
         location = 0x20021220;
         QMB_TransferBlocking(location,(uint32_t)&value,4,QMB_OPERATION_READ);
         HWIO_IPA_UC_MAILBOX_m_n_OUTI2(0,8,value);

         location = 0x200211A0;
         QMB_TransferBlocking(location,(uint32_t)&value,4,QMB_OPERATION_READ);
         HWIO_IPA_UC_MAILBOX_m_n_OUTI2(0,9,value);   

         location = 0x20021128;
         QMB_TransferBlocking(location,(uint32_t)&value,4,QMB_OPERATION_READ);
         HWIO_IPA_UC_MAILBOX_m_n_OUTI2(0,10,value);  
         #endif          
       	 break;

    case QMB_TEST_2:
         location = memCopyCmdParams.params.qmb_params_def.location;
         qmbParam.id = 1;
         QMB_SendTransfer(location,(uint32_t)&qmb_value,4,QMB_OPERATION_READ,qmbParam);
         break;

    case QMB_TEST_3:
         location = memCopyCmdParams.params.qmb_params_def.location;
         value = 0xBEEFBEEF;
         QMB_TransferBlocking(location,(uint32_t)&value,4,QMB_OPERATION_WRITE);
         CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_QMB_WRITE_COMPLETED, response.raw32b, FALSE);
      	  break;

   case QMB_TEST_4: 
         	location = memCopyCmdParams.params.qmb_params_def.location;         
         	value = 0xBEEFBEEF;         
         	qmbParam.id = 2;         
         	QMB_SendTransfer(location,(uint32_t)&value,4,QMB_OPERATION_WRITE,qmbParam);         
         	break;

    case QMB_TEST_5:
         location = memCopyCmdParams.params.qmb_params_def.location;
         location_2 = memCopyCmdParams.params.qmb_params_def.location_2;
         length  = memCopyCmdParams.params.qmb_params_def.length;
         
         qmbParam.id = 3;
         i= 0;
         do
         {  
           QMB_SendTransfer(location + (i*128),
           	                 (uint32_t)&qmb_value_2 + (i*128),
           	                  128,
           	                  QMB_OPERATION_READ,
           	                  qmbParam);           
           length   = length - 128;
           i++;
         }while(length >= 128); 
         
         qmbParam.id = 4;
         QMB_SendTransfer(location + (i*128),
                           (uint32_t)&qmb_value_2 + (i*128),
                            length,
                            QMB_OPERATION_READ,
                            qmbParam);           
      	  break;
      	  

    case QMB_TEST_6:
         location = memCopyCmdParams.params.qmb_params_def.location;
         location_2 = memCopyCmdParams.params.qmb_params_def.location_2;
         length  = memCopyCmdParams.params.qmb_params_def.length;
         
         qmbParam.id = 5;
         QMB_TransferBlocking( location,&qmb_value_2,
         	                       length,QMB_OPERATION_READ);
        
         i= 0;
         do
         {  
           QMB_SendTransfer(location_2 + (i*128),
           	                 (uint32_t)&qmb_value_2 + (i*128),
           	                  128,
           	                  QMB_OPERATION_WRITE,
           	                  qmbParam);           
           length   = length - 128;
           i++;
         }while(length >= 128); 
         
         qmbParam.id = 6;
         QMB_SendTransfer(location_2 + (i*128),
                           (uint32_t)&qmb_value_2 + (i*128),
                            length,
                            QMB_OPERATION_WRITE,
                            qmbParam);           
      	  break;   

     case QMB_TEST_7:
            location = memCopyCmdParams.params.qmb_params_def.location;
            qmbParam.id = 7;
            for(i=0;i<8;i++)
            {
              if(i==7)
              {
                qmbParam.id = 8;
              }  
              QMB_SendTransfer(location,(uint32_t)&qmb_value,4,QMB_OPERATION_READ,qmbParam);
            }  
            break;
            
    case QMB_TEST_8:
           location = memCopyCmdParams.params.qmb_params_def.location;
           
           value = 0xBEEFBEEF;         
           qmbParam.id = 9;  
           for(i=0;i<8;i++)       
           {
             if(i==7)
             {
               qmbParam.id = 10;
             }  
             QMB_SendTransfer(location,(uint32_t)&value,4,QMB_OPERATION_WRITE,qmbParam);
           }
           break;   	

    case QMB_TEST_9:
             location = memCopyCmdParams.params.qmb_params_def.location;
             location_2 = memCopyCmdParams.params.qmb_params_def.location_2;
             length  = memCopyCmdParams.params.qmb_params_def.length;
             
             qmbParam.id = 11;
             QMB_TransferBlocking( location,&qmb_value_2,
                                     length,QMB_OPERATION_READ);
            
             
             qmbParam.id = 12;
             QMB_TransferBlocking(location_2 ,
                                    (uint32_t)&qmb_value_2 ,
                                    length,QMB_OPERATION_WRITE);
             
             CPU_COMM_WriteResponse(
             	   IPA_HW_2_CPU_RESPONSE_QMB_MULTI_DMA_READ_COMPLETED, 
                 response.raw32b, 
                 FALSE               );
             
             break;
            
 
    case GSI_TEST_1:
    	
         ipa_hwp_setup_pipes();//Tx /Rx setup
         ipa_hwp_run_gsi_test_1();
      	  break;

    case GSI_TEST_2:
         ipa_hwp_setup_cons_pipe();//Tx /Rx setup
         ipa_hwp_run_gsi_test_2();
         break;

    case GSI_TEST_3:
         ipa_hwp_setup_pipes();//Tx /Rx setup
         ipa_hwp_run_gsi_test_3();         
         break;      	  
      	     
    case IC_VERIFY_TEST_1:
    	
         ipa_hwp_setup_pipes();//Tx /Rx setup
         ipa_hwp_run_ic_test_1();
      	  break;
      	  
    case TIMER_TEST_0:
         //HWIO_OUTI(IPA_UC_TIMER_CTRL_n,0,10);         
         CPU_COMM_WriteResponse(IPA_HW_2_CPU_RESPONSE_TIMER_COMPLETED, response.raw32b, FALSE);
         break;
         
    case TIMER_TEST_1:
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,1,10);
  	      break;
  	      
    case TIMER_TEST_2:
    	    NVIC_EnableIrq(NVIC_DRV_TIMER_2_IRQ);
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,2,10);
  	      break;
  	      
    case TIMER_TEST_3:
    	    NVIC_EnableIrq(NVIC_DRV_TIMER_3_IRQ);
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,10);
  	      break;
  	      
    case TIMER_TEST_4:
    	    NVIC_EnableIrq(NVIC_DRV_TIMER_4_IRQ);
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,4,100);
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,4,0);
         uc_timer0_rem_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,4);
         if(uc_timer0_rem_count == 0)
         {
           ipa_hwp_handle_timer_expiry();
         }
 	      	break;
 	      	
    case TIMER_TEST_5:
          //VERIFY start_timer/restart etc
         break;

    case IC_VERIFY_TEST_2: 
      	  break;
      	  
    default: assert_ex(0);
    
  }
  return 1;
}
   /*------------------------------------------------------------------------------------
                        Current Doorbell Allocation
                           ~~~~~~~~~~~~~~~~~~~~~~~~~~~
   ----------------------------------------------------------------------------------
   |    DB #      |             CLIENT          | MBOXIntHdlr | 'm' Val |  'n' Val  |
   ----------------------------------------------------------------------------------
   | DB  0 - 13   | MHI HW TR                   |     0       |     0   |   0 - 13  |//we are only using 0th and 2nd
   | DB 14 - 15   | IPA Async MemCpy            |     0       |     0   |  14 - 15  |
   ----------------------------------------------------------------------------------
   | DB 16 - 31   | MHI HW ER                   |     1       |     0   |  16 - 31  |
   |                                     (or)                                       |
   | DB 16        | PC Save/Clk Gate            |     1       |     0   |     16    |
   | DB 17        | PC Save/Clk Gate Resp       |     1       |     0   |     17    |
   | DB 18        | Clk UnGate Req              |     1       |     0   |     18    |
   | DB 19-21     | Q6 Zip                      |     1       |     0   |  19 - 21  |
   | DB 22        | Q6 Zip Reserved             |     1       |     0   |     22    |
   | DB 23        | CPU Comm Req                |     1       |     0   |     23    |
   | DB 24-31     |  --- Unused ---             |     1       |     0   |  24 - 31  |
   ----------------------------------------------------------------------------------
   | DB 32 - 47   |  --- Unused ---             |     2       |     1   |   0 - 15  |
   ----------------------------------------------------------------------------------
   | DB 48 - 51   | WDI                         |     3       |     1   |  16 - 19  |
   | DB 54 - 55   | NTN                         |     3       |     1   |  22 - 23  |
   | DB 56 - 63   |  --- Unused ---             |     3       |     1   |  24 - 31  |
   ----------------------------------------------------------------------------------
   | DB 64 - 127  |  --- Disabled ---           |     -       |     -   |     -     |
   ----------------------------------------------------------------------------------
-------------------------------------------------------------------------------------*/

void DOORBELL_ut_Init(void)
{
   uint8_t i,j;

   //Disable Mailbox interrupts for MHI
   for( i= NVIC_DRV_MBOX_0_IRQ,j=0; i<= NVIC_DRV_MBOX_3_IRQ; i++,j++)
   {
     NVIC_DisableIrq(i);
     HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, j, 0);

     NVIC_ClearIrq(i);
     HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, j,0x0000FFFF ); //mailboxes are defined in 16 LSB of the register

     NVIC_EnableIrq(i);
   }
     HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 0, 0x30);//only 5th bit enable - for UT 
     HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 1, 0x180);//only 8th bit enable - for UT 
     HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 2, 0x1);//only 1st bit enable - for UT 
     HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 3, 0x100);//only 8th bit enable - for UT 

 
#if 0
   NVIC_DisableIrq(NVIC_DRV_MBOX_0_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 0, 0);

   NVIC_DisableIrq(NVIC_DRV_MBOX_1_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 1, 0);

   NVIC_DisableIrq(NVIC_DRV_MBOX_2_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 2, 0);

   NVIC_DisableIrq(NVIC_DRV_MBOX_3_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 3, 0);

   //clear interrupts
   NVIC_ClearIrq(NVIC_DRV_MBOX_0_IRQ);
   NVIC_ClearIrq(NVIC_DRV_MBOX_1_IRQ);
   NVIC_ClearIrq(NVIC_DRV_MBOX_2_IRQ);
   NVIC_ClearIrq(NVIC_DRV_MBOX_3_IRQ);

   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 0, 0x0000FFFF); //mailboxes are defined in 16 LSB of the register
   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 1, 0x0000FFFF); 
   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 2, 0x0000FFFF); //only 1st bit clear - for UT 
   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 3, 0x0000FFFF); //only 1st bit clear - for UT 

   //enable interrupts
   NVIC_EnableIrq(NVIC_DRV_MBOX_0_IRQ);
   NVIC_EnableIrq(NVIC_DRV_MBOX_1_IRQ);
   NVIC_EnableIrq(NVIC_DRV_MBOX_2_IRQ);
   NVIC_EnableIrq(NVIC_DRV_MBOX_3_IRQ);

   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 0, 1);//only 1st bit enable - for UT 
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 1, 1);//only 1st bit enable - for UT 
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 2, 1);//only 1st bit enable - for UT 
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 3, 1);//only 1st bit enable - for UT 

 #endif

  HWIO_OUTFI(IPA_UC_TIMER_CTRL_n, 0, RETRIG, 0x0);
}

void ut_mbox0Int_Handler(void) __irq
{
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 0);
   uint32_t mailboxToServe;
   notif_t newNotif = {IMPLICIT_CLNT,MBOX_0_DB,0,0};

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,0);

   //verify there are doorbells to serve. Combine the common parts of both doorbell handlers

   if(sttsRegVal)
   {
	  mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_0]);

      //send notification to user
      newNotif.id = (uint8_t)((mailboxToServe)); //Pass the mailbox number in the notification

     if(mailboxToServe == 5)
      {
        newNotif.client = IMPLICIT_CLNT;
        newNotif.type = MBOX_0_DB;
      }

      NOTIF_Push(&newNotif, FALSE);

      ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_0] = mailboxToServe + 1; //no need to take care for wrap around - next interrupt will lead to case B

      ut_DOORBELL_DisableInt(MBOX_GROUP_0, (uint32_t)newNotif.id);

      //clear doorbell bit 
      HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 0, 1 << mailboxToServe);

      ut_DOORBELL_EnableInt(MBOX_GROUP_0, (uint32_t)newNotif.id,FALSE);

   }

}



void ut_mbox1Int_Handler(void) __irq
{
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 1);
   uint32_t mailboxToServe;
    notif_t newNotif = {IMPLICIT_CLNT,MBOX_1_DB,0,0};

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,1);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

   //verify there are doorbells to serve. Combine the common parts of both doorbell handlers
   if(sttsRegVal)
   {
  	  mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_1]);

      //send notification to user
     newNotif.id = (uint8_t)((mailboxToServe)); //Pass the mailbox number in the notification

     if(mailboxToServe == 8)
     {
       newNotif.type = MBOX_1_DB;              
     }

     NOTIF_Push(&newNotif, FALSE);

     
     ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_1] = mailboxToServe + 1; //no need to take care for wrap around - next interrupt will lead to case B

     ut_DOORBELL_DisableInt(MBOX_GROUP_1, (uint32_t)newNotif.id);

     //clear doorbell bit 
     HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 1, 1 << mailboxToServe);
     
     ut_DOORBELL_EnableInt(MBOX_GROUP_1, (uint32_t)newNotif.id,FALSE);
   }
   
   //assert_ex(0);
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}

void ut_mbox2Int_Handler(void) __irq
{
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 2);
   uint32_t mailboxToServe;
   notif_t newNotif = {IMPLICIT_CLNT,MBOX_2_DB,0,0};

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,2);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

   //verify there are doorbells to serve. Combine the common parts of both doorbell handlers

   if(sttsRegVal)
   {
	     mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_2]);

      //send notification to user
      newNotif.id = (uint8_t)((mailboxToServe)); //Pass the mailbox number in the notification

     if(mailboxToServe == 0)
      {
         newNotif.client = IMPLICIT_CLNT;
         newNotif.type = MBOX_2_DB;
      }

      NOTIF_Push(&newNotif, FALSE);

      ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_2] = mailboxToServe + 2; //no need to take care for wrap around - next interrupt will lead to case B

      //Disable Int for this mailbox. It'll be enabled by ChannelSM when needed
      ut_DOORBELL_DisableInt(MBOX_GROUP_2, (uint32_t)newNotif.id);

      //clear doorbell bit 
      HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 2, 1 << mailboxToServe);

      
      ut_DOORBELL_EnableInt(MBOX_GROUP_2, (uint32_t)newNotif.id,FALSE);
   }
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}
void ut_mbox3Int_Handler(void) __irq
{
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 3);
   uint32_t mailboxToServe;
    notif_t newNotif = {IMPLICIT_CLNT,MBOX_3_DB,0,0};

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,3);

  //verify there are doorbells to serve

   if(sttsRegVal)
   {
      mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_3]);

      //send notification to user - in the notification indicate the mailbox number
      newNotif.id = (uint8_t)((mailboxToServe)); //Pass the mail box number on which interrupt happened
      if(mailboxToServe == 8)
      {
        newNotif.type= MBOX_3_DB;                       
      }
      
      NOTIF_Push(&newNotif, FALSE);

      ut_gDoorbellDb.nextMailboxToServe[MBOX_GROUP_3] = mailboxToServe + 1; //no need to take care for wrap around - next interrupt will lead to case B

      //Disable Int for this mailbox. It'll be enabled by WDI Tx / Rx SM when needed
      ut_DOORBELL_DisableInt(MBOX_GROUP_3, (uint32_t)newNotif.id);

      //clear doorbell bit 
      HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 3, 1 << mailboxToServe);

      
      ut_DOORBELL_EnableInt(MBOX_GROUP_3, (uint32_t)newNotif.id,FALSE);
   }

}


void ut_Timer0Int_hdlr(void) 
{
  ipa_hwp_handle_timer_expiry();
}
void ut_Timer1Int_hdlr(void) 
{
  ipa_hwp_handle_timer_expiry();
}
void ut_Timer2Int_hdlr(void) 
{
  ipa_hwp_handle_timer_expiry();
}
void ut_Timer3Int_hdlr(void) 
{
  ipa_hwp_handle_timer_expiry();
}
void ut_Timer4Int_hdlr(void) 
{
  ipa_hwp_handle_timer_expiry();
}

void ipa_hwp_ut_ProcessNotification(notif_t *curNotif)
{
//  IpaHwCpuCmdCompletedResponseData_t response={{0}};
  uint32_t cmdParams;
 
//  response.params.status = IPA_HW_ERROR_NONE;
  //response.params.originalCmdOp = curNotif->payload;

  if  ( IPA_CPU_2_HW_CMD_UNIT_TEST == curNotif->payload )
  {
     cmdParams = gCpuCommDb.pSharedMem->cmdParams_lo;
  
     //Read the memcpy cmd params
     QMB_TransferBlocking((uint32_t)cmdParams,
                       (uint32_t)&memCopyCmdParams,
                       sizeof(IpaHwp_UnitTestParams_t),
                       QMB_OPERATION_READ);
     ipa_hwp_run_unit_test();  
  }
  //CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, response.raw32b, TRUE);

}

#endif
