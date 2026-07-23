/*========== ===============================================================*//**
    @file  ipa_hw_interface_zip.h

    @brief Define the IPA HW to IPA driver ZIP interface

    @note Struct packing is not in use. These structs are aligned along 4-byte 
    boundaries, other archs (ex: 8-byte aligned) must make necessary changes 
    for compatibility.
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
 
    $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/50m/inc/common/ipa_hw_interface_zip.h#1 $
------------------------------------------------------------------------------*/

#ifndef IPA_HW_INTERFACE_ZIP_H_
#define IPA_HW_INTERFACE_ZIP_H_
#include "ipa_hw_interface.h"

#define IPA_HW_NUMBER_OF_ZIP_QUEUES        2

/**
 * @brief   Mailbox register to communicate ZIP info (Init, HPQ 
 *          WP, LPQ WP) to IPA HWP. In terms of IPA registers,
 *          IPA_UC_MAILBOX_m_n, m=[0..3], n=[0..31], this will
 *          correspond to m = 0, n = 19/20/21. The physical
 *          address of the mailbox registers will be
 *          IPA_WRAPPER_BASE_PHYS + 0x00072000 + 4*(32*0 + n)
 *          where n = 19/20/21
 *  
*/
#define IPA_HW_ZIP_MBOX_GROUP           1

#define IPA_HW_ZIP_MBOX_m               0

#define IPA_HW_ZIP_INIT_MBOX_n         19 //CPU writes in the init cmd info at 
                                          //IPA_HW_ZIP_INIT_CMD_ADDR_OFFSET
                                          //and triggers this doorbell

#define IPA_HW_ZIP_HPQ_MBOX_n          20 //CPU writes the Write Index for the HPQ Bam fifo
                                          //at IPA_HW_ZIP_HPQ_WI_OFFSET
                                          //and triggers this doorbell

#define IPA_HW_ZIP_LPQ_MBOX_n          21 //CPU writes the Write Index for the LPQ Bam fifo
                                          //IPA_HW_ZIP_LPQ_WI_OFFSET
                                          //and triggers this doorbell      

/**
 * @brief   ZIP Shared Mem Region in DRAM to share ZIP related info between CPU and HWP
 *  
*/
#define IPA_HW_ZIP_SHAREDMEM_ADDR_OFFSET   0x67A00

#define IPA_HW_ZIP_SHAREDMEM_SIZE_IN_BYTES 512

#define IPA_HW_ZIP_HPQ_CNSMR_WI_OFFSET      IPA_HW_ZIP_SHAREDMEM_ADDR_OFFSET

#define IPA_HW_ZIP_LPQ_CNSMR_WI_OFFSET      (IPA_HW_ZIP_HPQ_CNSMR_WI_OFFSET + 4)

#define IPA_HW_ZIP_HPQ_PRDCR_WI_OFFSET      (IPA_HW_ZIP_LPQ_CNSMR_WI_OFFSET + 4)
#define IPA_HW_ZIP_LPQ_PRDCR_WI_OFFSET      (IPA_HW_ZIP_HPQ_PRDCR_WI_OFFSET + 4)


#define IPA_HW_ZIP_HPQ_PRDCR_RI_OFFSET      (IPA_HW_ZIP_LPQ_PRDCR_WI_OFFSET + 4)
#define IPA_HW_ZIP_LPQ_PRDCR_RI_OFFSET      (IPA_HW_ZIP_HPQ_PRDCR_RI_OFFSET + 4)

#define IPA_HW_ZIP_INIT_CMD_ADDR_OFFSET     (IPA_HW_ZIP_LPQ_PRDCR_RI_OFFSET + 4)

/* Data structures for CPU->HW ZIP commands*/

