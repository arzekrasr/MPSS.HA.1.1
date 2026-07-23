/*!
  @file
  iu_core_api.h

  @brief
  IU core shared memory interface.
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

#ifndef IU_CORE_API_H
#define IU_CORE_API_H

#include "iu_debug.h"
/*===========================================================================

                           INCLUDE FILES

===========================================================================*/




/*===========================================================================

                   EXTERNAL DEFINITIONS AND TYPES

===========================================================================*/

/*! @brief API structure version (should match api_version in iu_core_intf_t). */
#define IU_CORE_API_VERSION              0x11010001

/*! @brief Index of core interface within interface table. */
#define IU_INTF_CORE                     0


/*! @brief IU states, set in the MSB of iu_core_intf_t.state.
    States are cumulative (e.g. ACTIVE means initialized+active). 
    Error state is ORed with any other state. */
#define IU_INTF_STATE_INIT               (0x01000000)  /* Initialized by download */
#define IU_INTF_STATE_ACTIVE             (0x03000000)  /* Completed boot, running */
#define IU_INTF_STATE_SUSPEND            (0x09000000)  /* Suspended */
#define IU_INTF_STATE_RESUME             (0x0D000000)  /* Resuming/warm boot */
#define IU_INTF_STATE_MODE_MASK          (0x0F000000)  /* Mask for just the state bits */
#define IU_INTF_STATE_ERROR_BIT          31            /* Fatal error */
#define IU_INTF_STATE_ERROR_MASK         (BIT(IU_INTF_STATE_ERROR_BIT))


/*! @brief Hexagon to IU interrupts. 
    Pass these as the int_idx parameter to fw_iu_gen_interrupt().
    These directly map to IU interrupt indices, so there may be overlap. */
#define IU_INT_NMI            0   /* Non-maskable interrupt */
#define IU_INT_MAX            63  /* Max number of L1+L2 interrupts */

/*! @brief IU to Hexagon interrupts.
    Pass these as the irq parameter to fw_iu_get_irq_num() to remap to Q6 index. */
#define IU_IRQ_MAX            15

#ifndef MODEM_FW_NOT_HERCULES
// XXX Remove this after we sync tech APIs.
#define FW_IU_IRQ_CORE_RSP    0
#define FW_IU_INT_MAX         IU_INT_MAX
#define FW_IU_INT_NMI         IU_INT_NMI
#define FW_IU_IRQ_MAX         IU_IRQ_MAX

#endif


/*! @brief Core commands */
// 0 is reserved
#define IU_CMD_NOP                   1   /* No-op, just responds to command */
#define IU_CMD_SUSPEND               2   /* Core suspend/sleep. Wakeup requires warm boot. */


/*! @brief Offsets in iu_core_intf_t, used by asm. IU validates these
    against OFFSETOF(). */
//#define IU_CORE_INTF_API_VERSION_OFS     0
//#define IU_CORE_INTF_BUILD_VERSION_OFS   4
//#define IU_CORE_INTF_STATE_OFS           8
//#define IU_CORE_INTF_ERR_OFS             28
//#define IU_CORE_INTF_GPR_OFS             60	
//#define IU_CORE_INTF_SPR_OFS             188
#define IU_CORE_INTF_GPR_OFS             0	
#define IU_CORE_INTF_SPR_OFS             128
#define IU_CORE_INTF_DEBUG_OFS           164
//#define IU_CORE_INTF_SIZE                232


#ifndef __ASSEMBLER__

/*! @brief Interface table entry format. */
typedef struct
{
  uint32 addr;    /*!< Address of region */
  uint32 size;    /*!< Size (in bytes) of region */

} iu_intf_entry_t;


/*! @brief Core API structure.
    This is linked from the interface shared memory table always at
    index 0 (IU_INTF_CORE). 
    It holds IU state and top-level command/response interface.
 */
typedef struct //87bc
{//87bc
 uint32 GPR[32]; /*!< 0 offset */
 uint32 SPR[9]; /*! <128 offset */

  #if 0 
  uint32 api_version;   /*!< Version of the API (IU_CORE_API_VERSION) 0*/
  uint32 build_version; /*!< IU build version 4 */

  uint32 state;         /*!< Current operating state 8 */

  uint32 cmd_rsp[4];    /*!< Command/response interface 12 */

  uint32 err[8];        /*!< Error info 28 */
#endif
  uint32 debug[4];      /* !< Offset 164 */
  
  uint32 client;
  uint32 type;
  uint32 id;
  uint32 payload;
 // uint32 scratch[4];  /*!< Address (usually physical) of scratch code memory (32B) - offset 180 */
} iu_core_regs_t; 

// iu_intf_entry_t iu_intf_table[];
extern iu_core_regs_t iu_core_regs;

typedef struct
{
  uint32 opcode;
  uint32 value;
}iu_debug_info_t;

/*! @brief Debuginfo IDs.
Example debuginfo table (each line is 32 bits):

// Address of scratch code memory, size 16 bytes = 16/4 words. 
(IU_DEBUGINFO_HEADER<<16) | (IU_DEBUGINFO_ID_SCRATCH<<8) | (16/4),
&_iu_debug_scratch,

// Address of saved registers GPR[32]SPR[9], size (32+9) words.
(IU_DEBUGINFO_HEADER<<16) | (IU_DEBUGINFO_ID_REG_ADDR<<8) | (32+9),
iu_core_info.GPR,
 
// Indicates end of debuginfo table, must include a dummy data word
(IU_DEBUGINFO_HEADER<<16) | (IU_DEBUGINFO_ID_END<<8) | 0,
0x00000000
*/
 extern uint32 _iu_debug_scratch[];

 extern iu_debug_info_t  iu_debug_info[4];

#endif  // __ASSEMBLER__

#endif /* IU_CORE_API_H */
