/*=========================================================================*//**
    @file  ipa_power_collapse_uc.cpp

    @brief Power Collapse Code
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

/** include files **/
#include "global_defs.h"

#ifdef UC_FEATURE_POWER_COLLAPSE

#include "debug.h"
#include "nvic_drv.h"
#include "notif_mgr.h"
#include "ipa_power_collapse_uc.h"
#include "doorbell.h"
#include <string.h>
#include "qmb.h"

#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

//BAM defines
#define BAM_PIPE_CNT 20
#define BAM_EE_CNT  04

//Maximum number of registers that can be saved
#define IPA_PC_REG_DUMP_MAX_COUNT 796           // = num_gen_ipa_regs + num_bam_regs + num_imm_cmd_regs + sec_regs = 341 + 214 + 20 + 221

//Current set of registers to save
#define IPA_PC_NUM_REG_TO_SAVE    567

//Immediate command opcodes
#define LTE_DECIPH_INIT_OPCODE         1
#define LTE_DECIPH_CONFIG_OPCODE       2
#define IP_V4_FILTER_INIT_OPCODE       3
#define IP_V6_FILTER_INIT_OPCODE       4
#define IP_V4_NAT_INIT_OPCODE          5
#define LTE_KEYS_INIT_OPCODE           6
#define IP_V4_ROUTE_INIT_OPCODE        7
#define IP_V6_ROUTE_INIT_OPCODE        8
#define HDR_INIT_LOCAL_OPCODE          9
#define HDR_INIT_SYSTEM_OPCODE         10

//Command Queue addresses
#define IPA_PROC_UC_ACKQ_CMD           IPA_WRAPPER_BASE + 0x23198
#define IPA_UC_PROC_RX_CMDQ_CMD        IPA_WRAPPER_BASE + 0x23128
#define IPA_UC_PROC_RX_CMDQ_DATA_WR_0  IPA_WRAPPER_BASE + 0x23130
#define IPA_UC_PROC_RX_CMDQ_DATA_WR_1  IPA_WRAPPER_BASE + 0x23134
#define IPA_UC_PROC_RX_CMDQ_DATA_WR_2  IPA_WRAPPER_BASE + 0x23138

typedef enum {
   PC_IPA_BCR_ADDR,
   PC_IPA_IRQ_SRCS_MSK_EE_0_ADDR,
   PC_IPA_IRQ_EN_EE_0_ADDR,
   PC_IPA_IRQ_EOT_COAL_CFG_EE_0_ADDR,
   PC_IPA_IRQ_SRCS_MSK_EE_1_ADDR,
   PC_IPA_IRQ_EN_EE_1_ADDR,
   PC_IPA_IRQ_EOT_COAL_CFG_EE_1_ADDR,
   PC_IPA_IRQ_SRCS_MSK_EE_2_ADDR,
   PC_IPA_IRQ_EN_EE_2_ADDR,
   PC_IPA_IRQ_EOT_COAL_CFG_EE_2_ADDR,
   PC_IPA_IRQ_SRCS_MSK_EE_3_ADDR,
   PC_IPA_IRQ_EN_EE_3_ADDR,
   PC_IPA_IRQ_EOT_COAL_CFG_EE_3_ADDR,
   PC_IPA_GENERAL_CFG_1_ADDR,
   PC_IPA_GENERAL_CFG_2_ADDR,
   PC_IPA_ENDPOINT_CFG_ADDR,
   PC_IPA_FRAG_VALUES_ADDR,
   PC_IPA_REPLICATE_ADDR,
   PC_IPA_SPARE_REG_1_ADDR,
   PC_IPA_BAM_ACTIVATED_PORTS_ADDR,
   //TBD PC_IPA_DEBUG_REGS_ADDR,
   PC_IPA_UC_GENERAL_REGS_ADDR,
   PC_IPA_UC_EVENTS_REG_ADDR,
   //TBD PC_IPA_UC_INT_CTRL_REGS_ADDR,
   PC_ADDR_COUNT
} PC_ADDR_TYPE;

typedef enum {
   PC_IPA_IPV4_FILTER_INIT_VALUES_0_ADDR,
   PC_IPA_IPV4_FILTER_INIT_VALUES_1_ADDR,
   PC_IPA_IPV6_FILTER_INIT_VALUES_0_ADDR,
   PC_IPA_IPV6_FILTER_INIT_VALUES_1_ADDR,
   PC_IPA_IPV4_NAT_INIT_VALUES_0_ADDR,
   PC_IPA_IPV4_NAT_INIT_VALUES_1_ADDR,
   PC_IPA_IPV4_NAT_INIT_VALUES_2_ADDR,
   PC_IPA_IPV4_NAT_INIT_VALUES_3_ADDR,
   PC_IPA_IPV4_NAT_INIT_VALUES_4_ADDR,
   PC_IPA_IPV4_NAT_INIT_VALUES_5_ADDR,
   PC_IPA_IPV4_ROUTE_INIT_VALUES_0_ADDR,
   PC_IPA_IPV4_ROUTE_INIT_VALUES_1_ADDR,
   PC_IPA_IPV6_ROUTE_INIT_VALUES_0_ADDR,
   PC_IPA_IPV6_ROUTE_INIT_VALUES_1_ADDR,
   PC_IPA_HDR_INIT_LOCAL_VALUES_0_ADDR,
   PC_IPA_HDR_INIT_LOCAL_VALUES_1_ADDR,
   PC_IPA_HDR_INIT_SYSTEM_VALUES_ADDR,
   PC_IPA_LTE_DECIPH_INIT_VALUES_0_ADDR,
   PC_IPA_LTE_DECIPH_INIT_VALUES_1_ADDR,
   PC_IPA_IMM_CMD_ACCESS_PIPE_VALUES_ADDR,
   PC_IMM_CMD_ADDR_COUNT
} PC_IMM_CMD_ADDR_TYPE;

typedef enum {
   PC_IPA_IPV4_FILTER_INIT_CMD,
   PC_IPA_IPV6_FILTER_INIT_CMD,
   PC_IPA_IPV4_NAT_INIT_CMD,
   PC_IPA_IPV4_ROUTE_INIT_CMD,
   PC_IPA_IPV6_ROUTE_INIT_CMD,
   PC_IPA_HDR_INIT_LOCAL_CMD,
   PC_IPA_HDR_INIT_SYSTEM_CMD,
   PC_IPA_LTE_DECIPH_INIT_CMD,
   PC_IPA_IMM_CMD_COUNT
} PC_IPA_IMM_CMD_TYPE;

typedef enum {
   PC_IPA_BAM_CTRL_ADDR,
   PC_IPA_BAM_DESC_CNT_TRSHLD_ADDR,
   PC_IPA_BAM_IRQ_SRCS_MSK_ADDR,
   PC_IPA_BAM_IRQ_EN_ADDR,
   PC_IPA_BAM_TRUST_REG_ADDR,
   PC_IPA_BAM_CNFG_BITS_ADDR,
   PC_BAM_ADDR_COUNT
} PC_BAM_ADDR_TYPE;

typedef enum {
   PC_IPA_BAM_P_EVNT_DEST_ADDR_N_ADDR,
   PC_IPA_BAM_P_DATA_FIFO_ADDR_N_ADDR,
   PC_IPA_BAM_P_EVNT_GEN_TRSHLD_N_ADDR,
   PC_IPA_BAM_IRQ_SRCS_MSK_EE_N_ADDR,
   PC_IPA_BAM_PIPE_ATTR_EE_N_ADDR,
   PC_IPA_BAM_P_IRQ_EN_N_ADDR,
   PC_IPA_BAM_P_TRUST_REG_N_ADDR,
   PC_IPA_BAM_P_DESC_FIFO_ADDR_N_ADDR,
   PC_IPA_BAM_P_FIFO_SIZES_N_ADDR,
   PC_IPA_BAM_P_SW_OFSTS_N_ADDR,
   PC_IPA_BAM_P_EVNT_REG_N_ADDR,
   PC_IPA_BAM_P_CTRL_N_ADDR,
   PC_BAM_P_ADDR_COUNT
} PC_BAM_P_ADDR_TYPE;

