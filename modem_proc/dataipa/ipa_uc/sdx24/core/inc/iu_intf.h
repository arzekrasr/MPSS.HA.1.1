/*!
  @file
  iu_intf.h

  @brief
  Access to IU shared memory interface table.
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

#ifndef IU_INTF_H
#define IU_INTF_H

#include "iu.h"
#include "iu_core.h"


#ifndef __ASSEMBLER__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef COMPONENT

/*! @brief Add an shared memory structure to the interface section location _idx. 
    This would be placed in the global section of any C file. 
*/
#define IU_INTF_INSTALL(_idx,_var) _IU_INTF_INSTALL(_idx,_var)
#define _IU_INTF_INSTALL(_idx,_var) \
  const iu_intf_entry_t _intf_##_idx SECTION_RODATA(".intf" #_idx) = \
    { (uint32) &(_var), sizeof(_var) } 

#else

/* For non-components, no separate interface sections, so need to manually create
   common table. */
#define IU_INTF_INSTALL(_idx,_var)

#endif  // COMPONENT


/*! @brief Get pointer to given interface table index. */
INLINE iu_intf_entry_t *iu_get_intf(uint32 idx)
{
  ASSERT_ARGS(idx < IU_INTF_LEN, idx);
  iu_intf_entry_t *intf = (iu_intf_entry_t *) IU_INTF_BASE;
  return &intf[idx];
}


/*! @brief Get pointer to core interface. */
INLINE iu_core_intf_t *iu_get_core_intf(void)
{
  iu_intf_entry_t *intf = (iu_intf_entry_t *) (IU_INTF_BASE + IU_INTF_CORE*sizeof(iu_intf_entry_t));
  return (iu_core_intf_t *) intf->addr;
}

#endif  // __ASSEMBLER__


#ifdef __cplusplus
}  // extern "C"
#endif


#endif /* IU_INTF_H */

