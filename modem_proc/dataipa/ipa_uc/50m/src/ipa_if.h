/*=========================================================================*//**
    @file  ipa_if.h

    @brief IPA Interface Definitions 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef IPA_IF_
#define IPA_IF_

#include "notif_mgr.h"

typedef enum
{
   IPAIF_BAM = 0, // BAM Driver
   IPAIF_GSI = 1, // GSI Driver
}IPAIF_DRIVER;

typedef enum 
{
   IPAIF_DIR_CONSUMER = 0x0,  /**< The Pipe Reads data from data-fifo or system-memory.  */
   IPAIF_DIR_PRODUCER = 0x8,  /**< The Pipe Writes data to data-fifo or system-memory.   */
} IPAIF_DIR;

typedef uint8_t IPAIF_DescFlag_t;

typedef enum
{
   IPAIF_RET_CODE_SUCCESS    = 0,
   IPAIF_RET_CODE_FAILURE    = 1,
}IPAIF_RET_CODE_t;

/**
 * @brief   Flags for transfer descriptor. 
*/
typedef enum 
{
   IPAIF_DESC_FLAG_NONE     = 0x00,
   IPAIF_DESC_FLAG_EOT      = 0x40, /**< Generate End-Of-Transfer Notification. */
   IPAIF_DESC_FLAG_INT      = 0x80, /**< Generate notification for the frame.   */
   IPAIF_DESC_FLAG_IMM_CMD  = 0x01, /**< Flag to indicate Immediate Command     */
} IPAIF_DESC_FLAGS;

typedef struct IPAIF_Desc_t
{
   uint32_t ptr;              // pointer for buffer holding the data
   uint32_t size     :16;     // size in bytes of transfer
   uint32_t reserved :8;
   uint32_t flags    :8;      // enumerator IPAIF_DESC_FLAGS can be used for masking bits from this field
} IPAIF_Desc_t;

/**
 * @brief   Bam Descriptor Fifo State
*/
typedef enum 
{
   IPAIF_DESC_FIFO_EMPTY     = 0,   /**< Descriptor fifo is empty.  */
   IPAIF_DESC_FIFO_NOT_EMPTY = 1,   /**< Descriptor fifo is not empty.  */
   IPAIF_DESC_FIFO_FULL      = 2    /**< Descriptor fifo is full.  */
} IPAIF_DESC_FIFO_STATE;

typedef enum
{
   IPAIF_STATE_NOT_ALLOCATED  =  0x0,  /* Applicable to GCCA and ECCA */
   IPAIF_STATE_ALLOCATED      =  0x1,  /* Applicable to GCCA and ECCA */
   IPAIF_STATE_STARTED        =  0x2,  /* Applicable to GCCA and ECCA */
   IPAIF_STATE_STOPED         =  0X3,  /* Applicable to GCCA and ECCA */

   IPAIF_STATE_STOP_IN_PROC   =  0x4,  /* Applicable ONLY to GCCA */
   IPAIF_STATE_ERROR          =  0xF,  /* Applicable ONLY to GCCA */
}IPAIF_STATE_t;

/**
 * @brief   Initializes the function pointer table
 *
*/
void IPAIF_Init();

#endif /* IPA_IF_ */