#ifdef UC_FEATURE_PC_PROFILING
typedef struct {
   uint32_t PCSaveNum;              // Number of times PC Save Context is requested
   uint32_t PCSaveSuccess;          // Number of times PC Save Context is performed successfully 

   uint32_t PCSaveTotalTime;        // Accumulation of all context save time (for calculating average time taken)
   uint32_t PCSaveMaxTime;          // Maximum time taken to save context

   uint32_t PCRestoreNum;           // Number of times PC Restore Context is requested
   uint32_t PCRestoreSuccess;       // Number of times PC Restore Context is performed successfully 

   uint32_t PCRestoreTotalTime;     // Accumulation of all context restore time (for calculating average time taken)
   uint32_t PCRestoreMaxTime;       // Maximum time taken to restore context

   uint32_t PCCurrentState;   //PC_SAVE_CONTEXT_STATUS_SUCCESS identifies that we are in a state where we have saved the registers
                              //PC_RESTORE_CONTEXT_STATUS_SUCCESS indicates we have come out of PC and have successfully restored
                              //A value of 0 indicates that we never went into Power collapse
} IpaPCStats_t;
#endif /* UC_FEATURE_PC_PROFILING */ 

uint32_t ucDramBamStartIndex = 0;
uint32_t ipaBamActivatedPortsBeforePC = 0;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_status_to_sw_addr = 0;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_register_dump[IPA_PC_REG_DUMP_MAX_COUNT] = {0};

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_reg_dump_start_addr = 0;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_imm_cmd_reg_dump_start_addr = 0;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_sec_reg_dump_start_addr = 0;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_ipa_reg_dump_start_addr = 0;

PRAGMA_PLACE_DATA_IN_PCDATA
uint32_t pc_bam_reg_dump_start_addr = 0;

#ifdef UC_FEATURE_PC_PROFILING
PRAGMA_PLACE_DATA_IN_PCDATA
static IpaPCStats_t gIpaPCStats = {0};
#endif /* UC_FEATURE_PC_PROFILING */ 

//0xDEADDEAD indicates cold boot. 0xFADEFADE indicates IPA Power has been collapsed
uint32_t ipa_power_collapse_marker = 0xDEADDEAD;

//OPTIMIZE TODO: change END_ADDR to be the number of items(2 bytes) instead of end address or region.
// Current size:        (4+4)*18 = 144 bytes
// Post Change size:    (4+2)*18 = 108 bytes
// Diff: 36 bytes
uint32_t PC_ADDR_ARRAY [PC_ADDR_COUNT][2]  = 
{
  // START_ADDR,                    END_ADDR
  { IPA_WRAPPER_BASE + 0x000205B0, IPA_WRAPPER_BASE + 0x000205B0},  // PC_IPA_BCR_ADDR                      1 word
  { IPA_WRAPPER_BASE + 0x00021004, IPA_WRAPPER_BASE + 0x00021004},  // PC_IPA_IRQ_SRCS_MSK_EE_0_ADDR        END_ADDR - START_ADDR + 1 =  1 word
  { IPA_WRAPPER_BASE + 0x0002100C, IPA_WRAPPER_BASE + 0x0002100C},  // PC_IPA_IRQ_EN_EE_0_ADDR              1 word
  { IPA_WRAPPER_BASE + 0x00021014, IPA_WRAPPER_BASE + 0x00021014},  // PC_IPA_IRQ_EOT_COAL_CFG_EE_0_ADDR    1 word
  { IPA_WRAPPER_BASE + 0x00022004, IPA_WRAPPER_BASE + 0x00022004},  // PC_IPA_IRQ_SRCS_MSK_EE_1_ADDR        1 word
  { IPA_WRAPPER_BASE + 0x0002200C, IPA_WRAPPER_BASE + 0x0002200C},  // PC_IPA_IRQ_EN_EE_1_ADDR              1 word
  { IPA_WRAPPER_BASE + 0x00022014, IPA_WRAPPER_BASE + 0x00022014},  // PC_IPA_IRQ_EOT_COAL_CFG_EE_1_ADDR    1 word
  { IPA_WRAPPER_BASE + 0x00023004, IPA_WRAPPER_BASE + 0x00023004},  // PC_IPA_IRQ_SRCS_MSK_EE_2_ADDR        1 word
  { IPA_WRAPPER_BASE + 0x0002300C, IPA_WRAPPER_BASE + 0x0002300C},  // PC_IPA_IRQ_EN_EE_2_ADDR              1 word
  { IPA_WRAPPER_BASE + 0x00023014, IPA_WRAPPER_BASE + 0x00023014},  // PC_IPA_IRQ_EOT_COAL_CFG_EE_2_ADDR    1 word
  { IPA_WRAPPER_BASE + 0x00024004, IPA_WRAPPER_BASE + 0x00024004},  // PC_IPA_IRQ_SRCS_MSK_EE_3_ADDR        END_ADDR - START_ADDR + 1 =  1 word
  { IPA_WRAPPER_BASE + 0x0002400C, IPA_WRAPPER_BASE + 0x0002400C},  // PC_IPA_IRQ_EN_EE_3_ADDR              1 word
  { IPA_WRAPPER_BASE + 0x00024014, IPA_WRAPPER_BASE + 0x00024014},  // PC_IPA_IRQ_EOT_COAL_CFG_EE_3_ADDR    1 word                                                                    
  { IPA_WRAPPER_BASE + 0x00020030, IPA_WRAPPER_BASE + 0x0002006C},  // PC_IPA_GENERAL_CFG_1_ADDR            16 words
  { IPA_WRAPPER_BASE + 0x00020520, IPA_WRAPPER_BASE + 0x00020538},  // PC_IPA_GENERAL_CFG_2_ADDR            7 words
  { IPA_WRAPPER_BASE + 0x00020070, IPA_WRAPPER_BASE + 0x0002050C},  // PC_IPA_ENDPOINT_CFG_ADDR             296 words
  { IPA_WRAPPER_BASE + 0x000205D0, IPA_WRAPPER_BASE + 0x000205D0},  // PC_IPA_FRAG_VALUES_ADDR              1 word
  { IPA_WRAPPER_BASE + 0x00023088, IPA_WRAPPER_BASE + 0x00023088},  // TODO PC_IPA_REPLICATE_ADDR           1 word
  { IPA_WRAPPER_BASE + 0x00023090, IPA_WRAPPER_BASE + 0x00023090},  // TODO PC_IPA_SPARE_REG_1_ADDR         1 word
                                                                    // Needed for Packet_init_ex opcode after wakeup
                                                                    //                                      
  { IPA_WRAPPER_BASE + 0x000205D4, IPA_WRAPPER_BASE + 0x000205D4},  // PC_IPA_BAM_ACTIVATED_PORTS_ADDR      1 word
  //      { 0x00023028, 0x000230B4},  // TBD PC_IPA_DEBUG_REGS_ADDR
  { IPA_WRAPPER_BASE + 0x00038000, IPA_WRAPPER_BASE + 0x0003800C},  // PC_IPA_UC_GENERAL_REGS_ADDR          4 words
  { IPA_WRAPPER_BASE + 0x00038600, IPA_WRAPPER_BASE + 0x00038600}   // PC_IPA_UC_EVENTS_REG_ADDR            1 word
  //      { 0x00038300, 0x00038418},  // TBD PC_IPA_UC_INT_CTRL_REGS_ADDR
}; // Total = 341 words

