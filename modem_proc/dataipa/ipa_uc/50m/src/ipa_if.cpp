/*=========================================================================*//**
    @file  ipa_if.cpp

    @brief IPA Interface Definitions 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2015 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "comdef.h"
#include "ipa_if.h"
#include "bam.h"
#include "gsi.h"

void IPAIF_Init()
{
      // Call the appropriate Init function of GSI
      GSI_Init();

   return;
}
