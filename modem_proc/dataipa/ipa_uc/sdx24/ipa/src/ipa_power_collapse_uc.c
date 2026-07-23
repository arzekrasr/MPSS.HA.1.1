/*=========================================================================*//**
    @file  ipa_power_collapse_uc.c

    @brief Power Collapse Code
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2017 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

/** include files **/
#include "global_defs.h"

#ifdef UC_FEATURE_POWER_COLLAPSE


//0xDEADDEAD indicates cold boot. 0xFADEFADE indicates IPA Power has been collapsed
uint32_t ipa_power_collapse_marker = 0xDEADDEAD;


#endif // UC_FEATURE_POWER_COLLAPSE