//OPTIMIZE TODO: change END_ADDR to be the number of items instead of end address or region.
// Current size:        (4+4+4)*20 = 240 bytes
// Post Change size:    (4+1+4)*20 = 180 bytes
// Diff: 60 bytes
uint32_t PC_IMM_CMD_INFO_ARRAY [PC_IMM_CMD_ADDR_COUNT][3]  = 
{
  // START_ADDR,                   END_ADDR,                      SIZE_FIELD_MASK 
  // SIZE_FIELD_MASK is used to MASK out size parameter and pass that as 0 during Imm-Cmd Restore
  { IPA_WRAPPER_BASE + 0x00020564, IPA_WRAPPER_BASE + 0x00020564, 0xFFFFFFFF},  // PC_IPA_IPV4_FILTER_INIT_VALUES_0_ADDR,               1 word
  { IPA_WRAPPER_BASE + 0x00020568, IPA_WRAPPER_BASE + 0x00020568, 0xFFFFF000},  // PC_IPA_IPV4_FILTER_INIT_VALUES_1_ADDR,               1 word
  { IPA_WRAPPER_BASE + 0x0002056C, IPA_WRAPPER_BASE + 0x0002056C, 0xFFFFFFFF},  // PC_IPA_IPV6_FILTER_INIT_VALUES_0_ADDR,               1 word
  { IPA_WRAPPER_BASE + 0x00020570, IPA_WRAPPER_BASE + 0x00020570, 0xFFFFF000},  // PC_IPA_IPV6_FILTER_INIT_VALUES_1_ADDR,               1 word
  { IPA_WRAPPER_BASE + 0x00020574, IPA_WRAPPER_BASE + 0x00020574, 0xFFFFFFFF},  // PC_IPA_IPV4_NAT_INIT_VALUES_0_ADDR,                  1 word
  { IPA_WRAPPER_BASE + 0x00020578, IPA_WRAPPER_BASE + 0x00020578, 0xFFFFFFFF},  // PC_IPA_IPV4_NAT_INIT_VALUES_1_ADDR,                  1 word
  { IPA_WRAPPER_BASE + 0x0002057C, IPA_WRAPPER_BASE + 0x0002057C, 0xFFFFFFFF},  // PC_IPA_IPV4_NAT_INIT_VALUES_2_ADDR,                  1 word
  { IPA_WRAPPER_BASE + 0x00020580, IPA_WRAPPER_BASE + 0x00020580, 0xFFFFFFFF},  // PC_IPA_IPV4_NAT_INIT_VALUES_3_ADDR,                  1 word
  { IPA_WRAPPER_BASE + 0x00020584, IPA_WRAPPER_BASE + 0x00020584, 0xFFFFFFFF},  // PC_IPA_IPV4_NAT_INIT_VALUES_4_ADDR,                  1 word
  { IPA_WRAPPER_BASE + 0x00020588, IPA_WRAPPER_BASE + 0x00020588, 0xFFFFFFFF},  // PC_IPA_IPV4_NAT_INIT_VALUES_5_ADDR,                  1 word
  { IPA_WRAPPER_BASE + 0x0002058C, IPA_WRAPPER_BASE + 0x0002058C, 0xFFFFFFFF},  // PC_IPA_IPV4_ROUTE_INIT_VALUES_0_ADDR,                1 word
  { IPA_WRAPPER_BASE + 0x00020590, IPA_WRAPPER_BASE + 0x00020590, 0xFFFFF000},  // PC_IPA_IPV4_ROUTE_INIT_VALUES_1_ADDR,                1 word
  { IPA_WRAPPER_BASE + 0x00020594, IPA_WRAPPER_BASE + 0x00020594, 0xFFFFFFFF},  // PC_IPA_IPV6_ROUTE_INIT_VALUES_0_ADDR,                1 word
  { IPA_WRAPPER_BASE + 0x00020598, IPA_WRAPPER_BASE + 0x00020598, 0xFFFFF000},  // PC_IPA_IPV6_ROUTE_INIT_VALUES_1_ADDR,                1 word
  { IPA_WRAPPER_BASE + 0x0002059C, IPA_WRAPPER_BASE + 0x0002059C, 0xFFFFFFFF},  // PC_IPA_HDR_INIT_LOCAL_VALUES_0_ADDR,                 1 word
  { IPA_WRAPPER_BASE + 0x000205A4, IPA_WRAPPER_BASE + 0x000205A4, 0xFFFFF000},  // PC_IPA_HDR_INIT_LOCAL_VALUES_1_ADDR,                 1 word
  { IPA_WRAPPER_BASE + 0x000205A8, IPA_WRAPPER_BASE + 0x000205A8, 0xFFFFFFFF},  // PC_IPA_HDR_INIT_SYSTEM_VALUES_ADDR,                  1 word
  { IPA_WRAPPER_BASE + 0x000220C0, IPA_WRAPPER_BASE + 0x000220C0, 0xFFFFFFFF},  // PC_IPA_LTE_DECIPH_INIT_VALUES_0_ADDR,                1 word
  { IPA_WRAPPER_BASE + 0x000220C4, IPA_WRAPPER_BASE + 0x000220C4, 0xFFFFFFFF},  // PC_IPA_LTE_DECIPH_INIT_VALUES_1_ADDR,                1 word
  { IPA_WRAPPER_BASE + 0x000205AC, IPA_WRAPPER_BASE + 0x000205AC, 0xFFFFFFFF}   // PC_IPA_IMM_CMD_ACCESS_PIPE_VALUES_ADDR,              1 word
}; // Total = 20 words

//OPTIMIZE TODO: REG_COUNT can be contained in 1 byte, IMM_CMD_OPCODE can be contained in 1 byte
// Current size:        (4+4)*8 =   64 bytes
// Post Change size:    (1+1)*8 =   16 bytes     
// Diff: 48 bytes
uint32_t PC_IMM_CMD_RESTORE_INFO [PC_IPA_IMM_CMD_COUNT][2] = 
{
  // REG COUNT Containing Imm Cmd Related Info, IMM CMD OPCODE
  { 2 , IP_V4_FILTER_INIT_OPCODE },  // PC_IPA_IPV4_FILTER_INIT_CMD,
  { 2 , IP_V6_FILTER_INIT_OPCODE },  // PC_IPA_IPV6_FILTER_INIT_CMD,
  { 6 , IP_V4_NAT_INIT_OPCODE    },  // PC_IPA_IPV4_NAT_INIT_CMD,
  { 2 , IP_V4_ROUTE_INIT_OPCODE  },  // PC_IPA_IPV4_ROUTE_INIT_CMD,
  { 2 , IP_V6_ROUTE_INIT_OPCODE  },  // PC_IPA_IPV6_ROUTE_INIT_CMD,
  { 2 , HDR_INIT_LOCAL_OPCODE    },  // PC_IPA_HDR_INIT_LOCAL_CMD,
  { 1 , HDR_INIT_SYSTEM_OPCODE   },  // PC_IPA_HDR_INIT_SYSTEM_CMD,
  { 2 , LTE_DECIPH_INIT_OPCODE   }   // PC_IPA_LTE_DECIPH_INIT_CMD,
};

//OPTIMIZE TODO: END_ADDR should be of a small data type per the number of items, instead of 32bit address.
// Current size:        (4+4)*12 =  48 bytes 
// Post Change size:    (6*4)+6 =   30 bytes (if the number of items is < 255 )
// Diff: 18 bytes
uint32_t PC_BAM_ADDR_ARRAY [PC_BAM_ADDR_COUNT][2]  = 
{
  // START_ADDR,                   END_ADDR
  { IPA_WRAPPER_BASE + 0x00004000, IPA_WRAPPER_BASE + 0x00004000},  // PC_IPA_BAM_CTRL_ADDR             1 word
  { IPA_WRAPPER_BASE + 0x00004008, IPA_WRAPPER_BASE + 0x00004008},  // PC_IPA_BAM_DESC_CNT_TRSHLD_ADDR  1 word
  { IPA_WRAPPER_BASE + 0x00004010, IPA_WRAPPER_BASE + 0x00004010},  // PC_IPA_BAM_IRQ_SRCS_MSK_ADDR     1 word
  { IPA_WRAPPER_BASE + 0x0000401C, IPA_WRAPPER_BASE + 0x0000401C},  // PC_IPA_BAM_IRQ_EN_ADDR           1 word
  { IPA_WRAPPER_BASE + 0x00004070, IPA_WRAPPER_BASE + 0x00004070},  // PC_IPA_BAM_TRUST_REG_ADDR        1 word
  { IPA_WRAPPER_BASE + 0x0000407C, IPA_WRAPPER_BASE + 0x0000407C}   // PC_IPA_BAM_CNFG_BITS_ADDR        1 word
}; //total = 6 words

