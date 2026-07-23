/*!
  @file
  iu.h

  @brief
  IU common types/macros/functions.

  @detail
  This is a meta-include file of all the required standard headers for IU code.

*/

/*===========================================================================

  Copyright (c) 2017 Qualcomm Technologies Incorporated. 
  All Rights Reserved
  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  Qualcomm Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of Qualcomm Technologies Incorporated.

===========================================================================*/

#ifndef IU_H
#define IU_H

#ifndef __IU_ARCH__
#error "iu.h is only for IU targets."
#endif

/* FW definitions and macros (and comdef.h re-definitions) */
#include "iu_defs.h"

#ifndef __ASSEMBLER__
/* MDSP-specific types */
#include "iu_types.h" 

/* Utility macros and inline functions. */
#include "iu_util.h"  

#endif  // __ASSEMBLER__

#include "iu_target.h"

/* NOT including iu_hw.h. Include that only in source that needs it. */


#endif /* IU_H */
