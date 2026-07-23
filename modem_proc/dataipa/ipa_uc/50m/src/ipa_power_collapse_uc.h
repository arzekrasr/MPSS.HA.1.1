/*=========================================================================*//**
    @file  ipa_power_collapse_uc.h

    @brief Power Collapse Code
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
#ifndef __IPA_POWER_COLLAPSE_UC_H__
#define __IPA_POWER_COLLAPSE_UC_H__

#ifdef UC_FEATURE_POWER_COLLAPSE

#define PASS_FLAG    0xABCDBABA
#define FAIL_FLAG    0xDEADBABA
#define MAGIC_ADDR_1   0xFFFFFFF0
#define BAM_PIPE_CNT 20
#define MAX_SMR_REGISTERS 32
#define NUM_OF_REGIONS 38
#define BAM_EE_CNT  04
#define POWER_COLLAPSE_ENTRY_SIG 0xFADEFADE
#define POWER_COLLAPSE_NORMAL_BOOTUP_SIG 0xAAAAAAAA
#define POWER_COLLAPSE_WAKEUP_COMP_SIG 0xBBBBBBBB
#define POWER_COLLAPSE_TEST_COMP_SIG 0xCAFECAFE
#define IPA_uC_S_START_ADDR_TO_IPA_CNOC 0xFD4C0000


#define IPA_UC_DRAM 0x4000
#define IPA_UC_DRAM_PC_DEBUG_ADDR 0x5000
#define IPA_UC_DRAM_PC_TEST_END_ADDR 0x5004
#define IPA_UC_DRAM_PC_WAKEUP_IND_ADDR 0x5008
#define IPA_UC_DRAM_PC_WAKEUP_COMP_ADDR 0x500C
#define IPA_UC_DRAM_PC_REGS_START 0x5010
#define IPA_UC_DRAM_PC_IMM_CMD_REGS_START 0x6000
//#define IPA_UC_DRAM_PC_SECURITY_REGS_START 0x7000
#define IPA_UC_DRAM_SW_TABLES_START 0x6100
#define IPA_UC_DRAM_MAILBOX_START 0x7F00

#define IPA_VMIDMT_IDR0_ADDR           0x19020
#define IPA_UC_EXT_PPB_POWER_COLLAPSE_BASE          0xE0040000
#define IPA_UC_EXT_PPB_POWER_COLLAPSE_VMID_ADDR     (IPA_UC_EXT_PPB_POWER_COLLAPSE_BASE + 0x0)
#define IPA_UC_EXT_PPB_POWER_COLLAPSE_MSA_ADDR      (IPA_UC_EXT_PPB_POWER_COLLAPSE_BASE + 0x4)
#define IPA_UC_EXT_PPB_POWER_COLLAPSE_ATTR_EN_ADDR  (IPA_UC_EXT_PPB_POWER_COLLAPSE_BASE + 0x8)

#define IPA_MAILBOX_BASE_ADDRESS                0x7F00     //Mailbox base address mapped to uC DRAM
#define POWER_COLLAPSE_MAILBOX_REG_ADDR         0x7F40     //Mailbox 16 addr - Each mailbox reg is 4 bytes

//Definitions of the various bit patterns that will be used to indicate SW about the status of PC save / restore
#define PC_SAVE_CONTEXT_STATUS_SUCCESS          0xFADEFADE //Bit pattern for SW to identify that PC saving is done
#define PC_SAVE_CONTEXT_STATUS_FAIL             0x0BADFADE //Bit pattern for SW to indentify PC saving failed
#define PC_RESTORE_CONTEXT_STATUS_SUCCESS       0xCAFECAFE //Bit pattern for SW to identify PC restoration was successful
#define PC_RESTORE_CONTEXT_STATUS_FAIL          0x0BADCAFE //Bit pattern for SW to identify PC restoration failed
#define POWER_COLLAPSE_WAKEUP_IND_SIG           PC_SAVE_CONTEXT_STATUS_SUCCESS

typedef enum {
   PC_IPA_VMIDMT_CR0_ADDR,
   PC_IPA_VMIDMT_CR2_ADDR,
   PC_IPA_VMIDMT_ACR_ADDR,
   PC_IPA_VMIDMT_VMIDMTCR0_ADDR,
   PC_IPA_VMIDMT_VMIDMTACR_ADDR,
   PC_IPA_VMIDMT_SMR_N_ADDR,  // only non-secure registers are restored 
   PC_IPA_VMIDMT_S2VR_N_ADDR, // only non-secure registers are restored
   PC_IPA_VMIDMT_AS2VR_N_ADDR, // only non-secure registers are restored
   PC_VMIDMT_NS_ADDR_COUNT
} PC_VMIDMT_NS_ADDR_TYPE;

typedef enum {
   PC_IPA_VMIDMT_MCR_ADDR,
   PC_IPA_VMIDMT_MSDR0_ADDR,
   PC_VMIDMT_MSA_ADDR_COUNT
} PC_VMIDMT_MSA_ADDR_TYPE;

typedef enum {
   PC_IPA_XPU_CR_ADDR,
   PC_IPA_XPU_RPU_ACR_ADDR,
   PC_IPA_XPU_RGN_RACR_N_ADDR,  
   PC_IPA_XPU_RGN_SCR_N_ADDR, 
   PC_XPU_NS_ADDR_COUNT
} PC_XPU_NS_ADDR_TYPE;

typedef enum {
   PC_IPA_XPU_MCR_ADDR,
   PC_IPA_XPU_RGN_MCR_N_ADDR,
   PC_XPU_MSA_ADDR_COUNT
} PC_XPU_MSA_ADDR_TYPE;

enum ipa_power_collapse_request_type {
  IPA_PC_NOTIF_INVALID_REQ = 0x0,
  IPA_PC_NOTIF_SAVE_CONTEXT,
  IPA_PC_NOTIF_RESTORE_CONTEXT
};

void powerCollapse_Init(void);
void ipa_pc_process_notif(uint8_t request_type);
void ipa_pc_security_reconfig (void);

#endif //UC_FEATURE_POWER_COLLAPSE

#endif 
