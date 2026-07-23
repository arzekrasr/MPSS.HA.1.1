/*!
  @file
  msmhwiobase.h

  @brief
  Base Address definitions for IPA HW

*/
/*===========================================================================

  Copyright (c) 2017 QUALCOMM Technologies Incorporated. All Rights Reserved

  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  QUALCOMM Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of QUALCOMM Technologies Incorporated.

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/inc/IPA_4_2/msmhwiobase.h#1 $
==============================================================================*/

#ifndef __MSMHWIOBASE_H__
#define __MSMHWIOBASE_H__

/*------------------------------------------------------------------------------
 * MODULE: ipa_wrapper
 *------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
 * In SDX24, IPA was allocated 0x01E00000 address range. However for IU, 
 * the address accesses from 0x00000000-0x20000000 will be placed on the I/D bus 
 * and will not goto the S-bus. So if we try to access a IPA register from uC and 
 * place the transaction as 0x01EXXXXX, it'll end up going to the I/D bus instead 
 * of S-bus. To workaround this issue, the IPA address space is mapped to 
 * 0x21EXXXXX so the transactions get placed on the S-bus. There is hw transalation 
 * logic that will retranslate them back to 0x01EXXXXX addresses before it goes to 
 * the ipa_uc_interconnect.
 *------------------------------------------------------------------------------*/
#define IPA_WRAPPER_MSK                                   0x20000000

#define IPA_ACTUAL_WRAPPER_BASE                           0x05800000
#define IPA_ACTUAL_REG_BASE                               (IPA_ACTUAL_WRAPPER_BASE + 0x00040000)

#define IPA_IPA_WRAPPER_BASE                              (IPA_WRAPPER_MSK + IPA_ACTUAL_WRAPPER_BASE)
#define IPA_WRAPPER_BASE                                  IPA_IPA_WRAPPER_BASE
#define IPA_IPA_WRAPPER_BASE_SIZE                         0x00000000
#define IPA_IPA_WRAPPER_BASE_PHYS                         0x25800000

#define IPA_UC_IRAM_OFFSET_INTERNAL 0x10000 /* This mapping is for the physical address used by hardware within IPA. 
                                               It doesn’t map directly to system addresses (i.e IPA_UC_IRAM_OFFSET 0x60000) 
                                               since system address requires 4kb separation between resource groups */


#endif /* __MSMHWIOBASE_H__ */
