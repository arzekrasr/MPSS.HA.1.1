/*=========================================================================*//**
    @file  wdi_tx_sm.h

    @brief Interface to the module managing the WDI Tx state machine
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef WDI_TX_SM_H
#define WDI_TX_SM_H

#include "global_defs.h"

/**
 * @brief   Initializes the Tx Path state machine. This intern 
 *          will interact with the CE ring state machine. This
 *          function will retrieve the BAM pipe number that is
 *          associated with this Tx pipe from the command
 *          parameters.
 *  
 * @return  ipa_pipe_number used 
*/
uint8_t wdi_tx_sm_init_ch(void);

/**
 * @brief   Resumes the Tx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_tx_sm_resume_ch(uint8_t bam_pipe_num);

/**
 * @brief   Suspends the Tx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_tx_sm_suspend_ch(uint8_t bam_pipe_num);

/**
 * @brief   Function that is called by CE ring when suspend 
 *          procedure completes
 *  
 * @param [in] index  - index into the TX SM array 
 * @param [in] status - status of the suspend request  
 * 
*/
void wdi_tx_sm_suspend_complete(uint8_t index, uint8_t status);

/**
 * @brief   Enables the Tx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_tx_sm_enable_ch(uint8_t pipe_num);

/**
 * @brief   Disables the Tx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_tx_sm_disable_ch(uint8_t pipe_num);

/**
 * @brief   Tears down the Tx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_tx_sm_deinit_ch(uint8_t bam_pipe_num);

/**
 * @brief   Power up initialization of the TX State machines
 * 
*/
void wdi_tx_sm_init(void);

/**
 * @brief   Service the Tx Completion ring on doorbell. This 
 *          function brings in the ring elements into cache.
 *
 * @param [in]   index  Index into the TX State machine.
*/
void wdi_tx_sm_process_doorbell(uint8_t index);

/**
 * @brief   Handle the WDI_TX_SM QMB Ring element read 
 *          completion. Process the ring elements and submit
 *          them to the BAM driver for consumption by IPA
 *
 * @param [in]   index  Index into the TX State machine.
*/
void wdi_tx_sm_process_qmb_completion(uint8_t index);

/**
 * @brief   Handle the notification from CE ring state machine 
 *          that is sent when room in BAM pipe becomes
 *          available. This function brings in more RE (if
 *          needed) into cache and processes them continues with
 *          processing of the Ring elements in cache.
 *
 * @param [in]   index  Index into the TX State machine.
*/
void wdi_tx_sm_handle_bam_avail_notif(uint8_t index);

#endif //WDI_TX_SM_H
