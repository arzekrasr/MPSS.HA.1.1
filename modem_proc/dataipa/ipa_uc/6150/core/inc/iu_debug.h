/*!
  @file
  iu_debug.h

  @brief
  Debug monitor definitions.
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

#ifndef IU_DEBUG_H
#define IU_DEBUG_H

#ifndef __ASSEMBLER__

/*! @brief Debug monitor interface. */
typedef struct
{
  uint32 active;  /*!< Debugger sets to 1 when it is attached, otherwise 0 */
  uint32 status;  /*!< IU sets to 0x80000000|exid when it enters monitor.
                       Host clears to 0 to signal IU to execute scratch area. */
  uint32 mbox0;   /*!< Mailbox 0: loaded into R0 before executing scratch, 
                       and written from R0 after executing scratch. 
                       By core_intf convention, this is initialized with the 
                       address of the code scratch area (16 bytes) at boot. */
  uint32 mbox1;   /*!< Mailbox 1: loaded into R1 before executing scratch,
                       and written from R1 after executing scratch. */
} iu_core_debug_t; 

#endif  // __ASSEMBLER__


/*! @brief Offsets with iu_core_debug_t structure. */
#define IU_CORE_DEBUG_ACTIVE_IDX         0
#define IU_CORE_DEBUG_ACTIVE_OFS         (4*IU_CORE_DEBUG_ACTIVE_IDX)
#define IU_CORE_DEBUG_STATUS_IDX         1
#define IU_CORE_DEBUG_STATUS_OFS         (4*IU_CORE_DEBUG_STATUS_IDX)
#define IU_CORE_DEBUG_MBOX0_IDX          2
#define IU_CORE_DEBUG_MBOX0_OFS          (4*IU_CORE_DEBUG_MBOX0_IDX)
#define IU_CORE_DEBUG_MBOX1_IDX          3
#define IU_CORE_DEBUG_MBOX1_OFS          (4*IU_CORE_DEBUG_MBOX1_IDX)
#define IU_CORE_DEBUG_WORDS              4
#define IU_CORE_DEBUG_SIZE               (4*IU_CORE_DEBUG_WORDS)



/*! @brief Debuginfo IDs.
    The host (or IU) can provide a debuginfo table for the debugger to query
    at runtime, using the <debuginfo> XML tag.
    Many of these have corresponding parameters in the debugger XML config. 
    Values queried from the target override values specified in the XML (or
    in place of it), as a way for target to provide dynamic configuration.

    The debuginfo table consists of (32-bit) word pairs: the first word 
    contains the header, second contains the data.
    The table must always end with an ID_END (and dummy data word).
    Table can exist on the host (e.g. DDR, TCM, accessible by Q6) or on the IU.

    Header format:
    bits[31:16]:  Magic number (IU_DEBUGINFO_HEADER)
    bits[15:8]:   ID (IU_DEBUGINFO_ID_*)
    bits[7:0]:    info - ID-specific information (length, etc.)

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

/*! @brief Must be bits[31:16] of each debuginfo header. */
#define IU_DEBUGINFO_HEADER_MSB          0x4955

/*! @brief No-op - debugger ignores this item. Host can use this for padding
    or storing local data, if desired.
    No corresponding XML configuration.
    info: ignored
    data: ignored
 */
#define IU_DEBUGINFO_ID_NOP              0x00

/*! @brief Enable - flag to indicate the target can be debugged.
    This can be used for a host (e.g. Q6) to indicate that the IU is powered
    up and PDMEM can be accessed.
    Corresponds to <enable> XML configuration, though a static value is not
    generally useful.
    info: 0 (other values reserved to indicate special status)
    data: 0=disabled, any non-zero=enabled
 */
#define IU_DEBUGINFO_ID_ENABLE           0x01

/*! @brief debug_addr - address of iu_core_debug_t structure on IU.
    Equivalent to <debug_addr> in XML.
    info: number of words in iu_core_debug_t (4)
    data: address in IU memory space of iu_code_debug_t structure 
 */
#define IU_DEBUGINFO_ID_DEBUG_ADDR       0x02

/*! @brief reg_addr - address of saved register state on IU.
    GPR[32] followed immediately by SPR[9].
    Equivalent to <reg_addr> in XML.
    info: Number of register words (41)
    data: address in IU memory space of register arrays
 */
#define IU_DEBUGINFO_ID_REG_ADDR         0x03

/*! @brief scratch_addr - address of instruction scratch memory on IU.
    The scratch area is used to stuff instructions from the debugger. 
    Equivalent to <scratch_addr> in XML.
    info: Number of scratch area words (4)
    data: address in IU memoory space of PMEM scratch
 */
#define IU_DEBUGINFO_ID_SCRATCH_ADDR     0x04

/*! @brief halt_addr - address which can be written to halt IU.
    See also halt_value.
    Equivalent to <halt_addr> in XML.
    info: 0 (other values reserved to indicate special halt behavior)
    data: address in host memory space of halt register
 */
#define IU_DEBUGINFO_ID_HALT_ADDR        0x05

/*! @brief halt_value - value to write to halt_addr to halt IU.
    Equivalent to <halt_value> in XML.
    info: 0 (other values reserved to indicate special behavior)
    data: value to write to halt_addr
 */
#define IU_DEBUGINFO_ID_HALT_VALUE       0x06

/*! @brief info_addr - reference to another address holding debuginfo.
    When encountering this ID, debuginfo parsing continues at the given
    address, and does NOT return - that is, the remainder of the current
    table is ignored.
    info: 0=default host access type (typically virtual),
          1=configured host access type (typically physical)
    data: host address of debuginfo table 
 */
#define IU_DEBUGINFO_ID_INFO_ADDR        0x80

/*! @brief End - indicates end of debuginfo table.
    Table must always end with this ID.
    info: ignored
    data: ignored
 */
#define IU_DEBUGINFO_ID_END              0xFF



/*! @brief Macro to define a debuginfo header. */
#define IU_DEBUGINFO_HEADER(_id,_info)  ( (IU_DEBUGINFO_HEADER_MSB<<16)|((_id)<<8)|(_info) )



#endif /* IU_DEBUG_H */
