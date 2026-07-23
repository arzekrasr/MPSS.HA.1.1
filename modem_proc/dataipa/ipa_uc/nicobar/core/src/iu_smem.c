/*!
  @file
  iu_smem.c

  @brief
  Shared memory interface.
*/

/*===========================================================================

  Copyright (c) 2017 Qualcomm Technologies Incorporated. 
  All rights reserved.
  Qualcomm Confidential and Proprietary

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


/*===========================================================================

                           INCLUDE FILES

===========================================================================*/

#include "iu.h"
#include "iu_core.h"
#include "iu_core_api.h"

#ifdef MODEM_FW_NOT_HERCULES
// XXX Remove this (and prototypes from iu_core.h), smem registration should be static
#endif


/*===========================================================================

                   INTERNAL DEFINITIONS AND TYPES

===========================================================================*/


/*===========================================================================

                         LOCAL VARIABLES

===========================================================================*/



/*===========================================================================

                    INTERNAL FUNCTION PROTOTYPES

===========================================================================*/



/*===========================================================================

                                FUNCTIONS

===========================================================================*/


/*===========================================================================

  FUNCTION:  iu_smem_register

===========================================================================*/
/*!
    @brief
    Register a shared memory region.

    @detail
    Add the shared memory ptr/size to the IU interface table, where it can 
    be queried by other processors.

    If the interface is already registered, fatal error.

    Do deregister the region, pass NULL as the address.

    @return
    None.
*/
/*=========================================================================*/
void iu_smem_register
(
  uint32 intf_id,     /*!< SMEM interface ID */
  void *addr,         /*!< Address of region */
  uint32 size         /*!< Size (in bytes) of region */
) 
{
#if 0  
#ifdef MODEM_FW_NOT_HERCULES
// XXX Move intf table here, with a target-specific size, and assert intf_id
//     is in range. 
#endif

  extern iu_intf_entry_t iu_intf_table[];
    
  iu_intf_entry_t *intf = &iu_intf_table[intf_id];

  /* Either registering with intf==NULL, or deregistering with addr==NULL */
  ASSERT((addr == NULL) || (intf->addr == NULL));

  intf->addr = (uint32) addr;
  intf->size = size;
 #endif 
} /* iu_smem_register() */



