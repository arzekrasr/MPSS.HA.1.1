/*=========================================================================*//**
    @file  zip_proc.cpp

    @brief This module implements the CMP/DCMP State machine.
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_ZIP

#include "ipa_hw_interface_i.h"
#include "ipa_hw_interface_zip.h"
#include "cpu_comm.h"
#include "qmb.h"
#include "doorbell.h"
#include "ipa_if.h"
#include "bam.h"
#include "notif_mgr.h"
#include "zip_proc.h"
#include "nvic_drv.h"
#include "ipa.h"
#include "ipa_uc_mem_layout.h"

/*------------------------------------------------------------------------------
                               Macro Definitions
------------------------------------------------------------------------------*/
#define ZIP_CONTINUE_Q_PROC 0xFF
#define ZIP_MAX_DESC_PROCESSED_PER_NOTIF  4

//Immediate Command Opcodes
#define REGISTER_WRITE_OPCODE 12
#define DMA_TASK_OPCODE       17
#define Q6ZIP_EP_CFG_WRITE    22


#define RX_ORDER_MIDDLE   0x0
#define RX_ORDER_FIRST    0x1 
#define RX_ORDER_LAST     0x2
#define RX_ORDER_ONLY     0x3 

#define RX_FLAGS          0xFFFF03FF  //RX_FLAGS field set in 
                                      //IPA_UC_RX_HND_CMDQ_DATA_WR_1

#define IPA_UC_VIRTUAL_PIPE_29 29

#ifdef UC_FEATURE_ZIP_TX_WA
#define DCMP_SRC_GRP 0x5
#define DCMP_ENGINE_GRP 0x5
#define DCMP_DEST_PIPE 0x4
#define DCMP_SRC_PIPE 0x8
#define ACK_MNGR_MASK 0x1D //ACK-MNGR Masking for DCMP_SRC_PIPE (0x8) 

#define DATA_SECTOR      0x8
#define DATA_SECTOR_LIST 0x9
#define DATA_CONTEXT     0x0
#define ACK_ENTRY        0x7

#define UC_IPA_CLOCK_COUNT_VAL 0xFFFF
#endif /* UC_FEATURE_ZIP_TX_WA */

/*------------------------------------------------------------------------------
  Enumeration for the function return codes
------------------------------------------------------------------------------*/
typedef enum
{
  ZIP_ERROR      = 0x0,
  ZIP_SUCCESS    = 0x1,
  ZIP_DELAY      = 0x2
}zip_return_type_e;

/*------------------------------------------------------------------------------
  Enumeration for the types of BAM descriptor
------------------------------------------------------------------------------*/
typedef enum
{
  IC_DESC        = 0x0,
  DATA_DESC      = 0x1,
  INVALID_DESC
}bam_desc_type_e;

/*------------------------------------------------------------------------------
  Enumeration for the different priority Qs
  Index 0 - Indicates High Priority
------------------------------------------------------------------------------*/
typedef enum
{
  ZIP_HPQ        = 0x0,  //High Priority Q
  ZIP_LPQ        = 0x1,  //Low Priority Q
  ZIP_MAX_Q_CNT
}zip_q_type_e;

/*------------------------------------------------------------------------------
  Enumeration for the different states of ZIP_SM
------------------------------------------------------------------------------*/
typedef enum
{
  ZIP_STATE_UNINITIALIZED             = 0x0,

  //All running states have bit 5 set to 1
  ZIP_STATE_RUN_WAIT_DB               = 0x11,
  ZIP_STATE_RUN_WAIT_ACKQ_NONEMPTY    = 0x12,
  
  ZIP_STATE_INVALID                   = 0x20
} zip_sm_state_type_e;

/*------------------------------------------------------------------------------
                            Structure Definitions
------------------------------------------------------------------------------*/
/* Structure that defines the Register Write Immediate Command */
typedef struct
{
  uint32_t reserved            : 15;
  uint32_t skip_pipeline_clear :  1;
  uint32_t offset              : 16;
  uint32_t value               : 32;
  uint32_t bit_enable          : 32;
} ipa_uc_ic_register_write_s;

typedef union ipa_uc_rx_hnd_cmdq_status_u
{
   struct ipa_uc_rx_hnd_cmdq_status_s
   {
      uint32_t status           : 1;
      uint32_t cmdq_empty       : 1;
      uint32_t cmdq_full        : 1;
      uint32_t reserved_bit3    : 1;
      uint32_t cmdq_count       : 4;
      uint32_t cmdq_depth       : 4;
      uint32_t reserved31_12    : 20;
   }def;
   uint32_t value;
}ipa_uc_rx_hnd_cmdq_status_u;

typedef struct 
{
  uint32 cmdq_ctx_id_f : 4;
  uint32 cmdq_src_id_f : 8;
  uint32 cmdq_src_pipe_f : 5;
  uint32 cmdq_opcode_f : 2;
  uint32 cmdq_rep_f : 1;
  uint32 reserved0 : 12;
} ipa_hwio_def_ipa_dps_tx_cmdq_data_rd_0_s;

/* Union definition of register */
typedef union 
{
  ipa_hwio_def_ipa_dps_tx_cmdq_data_rd_0_s def;
  uint32 value;
} ipa_hwio_def_ipa_dps_tx_cmdq_data_rd_0_u;

/* Structure that defines the Priority Q Info */
typedef struct
{
  IPAIF_Desc_t*  bam_fifo_base;   // Base address of the BAM Fifo
  uint32_t    ri;                // Bam Fifo Read Index
  uint32_t    wi;                // Bam Fifo Write Index
  uint16_t    bam_fifo_size;     // Bam fifo Size in elements
  uint8_t     cnsmr_pipe;        // Consumer pipe that is tied to this Q
  uint8_t     prdcr_pipe;        // Producer pipe that is tied to this Q
}zip_q_info_type_s;

typedef PACKED struct PACKED_POST 
{
  uint64 reserved_1      : 16; 
  uint64 mode            : 3; 
  uint64 pad             : 1; 
  uint64 reserved_2      : 44;
} ipa_hw_imm_cmd_q6zip_ep_cfg_write_s;

typedef enum
{
  IPA_ZIP_COMP_RW = 0x06,
  IPA_ZIP_DECOMP_RO = 0x01,
  IPA_ZIP_DECOMP_RW = 0x05,
  IPA_ZIP_DMA = 0x03,
  IPA_ZIP_MAX = 0x00,
} ipa_zip_endp_init_mode_e;

/*
  Structure that defines the ZIP State machine
*/
typedef struct
{
  zip_q_info_type_s    zip_q[IPA_HW_NUMBER_OF_ZIP_QUEUES]; // Q Info
#ifdef UC_FEATURE_ZIP_TX_WA
  zip_q_info_type_s    zip_prod_q[IPA_HW_NUMBER_OF_ZIP_QUEUES];  // Q info where the Zip output is written
  uint32_t             zip_tx_start_delay_maxtime;
  uint32_t             zip_tx_start_delay_totaltime;
  uint8_t              zip_tx_pkt_status_enabled;
  uint8_t              zip_tx_irq_coal_timer_val;
  uint8_t              zip_q6_irq_pending;            //Flag to indicate if IRQ to Q6 is pending
  uint8_t              zip_q6_irq_coal_timer_running; //Flag to indicate if IRQ Coal timer is running
  uint16_t             prev_src_id;                   //Previous Comp/Decomp Source ID

  ipa_hwio_def_ipa_dps_tx_cmdq_data_rd_0_u dps_tx_cmdq_data_rd;
  volatile uint32 dcmpCtxID;
  volatile uint32 dcmpSectorId;
  volatile uint32 dcmpSectorListId;
  volatile uint32 sentDataCountInBytes;
  volatile uint32 fifo_cnt;
  volatile ipa_IpPacketContext* ipPacketContextPtr;
  uint32_t num_stale_dps_tx_cmd_pops;
  ipa_zip_endp_init_mode_e curr_eng_mode;

#endif /* UC_FEATURE_ZIP_TX_WA */
  zip_sm_state_type_e  zip_sm_state;                       // state of ZIP state machine 
  uint8_t              num_desc_processed;            //Num of descriptors processed 
                                                      //in a single run before relinquishing CPU
  uint16_t             lpq_accm_timer_val;            //LPQ delayed injection timer value in IPA Clock ticks
} zip_sm_type_s;

