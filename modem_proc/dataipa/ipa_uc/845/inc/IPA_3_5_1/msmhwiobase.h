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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/845/inc/IPA_3_5_1/msmhwiobase.h#1 $
  $Author: pwbldsvc $

  ===========================================================================
*/

/*------------------------------------------------------------------------------
 * MODULE: ipa_wrapper
 *------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------
 * In SDM845, IPA was allocated 0x01E00000 address range. However for CM3, 
 * the address accesses from 0x00000000-0x20000000 will be placed on the I/D bus 
 * and will not goto the S-bus. So if we try to access a IPA register from uC and 
 * place the transaction as 0x01EXXXXX, it'll end up going to the I/D bus instead 
 * of S-bus. To workaround this issue, the IPA address space is mapped to 
 * 0x27bXXXXX so the transactions get placed on the S-bus. There is hw transalation 
 * logic that will retranslate them back to 0x07bXXXXX addresses before it goes to 
 * the ipa_uc_interconnect.
 *------------------------------------------------------------------------------*/
#define IPA_WRAPPER_MSK                                   0x20000000

#define IPA_ACTUAL_WRAPPER_BASE                           0x01E00000
#define IPA_ACTUAL_REG_BASE                               (IPA_ACTUAL_WRAPPER_BASE + 0x00040000)

#define IPA_0_IPA_WRAPPER_BASE                            (IPA_WRAPPER_MSK + IPA_ACTUAL_WRAPPER_BASE)
#define IPA_WRAPPER_BASE                                  IPA_0_IPA_WRAPPER_BASE
#define IPA_IPA_WRAPPER_BASE_SIZE                         0x00000000
#define IPA_0_IPA_WRAPPER_BASE_PHYS                       0x21E00000

#define IPA_RG10_START_ADDR                               0x01E43000
#define IPA_RG10_END_ADDR                                 0x01E44000

#endif /* __MSMHWIOBASE_H__ */
