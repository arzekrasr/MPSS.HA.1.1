/*=========================================================================*//**
    @file  wdi_ce_ring_sm.h

    @brief Interface to the module managing the CE ring state machine
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef WDI_CE_RING_SM_H
#define WDI_CE_RING_SM_H

#include "global_defs.h"
/**
 * @brief   Initializes the State machine managing the Copy 
 *          Engine ring for a particular Tx channel
 *
 * @param [in]   index        index into the array of CE ring 
 *                            index
 * @param [in]   bam_pipe_num Bam pipe associated with this TX 
 *                            channel
 * @return 0 is everything is successful. Error code otherwise
*/
uint8_t wdi_ce_ring_sm_init_ch(uint8_t index, uint8_t bam_pipe_num);

/**
 * @brief   De-Initializes the State machine managing the Copy 
 *          Engine ring for a particular Tx channel
 *
 * @param [in]   index        index into the array of CE ring 
 *                            index
*/
void wdi_ce_ring_sm_deinit_ch(uint8_t index);

/**
 * @brief   Enables the State machine managing the Copy 
 *          Engine ring for a particular Tx channel
 *
 * @param [in]   index        index into the array of CE ring 
 *                            index
*/
void wdi_ce_ring_sm_enable_ch(uint8_t index);

/**
 * @brief   Disables the State machine managing the Copy Engine 
 *          ring for a particular Tx channel
 *
 * @param [in]   index        index into the array of CE ring 
 *                            index
*/
void wdi_ce_ring_sm_disable_ch(uint8_t index);

/**
 * @brief   Suspends the CE ring state machine
 *
 * @param [in]   index        index into the array of CE ring 
 *                            index
*/
boolean wdi_ce_ring_sm_suspend_ch(uint8_t index);

/**
 * @brief   Resumes the State machine managing the Copy 
 *          Engine ring for a particular Tx channel. This is
 *          when the channel moves to RUNNING state
 *
 * @param [in]   index        index into the array of CE ring 
 *                            index
*/
void wdi_ce_ring_sm_resume_ch(uint8_t index);

/**
 * @brief   Handles the interrupt from BAM / IPA (EOT COAL). 
 *          This function process the BAM descriptors that have
 *          been closed by IPA. It then populates the elements
 *          of the Copy Engine Source Ring and issues a doorbell
 *          to the WLAN FW
 *
 * @param [in]   index        index into the array of CE ring 
 * 
*/
void wdi_ce_ring_sm_handle_bam_int(uint8_t index);

/**
 * @brief   Handles the interrupt from QMB about the completion 
 *          of the write event. We should check if there are
 *          more BAM descriptors to process. If not move to
 *          waiting for BAM state
 *
 * @param [in]   index        index into the array of CE ring 
 * 
*/
void wdi_ce_ring_sm_handle_qmb_int(uint8_t index);

/**
 * @brief   Updates the CE ring with the BAM handle.
 *
 * @param [in]   index        index into the array of CE ring 
 * @param [in]   bam_pipe_hdl Handle to the BAM pipe
 * 
*/
void wdi_ce_ring_store_bam_handle(uint8_t index, uint8_t bam_pipe_hdl);

/**
 * @brief   Initializes the CE ring module.
 * 
 * 
*/
void wdi_ce_ring_sm_init(void);
#endif // WDI_CE_RING_SM_H