#ifdef UC_ZIP_LOGGING
typedef enum
{
  PKT_LEN_TYPE                = 0x1, //Stores Input Pkt length and Zip Type
  DPS_TX_CMDQ                 = 0x2, //Stores HWIO_IN(IPA_DPS_TX_CMDQ_DATA_RD_0)
  CTX_ID                      = 0x3, //Stores dps_tx_cmdq_data_rd.def.cmdq_ctx_id_f;
  SECTOR_LIST_ID              = 0x4, //Stores ipPacketContextPtr->ipv4Packet.sectors.sec_dcmp
  SECTOR_ID                   = 0x5, //Stores HWIO_INF(IPA_RSRC_MNGR_DB_LIST_READ, RSRC_LIST_HEAD_RSRC);
  SECTOR_REL_CFG              = 0x6, //Stores value set in IPA_RSRC_MNGR_SW_ACCESS_REL_CFG(DATA_SECTOR)
  SECTOR_LIST_REL_CFG         = 0x7, //Stores value set in IPA_RSRC_MNGR_SW_ACCESS_REL_CFG(DATA_SECTOR_LIST)
  DATA_CONTEXT_REL_CFG        = 0x8, //Stores value set in IPA_RSRC_MNGR_SW_ACCESS_REL_CFG(DATA_CONTEXT)
  ACK_ENTRY_REL_CFG           = 0x9, //Stores value set in IPA_RSRC_MNGR_SW_ACCESS_REL_CFG(ACK_ENTRY) 
  INVALID_OPCODE              = 0xFF,
} zip_log_type_e;

/* Log info*/
typedef struct
{
  zip_log_type_e opcode;
  uint32_t val;
}zip_log_s;

#define MAX_LOG_ENTRIES 500

zip_log_s zip_log[MAX_LOG_ENTRIES];
uint32_t log_wp = 0;

#endif /* UC_ZIP_LOGGING */

/*============================================================================== 
                             GLOBAL VARIABLES
==============================================================================*/
/*
  Global Data structure for ZIP SM
*/
static zip_sm_type_s zip_sm;

/*
  Hard Coded address locations for ZIP Init Cmd Data, HPQ/LPQ Write Index info
*/
//HPQ Write index is at [0] and LPQ write index is at [1]
static uint32 zip_Q_write_indices[ZIP_MAX_Q_CNT] __attribute__((at(IPA_HW_ZIP_HPQ_CNSMR_WI_OFFSET-IPA_UC_IRAM_OFFSET)));

static IpaHwZipInitCmdData_t zip_init_cmd_data __attribute__((at(IPA_HW_ZIP_INIT_CMD_ADDR_OFFSET-IPA_UC_IRAM_OFFSET))) = {0};

#ifdef UC_FEATURE_ZIP_TX_WA
static uint32 zip_prod_q_wi[ZIP_MAX_Q_CNT] __attribute__((at(IPA_HW_ZIP_HPQ_PRDCR_WI_OFFSET-IPA_UC_IRAM_OFFSET)));
static uint32 zip_prod_q_ri[ZIP_MAX_Q_CNT] __attribute__((at(IPA_HW_ZIP_HPQ_PRDCR_RI_OFFSET-IPA_UC_IRAM_OFFSET)));
#endif /* UC_FEATURE_ZIP_TX_WA */


/*============================================================================== 
                             Function Definition
==============================================================================*/

#include <stdint.h>
#define INP32(x)  (*((volatile uint32_t*)((intptr_t)(x))))
#define INP8(x)  (*((volatile uint8_t*)((intptr_t)(x))))
#define OUTP32(x,y) INP32(x)=(y)

#define IPA_IPA_UC_QMB_SYS_ADDR                  0x27B70100
#define IPA_IPA_UC_QMB_SYS_ADDR_MSB              0x27B70104
#define IPA_IPA_UC_QMB_LOCAL_ADDR                0x27B70108
#define IPA_IPA_UC_QMB_LENGTH                    0x27B7010C
#define IPA_IPA_UC_QMB_TRIGGER                   0x27B70110
#define IPA_IPA_UC_QMB_PENDING_TID               0x27B70114
#define IPA_IPA_UC_QMB_COMPLETED_WR_FIFO         0x27B70120
#define IPA_IPA_UC_QMB_STATUS                    0x27B7012C
#define WRITE_DATA_POSTED                        0x0001
#define QMB_STATUS_BYTE2_RST_VALUE               0x04

#ifdef UC_ZIP_LOGGING
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_log_push(zip_log_s * zip_log_elem)
{
   zip_log[log_wp].opcode = zip_log_elem->opcode;
   zip_log[log_wp].val = zip_log_elem->val;

   log_wp = (log_wp + 1)%MAX_LOG_ENTRIES;
}
#endif /* UC_ZIP_LOGGING */


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
__forceinline void zip_memcpy_local2sys 
(  
   uint32_t tr_len,
   uint32_t local_addr,
   uint32_t sys_address ) 
{

   uint32_t tr_cnt=0;
   uint32_t pendingTIDRead = 0;
   uint32_t pop_fifo;

   if (tr_len ==0) return;

   while (tr_len > 0) 
   {
      uint32_t length=(tr_len>128)?128:tr_len;

      HWIO_OUT(IPA_UC_QMB_LENGTH, (length-1));
      HWIO_OUT(IPA_UC_QMB_LOCAL_ADDR,local_addr);
      HWIO_OUT(IPA_UC_QMB_SYS_ADDR,sys_address);
      
      //HWIO_OUT(IPA_UC_EVENTS, QDSS_SECTOR_DMAW_BURST_TRIGGER_START);

      do 
      {
         OUTP32(IPA_IPA_UC_QMB_TRIGGER,WRITE_DATA_POSTED);

         // Due to QMB issue on IPAv3.0 TID reg must be read twice, the second read will be
         // considered the correct read. First read might contain stale TID.
         pendingTIDRead = INP32(IPA_IPA_UC_QMB_PENDING_TID);
      } while (0 != (INP32(IPA_IPA_UC_QMB_PENDING_TID) & 0x1000));
      //HWIO_OUT(IPA_UC_EVENTS, QDSS_SECTOR_DMAW_BURST_TRIGGER);

      local_addr += 128;
      sys_address += 128;
      tr_len -= length;
      tr_cnt++;
  }

#ifdef UC_QDSS_ZIP_PROFILING
    HWIO_OUT(IPA_UC_EVENTS, QDSS_SECTOR_DMAW_PROGRAMMED);
#endif /* UC_QDSS_ZIP_PROFILING */

    //If we get stuck in this loop, it would imply that QMB hit a ERROR_BUS. 
    //Check if the output buffer is 128B aligned.
    while (tr_cnt != (INP8(IPA_IPA_UC_QMB_STATUS+3) & 0x0F));
    while (tr_cnt--) 
    {
      pop_fifo = INP32(IPA_IPA_UC_QMB_COMPLETED_WR_FIFO);
    }   
}



