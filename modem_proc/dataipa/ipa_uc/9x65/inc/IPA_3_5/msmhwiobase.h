#ifndef __MSMHWIOBASE_H__
#define __MSMHWIOBASE_H__
/*
===========================================================================
*/
/**
  @file msmhwiobase.h
*/
/*
  ===========================================================================

  Copyright (c) 2014 Qualcomm Technologies Incorporated.
  All Rights Reserved.
  QUALCOMM Proprietary and Confidential.

  ===========================================================================

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/9x65/inc/IPA_3_5/msmhwiobase.h#1 $
  $Author: pwbldsvc $

  ===========================================================================
*/

/*------------------------------------------------------------------------------
 * MODULE: ipa_wrapper
 *------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
 * In 9x55, IPA was allocated 0x07b00000 address range. However for CM3, 
 * the address accesses from 0x00000000-0x20000000 will be placed on the I/D bus 
 * and will not goto the S-bus. So if we try to access a IPA register from uC and 
 * place the transaction as 0x07bXXXXX, it'll end up going to the I/D bus instead 
 * of S-bus. To workaround this issue, the IPA address space is mapped to 
 * 0x27bXXXXX so the transactions get placed on the S-bus. There is hw transalation 
 * logic that will retranslate them back to 0x07bXXXXX addresses before it goes to 
 * the ipa_uc_interconnect.
 *------------------------------------------------------------------------------*/
#define IPA_WRAPPER_MSK                                   0x20000000

#define IPA_ACTUAL_WRAPPER_BASE                           0x07b00000
#define IPA_ACTUAL_REG_BASE                               (IPA_ACTUAL_WRAPPER_BASE + 0x00040000)

#define IPA_IPA_WRAPPER_BASE                              (IPA_WRAPPER_MSK + IPA_ACTUAL_WRAPPER_BASE)
#define IPA_WRAPPER_BASE                                  IPA_IPA_WRAPPER_BASE
#define IPA_IPA_WRAPPER_BASE_SIZE                         0x00000000
#define IPA_IPA_WRAPPER_BASE_PHYS                         0x27b00000

#define IPA_RG10_START_ADDR                               0x07B43000
#define IPA_RG10_END_ADDR                                 0x07B44000

#endif /* __MSMHWIOBASE_H__ */