/**
 * @brief   Structure holding the ZIP Init parameters passed through doorbell_0_18.
 *          Parameters are sent as pointer thus should reside in address accessible to HW
*/
typedef struct
{
   uint8_t  hpq_cnsmr_pipe_number;    /**< IPA pipe # to be used for imm cmds injected from High priority Q */
   uint8_t  lpq_cnsmr_pipe_number;    /**< IPA pipe # to be used for imm cmds injected from Low priority Q */
   uint8_t  hpq_prdcr_pipe_number;        /**< IPA pipe # where ZIP requests from hpq cnsmr pipe will be sent */
   uint8_t  lpq_prdcr_pipe_number;        /**< IPA pipe # where ZIP requests from hpq cnsmr pipe will be sent */

   uint32_t hpq_cnsmr_bam_fifo_base_addr_ofst;  /**< Address offset of HPQ consumer Bam Fifo base in the ZIP Shared Mem Region */
   uint32_t lpq_cnsmr_bam_fifo_base_addr_ofst;  /**< Address offset of LPQ consumer Bam Fifo base in the ZIP Shared Mem Region */

   uint32_t hpq_prdcr_bam_fifo_base_addr_ofst;  /**< Address offset of HPQ producer Bam Fifo base in the ZIP Shared Mem Region */
   uint32_t lpq_prdcr_bam_fifo_base_addr_ofst;  /**< Address offset of LPQ producer Bam Fifo base in the ZIP Shared Mem Region */

   uint16_t hpq_cnsmr_bam_fifo_size;        /**< HPQ consumer Bam Fifo Size in elements */
   uint16_t lpq_cnsmr_bam_fifo_size;        /**< LPQ consumer Bam fifo Size in elements */

   uint16_t hpq_prdcr_bam_fifo_size;        /**< HPQ producer Bam Fifo Size in elements */
   uint16_t lpq_prdcr_bam_fifo_size;        /**< LPQ producer Bam fifo Size in elements */

   uint16_t lpq_accm_timer_val;           /**< LPQ delayed injection timer value in IPA Clock ticks */
   uint8_t  pkt_status_enabled ;          /**< Flag to indicate if HWP should generate a status packet upon TX of a zip request 
                                               0 - Not Enabled, 1 - Enabled */
   uint8_t irq_coal_timer_val;            /**< Value is in Sleep Clock Cycles(~32Khz). Valid values 1 - 255
                                               e.g: Value of 2 will run a coal timer of 62.5us */

}IpaHwZipInitCmdData_t;

/**
 * @brief   Structure holding the ZIP Packet Status
*/
typedef struct
{
   uint16_t ro_cycle_used;    /**< Number of cycles used to de/compress last page */
   uint16_t rw_cycle_used;    /**< Number of cycles used to de/compress last page */
   uint32_t tag_timer;        /**< IPA Tag Timer value at the time of Tx write completion */
}IpaHwZipPktSttsData_t;

/******************************************************************************
               Data Types related to Statistics Collection 
******************************************************************************/
/**
 * @brief   Structure holding the ZIP Q statistics
*/
typedef struct
{
   uint32_t doorbellInt;             /**< The number of doorbell int */
   uint32_t num_ic_processed;        /**< The number of Imm Commands Processed */
   uint32_t num_bam_desc_processed;  /**< The number of Bam Descriptors Processed */
}IpaHwStatsZipQInfoData_t;

/**
 * @brief   Structure holding the ZIP Operation statistics
*/
typedef struct
{
   IpaHwStatsZipQInfoData_t zipQStats[IPA_HW_NUMBER_OF_ZIP_QUEUES]; /**< Stats pertaining to each Q */
   uint32_t                 NumWaitOnAckqNonEmpty;                  /**< Num times ZIP SM waits for ACKQ Non Empty IRQ */
   uint32_t                 NumIgnoredAckqNonEmpty;                 /**< Num times ACKQ Non Empty IRQ was ignored */
}IpaHwStatsZipInfoData_t;

/**
 * @brief   ZIP error types.
*/
typedef enum
{
   IPA_HW_ZIP_ENGINE_ERROR 	        = FEATURE_ENUM_VAL(IPA_HW_FEATURE_ZIP, 0),  /**< Comp/Decomp Engine encountered an error */
   IPA_HW_ZIP_DEST_PIPE_MISMATCH_ERROR  = FEATURE_ENUM_VAL(IPA_HW_FEATURE_ZIP, 1),  /**< DEST_PIPE_INDEX in IPA_ENDP_INIT_MODE for cnsmr pipe does not match expected dest pipe index */
   IPA_HW_ZIP_STATUS_NOT_ENABLED_ERROR  = FEATURE_ENUM_VAL(IPA_HW_FEATURE_ZIP, 2),  /**< Status not enabled on producer pipe */
}IPA_HW_ZIP_ERRORS;


#endif /* IPA_HW_INTERFACE_ZIP_H_ */