///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_init_cfg_tx_wa()
{
   uint32_t bitmap;
			
   /* Step 1a-d */
   HWIO_OUTF(IPA_RSRC_GRP_CFG, SRC_GRP_SPECIAL_VALID, 1); //special resource grp exists
   HWIO_OUTF(IPA_RSRC_GRP_CFG, SRC_GRP_SPECIAL_INDEX, DCMP_SRC_GRP);
   HWIO_OUTF(IPA_RSRC_GRP_CFG, DST_PIPE_SPECIAL_VALID, 1); //special resource grp exists
   HWIO_OUTF(IPA_RSRC_GRP_CFG, DST_PIPE_SPECIAL_INDEX, DCMP_DEST_PIPE); //dest pipe = 4
	
   /* Step 2 */
   HWIO_OUTFI(IPA_ENDP_INIT_MODE_n, DCMP_SRC_PIPE, HDR_FTCH_DISABLE, 1);
	
   /* Step 3 */
   bitmap = HWIO_INF(IPA_DPS_TX_CMDQ_CFG_RD, BLOCK_RD);
   //bitmap &= ~(1 << DCMP_DEST_PIPE);
   //bitmap |= (isPause << DCMP_DEST_PIPE);
   bitmap |= (1 << DCMP_DEST_PIPE);
   HWIO_OUTF(IPA_DPS_TX_CMDQ_CFG_RD, BLOCK_RD, bitmap);
   HWIO_OUTF(IPA_DPS_TX_CMDQ_CMD, CMD_CLIENT, DCMP_DEST_PIPE);
	
   /* Step 4: Limit outstanding writes for PCIe accesses to 8 */
   HWIO_OUTF(IPA_QSB_MAX_WRITES , GEN_QMB_1_MAX_WRITES, 0x8); 
   
   /* Step 5: Allow at least 4 outstanding writes for DDR */
   HWIO_OUTF(IPA_QSB_MAX_WRITES , GEN_QMB_0_MAX_WRITES, 0x8); //Write number between 4 and 8
	
   /* Step 6 */
   HWIO_OUTFI(IPA_ENDP_INIT_CFG_n, DCMP_DEST_PIPE, GEN_QMB_MASTER_SEL, 0);
	
   /* Step 7 */
   bitmap = HWIO_IN(IPA_SPARE_REG_1);
   HWIO_OUT(IPA_SPARE_REG_1, bitmap|(1 << ACK_MNGR_MASK));
	
} /* zip_init_cfg_tx_wa */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_init(void)
{
  zip_sm.lpq_accm_timer_val = 1200; //8uS at 150Mhz

  //enable Timer 3 interrupt
  NVIC_EnableIrq(NVIC_DRV_TIMER_3_IRQ);

#ifdef UC_FEATURE_ZIP_TX_WA

  //Init the prev_src_id to an invalid value
  zip_sm.prev_src_id = 0xFFFF;
  zip_sm.curr_eng_mode = IPA_ZIP_MAX;

  //enable Timer 1 interrupt
  NVIC_EnableIrq(NVIC_DRV_TIMER_1_IRQ);


  //zip_init_cfg_tx_wa();  //Q6 will be performing this before initing Zip
#endif /* UC_FEATURE_ZIP_TX_WA */
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_issue_ic
(
   uint8_t   ic_opcode, 
   uint8_t   src_pipe,
   uint32_t  ic_word_cnt,
   uint32_t* ic_word_Array
)
{
   uint32_t i;
   uint32_t pending_ic_word_cnt = ic_word_cnt;

   ipa_hw_imm_cmd_q6zip_ep_cfg_write_s* ep_cfg = (ipa_hw_imm_cmd_q6zip_ep_cfg_write_s*) ic_word_Array;

   if (ic_opcode == Q6ZIP_EP_CFG_WRITE)
   {
     zip_sm.curr_eng_mode = (ipa_zip_endp_init_mode_e)(ep_cfg->mode);
   }

   //Preamble command
   HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_0, 0x0);
   HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_1, ((ic_opcode << 16) | src_pipe));
   HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_2, 0x0); //zero out wr_2
   HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_3, 0x0); //zero out wr_3
   HWIO_OUT(IPA_UC_RX_HND_CMDQ_CMD, 0x1); //WRITE_CMD=1
   
   //for every two registers, we enqueue a command. The third word is always OPCODE.
   for (i = 0 ; i < ic_word_cnt ; i+=2 )
   {
      HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_0, ic_word_Array[i]);
      pending_ic_word_cnt--;

      if (0 != pending_ic_word_cnt)
      {
         HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_2, ic_word_Array[i+1]);
         pending_ic_word_cnt--;
      }
      else
      { 
         //Need to zero out the WR_2 register if we are filling only WR_0
         HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_2, 0x0);
      }

      HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_1, ((ic_opcode << 16) | src_pipe));
      HWIO_OUT(IPA_UC_RX_HND_CMDQ_CMD, 0x1); //Bit 0 = WRITE_CMD
   }

} /* zip_issue_ic */


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
boolean zip_pop_proc_uc_ackq(void)
{
   uint8_t ret_val = FALSE; //Return true if we popped atleast one cmd

   //Loop through and pop until ACKQ becomes empty
   while (0 == HWIO_INF(IPA_UC_ACKQ_STATUS, ACKQ_EMPTY))
   {
      HWIO_OUT(IPA_UC_ACKQ_CMD, 0x2); //Bit 1 = POP_CMD
      ret_val = TRUE;
   }

   return ret_val;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_enable_proc_uc_ackq_nonempty_int(void)
{
   HWIO_OUTI(IPA_IRQ_CLR_EE_n, HAL_EE_UC, 
             (1 << HWIO_SHFT(IPA_IRQ_CLR_EE_n, PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_CLR)));

   HWIO_OUTFI(IPA_IRQ_EN_EE_n, HAL_EE_UC, PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_EN, 1);

   if (TRUE == zip_pop_proc_uc_ackq())
   {
      HWIO_OUTFI(IPA_IRQ_EN_EE_n, HAL_EE_UC, PROC_TO_UC_ACK_Q_NOT_EMPTY_IRQ_EN, 0);

      notif_t newNotif = {IMPLICIT_CTXT,ZIP_ACKQ_NON_EMPTY,0,0};
      //Send notification to self
      NOTIF_Push(newNotif, TRUE);    
   }

   //Move the state to ZIP_STATE_RUN_WAIT_ACKQ_NONEMPTY
   zip_sm.zip_sm_state = ZIP_STATE_RUN_WAIT_ACKQ_NONEMPTY;

#ifdef UC_ENABLE_DEBUG_LOGGING
   gIpaStats.zipStats.NumWaitOnAckqNonEmpty++;
#endif // UC_ENABLE_DEBUG_LOGGING
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
zip_return_type_e zip_process_bam_desc
(
   IPAIF_Desc_t* desc_ptr, 
   uint8_t src_pipe,
   uint8_t curr_processing_q,
   bam_desc_type_e* bam_desc_type
)
{
   uint32_t ic_word_cnt           = 0;
   uint16_t ic_opcode             = 0;
   zip_return_type_e ret_val      = ZIP_SUCCESS;
   volatile ipa_uc_rx_hnd_cmdq_status_u cmdq_status = {0};

#ifdef UC_ZIP_LOGGING
   zip_log_s zip_log;
#endif /* UC_ZIP_LOGGING */

   do
   {

#ifndef UC_FEATURE_ZIP_TX_WA
     /*------------------------------------------------------------------------ 
                      CHECK UC_RX_HND_CMDQ AVAILABILITY
      ------------------------------------------------------------------------*/
     //Pop the ACKq before programming to the cmd q. We do it before
     //and not after programming cmd q since we might have been waiting
     //on PROC_TO_UC_ACK_Q_NOT_EMPTY irq
     zip_pop_proc_uc_ackq();

     //Check if UC_RX_HND_CMDQ has enough space to fit the entire imm cmd
     cmdq_status.value = HWIO_IN(IPA_UC_RX_HND_CMDQ_STATUS);

     //Simplification: Normal Data Desc takes 1 CMD and Q6ZIP_EP_CFG_WRITE
     // IC takes (1 CMD + 1 CMD for preamble). So Always check if there is 
     // space for 3 Cmds in the CMD Q
     if ((cmdq_status.def.cmdq_depth - cmdq_status.def.cmdq_count) < 2)
     {
        //Todo: Need to move to wait for ackq non empty
        zip_enable_proc_uc_ackq_nonempty_int();
        ret_val = ZIP_DELAY;
        break;
     }
#else
     //With the TX WA, ACKs are not pushed to the ACKq. So 
     //Poll until cmdq can fit atleast 3 cmds
     do
     {
        //Check if UC_RX_HND_CMDQ has enough space to fit the entire imm cmd
        cmdq_status.value = HWIO_IN(IPA_UC_RX_HND_CMDQ_STATUS);
     }while ((cmdq_status.def.cmdq_depth - cmdq_status.def.cmdq_count) < 2);
#endif /* UC_FEATURE_ZIP_TX_WA */

     /*------------------------------------------------------------------------ 
                            IMM CMD/BAM DESC PROCESSING
      ------------------------------------------------------------------------*/
     //Check if this is an Imm Cmd
     if ( desc_ptr->flags & IPAIF_DESC_FLAG_IMM_CMD )
     {
        ic_opcode = desc_ptr->size;

        if(ic_opcode == REGISTER_WRITE_OPCODE)
        {
           ic_word_cnt = 3;
        }
        else if (ic_opcode == Q6ZIP_EP_CFG_WRITE)
        {
           ic_word_cnt = 2;
        }
        else if ((ic_opcode & 0xFF) == DMA_TASK_OPCODE)
        {
           ic_word_cnt = 6; //Assuming only 1 subframe is queued
        }
        else
        {
           ret_val = ZIP_ERROR;
           break;
        }

        //Note: IC buffer resides in uC DRAM. However
        //Q6 populates the physical address in the bam descriptor
        //so compute the DRAM location
        zip_issue_ic(ic_opcode, src_pipe, ic_word_cnt, 
                     (uint32_t*)(desc_ptr->ptr - (IPA_ACTUAL_WRAPPER_BASE+IPA_UC_IRAM_OFFSET)));
        
        *bam_desc_type = IC_DESC;

#ifdef UC_ENABLE_DEBUG_LOGGING
        if (ZIP_MAX_Q_CNT != curr_processing_q)
        {
          gIpaStats.zipStats.zipQStats[curr_processing_q].num_ic_processed++;     
        }
#endif /* UC_ENABLE_DEBUG_LOGGING */

     }
     else 
     {
        /*---------------------------------------------------------------------
              Submit rx cmds for normal data desc and send it to Cmd Q
        ---------------------------------------------------------------------*/

        //                IPA_UC_RX_HND_CMDQ_DATA_WR_0
        //31:16 CMDQ_SRC_LEN_F SRC length. (DATA SIZE of Present CMD. For our case 
        //                                we queue only one Cmd per CMP/DCMP 
        //                                request. So Data size = total pkt size)
        //15:0 CMDQ_PACKET_LEN_F RX Packet 
        //     Length (bytes).           (TOTAL PKT SIZE)                         
        HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_0, ((desc_ptr->size << 16) |
                                                 (desc_ptr->size)));


        //                IPA_UC_RX_HND_CMDQ_DATA_WR_1
        //31:24 CMDQ_METADATA_F               (Metadata information from CMDQ feed)
        //23:16 CMDQ_OPCODE_F                 (CMDQ opcode)
        //15:10 CMDQ_FLAGS_F Flags:           (6’b0 i.e No Flags to set)
        //9:8 CMDQ_ORDER_F Order: 
        //      00 - middle, 01 - first, 
        //      10 - last,   11 – only        (11 - This is the only CMDs for this packet)
        //7:0 CMDQ_SRC_PIPE_F SRC pipe.         (SRC pipe reserved for Zip proc)
        HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_1, ((RX_ORDER_ONLY << 8) | (src_pipe)));


        //                IPA_UC_RX_HND_CMDQ_DATA_WR_2
        //31:0 CMDQ_ADDR_LSB_F               (Address LSB)
        HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_2, desc_ptr->ptr); //We only use 32 Bit addresses


        //                IPA_UC_RX_HND_CMDQ_DATA_WR_3
        //31:0 CMDQ_ADDR_MSB_F               (Address MSB)
        HWIO_OUT(IPA_UC_RX_HND_CMDQ_DATA_WR_3, 0);

        //                      WRITE_CMD
        HWIO_OUT(IPA_UC_RX_HND_CMDQ_CMD, 0x1); 

        *bam_desc_type = DATA_DESC;

#ifdef UC_ZIP_LOGGING
        zip_log.opcode = PKT_LEN_TYPE;
        zip_log.val    = ((zip_sm.curr_eng_mode << 16) | desc_ptr->size);
        zip_log_push(&zip_log);
#endif /* UC_ZIP_LOGGING */  
     }
   }
   while (0); 

   return ret_val;
} /* zip_process_bam_desc */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint8_t zip_select_q_to_process(void)
{
   //Note: This is not really intuitive that we give high priority 
   //to the HPQ. We simply get that prioritization because the HPQ index is 0
   //and LPQ is 1.
   uint8_t i;
   uint8_t zip_q_to_proc = ZIP_MAX_Q_CNT;

   for (i=0; i < ZIP_MAX_Q_CNT; i++)
   {
      //Update Wi
      zip_sm.zip_q[i].wi = zip_Q_write_indices[i];

#ifdef UC_FEATURE_ZIP_TX_WA
      //Update prod wi 
      zip_sm.zip_prod_q[i].wi = zip_prod_q_wi[i];
#endif /* UC_FEATURE_ZIP_TX_WA */
                           
      if (zip_sm.zip_q[i].ri != zip_sm.zip_q[i].wi)
      {
         zip_q_to_proc = i;
         break;
      }
   }

   //Return LPQ only if timer is not running
   if ((ZIP_HPQ == zip_q_to_proc) ||
       ((ZIP_LPQ == zip_q_to_proc) && (0 == (uint16_t)HWIO_INI(IPA_UC_TIMER_STATUS_n,3)))
      )
   {
     return zip_q_to_proc;
   }
   else
   {
     return ZIP_MAX_Q_CNT;
   }

} /* zip_select_q_to_process */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_enable_q_dbs(void)
{
   uint16_t uc_timer_3_cnt = (uint16_t)HWIO_INI(IPA_UC_TIMER_STATUS_n,3);

   DOORBELL_EnableInt(IPA_HW_ZIP_MBOX_GROUP, ZIP_HPQ_MBOX_IDX);

   //Enable LPQ DB only if timer is not running
   if (0 == uc_timer_3_cnt)
   {
     DOORBELL_EnableInt(IPA_HW_ZIP_MBOX_GROUP, ZIP_LPQ_MBOX_IDX);
   }

   if (ZIP_MAX_Q_CNT != zip_select_q_to_process())
   {
      DOORBELL_DisableIntMask(IPA_HW_ZIP_MBOX_GROUP, ZIP_MAILBOX_Q_MASK);

      notif_t newNotif = {IMPLICIT_CTXT,ZIP_DOORBELL,ZIP_CONTINUE_Q_PROC,0};

      //Send notification to self
      NOTIF_Push(newNotif, TRUE);
   }

} /* zip_enable_q_dbs */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_check_ipa_endp_state(void)
{
   uint8_t i;

   for (i = 0 ; i < ZIP_MAX_Q_CNT ; i++ )
   {
      //Validate the Dest_pipe_index in the Consumer pipe endp
      if (HWIO_INFI(IPA_ENDP_INIT_MODE_n, zip_sm.zip_q[i].cnsmr_pipe, DEST_PIPE_INDEX) 
          != zip_sm.zip_q[i].prdcr_pipe)
      {
         NOTIF_HandleSystemError((uint8_t)IPA_HW_ZIP_DEST_PIPE_MISMATCH_ERROR, 
                                    zip_sm.zip_q[i].cnsmr_pipe, 0);
      }

      //Validate that status is enabled for the Destination producer pipe
      if (HWIO_INFI(IPA_ENDP_STATUS_n, zip_sm.zip_q[i].prdcr_pipe, STATUS_EN) != 1)
      {
         NOTIF_HandleSystemError((uint8_t)IPA_HW_ZIP_DEST_PIPE_MISMATCH_ERROR, 
                                    zip_sm.zip_q[i].prdcr_pipe, 0);
      }

   }
} /* zip_check_ipa_endp_state */