//OPTIMIZE TODO: PER_N_OFST could be possibly stored in 2 bytes, NumOfPipes/EE could be stored in 1 byte
// Current size:        (4*3)*12 =  144 bytes
// Post Change size:    (4*12)+(2*12)+(1*12) = 84 bytes
// Diff: 60 bytes
uint32_t PC_BAM_P_ADDR_ARRAY [PC_BAM_P_ADDR_COUNT][3]  = 
{
  // START_ADDR,                   PER_N_OFST, NumOfPipes/EE (N)                                                    
  // BAM2BAM Pipes
  { IPA_WRAPPER_BASE + 0x0000582C, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_EVNT_DEST_ADDR_N_ADDR    20 words
  { IPA_WRAPPER_BASE + 0x00005824, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_DATA_FIFO_ADDR_N_ADDR    20 words
  { IPA_WRAPPER_BASE + 0x00005828, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_EVNT_GEN_TRSHLD_N_ADDR   20 words
  // System or BAM2BAM pipes                                 
  { IPA_WRAPPER_BASE + 0x00004804, 0x00000080, BAM_EE_CNT   },  // PC_IPA_BAM_IRQ_SRCS_MSK_EE_N_ADDR     4 words
  { IPA_WRAPPER_BASE + 0x0000480C, 0x00000080, BAM_EE_CNT   },  // PC_IPA_BAM_PIPE_ATTR_EE_N_ADDR        4 words    
  { IPA_WRAPPER_BASE + 0x00005018, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_IRQ_EN_N_ADDR            20 words
  { IPA_WRAPPER_BASE + 0x00005030, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_TRUST_REG_N_ADDR         20 words
  { IPA_WRAPPER_BASE + 0x0000581C, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_DESC_FIFO_ADDR_N_ADDR    20 words
  { IPA_WRAPPER_BASE + 0x00005820, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_FIFO_SIZES_N_ADDR        20 words
  { IPA_WRAPPER_BASE + 0x00005800, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_SW_OFSTS_N_ADDR          20 words
  { IPA_WRAPPER_BASE + 0x00005818, 0x00001000, BAM_PIPE_CNT },  // PC_IPA_BAM_P_EVNT_REG_N_ADDR          20 words
  { IPA_WRAPPER_BASE + 0x00005000, 0x00001000, BAM_PIPE_CNT }   // PC_IPA_BAM_P_CTRL_N_ADDR              20 words
}; //total = 208 words

//OPTIMIZE TODO: contain PER_N_OFST in 2 bytes, contain HalfWord in 1 byte
// Current size:        (4+4+4)*4 = 48 bytes
// Post Change size:    (4+2+1)*4 = 28 bytes
// Diff: 20 bytes
 
// 16 bit BAM_P_SW_OFSTSn. SW_DESC_OFST[15:0] need to be copied to 4 registers
// BAM_P_RETR_CNTXT_n.RETR_DESC_OFST[31:16]
// BAM_P_SI_CNTXT_n.SI_DESC_OFST[15:0]
// BAM_P_DF_CNTXT_n.DF_DESC_OFST[15:0]
// BAM_P_SW_OFSTSn.SW_DESC_OFST[15:0]
uint32_t PC_BAM_P_BLOCK_POINTER_ADDR_ARRAY [4][3]  = 
{
  // START_ADDR,                   PER_N_OFST, HalfWord (0- lower, 1-Upper)                                                    
  { IPA_WRAPPER_BASE + 0x00005800, 0x00001000, 0 },  // PC_IPA_BAM_P_SW_OFSTS_N_ADDR
  { IPA_WRAPPER_BASE + 0x00005834, 0x00001000, 1 },  // PC_IPA_BAM_P_RETR_CNTXT_N_ADDR
  { IPA_WRAPPER_BASE + 0x00005838, 0x00001000, 0 },  // PC_IPA_BAM_P_SI_CNTXT_N_ADDR
  { IPA_WRAPPER_BASE + 0x00005830, 0x00001000, 0 }   // PC_IPA_BAM_P_DF_CNTXT_N_ADDR
};

//OPTIMIZE TODO: contain PER_N_OFST in 1 byte, contain NumOfSMR/S2VR in 1 byte
// Current size:        (4+4+4)*8 = 96 bytes
// Post Change size:    (4+1+1)*8 = 48 bytes
// Diff: 48 bytes
uint32_t PC_VMIDMT_NS_ADDR_ARRAY [PC_VMIDMT_NS_ADDR_COUNT][3]  = {
                                                   // START_ADDR, PER_N_OFST, NumOfSMR/S2VR (N)                                                    
                                                    { 0x00019000, 0x00000000,                 1},  // PC_IPA_VMIDMT_CR0_ADDR            1 word
                                                    { 0x00019008, 0x00000000,                 1},  // PC_IPA_VMIDMT_CR2_ADDR            1 word
                                                    { 0x00019010, 0x00000000,                 1},  // PC_IPA_VMIDMT_ACR_ADDR            1 word
                                                    { 0x00019090, 0x00000000,                 1},  // PC_IPA_VMIDMT_VMIDMTCR0_ADDR      1 word
                                                    { 0x0001909C, 0x00000000,                 1},  // PC_IPA_VMIDMT_VMIDMTACR_ADDR      1 word
                                                    { 0x00019800, 0x00000004, MAX_SMR_REGISTERS},  // PC_IPA_VMIDMT_SMR_N_ADDR          32 words
                                                    { 0x00019C00, 0x00000004, MAX_SMR_REGISTERS},  // PC_IPA_VMIDMT_S2VR_N_ADDR         32 words
                                                    { 0x00019E00, 0x00000004, MAX_SMR_REGISTERS}   // PC_IPA_VMIDMT_AS2VR_N_ADDR        32 words
}; // Total = 101 words

//OPTIMIZE TODO: contain END_ADDR in 1 byte
// Current size:        (4+4)*2 = 16 bytes
// Post Change size:    (4+1)*2 = 10 bytes
// Diff: 6 bytes
uint32_t PC_VMIDMT_MSA_ADDR_ARRAY [PC_VMIDMT_MSA_ADDR_COUNT][2]  = {
                                                   // START_ADDR, END_ADDR
                                                    { 0x00019494, 0x00019494},  // PC_IPA_VMIDMT_MCR_ADDR       1 word
                                                    { 0x00019480, 0x00019480},  // PC_IPA_VMIDMT_MSDR0_ADDR     1 word
}; // Total = 2 words

//OPTIMIZE TODO: contain PER_N_OFST in 1 byte, contain NumOfRegions in 1 byte
// Current size:        (4+4+4)*4 = 48 bytes
// Post Change size:    (4+1+1)*4 = 24 bytes
// Diff: 24 bytes
uint32_t PC_XPU_NS_ADDR_ARRAY [PC_XPU_NS_ADDR_COUNT][3]  = {
                                                   // START_ADDR, PER_N_OFST, NumOfRegions (N)  
                                                    { 0x00002080, 0x00000000,              1},  // PC_IPA_XPU_CR_ADDR           1 word
                                                    { 0x00002200, 0x00000080, NUM_OF_REGIONS},  // PC_IPA_XPU_RGN_RACR_N_ADDR   38 words
                                                    { 0x000020A0, 0x00000000,              1},  // PC_IPA_XPU_RPU_ACR_ADDR      1 word
                                                    { 0x00002250, 0x00000080, NUM_OF_REGIONS}   // PC_IPA_XPU_RGN_SCR_N_ADDR    38 words
                                                    /*NOTE: The order of save/restore PC_IPA_XPU_RPU_ACR_ADDR and PC_IPA_XPU_RGN_RACR_N_ADDR was swapped
                                                      to prevent a window where RPM's access to mailbox would result in a violation */
}; // Total = 78

//OPTIMIZE TODO: //OPTIMIZE TODO: contain PER_N_OFST in 1 byte, contain NumOfRegions in 1 byte
// Current size:        (4+4+4)*2 = 24 bytes
// Post Change size:    (4+1+1)*2 = 12 bytes
// Diff: 12 bytes
uint32_t PC_XPU_MSA_ADDR_ARRAY [PC_XPU_MSA_ADDR_COUNT][3]  = {
                                                   // START_ADDR, PER_N_OFST, NumOfRegions (N) 
                                                    { 0x00002100, 0x00000000,              1},  // PC_IPA_XPU_MCR_ADDR          1 word
                                                    { 0x00002254, 0x00000080, NUM_OF_REGIONS}   // PC_IPA_XPU_RGN_MCR_N_ADDR    38 words
}; // Total = 39 words

void ipa_pc_security_reconfig (void)
{
   int i, j, temp, index;  
   uint32_t temp_start_addr, temp_end_addr;
   uint32_t per_N_offset;
   uint32_t numOfElements;
   uint32_t numNsSmrG; 
   uint32_t dummy_transaction;

   // Restoring Security (VMIDMT/XPU) related registers from UC DRAM  
   index = 0;

   // Restoring Required VMID for UC transactions. It will be same as one driven on QRIB 
   gReqdUCVmid = in_dword(pc_sec_reg_dump_start_addr);
   index ++;

   // Configuring UC PC Related Security Control registers to drive VMID
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_VMID_ADDR,gReqdUCVmid);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR,0x0);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x1);

   //Reading back registers for UC read coverage
   temp = in_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_VMID_ADDR);
   temp = in_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR);
   temp = in_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR);

   //Reading Number of Non-Secure SMR/S2VR registers from IPA_VMIDMT_IDR0_ADDR
   temp = in_dword(IPA_VMIDMT_IDR0_ADDR + IPA_uC_S_START_ADDR_TO_IPA_CNOC);                   //OPTIMIZE TODO: Avoid this calc; calc addr statically.
   numNsSmrG = (temp & 0x000000FF);

   //ReStoring Non-Secure VMIDMT configuration registers from UC DRAM
   for(i=0;i< PC_VMIDMT_NS_ADDR_COUNT;i++){
      temp_start_addr = PC_VMIDMT_NS_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;    //OPTIMIZE TODO: Add the 'start addr' statically. 
      per_N_offset    = PC_VMIDMT_NS_ADDR_ARRAY[i][1];
      numOfElements   = PC_VMIDMT_NS_ADDR_ARRAY[i][2];

      for(j = 0; (j < numOfElements)&&(j < numNsSmrG); j+=1, index++){
         temp = in_dword(0x4*index + pc_sec_reg_dump_start_addr);
         out_dword(temp_start_addr + j*per_N_offset, temp); 
      }
   }

   // Configuring UC PC Related Security Control registers to drive MSA
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR,0x1);

   // ReStoring MSA domain VMIDMT configuration registers from UC DRAM
   for(i=0;i<PC_VMIDMT_MSA_ADDR_COUNT ;i++){
      temp_start_addr = PC_VMIDMT_MSA_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC; //OPTIMIZE TODO: Add the 'start addr' statically.
      temp_end_addr   = PC_VMIDMT_MSA_ADDR_ARRAY[i][1] + IPA_uC_S_START_ADDR_TO_IPA_CNOC; //OPTIMIZE TODO: Add the 'start addr' statically.

      for(j = temp_start_addr; j <= temp_end_addr; j+=4, index++){
        temp = in_dword(0x4*index + pc_sec_reg_dump_start_addr);
        out_dword(j,temp); 
      }
   }

   //Disabling UC EXT PPB control registers 
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x0);

   // Configuring UC PC Related Security Control registers to drive VMID
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_VMID_ADDR,gReqdUCVmid);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR,0x0);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x1);

   //ReStoring Non-Secure XPU configuration registers from UC DRAM
   for(i=0;i< PC_XPU_NS_ADDR_COUNT;i++){
      temp_start_addr = PC_XPU_NS_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;   //OPTIMIZE TODO: Add the 'start addr' statically.
      per_N_offset    = PC_XPU_NS_ADDR_ARRAY[i][1];
      numOfElements   = PC_XPU_NS_ADDR_ARRAY[i][2];

      for(j = 0; j < numOfElements; j+=1, index++){
         temp = in_dword(0x4*index + pc_sec_reg_dump_start_addr);
         out_dword(temp_start_addr + j*per_N_offset, temp); 
      }
   }

   // Configuring UC PC Related Security Control registers to drive MSA
   // TODO: Why is this section different from the HPG item# 10?
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR,0x1);

   // ReStoring MSA domain XPU configuration registers from UC DRAM
   for(i=0;i<PC_XPU_MSA_ADDR_COUNT ;i++){
      temp_start_addr = PC_XPU_MSA_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;  //OPTIMIZE TODO: Add the 'start addr' statically.
      per_N_offset    = PC_XPU_MSA_ADDR_ARRAY[i][1];
      numOfElements   = PC_XPU_MSA_ADDR_ARRAY[i][2];

      for(j = 0; j < numOfElements; j+=1, index++){
         temp = in_dword(0x4*index + pc_sec_reg_dump_start_addr);
         out_dword(temp_start_addr + j*per_N_offset, temp); 
      }
   }

   //Disabling UC EXT PPB control registers 
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x0);

   //Writing 0x1D (29) as ID for UC IPA accesses bit[8] needs to be 1 
   HWIO_IPA_UC_QMB_MISC_OUTM(HWIO_IPA_UC_QMB_MISC_USER_BMSK, 0x11D);

   //Issuing dummy QMB "non-posted" (blocking) Read for VMID SLaveway to capture UC VMID for further transaction
   QMB_TransferBlocking(0x0, (uint32_t)&dummy_transaction, sizeof(dummy_transaction), QMB_OPERATION_READ);

   HWIO_IPA_UC_QMB_MISC_OUTM(HWIO_IPA_UC_QMB_MISC_USER_BMSK, 0);
}// end of ipa_pc_security_reconfig


