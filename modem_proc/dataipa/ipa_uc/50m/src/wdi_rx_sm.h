/*=========================================================================*//**
    @file  wdi_rx_sm.h

    @brief Interface to the module managing the WDI Rx state machine
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef WDI_RX_SM_H
#define WDI_RX_SM_H

#include "global_defs.h"

/**
 * @brief   Initializes the Rx Path state machine. This function 
 *          uses the parameters provided in the RX path set up
 *          command
 *  
 * @return  ipa_pipe_number used 
*/
uint8_t wdi_rx_sm_init_ch(void);

/**
 * @brief   This function configures the RX state machine with 
 *          extended paramters. An example of the paramter is
 *          the QMAP id to be set in the metadata register. The
 *          paramters are present in gCpuCommDb.lastCmdData[0]
 * 
*/
void wdi_rx_sm_process_ext_cfg_req(void);

/**
 * @brief   Resumes the Rx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_rx_sm_resume_ch(uint8_t bam_pipe_num);

/**
 * @brief   Suspends the Rx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_rx_sm_suspend_ch(uint8_t bam_pipe_num);

/**
 * @brief   Enables the Rx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_rx_sm_enable_ch(uint8_t pipe_num);

/**
 * @brief   Disables the Rx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_rx_sm_disable_ch(uint8_t pipe_num);


/**
 * @brief   Tears down the Rx data channel for WDI.
 *  
 * @param   bam_pipe_num - The BAM pipe number provided by CPU 
 * 
*/
void wdi_rx_sm_deinit_ch(uint8_t bam_pipe_num);

/**
 * @brief   Power up initialization of the TX State machines
 * 
*/
void wdi_rx_sm_init(void);

/**
 * @brief   Service the Rx ring on doorbell. This function 
 *          brings in the ring elements into cache.
 *
 * @param [in]   index  Index into the RX State machine.
*/
void wdi_rx_sm_process_doorbell(uint8_t index);

/**
 * @brief   Handle the WDI_RX_SM QMB Ring element read 
 *          completion. Process the ring elements and submit
 *          them to the BAM driver for consumption by IPA
 *
 * @param [in]   index  Index into the RX State machine.
*/
void wdi_rx_sm_process_qmb_completion(uint8_t index);

/**
 * @brief   Handles the interrupt from BAM / IPA (EOT COAL). 
 *          This function process the BAM descriptors that have
 *          been closed by IPA. It then updates the read pointer
 *          that lets the WLAN FW about the packets that can be
 *          recalimed
 *
 * @param [in]   index  Index into the RX State machine.
*/
void wdi_rx_sm_handle_bam_int(uint8_t index);

#endif //WDI_RX_SM_H
