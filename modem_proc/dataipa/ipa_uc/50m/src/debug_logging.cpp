/*=========================================================================*//**
    @file  debug_logging.cpp

    @brief Implements the debug logging module
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "debug_logging.h"
#include "ipa_hw_interface.h"
#include "ipa_hw_interface_mhi.h"
#include "cpu_comm.h"

#ifdef UC_ENABLE_DEBUG_LOGGING

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void DEBUG_SendDbgEvent(void)
{
   /*--------------------------------------------------------------------------
                          Send uC event to CPU
   --------------------------------------------------------------------------*/ 
   CPU_COMM_WriteEvent(IPA_HW_2_CPU_EVENT_LOG_INFO, 
                       IPA_HW_SRAM_DEBUG_EVENT_ADDR - IPA_WRAPPER_BASE);
}

#endif /* UC_ENABLE_DEBUG_LOGGING */