// Task to perform reconfiguration of general IPA registers
void ipa_pc_gen_reconfig (void)
{
   uint32_t i, j, temp, index = 0;  
   uint32_t temp_start_addr, temp_end_addr;

   // Restoring IPA registers from UC DRAM
   for(i=0;i< PC_ADDR_COUNT;i++){
      temp_start_addr = PC_ADDR_ARRAY[i][0];
      temp_end_addr   = PC_ADDR_ARRAY[i][1];

      for(j = temp_start_addr; j <= temp_end_addr; j+=4, index++){
         temp = in_dword((0x4*index + pc_ipa_reg_dump_start_addr)); 
         if(i == PC_IPA_BAM_ACTIVATED_PORTS_ADDR){ // Dont restore BAM_ACTIVATED_PORTS value.. use it during PC_IPA_BAM_P_EVNT_REG_N_ADDR configuration
            ipaBamActivatedPortsBeforePC  = temp;
         }
         else{
            out_dword(j,temp);
         }
      }
   }

   //Store the BAM register start index in a global. We will switch to configuring table before the BAM config happens
   //Reason for this?
   ucDramBamStartIndex = index;

}// end of  ipa_pc_gen_reconfig 


// Task to perform reconfiguration of general BAM registers
void ipa_pc_bam_reconfig (void)
{
   uint32 i, j, k, temp, index=0;  
   uint32_t temp_start_addr, temp_end_addr;
   uint32_t per_N_offset;
   uint32_t numOfElements;
   uint32_t reqBamPCtrl [BAM_PIPE_CNT];
   uint32_t pipe_sw_desc_ofst [BAM_PIPE_CNT];
   uint32_t pipe_desc_fifo_peer_ofst [BAM_PIPE_CNT];
   uint32_t pointerUpdAddr, pointerUpdPerNOffset, pointerUpdHalfWord;

   // Restoring BAM registers from UC DRAM
   for(i=0;i< PC_BAM_ADDR_COUNT;i++){
      temp_start_addr = PC_BAM_ADDR_ARRAY[i][0];
      temp_end_addr   = PC_BAM_ADDR_ARRAY[i][1];

      for(j = temp_start_addr; j <= temp_end_addr; j+=4, index++){
         temp = in_dword((0x4*index + pc_bam_reg_dump_start_addr)); 
         out_dword(j,temp);
      }
   }

   // Restoring BAM per pipe or per EE registers from UC DRAM
   for(i=0;i< PC_BAM_P_ADDR_COUNT;i++)
   {
      temp_start_addr = PC_BAM_P_ADDR_ARRAY[i][0];
      per_N_offset    = PC_BAM_P_ADDR_ARRAY[i][1];
      numOfElements   = PC_BAM_P_ADDR_ARRAY[i][2];

      for(j = 0; j < numOfElements ; j+=1, index++){
         temp = in_dword((0x4*index + pc_bam_reg_dump_start_addr)); 

         if (i == PC_IPA_BAM_P_SW_OFSTS_N_ADDR){
            // 16 bit BAM_P_SW_OFSTSn. SW_DESC_OFST[15:0] need to be copied to 4 registers
            // BAM_P_RETR_CNTXT_n.RETR_DESC_OFST[31:16]
            // BAM_P_SI_CNTXT_n.SI_DESC_OFST[15:0]
            // BAM_P_DF_CNTXT_n.DF_DESC_OFST[15:0]
            // BAM_P_SW_OFSTSn.SW_DESC_OFST[15:0]
            for(k=0; k<4; k++){
              pointerUpdAddr        = PC_BAM_P_BLOCK_POINTER_ADDR_ARRAY[k][0];
              pointerUpdPerNOffset  = PC_BAM_P_BLOCK_POINTER_ADDR_ARRAY[k][1];
              pointerUpdHalfWord    = PC_BAM_P_BLOCK_POINTER_ADDR_ARRAY[k][2];
              out_dword(pointerUpdAddr + j*pointerUpdPerNOffset,(temp&0xFFFF)<<(16*pointerUpdHalfWord));
            }
            pipe_sw_desc_ofst[j] = temp & 0xFFFF;

         } //if (i == PC_IPA_BAM_P_SW_OFSTS_N_ADDR)
         else if (i == PC_IPA_BAM_P_CTRL_N_ADDR)
         {
            // Writing BAM_P_CTRL[1] at the end   
            out_dword(temp_start_addr + j*per_N_offset,temp&0xFFFFFFFD);
            reqBamPCtrl[j] = temp;
       
         } // else if (i == PC_IPA_BAM_P_CTRL_N_ADDR)
         else if (i == PC_IPA_BAM_P_EVNT_REG_N_ADDR){
            // Saving configured value of P_DESC_FIFO_PEER_OFST
            pipe_desc_fifo_peer_ofst[j] = temp & 0xFFFF;
            // out_dword(temp_start_addr + j*per_N_offset,temp); This write is redundant as BAM_NDP doesnt allow write to EVNT_REG till pipe is enabled
         } // else if (i == PC_IPA_BAM_P_EVNT_REG_N_ADDR)
         else{
            out_dword(temp_start_addr + j*per_N_offset,temp);
         }

      }// for(j = 0; j < numOfElements ; j+=1, index++)
   }// for(i=0;i< PC_BAM_P_ADDR_COUNT;i++)

   // Enabling BAM pipe by setting BAM_P_CTRL[1] at end
   temp_start_addr = PC_BAM_P_ADDR_ARRAY[PC_IPA_BAM_P_CTRL_N_ADDR][0];
   per_N_offset    = PC_BAM_P_ADDR_ARRAY[PC_IPA_BAM_P_CTRL_N_ADDR][1];
   numOfElements   = PC_BAM_P_ADDR_ARRAY[PC_IPA_BAM_P_CTRL_N_ADDR][2];

   for(j = 0; j < numOfElements ; j+=1){
      out_dword(temp_start_addr + j*per_N_offset, reqBamPCtrl[j]);
   }

   // For System-BAM pipes, issuing Descriptor write events If stored peer offset != SW offset
   temp_start_addr = PC_BAM_P_ADDR_ARRAY[PC_IPA_BAM_P_EVNT_REG_N_ADDR][0];
   per_N_offset    = PC_BAM_P_ADDR_ARRAY[PC_IPA_BAM_P_EVNT_REG_N_ADDR][1];
   numOfElements   = PC_BAM_P_ADDR_ARRAY[PC_IPA_BAM_P_EVNT_REG_N_ADDR][2];
   for(j = 0; j < numOfElements ; j+=1){
      if( ((reqBamPCtrl[j] & 0x20) == 0x20)  && // SYSTEM_PIPE
          (pipe_sw_desc_ofst[j] != pipe_desc_fifo_peer_ofst[j]) && // stored peer offset != SW offset
          (((ipaBamActivatedPortsBeforePC >> j) & 0x1) == 1)       // BAM has published bytes on this pipe after reset/power_collapse
                                                                   // in case no bytes are published after reset or previous power collapse,
                                                                   // then PIPE_DESC_FIFO_PEER_OFSET wont be reconfigured. IT would remain 0.
                                                                   // new bytes published by SW will write required value in this register
                                                                   // Register is reconfigured only when its value is different from SW_OFFSET
                                                                   // and something was published after last power collapse (to avoid 
                                                                   // reconfiguration with value of 0 in second power collapse following a
                                                                   // power collapse with PEER_OFSET = SW_OFSET). In first power collapse,
                                                                   // EVNT_REG wont be reconfigured (remains 0) as value is same as SW_OFSET. Now on
                                                                   // second power collapse without new byte published on pipe, PEER_OFSET value
                                                                   // stored in UC would be 0 while SW_OFSET would be actual value. 
                                                                   // If reconfiguration now sets DESC_FIFO_PEER_OFSET to 0, then BAM would
                                                                   // incorrectly start accessing descriptors as PEER_OFSET and SW_OFSET
                                                                   // might be different (QCTDD00804731) 
          )
         {
            out_dword(temp_start_addr + j*per_N_offset, pipe_desc_fifo_peer_ofst[j]);
         }
   }
}// end of  ipa_pc_bam_reconfig 


