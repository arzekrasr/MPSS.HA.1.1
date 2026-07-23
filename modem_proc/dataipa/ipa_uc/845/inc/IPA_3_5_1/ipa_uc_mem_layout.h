/*!
  @file
  ipa_uc_mem_layout.h

  @brief
  This file contains memory layout for the IPA uC

*/
/*===========================================================================

  Copyright (c) 2013 QUALCOMM Technologies Incorporated. All Rights Reserved

  Qualcomm Proprietary

  Export of this technology or software is regctlated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  QUALCOMM Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of QUALCOMM Technologies Incorporated.

===========================================================================*/

/*===========================================================================

                        EDIT HISTORY FOR MODULE

This section contains comments describing changes made to the modctle.
Notice that changes are listed in reverse chronological order.

$Header:

when       who     what, where, why
--------   ---     ----------------------------------------------------------
06/10/15   ack      Initial version
===========================================================================*/

#ifndef IPA_UC_MEM_LAYOUT_H_
#define IPA_UC_MEM_LAYOUT_H_

/*------------------------------------------------------------- 
         
           uC MEMORY PARTITION - IPA V3
           ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 
       |========================| 0x7FFF  --
       |                        |           | 
       |       MBOX ALIAS       |           |- 512 Bytes
       |                        |           |
       |========================| 0x7E00  --
       |                        |           |
       |         STACK          |           |- 512 Bytes 
       |                        |           |
       |========================| 0x7C00  --
       |                        |           |
       |     GSI TR and ER      |           |- 2 KB 
       |                        |           |
       |========================| 0x7400  -- 
       |                        |           | 
       |     Remaining DRAM     |           |-  13 KB
       |                        |           |
       |========================| 0x4000  --
       |                        |           |
       |                        |           |
       |                        |           | 
       |         IRAM           |           |-  16 KB 
       |                        |           | 
       |                        |           |
       |                        |           | 
        ========================  0x0000  --
 
--------------------------------------------------------------*/
       

#define IRAM_START_ADDR   0x0           
#define IRAM_SIZE         0x4000	/* IRAM Size: 16K */

#define DRAM_START_ADDR   0x4000
#define DRAM_TOTAL_SIZE   0x3E00	/* DRAM Size: 16K - (128 mailbox reg * 4 bytes) (Includes stack size and GSI TR/ER) */

#define DRAM_AVAILABLE_SIZE  0x3400 /* 16K - (128 mailbox reg * 4 bytes) - 512B stack - 2KB GSI rings*/

#define STACK_START_ADDR  0x7E00	/* Stack Top = At the top of DRAM. Aligned to 4 bytes*/
#define STACK_SIZE       -0x200		/* Stack size = 512 Bytes (grows downwards) */

#define IPA_UC_IRAM_OFFSET 0x60000

#define IPA_UC_IRAM_OFFSET_INTERNAL 0x10000 /* This mapping is for the physical address used by hardware within IPA. 
                                               It doesn’t map directly to system addresses (i.e IPA_UC_IRAM_OFFSET 0x60000) 
                                               since system address requires 4kb separation between resource groups */

#endif /* IPA_UC_MEM_LAYOUT_H_ */