#ifdef UC_FEATURE_ZIP_TX_WA
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_trigger_irq_to_Q6(void)
{
  
  HWIO_OUTI(IPA_SET_UC_IRQ_EE_n, HAL_EE_Q6, (1 << HWIO_SHFT(IPA_SET_UC_IRQ_EE_n, SET_UC_IRQ_2)));

  zip_sm.zip_q6_irq_pending = FALSE;

  if (TRUE == zip_sm.zip_q6_irq_coal_timer_running)
  {
    HWIO_OUTI(IPA_UC_TIMER_CTRL_n,1,0); //Stop Timer
    zip_sm.zip_q6_irq_coal_timer_running = FALSE;
  }

} /* zip_trigger_irq_to_Q6 */



///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_release(uint32 resourceType, uint32 resourceGroup, uint32 resourceId, uint32 resourceListId)
{

  uint32 regValue = 0;
#ifdef UC_ZIP_LOGGING
  zip_log_s zip_log;
#endif /* UC_ZIP_LOGGING */

   regValue  = resourceType << HWIO_SHFT(IPA_RSRC_MNGR_SW_ACCESS_REL_CFG, REL_RSRC_TYPE);
   regValue |= resourceGroup << HWIO_SHFT(IPA_RSRC_MNGR_SW_ACCESS_REL_CFG, REL_RSRC_GRP);
   regValue |= resourceId << HWIO_SHFT(IPA_RSRC_MNGR_SW_ACCESS_REL_CFG, REL_RSRC_ID);
   regValue |= resourceListId << HWIO_SHFT(IPA_RSRC_MNGR_SW_ACCESS_REL_CFG, REL_LIST_ID);

   HWIO_OUT(IPA_RSRC_MNGR_SW_ACCESS_REL_CFG, regValue);

#ifdef UC_ZIP_LOGGING
   switch (resourceType)
   {
     case DATA_SECTOR:
       zip_log.opcode = SECTOR_REL_CFG;
       break;
     case DATA_SECTOR_LIST:
       zip_log.opcode = SECTOR_LIST_REL_CFG;
      break;
     case DATA_CONTEXT:
       zip_log.opcode = DATA_CONTEXT_REL_CFG;
       break;
     case ACK_ENTRY:
       zip_log.opcode = ACK_ENTRY_REL_CFG;
       break;
     default: 
       zip_log.opcode = INVALID_OPCODE;
   }

   zip_log.val = regValue;
   zip_log_push(&zip_log);
#endif /* UC_ZIP_LOGGING */

   HWIO_OUT(IPA_RSRC_MNGR_SW_ACCESS_CMD, (1 << HWIO_SHFT(IPA_RSRC_MNGR_SW_ACCESS_CMD, REL_VALID)));
   while((HWIO_INF(IPA_RSRC_MNGR_SW_ACCESS_STATUS , REL_READY)) == 0);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
inline void zip_release_ack_entry()
{
   uint32_t ackEntryCnt;
   ackEntryCnt = HWIO_INFI(IPA_SRC_RSRC_GRP_4567_RSRC_TYPE_CNT_n, 7, SRC_RSRC_GRP_5_CNT);
   while(ackEntryCnt)
   {
      zip_release(ACK_ENTRY, DCMP_SRC_GRP, 0x3F, 0x3F);
      ackEntryCnt--;
   }   
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_cleanup_seq(uint32_t dcmpSectorListId, uint32_t dcmpCtxID)
{

   /* Step 1 */
   zip_release(DATA_SECTOR_LIST, DCMP_ENGINE_GRP, dcmpSectorListId, 0x3F); // hardcode the ids?
   /* Step 2 */
   zip_release(DATA_CONTEXT, DCMP_SRC_GRP, dcmpCtxID, 0x3F);
   /* Step 3 */

   zip_release_ack_entry();
         
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
inline uint32* zip_GetIpPacketPtr(uint32 dcmpCtxID)
{
   uint32 offset              = HWIO_ADDR(IPA_RAM_HW_FIRST) + 0x2A00;

   if(IPA_MAX_PACKET_CONTEXT_ID < dcmpCtxID)
   {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, 
                                    IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0); 
   }  

   offset += ( IPA_PACKET_CONTEXT_SIZE_IN_BYTES * dcmpCtxID);
   return (uint32*)offset;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_handle_tx(uint8_t curr_processing_q)
{
   IPAIF_Desc_t* prod_data_desc_ptr    = NULL; 
   IPAIF_Desc_t* prod_status_desc_ptr  = NULL; 
   
   /* For new sequence */
   
   volatile uint32 sectorSize = 0, sectorAddr = 0, qmbTransactionLen = 0, sectorSizeDelta = 0;
 
   volatile uint32 dcphValidLen = 0;
   volatile uint32 revisedPacketLen = 0;
   volatile uint32 numOfQmbTransactions = 0, prod_data_buff_Addr = 0, prod_status_buff_Addr = 0, k = 0, startSectorAddr = 0;
   volatile uint32 readContextId = 0;
   volatile uint32 qmbPendingTid = 0;
   
   IpaHwZipPktSttsData_t pktStts = {0};

#ifdef UC_ZIP_LOGGING
   zip_log_s zip_log;
#endif /* UC_ZIP_LOGGING */

   zip_sm.dps_tx_cmdq_data_rd.value = 0;
   zip_sm.dcmpCtxID = 0;
   zip_sm.dcmpSectorId = 0;
   zip_sm.dcmpSectorListId = 0;
   zip_sm.fifo_cnt = 0;
   zip_sm.ipPacketContextPtr = NULL;
   
   //Note: Bam Fifo should reside in directly accessible memory (IPA SRAM)
   prod_data_desc_ptr = zip_sm.zip_prod_q[curr_processing_q].bam_fifo_base + \
                        zip_sm.zip_prod_q[curr_processing_q].ri;


   prod_status_desc_ptr = zip_sm.zip_prod_q[curr_processing_q].bam_fifo_base + \
                          (zip_sm.zip_prod_q[curr_processing_q].ri+1);


   
   
   /* DPS_TX_CMDQ Handling */
   /* Step 1 */  
   do
   {
      zip_sm.fifo_cnt = HWIO_INF(IPA_DPS_TX_CMDQ_COUNT ,FIFO_COUNT);
   }while(zip_sm.fifo_cnt == 0);
   
   /* Step 2 */
   HWIO_OUTF(IPA_DPS_TX_CMDQ_CMD, RD_REQ, 1);
   /* Verifying that read is valid */
   do
   {
      zip_sm.dps_tx_cmdq_data_rd.value = HWIO_IN(IPA_DPS_TX_CMDQ_DATA_RD_0);
#ifdef UC_ZIP_LOGGING
      zip_log.opcode = DPS_TX_CMDQ;
      zip_log.val    = zip_sm.dps_tx_cmdq_data_rd.value;
      zip_log_push(&zip_log);
#endif /* UC_ZIP_LOGGING */

      if ((zip_sm.dps_tx_cmdq_data_rd.def.cmdq_src_pipe_f == DCMP_SRC_PIPE) &&
          (zip_sm.prev_src_id == zip_sm.dps_tx_cmdq_data_rd.def.cmdq_src_id_f)
          )
      {
        // Pop Cmd
         HWIO_OUT(IPA_DPS_TX_CMDQ_CMD, 
                   (DCMP_DEST_PIPE << HWIO_SHFT(IPA_DPS_TX_CMDQ_CMD, CMD_CLIENT)) | 
                   HWIO_FMSK(IPA_DPS_TX_CMDQ_CMD, POP_CMD) | 
                   HWIO_FMSK(IPA_DPS_TX_CMDQ_CMD, RD_REQ) );
         zip_sm.num_stale_dps_tx_cmd_pops++;

         //Poll again on IPA_DPS_TX_CMDQ_COUNT::FIFO_COUNT until larger than 0
         do
         {
            zip_sm.fifo_cnt = HWIO_INF(IPA_DPS_TX_CMDQ_COUNT ,FIFO_COUNT);
         }while(zip_sm.fifo_cnt == 0);
         
      }

   }while( (zip_sm.dps_tx_cmdq_data_rd.def.cmdq_src_pipe_f != DCMP_SRC_PIPE) || 
           ((zip_sm.dps_tx_cmdq_data_rd.def.cmdq_src_pipe_f == DCMP_SRC_PIPE) && (zip_sm.prev_src_id == zip_sm.dps_tx_cmdq_data_rd.def.cmdq_src_id_f)) );

   HWIO_OUTF(IPA_DPS_TX_CMDQ_CMD, RD_REQ, 0);

   /* Step 3: Read context ID from DPS_TX*/
   zip_sm.dcmpCtxID = zip_sm.dps_tx_cmdq_data_rd.def.cmdq_ctx_id_f;
#ifdef UC_ZIP_LOGGING
   zip_log.opcode = CTX_ID;
   zip_log.val    = zip_sm.dcmpCtxID;
   zip_log_push(&zip_log);
#endif /* UC_ZIP_LOGGING */

   zip_sm.ipPacketContextPtr = (ipa_IpPacketContext*)zip_GetIpPacketPtr(zip_sm.dcmpCtxID);


   /* Ensure that the pkt context belongs to DCMP */
   if ((zip_sm.ipPacketContextPtr->ipv4Packet.sectors.src_pipe != DCMP_SRC_PIPE) ||
       (zip_sm.ipPacketContextPtr->ipv4Packet.sectors.dest_pipe != DCMP_DEST_PIPE)
      )
   {
      NOTIF_HandleSystemError((uint8_t)IPA_HW_ZIP_DEST_PIPE_MISMATCH_ERROR, 
                               IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
   }

   zip_sm.dcmpSectorListId = zip_sm.ipPacketContextPtr->ipv4Packet.sectors.sec_dcmp;
#ifdef UC_ZIP_LOGGING
   zip_log.opcode = SECTOR_LIST_ID;
   zip_log.val    = zip_sm.dcmpSectorListId;
   zip_log_push(&zip_log);
#endif /* UC_ZIP_LOGGING */
   
   zip_sm.prev_src_id = zip_sm.dps_tx_cmdq_data_rd.def.cmdq_src_id_f;
   
   /* Step 4 */
   HWIO_OUTF(IPA_RSRC_MNGR_DB_CFG, RSRC_ID_SEL, (zip_sm.dcmpSectorListId + 0x30)); /* 0x30 offset for getting list*/

   /* Step 5 */
   zip_sm.sentDataCountInBytes = 0;
   
   /* Data Sector Handling */
   sectorSize = 512;/* initialize for each packet*/
   prod_data_buff_Addr = prod_data_desc_ptr->ptr;
   prod_status_buff_Addr = prod_status_desc_ptr->ptr;
   HWIO_OUTF(IPA_UC_QMB_MISC, USER, DCMP_DEST_PIPE);

   do 
   {
      /* Make sure we have sectors to work with */
#ifdef UC_QDSS_ZIP_PROFILING
      HWIO_OUT(IPA_UC_EVENTS, QDSS_SECTOR_READY_CHECK_START);
#endif /* UC_QDSS_ZIP_PROFILING */
      while(1)
      {
         /* Step 1 */
         dcphValidLen = zip_sm.ipPacketContextPtr->ipv4Packet.length.dcph_valid_length;
         revisedPacketLen = zip_sm.ipPacketContextPtr->ipv4Packet.length.revised_packet_length;
         
         
         if((dcphValidLen - zip_sm.sentDataCountInBytes) >= 512)/* full sector is ready */
         {
            sectorSize = 512;
            break;
         }
         else if(dcphValidLen >= revisedPacketLen)/* partial last sector is ready */
         {
            sectorSize = revisedPacketLen - zip_sm.sentDataCountInBytes; 
            break;
         }
      }

      /* Step 2: Search for sector index */
      zip_sm.dcmpSectorId = HWIO_INF(IPA_RSRC_MNGR_DB_LIST_READ, RSRC_LIST_HEAD_RSRC);  
#ifdef UC_ZIP_LOGGING
      zip_log.opcode = SECTOR_ID;
      zip_log.val    = zip_sm.dcmpSectorId;
      zip_log_push(&zip_log);
#endif /* UC_ZIP_LOGGING */

      /* Step 3: Part of the sequence: Send qmb transaction */
#ifdef UC_QDSS_ZIP_PROFILING
      HWIO_OUT(IPA_UC_EVENTS, QDSS_SECTOR_DMAW_START);
#endif /* UC_QDSS_ZIP_PROFILING */

      startSectorAddr = 0x3000 + (0x200 * zip_sm.dcmpSectorId);
      
      sectorSizeDelta = sectorSize;
      numOfQmbTransactions = 0;
      sectorAddr = startSectorAddr;

      zip_memcpy_local2sys(sectorSize, sectorAddr, (prod_data_buff_Addr+zip_sm.sentDataCountInBytes));

#ifdef UC_QDSS_ZIP_PROFILING
      HWIO_OUT(IPA_UC_EVENTS, QDSS_SECTOR_DMAW_COMPLETED);
#endif /* UC_QDSS_ZIP_PROFILING */    
    
      zip_sm.sentDataCountInBytes += sectorSize;

      /* Step 4: Pop all commands from DPS_TX_CMDQ until SRC-ID of DATA_RD_0 changed or CMDQ is empty */
      // Set RD_REQ to 1 and rewrite CMD_CLIENT
      HWIO_OUT(IPA_DPS_TX_CMDQ_CMD, 
                ((DCMP_DEST_PIPE << HWIO_SHFT(IPA_DPS_TX_CMDQ_CMD, CMD_CLIENT)) | 
                 HWIO_FMSK(IPA_DPS_TX_CMDQ_CMD, RD_REQ)));
      while(0 != HWIO_INF(IPA_DPS_TX_CMDQ_COUNT ,FIFO_COUNT))
      {
         do
         {
            zip_sm.dps_tx_cmdq_data_rd.value = HWIO_IN(IPA_DPS_TX_CMDQ_DATA_RD_0);
         }while( (zip_sm.dps_tx_cmdq_data_rd.def.cmdq_src_pipe_f != DCMP_SRC_PIPE));

         readContextId  = zip_sm.dps_tx_cmdq_data_rd.def.cmdq_ctx_id_f;
         /* Checking if the cmd to pop is of the next packet - if yes no popping should be finished */
         if(readContextId  != zip_sm.dcmpCtxID)
         {  
            break;
         }
         // Pop Cmd
         HWIO_OUT(IPA_DPS_TX_CMDQ_CMD, 
                   (DCMP_DEST_PIPE << HWIO_SHFT(IPA_DPS_TX_CMDQ_CMD, CMD_CLIENT)) | 
                   HWIO_FMSK(IPA_DPS_TX_CMDQ_CMD, POP_CMD) | 
                   HWIO_FMSK(IPA_DPS_TX_CMDQ_CMD, RD_REQ) );
      }
      // Set RD_REQ to 0
      // By just rewritting the CMD_CLIENT field we can set RD_REQ field to 0
      HWIO_OUT(IPA_DPS_TX_CMDQ_CMD, (DCMP_DEST_PIPE << HWIO_SHFT(IPA_DPS_TX_CMDQ_CMD, CMD_CLIENT)));
   
      /* Step 5: Release sector */
      zip_release(DATA_SECTOR, DCMP_ENGINE_GRP, zip_sm.dcmpSectorId, zip_sm.dcmpSectorListId);

   } while (zip_sm.sentDataCountInBytes < revisedPacketLen);/* Until there are still sectors to work on - end of packet */
  
   //Update the length in the prod_desc
   prod_data_desc_ptr->size = revisedPacketLen;


   /* Cleanup sequence */
   zip_cleanup_seq(zip_sm.dcmpSectorListId, zip_sm.dcmpCtxID);
   
   //Construct the status report here
   if (zip_sm.zip_tx_pkt_status_enabled)
   {
     pktStts.ro_cycle_used = HWIO_INF(IPA_DCMP_RO_STATUS, IPA_DCMP_RO_CYCLE_USED);
     pktStts.rw_cycle_used = HWIO_INF(IPA_DCMP_RW_STATUS, IPA_DCMP_RW_CYCLE_USED);
     pktStts.tag_timer = HWIO_IN(IPA_TAG_TIMER);

     //Add the uC IRAM offset of 64K to the provided IRAM/DRAM local address
     zip_memcpy_local2sys(sizeof(pktStts), (IPA_UC_IRAM_OFFSET_INTERNAL | ((uint32_t)&pktStts)), prod_status_buff_Addr);
   }

   //polling on outstanding write cnt for qmb completion. This ensures that all the writes are completed
   //and we can signal Q6 to read from the destination buffer
   while (INP8(IPA_IPA_UC_QMB_STATUS+2) != QMB_STATUS_BYTE2_RST_VALUE);
   

   //Increment RI by 2 since we consumed two descriptors
   zip_sm.zip_prod_q[curr_processing_q].ri = (zip_sm.zip_prod_q[curr_processing_q].ri + 2)% 
                                              (zip_sm.zip_prod_q[curr_processing_q].bam_fifo_size);


   zip_prod_q_ri[curr_processing_q] = zip_sm.zip_prod_q[curr_processing_q].ri;

#ifdef UC_QDSS_ZIP_PROFILING
   HWIO_OUT(IPA_UC_EVENTS, QDSS_ZIP_TX_COMPLETE);
#endif /* UC_QDSS_ZIP_PROFILING */

   //If Q6 wants an immediate interrupt, it'll set the INT flag in the prod desc. Else run a timer
   if (prod_data_desc_ptr->flags & IPAIF_DESC_FLAG_INT)
   {
   //Trigger uc irq 2 to Q6
      zip_trigger_irq_to_Q6();
   }
   else if (FALSE == zip_sm.zip_q6_irq_coal_timer_running)
   {
      //Start Timer
      HWIO_OUTI(IPA_UC_TIMER_CTRL_n,1, (uint32_t) zip_sm.zip_tx_irq_coal_timer_val); 
      zip_sm.zip_q6_irq_coal_timer_running = TRUE;
      zip_sm.zip_q6_irq_pending = TRUE;
   }

   //Reset QMB VMID
   HWIO_OUTF(IPA_UC_QMB_MISC, USER, QMB_SID);
} /* zip_handle_tx */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void timer1Int_Handler(void) __irq
{
  notif_t newNotif = {IMPLICIT_CTXT,ZIP_IRQ_COAL_TIMER_EXPIRED,0,0};

  NOTIF_Push(newNotif, FALSE);    
}

#endif /* UC_FEATURE_ZIP_TX_WA */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void zip_process_q(void)
{
   IPAIF_Desc_t* desc_ptr       = NULL;
   uint8_t curr_processing_q = ZIP_MAX_Q_CNT;
   uint8_t prev_processed_q  = ZIP_MAX_Q_CNT;
   zip_return_type_e ret_val = ZIP_SUCCESS;
   bam_desc_type_e bam_desc_type = INVALID_DESC;

   //Count the number of descriptors we process at a time.
   //If there is a constant stream of zip work to do, we need to
   //post a command to self (and process them later). This is to ensure
   //that we relinquish CPU for other tasks to avoid any processing stalls
   zip_sm.num_desc_processed = 0;

   do
   {
#if 0 //Switch off LPQ Accm
      //Start/Restart the LPQ ACCM timer:
      //Condition 1: Data Descriptor && 
      //Condition 2: (HPQ || LPQ)
      if ((DATA_DESC == bam_desc_type) && 
          ((ZIP_HPQ == prev_processed_q) || (ZIP_LPQ == prev_processed_q))
         )
      {
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,zip_sm.lpq_accm_timer_val);
      }
#endif

      //Fetch the latest wi and select the Q to process
      curr_processing_q = zip_select_q_to_process();

      if ((ZIP_MAX_Q_CNT > curr_processing_q) &&
          (ZIP_MAX_DESC_PROCESSED_PER_NOTIF > zip_sm.num_desc_processed)
         )
      {
         //Note: Bam Fifo should reside in directly accessible memory (IPA SRAM)
         desc_ptr = zip_sm.zip_q[curr_processing_q].bam_fifo_base + \
                    zip_sm.zip_q[curr_processing_q].ri;

         //Validate Pipe states before proceeding with the request
         zip_check_ipa_endp_state();

         ret_val = zip_process_bam_desc(desc_ptr, 
                                   zip_sm.zip_q[curr_processing_q].cnsmr_pipe,
                                   curr_processing_q,
                                   &bam_desc_type);
         if (ZIP_ERROR == ret_val)
         {
            //For now using the existing error code. See if it warrants to have seperate err codes
            NOTIF_HandleSystemError((uint8_t)IPA_HW_DMA_ERROR, 
                                    IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);      
         }
         else if (ZIP_DELAY == ret_val)
         {
            //Processing is delayed, stop further processing
            break;
         }

#ifdef UC_QDSS_ZIP_PROFILING
         HWIO_OUT(IPA_UC_EVENTS, QDSS_REQ_PROG_TO_CMDQ);
#endif /* UC_QDSS_ZIP_PROFILING */ 

         prev_processed_q = curr_processing_q;

         zip_sm.zip_q[curr_processing_q].ri = (zip_sm.zip_q[curr_processing_q].ri + 1)% 
                                              (zip_sm.zip_q[curr_processing_q].bam_fifo_size);

         zip_sm.num_desc_processed++;

#ifdef UC_ENABLE_DEBUG_LOGGING
         gIpaStats.zipStats.zipQStats[curr_processing_q].num_bam_desc_processed++;
#endif /* UC_ENABLE_DEBUG_LOGGING */


#ifdef UC_FEATURE_ZIP_TX_WA
         /*Note that we need to cleanup the ACK-Entry Resource if we only injected 
           ICs. However in most cases, an IC will be followed by a zip request.
           So we can perform the TX handling and the resource release after the
           ZIP request is processed */

         if (DATA_DESC == bam_desc_type )
         {
            uint16_t ipa_clk_elapsed_time;
            uint16_t uc_timer3_rem_count;

            //Perform TX handling
            //Non-zip clients might have submitted some write transactions. 
            //Ensure that they are completed before we start the ZIP TX Write
            //Start uC IPA clock Timer for profiling the TX delay
            HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,UC_IPA_CLOCK_COUNT_VAL); 

            while (INP8(IPA_IPA_UC_QMB_STATUS+2) != QMB_STATUS_BYTE2_RST_VALUE); //Loop until OUTSTANDING_WR_CNT != 0
            uc_timer3_rem_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,3);
            HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,0); //Stop Timer

            NVIC_DisableInterrupts();
            zip_handle_tx(curr_processing_q);       
            NVIC_EnableInterrupts();

            //Compute the delay. Note that we do the profiling math after performing 
            //the TX WA in order to not delay the TX WA further
            ipa_clk_elapsed_time = UC_IPA_CLOCK_COUNT_VAL - uc_timer3_rem_count;

            zip_sm.zip_tx_start_delay_totaltime +=  ipa_clk_elapsed_time;

            if (zip_sm.zip_tx_start_delay_maxtime < ipa_clk_elapsed_time)
            {
               zip_sm.zip_tx_start_delay_maxtime = ipa_clk_elapsed_time;
            }
         }
#endif /* UC_FEATURE_ZIP_TX_WA */
      }
      else
      {
         //If we reached the max processing limit and still have work to do, post a notif to self
         if (curr_processing_q < ZIP_MAX_Q_CNT)
         {
            notif_t newNotif = {IMPLICIT_CTXT,ZIP_DOORBELL,ZIP_CONTINUE_Q_PROC,0};

            //Send notification to self
            NOTIF_Push(newNotif, TRUE);
           
         }
         else 
         {
           //No more Qs to process. Enable DBs and exit the loop
           zip_enable_q_dbs();
         }

         //Move to wait for DB state
         zip_sm.zip_sm_state = ZIP_STATE_RUN_WAIT_DB;

         //break out of the processing loop
         break;
      }
 
   }while(1);
          
} /* zip_process_q */


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void  zip_process_notification(const notif_t &curNotif)
{ 
   if (ZIP_DOORBELL == curNotif.type)
   {
     switch (curNotif.id)
     {
       case ZIP_INIT_MBOX_IDX:
       {
          //Q6 has updated the Init Cmd Info in DRAM and rung the db
          zip_sm.zip_q[ZIP_HPQ].cnsmr_pipe = zip_init_cmd_data.hpq_cnsmr_pipe_number;
          zip_sm.zip_q[ZIP_HPQ].prdcr_pipe = zip_init_cmd_data.hpq_prdcr_pipe_number;

          //Fifo is in IPA DRAM. Hence compute the correct address from the offset provided
          zip_sm.zip_q[ZIP_HPQ].bam_fifo_base = 
              (IPAIF_Desc_t*)(zip_init_cmd_data.hpq_cnsmr_bam_fifo_base_addr_ofst - IPA_UC_IRAM_OFFSET);

          zip_sm.zip_q[ZIP_HPQ].bam_fifo_size = zip_init_cmd_data.hpq_cnsmr_bam_fifo_size;

          //Reset ri and wi to handle SSR case where Q6 goes through a reset and 
          //calls zip init again
          zip_sm.zip_q[ZIP_HPQ].ri            = 0;  
          zip_sm.zip_q[ZIP_HPQ].wi            = 0;

          zip_sm.zip_q[ZIP_LPQ].cnsmr_pipe = zip_init_cmd_data.lpq_cnsmr_pipe_number;
          zip_sm.zip_q[ZIP_LPQ].prdcr_pipe = zip_init_cmd_data.lpq_prdcr_pipe_number;

          //Fifo is in IPA DRAM. Hence compute the correct address from the offset provided
          zip_sm.zip_q[ZIP_LPQ].bam_fifo_base = 
              (IPAIF_Desc_t*)(zip_init_cmd_data.lpq_cnsmr_bam_fifo_base_addr_ofst - IPA_UC_IRAM_OFFSET);

          zip_sm.zip_q[ZIP_LPQ].bam_fifo_size = zip_init_cmd_data.lpq_cnsmr_bam_fifo_size;

          //Reset ri and wi to handle SSR case where Q6 goes through a reset and 
          //calls zip init again
          zip_sm.zip_q[ZIP_LPQ].ri            = 0;  
          zip_sm.zip_q[ZIP_LPQ].wi            = 0;

          //Reset the LPQ and HPQ write indices to 0
          zip_Q_write_indices[ZIP_HPQ] = 0;
          zip_Q_write_indices[ZIP_LPQ] = 0;

          if (0 != zip_init_cmd_data.lpq_accm_timer_val)
          {
            zip_sm.lpq_accm_timer_val          = zip_init_cmd_data.lpq_accm_timer_val;
          }

#ifdef UC_FEATURE_ZIP_TX_WA
          zip_sm.zip_prod_q[ZIP_HPQ].cnsmr_pipe = zip_init_cmd_data.hpq_cnsmr_pipe_number;
          zip_sm.zip_prod_q[ZIP_HPQ].prdcr_pipe = zip_init_cmd_data.hpq_prdcr_pipe_number;

          //Fifo is in IPA DRAM. Hence compute the correct address from the offset provided
          zip_sm.zip_prod_q[ZIP_HPQ].bam_fifo_base = 
              (IPAIF_Desc_t*)(zip_init_cmd_data.hpq_prdcr_bam_fifo_base_addr_ofst - IPA_UC_IRAM_OFFSET);

          zip_sm.zip_prod_q[ZIP_HPQ].bam_fifo_size = zip_init_cmd_data.hpq_prdcr_bam_fifo_size;

          //Reset ri and wi to handle SSR case where Q6 goes through a reset and 
          //calls zip init again
          zip_sm.zip_prod_q[ZIP_HPQ].ri            = 0;  
          zip_sm.zip_prod_q[ZIP_HPQ].wi            = 0;
          zip_prod_q_wi[ZIP_HPQ]                   = 0;
          zip_prod_q_ri[ZIP_HPQ]                   = 0;

          zip_sm.zip_prod_q[ZIP_LPQ].cnsmr_pipe = zip_init_cmd_data.lpq_cnsmr_pipe_number;
          zip_sm.zip_prod_q[ZIP_LPQ].prdcr_pipe = zip_init_cmd_data.lpq_prdcr_pipe_number;

          //Fifo is in IPA DRAM. Hence compute the correct address from the offset provided
          zip_sm.zip_prod_q[ZIP_LPQ].bam_fifo_base = 
              (IPAIF_Desc_t*)(zip_init_cmd_data.lpq_prdcr_bam_fifo_base_addr_ofst - IPA_UC_IRAM_OFFSET);

          zip_sm.zip_prod_q[ZIP_LPQ].bam_fifo_size = zip_init_cmd_data.lpq_prdcr_bam_fifo_size;

          //Reset ri and wi to handle SSR case where Q6 goes through a reset and 
          //calls zip init again
          zip_sm.zip_prod_q[ZIP_LPQ].ri            = 0;  
          zip_sm.zip_prod_q[ZIP_LPQ].wi            = 0;
          zip_prod_q_wi[ZIP_LPQ]                   = 0;
          zip_prod_q_ri[ZIP_LPQ]                   = 0;

          //Store the flag that indicates if status packet needs to be generated
          zip_sm.zip_tx_pkt_status_enabled = zip_init_cmd_data.pkt_status_enabled;

          //Store the irq coal timer count value received from Q6
          zip_sm.zip_tx_irq_coal_timer_val =  zip_init_cmd_data.irq_coal_timer_val;

#endif /* UC_FEATURE_ZIP_TX_WA */

          //Move to wait for DB state
          zip_sm.zip_sm_state = ZIP_STATE_RUN_WAIT_DB;

          break;
       }

       case ZIP_HPQ_MBOX_IDX:
       case ZIP_LPQ_MBOX_IDX:
       case ZIP_CONTINUE_Q_PROC:
       {
          //Validate Pipe states before proceeding with the request
          //Note: HPG recommends performing this check upon the LPQ prioritization timer expiry
          //Instead of performing this check in timer expiry hdlr in IRQ ctxt, we'll perform it here
          //since from timer expiry hdlr we just fake a DB notification.
          zip_check_ipa_endp_state();

          if (ZIP_STATE_RUN_WAIT_DB == zip_sm.zip_sm_state)
          {
             zip_process_q();
          }
          break;
       }

       default:
          NOTIF_HandleSystemError((uint8_t)IPA_HW_INVALID_DOORBELL_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
          break;
     }
   }
   else if (ZIP_ACKQ_NON_EMPTY == curNotif.type)
   {
      if (ZIP_STATE_RUN_WAIT_ACKQ_NONEMPTY == zip_sm.zip_sm_state)
      {
         zip_process_q();
      }
#ifdef UC_ENABLE_DEBUG_LOGGING
      else
      {
        gIpaStats.zipStats.NumIgnoredAckqNonEmpty++;
      }
#endif // UC_ENABLE_DEBUG_LOGGING
   }
   else if (ZIP_ENGINE_ERROR == curNotif.type)
   {
      NOTIF_HandleSystemError(IPA_HW_ZIP_ENGINE_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
   }
#ifdef UC_FEATURE_ZIP_TX_WA
   else if (ZIP_IRQ_COAL_TIMER_EXPIRED == curNotif.type)
   {
      zip_sm.zip_q6_irq_coal_timer_running = FALSE;
      if (TRUE == zip_sm.zip_q6_irq_pending)
      {
         zip_trigger_irq_to_Q6();
      }
   }
#endif /* UC_FEATURE_ZIP_TX_WA */

} /* zip_process_notification */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void timer3Int_Handler(void) __irq
{
   notif_t newNotif = {IMPLICIT_CTXT,ZIP_DOORBELL,ZIP_LPQ_MBOX_IDX,0};

   //We can disable both doorbells since we fake a doorbell here
   DOORBELL_DisableIntMask(IPA_HW_ZIP_MBOX_GROUP, ZIP_MAILBOX_Q_MASK);

   //Fake a LPQ DB
   NOTIF_Push(newNotif, TRUE);

} /* timer3Int_Handler */


#endif //UC_FEATURE_ZIP