// Task to issue Zero Size Immediate Commands for Power Collapse Context Restore
void IssueImmCmd (
   byte immCmdOpcode,            // 8 bit opcode of imm cmd
   byte immCmdPipe,              // 8 bit pipe number corresponding to imm cmd
   int immCmdRegCnt,             // number of valid enteries in regValArray corresponding to ImmCmd                     
   uint32_t* regValArray,        // regVal array with values stored in UC-DRAM corresponding to ImmCmd
   uint32_t* sizeMaskArray       // size Mask array corresponding to register values stored in UC-DRAM corresponding to ImmCmd
   ){

   int i;

   //Preamble command
   out_dword(IPA_UC_PROC_RX_CMDQ_DATA_WR_0, 0x0);
   out_dword(IPA_UC_PROC_RX_CMDQ_DATA_WR_1, immCmdPipe);
   out_dword(IPA_UC_PROC_RX_CMDQ_DATA_WR_2, (immCmdOpcode << 16));
   out_dword(IPA_UC_PROC_RX_CMDQ_CMD, 0x1); //WRITE_CMD=1

   //for every two registers, we enqueue a command. The third word is always OPCODE.
   for (i = 0 ; i < immCmdRegCnt ; i+=2 ){
      out_dword(IPA_UC_PROC_RX_CMDQ_DATA_WR_0, regValArray[i] & sizeMaskArray[i]);
      out_dword(IPA_UC_PROC_RX_CMDQ_DATA_WR_1, regValArray[i+1] & sizeMaskArray[i+1]);
      out_dword(IPA_UC_PROC_RX_CMDQ_DATA_WR_2, (immCmdOpcode << 16));
      out_dword(IPA_UC_PROC_RX_CMDQ_CMD, 0x1); //WRITE_CMD=1
   }
} // IssueImmCmd

// Task to perform reconfiguration of IPA design using information stored from Imm Cmds
void ipa_pc_imm_cmd_reconfig (void)
{
   uint32_t i, j, temp, index=0;  
   uint32_t temp_start_index, temp_end_index; // index into UC_DRAM containing IMM_CMD related REG values 
                                              // starting from pc_imm_cmd_reg_dump_start_addr
   uint32_t regValArray[6]; //MAX 6 registers have information related to IPV4_NAT_INIT cmd
   uint32_t sizeMaskArray[6]; //SIZE MASK values for the registers containing information related to IPV4_NAT_INIT cmd
   byte     immCmdGenPipe,immCmdHdriPipe,immCmdNatPipe,immCmdFilterRouterPipe,cmdPipe;

   // Restoring IMMD CMD related registers from UC DRAM
   temp_start_index = 0;

   //Reading IPA_IMM_CMD_ACCESS_PIPE_VALUES contents from UC DRAM
   // TODO: Find out why this differs from HPG: 0xFF vs 0x1F
   temp = in_dword(PC_IPA_IMM_CMD_ACCESS_PIPE_VALUES_ADDR*4 + pc_imm_cmd_reg_dump_start_addr); 
   immCmdGenPipe             = (temp & 0x1F000000) >> 24;
   immCmdHdriPipe            = (temp & 0x001F0000) >> 16;
   immCmdNatPipe             = (temp & 0x00001F00) >> 8;
   immCmdFilterRouterPipe    = (temp & 0x0000001F) >> 0;

   for(i=0;i< PC_IPA_IMM_CMD_COUNT;i++){
      for(j = 0; j < 6; j+=1){
         regValArray[j]   = 0;
         sizeMaskArray[j] = 0;
      }

      //PC_IMM_CMD_RESTORE_INFO[i][0] contains number of regs stored in UC-DRAM corresponding to this imm cmd
      temp_end_index   = temp_start_index + PC_IMM_CMD_RESTORE_INFO[i][0];
      index = 0;

      for(j = temp_start_index; j < temp_end_index; j+=1){
         // Restore the stored imm cmd related registers from UC_DRAM  
         regValArray[index] = in_dword(0x4*j + pc_imm_cmd_reg_dump_start_addr); 
         // Prepare SIZE-MASK for each register in order to set size = 0
         // j maps to same registers information in PC_IMM_CMD_INFO_ARRAY
         sizeMaskArray[index] = PC_IMM_CMD_INFO_ARRAY[j][2];
         index++;
      }

      switch (i) // Imm Cmd Index
      {
         case PC_IPA_IPV4_FILTER_INIT_CMD: cmdPipe = immCmdFilterRouterPipe; break;
         case PC_IPA_IPV6_FILTER_INIT_CMD: cmdPipe = immCmdFilterRouterPipe; break;
         case PC_IPA_IPV4_NAT_INIT_CMD:    cmdPipe = immCmdNatPipe;          break;
         case PC_IPA_IPV4_ROUTE_INIT_CMD:  cmdPipe = immCmdFilterRouterPipe; break;
         case PC_IPA_IPV6_ROUTE_INIT_CMD:  cmdPipe = immCmdFilterRouterPipe; break;
         case PC_IPA_HDR_INIT_LOCAL_CMD:   cmdPipe = immCmdHdriPipe;         break;
         case PC_IPA_HDR_INIT_SYSTEM_CMD:  cmdPipe = immCmdHdriPipe;         break;
         case PC_IPA_LTE_DECIPH_INIT_CMD:  cmdPipe = immCmdGenPipe;          break;
      }

      //Issue the immediate commands
      //Index will have the same value as PC_IMM_CMD_RESTORE_INFO[i][0]
      IssueImmCmd(PC_IMM_CMD_RESTORE_INFO[i][1], cmdPipe, index, regValArray,sizeMaskArray);        
      temp_start_index = temp_end_index;
   }

   for(i=0;i< PC_IPA_IMM_CMD_COUNT;i++){ //Poping ACKS from PROC_UC_ACKQ
      out_dword(IPA_PROC_UC_ACKQ_CMD,0x2); //POP_CMD=1
   }

}// ipa_pc_imm_cmd_reconfig 


uint32_t ipa_pc_restore_context(){
   if(pc_imm_cmd_reg_dump_start_addr == 0 || pc_reg_dump_start_addr == 0 || 
      pc_sec_reg_dump_start_addr == 0 || pc_bam_reg_dump_start_addr == 0){
      DEBUG_SW_BREAK();
   }

   // Do Power Collapse Context restore
   ipa_pc_security_reconfig();
   ipa_pc_gen_reconfig();
   ipa_pc_imm_cmd_reconfig();
   ipa_pc_bam_reconfig();

   return PC_RESTORE_CONTEXT_STATUS_SUCCESS;
}

// Task to save IPA/BAM registers and Imm Cmd related information that is needed to be restored on PC wakeup
uint32_t ipa_pc_save_context(void)
{
   uint32_t i, j, temp, index;  
   uint32_t temp_start_addr, temp_end_addr;
   uint32_t per_N_offset;
   uint32_t numOfElements;
   uint32_t numNsSmrG;
   index = 0;

   //Cache the start address of the register dumps
   pc_reg_dump_start_addr = (uint32_t)&pc_register_dump;                 //OPTIMIZE TODO: Why is caching the start addr needed?
  
   // Storing IPA registers in UC DRAM
   pc_ipa_reg_dump_start_addr = (0x4*index + pc_reg_dump_start_addr);

   for(i=0;i< PC_ADDR_COUNT;i++){
      temp_start_addr = PC_ADDR_ARRAY[i][0];
      temp_end_addr   = PC_ADDR_ARRAY[i][1];

      for(j = temp_start_addr; j <= temp_end_addr; j+=4, index++){
         temp = in_dword(j); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   // Storing BAM registers in UC DRAM
   pc_bam_reg_dump_start_addr = (0x4*index + pc_reg_dump_start_addr);

   for(i=0;i< PC_BAM_ADDR_COUNT;i++){
      temp_start_addr = PC_BAM_ADDR_ARRAY[i][0];
      temp_end_addr   = PC_BAM_ADDR_ARRAY[i][1];

      for(j = temp_start_addr; j <= temp_end_addr; j+=4, index++){
         temp = in_dword(j); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   // Storing BAM per pipe or per EE registers in UC DRAM
   for(i=0;i< PC_BAM_P_ADDR_COUNT;i++){
      temp_start_addr = PC_BAM_P_ADDR_ARRAY[i][0];
      per_N_offset    = PC_BAM_P_ADDR_ARRAY[i][1];
      numOfElements   = PC_BAM_P_ADDR_ARRAY[i][2];

      for(j = 0; j < numOfElements ; j+=1, index++){
         temp = in_dword(temp_start_addr + j*per_N_offset); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   // Storing IMMD CMD related registers in UC DRAM
   //Store the start of immediate command registers
   pc_imm_cmd_reg_dump_start_addr = (0x4*index + pc_reg_dump_start_addr);

   for(i=0;i< PC_IMM_CMD_ADDR_COUNT;i++){
      temp_start_addr = PC_IMM_CMD_INFO_ARRAY[i][0];
      temp_end_addr   = PC_IMM_CMD_INFO_ARRAY[i][1];

      for(j = temp_start_addr; j <= temp_end_addr; j+=4, index++){
         temp = in_dword(j); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   // Storing Security (VMIDMT/XPU) related registers in UC DRAM  
   // Store the start of security registers
   pc_sec_reg_dump_start_addr = (0x4*index + pc_reg_dump_start_addr);

   //Save it to DRAM Security Restore Area to use during reconfiguration
   out_dword((0x4*index + pc_reg_dump_start_addr),gReqdUCVmid);
   index ++;     

   //Reading Number of Non-Secure SMR/S2VR registers from IPA_VMIDMT_IDR0_ADDR
   temp = in_dword(IPA_VMIDMT_IDR0_ADDR + IPA_uC_S_START_ADDR_TO_IPA_CNOC); //OPTIMIZE TODO: perform addition statically
   numNsSmrG = (temp & 0x000000FF);

   //Storing Non-Secure VMIDMT configuration registers in UC DRAM
   for(i=0;i< PC_VMIDMT_NS_ADDR_COUNT;i++){
      temp_start_addr = PC_VMIDMT_NS_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;  //OPTIMIZE TODO: perform addition statically
      per_N_offset    = PC_VMIDMT_NS_ADDR_ARRAY[i][1];
      numOfElements   = PC_VMIDMT_NS_ADDR_ARRAY[i][2];

      for(j = 0; (j < numOfElements)&&(j < numNsSmrG); j+=1, index++){
         temp = in_dword(temp_start_addr + j*per_N_offset); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   // Configuring UC PC Related Security Control registers to drive MSA
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_VMID_ADDR,gReqdUCVmid);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR,0x1);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x1);

   // Storing MSA domain VMIDMT configuration registers in UC DRAM
   for(i=0;i<PC_VMIDMT_MSA_ADDR_COUNT ;i++){
      temp_start_addr = PC_VMIDMT_MSA_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;
      temp_end_addr   = PC_VMIDMT_MSA_ADDR_ARRAY[i][1] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;

      for(j = temp_start_addr; j <= temp_end_addr; j+=4, index++){
         temp = in_dword(j); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   //Disabling UC EXT PPB control registers 
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x0);


   //Storing Non-Secure XPU configuration registers in UC DRAM
   for(i=0;i< PC_XPU_NS_ADDR_COUNT;i++){
      temp_start_addr = PC_XPU_NS_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;     //OPTIMIZE TODO: perform addition statically
      per_N_offset    = PC_XPU_NS_ADDR_ARRAY[i][1];
      numOfElements   = PC_XPU_NS_ADDR_ARRAY[i][2];

      for(j = 0; j < numOfElements; j+=1, index++){
         temp = in_dword(temp_start_addr + j*per_N_offset); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   // Configuring UC PC Related Security Control registers to drive MSA
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_VMID_ADDR,gReqdUCVmid);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR,0x1);
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x1);

  // Sanity Check for MSA reg write
  uint32_t tempVar;
  tempVar = in_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_VMID_ADDR);
  if (tempVar != gReqdUCVmid) {
    NOTIF_HandleSystemError(IPA_HW_FATAL_SYSTEM_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0); 
  }
  tempVar = in_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR);
  if (tempVar != 0x1) {
    NOTIF_HandleSystemError(IPA_HW_FATAL_SYSTEM_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0); 
  }
  tempVar = in_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR);
  if (tempVar != 0x1) {
    NOTIF_HandleSystemError(IPA_HW_FATAL_SYSTEM_ERROR, IPA_HW_FIRST_ERROR_ADDRESS_RESET_VALUE, 0);
  }

   // Storing MSA domain XPU configuration registers in UC DRAM
   for(i=0;i<PC_XPU_MSA_ADDR_COUNT ;i++){
      temp_start_addr = PC_XPU_MSA_ADDR_ARRAY[i][0] + IPA_uC_S_START_ADDR_TO_IPA_CNOC;    //OPTIMIZE TODO: perform addition statically
      per_N_offset    = PC_XPU_MSA_ADDR_ARRAY[i][1];
      numOfElements   = PC_XPU_MSA_ADDR_ARRAY[i][2];

      for(j = 0; j < numOfElements; j+=1, index++){
         temp = in_dword(temp_start_addr + j*per_N_offset); 
         out_dword((0x4*index + pc_reg_dump_start_addr),temp);
      }
   }

   //Disabling UC EXT PPB control registers 
   out_dword(IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR,0x0);


   //Check if we have gone beyond the memory allocated for dumping the resgisters
   if(((index-1)*4) >= sizeof(pc_register_dump)){
      DEBUG_SW_BREAK();
   }

   // Writing POWER_COLLAPSE_WAKEUP_IND_SIG to UC_DRAM variable ipa_power_collapse_marker
   // During wakeup UC would read this address to differentiate NORMAL BOOT and PC wakeup
   out_dword(&ipa_power_collapse_marker, POWER_COLLAPSE_WAKEUP_IND_SIG);

   return PC_SAVE_CONTEXT_STATUS_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void powerCollapse_Init(void)
{
   notif_t pc_wake_up_notif = {IMPLICIT_CTXT, POWER_COLLAPSE, 
                               (uint8_t)IPA_PC_NOTIF_RESTORE_CONTEXT, 0};

   //Push notification here if we are coming out of PC
   if(ipa_power_collapse_marker == POWER_COLLAPSE_WAKEUP_IND_SIG)
   {

#ifdef UC_FEATURE_PC_PROFILING
      // warmboot, load the timer to measure PC Restore Context
      HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_START_VAL);
#endif /* UC_FEATURE_PC_PROFILING */ 

      //send notification to Power Collapse module
      NOTIF_Push(pc_wake_up_notif, TRUE);
   }
}

void ipa_pc_process_notif(uint8_t request_type)
{
   uint32_t ret_val = 0;
#ifdef UC_FEATURE_PC_PROFILING
   uint16_t uc_timer3_rem_count;
#endif /* UC_FEATURE_PC_PROFILING */ 
   if(IPA_PC_NOTIF_SAVE_CONTEXT == request_type){
      pc_status_to_sw_addr = DOORBELL_GetValue(MBOX_GROUP_1,0);

#ifdef UC_FEATURE_PC_PROFILING
      //Increment the stats
      gIpaPCStats.PCSaveNum++;
#endif /* UC_FEATURE_PC_PROFILING */ 

      //Need to check if the address is accessible to uC
      if(pc_status_to_sw_addr != NULL){
         //Call the function to save context and write the status to SW in the address
         //requested
         ret_val = ipa_pc_save_context();
         //out_dword(pc_status_to_sw_addr, ret_val);
      
         //QMB_TransferBlocking(pc_status_to_sw_addr, (uint32_t)(&ret_val), sizeof(ret_val), QMB_OPERATION_WRITE);

         //Respond to RPM by writing to MABOX 17
         DOORBELL_SetValue(MBOX_GROUP_1,1,ret_val);

#ifdef UC_FEATURE_PC_PROFILING
         //Read the current status from the count down timer. 
         //Assumption is that we would not have spent 0.4 ms since we loaded the timer in the PC ISR
         uc_timer3_rem_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,3);
  
         //Timer active - Stop the countdown timer
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_RESET_VAL);
#endif /* UC_FEATURE_PC_PROFILING */           

         if(ret_val == PC_SAVE_CONTEXT_STATUS_SUCCESS)
         {

#ifdef UC_FEATURE_PC_PROFILING
            // Update PC statistics 
            gIpaPCStats.PCSaveSuccess++;
            gIpaPCStats.PCCurrentState = ret_val;

            gIpaPCStats.PCSaveTotalTime += (IPA_UC_CPU_PROFILING_TIMER_START_VAL - uc_timer3_rem_count);

            if (gIpaPCStats.PCSaveMaxTime < (IPA_UC_CPU_PROFILING_TIMER_START_VAL - uc_timer3_rem_count))
            {
               gIpaPCStats.PCSaveMaxTime = (IPA_UC_CPU_PROFILING_TIMER_START_VAL - uc_timer3_rem_count);
            }
#endif /* UC_FEATURE_PC_PROFILING */ 

         }
      }
      else{
         DEBUG_SW_BREAK();
      }
    
   }
   else if(IPA_PC_NOTIF_RESTORE_CONTEXT == request_type){

#ifdef UC_FEATURE_PC_PROFILING
      //Increment the stats
      gIpaPCStats.PCRestoreNum++;
#endif /* UC_FEATURE_PC_PROFILING */ 

      if(pc_status_to_sw_addr != NULL){
         ret_val = ipa_pc_restore_context();

         //Adjust address written to MB16 so that uC can access it
         pc_status_to_sw_addr = (pc_status_to_sw_addr | IPA_WRAPPER_MSK);

         //Restore the IPA registers and write status to SW
         if( pc_status_to_sw_addr == HWIO_ADDRI2(IPA_UC_MAILBOX_m_n, 0, 17) )
         {
            //QMB_TransferBlocking(pc_status_to_sw_addr, (uint32_t)(&ret_val), sizeof(ret_val), QMB_OPERATION_WRITE);
            DOORBELL_SetValue(MBOX_GROUP_1,1,ret_val);
         }
         else // Address written to mailbox register is not pointing to MBOX_REG_17
         {
            assert_ex(false);
         }
#ifdef UC_FEATURE_PC_PROFILING
         //Read the current status from the count down timer. 
         //Assumption is that we would not have spent 0.4 ms in the function that we are profiling
         uc_timer3_rem_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,3);

         //Timer active - Stop the countdown timer
         HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_RESET_VAL);
#endif /* UC_FEATURE_PC_PROFILING */ 

         //Update the current state
         if(ret_val == PC_RESTORE_CONTEXT_STATUS_SUCCESS){

#ifdef UC_FEATURE_PC_PROFILING
            //Update PC Statistics
            gIpaPCStats.PCCurrentState = ret_val;
            gIpaPCStats.PCRestoreSuccess++;

            gIpaPCStats.PCRestoreTotalTime += (IPA_UC_CPU_PROFILING_TIMER_START_VAL - uc_timer3_rem_count);
            
            if (gIpaPCStats.PCRestoreMaxTime < (IPA_UC_CPU_PROFILING_TIMER_START_VAL - uc_timer3_rem_count)) 
            {
               gIpaPCStats.PCRestoreMaxTime = (IPA_UC_CPU_PROFILING_TIMER_START_VAL - uc_timer3_rem_count);
            }
#endif /* UC_FEATURE_PC_PROFILING */ 

            //Reset the pc_status_to_sw_addr
            pc_status_to_sw_addr = NULL;

            //Clear the pc_register_dump once we complete the restoration
            //memset(&pc_register_dump, 0, sizeof(pc_register_dump));

            //Clear the global which indicate the starting addr where Immediate command 
            //(table configuration) related registers are backed up
            pc_imm_cmd_reg_dump_start_addr = 0;

            //Clear the global which indicates the starting address of the register dump
            pc_reg_dump_start_addr = 0;

            //Clear the global which indicates the starting addr where security regs are backed up
            pc_sec_reg_dump_start_addr = 0;

            //Clear the global which indicates the starting addr where ipa registers are backed up
            pc_ipa_reg_dump_start_addr = 0;

            //Clear the global which indicates the starting addr where BAM registers are backed up
            pc_bam_reg_dump_start_addr = 0;
         }
         else{
            DEBUG_SW_BREAK();
         }
      }
      else{
         DEBUG_SW_BREAK();
      }
   }
   else{
      DEBUG_SW_BREAK();
   }
}

#endif // UC_FEATURE_POWER_COLLAPSE
