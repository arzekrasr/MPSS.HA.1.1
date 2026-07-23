/*!
  @file
  iu_hw.h

  @brief
  Hardware interface for IU peripherals.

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

#ifndef IU_HW_H
#define IU_HW_H

/*===========================================================================

                           INCLUDE FILES

===========================================================================*/

#include "iu.h"

/* Target-specific HW includes */
//#include TARGET_HW_INCLUDE


/*===========================================================================

                   EXTERNAL DEFINITIONS AND TYPES

===========================================================================*/


/*===========================================================================
 * These definitions were copied from msmhwio.h
 *
 * For many of these, there are indexed forms for register arrays, e.g.
 * HWIO_INI and HWIO_INI2.
 *
 * #define HWIO_IN(hwiosym)
 *    Perform input on register hwiosym. 
 *
 * #define HWIO_INM(hwiosym, m)
 *    Perform masked input on register hwiosym applying mask m. 
 *
 * #define HWIO_INF(hwio_regsym, hwio_fldsym)
 *    Read the value from the given field in the given register.
 *
 * #define HWIO_OUT(hwiosym, val)
 *    Write input val on register hwiosym. 
 *
 * #define HWIO_OUTM(hwiosym, mask, val)
 *    Write input val on register hwiosym. Input mask is applied to val 
 *    such that only bits in mask are updated on register hwiosym.
 *    Not atomic, will do a read-modify-write.
 *
 * #define HWIO_OUTF(hwio_regsym, hwio_fldsym, val)
 *    Set the given field in the given register to the given value, without
 *    modifying other fields.
 *    Not atomic, will do a read-modify-write.
 *
 * #define HWIO_ADDR(hwiosym)
 *    Get the register address of hwiosym, in processor virtual address space.
 *
 * #define HWIO_PHYS(hwiosym)
 *    Get the register address of hwiosym, in physical address space. 
 *
 * #define HWIO_RMSK(hwiosym)
 *    Get the mask describing valid bits in register hwiosym. 
 *
 * #define HWIO_FMSK(hwio_regsym, hwio_fldsym)
 *    Get the bit field mask for bit field hwio_fldsym in register hwio_regsym.
 *
 * #define HWIO_SHFT(hwio_regsym, hwio_fldsym)
 *    Get the shift value of the least significant bit of bit field hwio_fldsym
 *    in register hwio_regsym. 
 *
 * #define HWIO_FVAL(hwio_regsym, hwio_fldsym, val)
 *    Shift and mask the given val to the reg/field position.
 *    Does not do HW access. 
 *
 * #define HWIO_SETFVAL(hwio_regsym, hwio_fldsym, reg, val)
 *    Set the field to val of a locally stored variable "reg".
 *    Like HWIO_OUTF, but without accessing HW.
 *
 * #define HWIO_EXTRACTFVAL(hwio_regsym, hwio_fldsym, reg)
 *    Get the field to val of a locally stored variable "reg".
 *    Like HWIO_INF, but without accessing HW.
 *
 * #define HWIO_INSERT(reg, hwio_regsym, hwio_fldsym, val) 
 * #define HWIO_EXTRACT(reg, hwio_regsym, hwio_fldsym)
 *    Like HWIO_SETFVAL and HWIO_EXTRACTFVAL with different argument ordering,
 *    legacy use.
 *
 *===========================================================================*/

#define HWIO_IN(hwiosym)                                 __msmhwio_in(hwiosym)
#define HWIO_INI(hwiosym, index)                         __msmhwio_ini(hwiosym, index)
#define HWIO_INI2(hwiosym, index1, index2)               __msmhwio_ini2(hwiosym, index1, index2)
#define HWIO_INM(hwiosym, mask)                          __msmhwio_inm(hwiosym, mask)
#define HWIO_INMI(hwiosym, index, mask)                  __msmhwio_inmi(hwiosym, index, mask)
#define HWIO_INMI2(hwiosym, index1, index2, mask)        __msmhwio_inmi2(hwiosym, index1, index2, mask)
#define HWIO_OUT(hwiosym, val)                           __msmhwio_out(hwiosym, val)
#define HWIO_OUTI(hwiosym, index, val)                   __msmhwio_outi(hwiosym, index, val)
#define HWIO_OUTI2(hwiosym, index1, index2, val)         __msmhwio_outi2(hwiosym, index1, index2, val)
#define HWIO_OUTM(hwiosym, mask, val)                    __msmhwio_outm(hwiosym, mask, val)
#define HWIO_OUTMI(hwiosym, index, mask, val)            __msmhwio_outmi(hwiosym, index, mask, val)
#define HWIO_OUTMI2(hwiosym, index1, index2, mask, val)  __msmhwio_outmi2(hwiosym, index1, index2, mask, val)
#define HWIO_ADDR(hwiosym)                               __msmhwio_addr(hwiosym)
#define HWIO_ADDRI(hwiosym, index)                       __msmhwio_addri(hwiosym, index)
#define HWIO_ADDRI2(hwiosym, index1, index2)             __msmhwio_addri2(hwiosym, index1, index2)
#define HWIO_RMSK(hwiosym)                               __msmhwio_rmsk(hwiosym)
#define HWIO_RMSKI(hwiosym, index)                       __msmhwio_rmski(hwiosym, index)
#define HWIO_SHFT(hwio_regsym, hwio_fldsym)              __msmhwio_shft(hwio_regsym, hwio_fldsym)
#define HWIO_FMSK(hwio_regsym, hwio_fldsym)              __msmhwio_fmsk(hwio_regsym, hwio_fldsym)
#define HWIO_PHYS(hwiosym)                               __msmhwio_phys(hwiosym)
#define HWIO_PHYSI(hwiosym, index)                       __msmhwio_physi(hwiosym, index)
#define HWIO_PHYSI2(hwiosym, index1, index2)             __msmhwio_physi2(hwiosym, index1, index2)

#define HWIO_INF(io, field)                              (HWIO_INM(io, HWIO_FMSK(io, field)) >> HWIO_SHFT(io, field))
#define HWIO_INFI(io, index, field)                      (HWIO_INMI(io, index, HWIO_FMSK(io, field)) >> HWIO_SHFT(io, field))
#define HWIO_INFI2(io, index1, index2, field)            (HWIO_INMI2(io, index1, index2, HWIO_FMSK(io, field)) >> HWIO_SHFT(io, field))
#define HWIO_OUTF(io, field, val)                        HWIO_OUTM(io, HWIO_FMSK(io, field), (uint32)(val) << HWIO_SHFT(io, field))
#define HWIO_OUTFI(io, index, field, val)                HWIO_OUTMI(io, index, HWIO_FMSK(io, field), (uint32)(val) << HWIO_SHFT(io, field))
#define HWIO_OUTFI2(io, index1, index2, field, val)      HWIO_OUTMI2(io, index1, index2, HWIO_FMSK(io, field), (uint32)(val) << HWIO_SHFT(io, field))
#define HWIO_FVAL(io, field, val)                        (((uint32)(val) << HWIO_SHFT(io, field)) & HWIO_FMSK(io, field))
#define HWIO_SETFVAL(io, field, reg, val)                (((uint32)(reg) & ~HWIO_FMSK(io, field)) | HWIO_FVAL(io, field, val))   
#define HWIO_EXTRACTFVAL(io, field, reg)                 (((uint32)(reg) & HWIO_FMSK(io, field)) >> HWIO_SHFT(io, field))
#define HWIO_EXTRACT(reg, io, field)                     HWIO_EXTRACTFVAL(io, field, reg)
#define HWIO_INSERT(reg, io, field, val)                 HWIO_SETFVAL(io, field, reg, val)

#define __msmhwio_in(hwiosym)                            HWIO_##hwiosym##_IN
#define __msmhwio_ini(hwiosym, index)                    HWIO_##hwiosym##_INI(index)
#define __msmhwio_ini2(hwiosym, index1, index2)          HWIO_##hwiosym##_INI2(index1, index2)
#define __msmhwio_inm(hwiosym, mask)                     HWIO_##hwiosym##_INM(mask)
#define __msmhwio_inmi(hwiosym, index, mask)             HWIO_##hwiosym##_INMI(index, mask)
#define __msmhwio_inmi2(hwiosym, index1, index2, mask)   HWIO_##hwiosym##_INMI2(index1, index2, mask)
#define __msmhwio_out(hwiosym, val)                      HWIO_##hwiosym##_OUT(val)
#define __msmhwio_outi(hwiosym, index, val)              HWIO_##hwiosym##_OUTI(index,val)
#define __msmhwio_outi2(hwiosym, index1, index2, val)    HWIO_##hwiosym##_OUTI2(index1, index2, val)
#define __msmhwio_outm(hwiosym, mask, val)               HWIO_##hwiosym##_OUTM(mask, val)
#define __msmhwio_outmi(hwiosym, index, mask, val)       HWIO_##hwiosym##_OUTMI(index, mask, val)
#define __msmhwio_outmi2(hwiosym, index1, index2, mask, val) HWIO_##hwiosym##_OUTMI2(index1, index2, mask, val)
#define __msmhwio_addr(hwiosym)                          HWIO_##hwiosym##_ADDR
#define __msmhwio_addri(hwiosym, index)                  HWIO_##hwiosym##_ADDR(index)
#define __msmhwio_addri2(hwiosym, index1, index2)        HWIO_##hwiosym##_ADDR(index1, index2)
#define __msmhwio_rmsk(hwiosym)                          HWIO_##hwiosym##_RMSK
#define __msmhwio_rmski(hwiosym, index)                  HWIO_##hwiosym##_RMSK(index)
#define __msmhwio_fmsk(hwio_regsym, hwio_fldsym)         HWIO_##hwio_regsym##_##hwio_fldsym##_BMSK
#define __msmhwio_shft(hwio_regsym, hwio_fldsym)         HWIO_##hwio_regsym##_##hwio_fldsym##_SHFT
#define __msmhwio_phys(hwiosym)                          HWIO_##hwiosym##_PHYS
#define __msmhwio_physi(hwiosym, index)                  HWIO_##hwiosym##_PHYS(index)
#define __msmhwio_physi2(hwiosym, index1, index2)        HWIO_##hwiosym##_PHYS(index1, index2)

#define in_dword(addr)              (__inpdw(addr))
#define in_dword_masked(addr, mask) (__inpdw(addr) & (mask))
#define out_dword(addr, val)        __outpdw(addr,val)
#define out_dword_masked_ns(io, mask, val, current_reg_content) \
  (void) out_dword( io, ((current_reg_content & (uint32)(~(mask))) | ((uint32)((val) & (mask)))) )

#define __inpdw(port)       (*((volatile uint32 *) (port)))
#define __outpdw(port, val) (*((volatile uint32 *) (port)) = ((uint32) (val)))



/*===========================================================================
 * Macros for accessing CPRIF, similar to the above.
 *===========================================================================*/

#define HWCPRIF_IN(hwiosym)                                 __hwcprif_in(hwiosym)
#define HWCPRIF_INI(hwiosym, index)                         __hwcprif_ini(hwiosym, index)
#define HWCPRIF_INI2(hwiosym, index1, index2)               __hwcprif_ini2(hwiosym, index1, index2)
#define HWCPRIF_INM(hwiosym, mask)                          __hwcprif_inm(hwiosym, mask)
#define HWCPRIF_INMI(hwiosym, index, mask)                  __hwcprif_inmi(hwiosym, index, mask)
#define HWCPRIF_INMI2(hwiosym, index1, index2, mask)        __hwcprif_inmi2(hwiosym, index1, index2, mask)
#define HWCPRIF_OUT(hwiosym, val)                           __hwcprif_out(hwiosym, val)
#define HWCPRIF_OUTI(hwiosym, index, val)                   __hwcprif_outi(hwiosym, index, val)
#define HWCPRIF_OUTI2(hwiosym, index1, index2, val)         __hwcprif_outi2(hwiosym, index1, index2, val)
#define HWCPRIF_OUTM(hwiosym, mask, val)                    __hwcprif_outm(hwiosym, mask, val)
#define HWCPRIF_OUTMI(hwiosym, index, mask, val)            __hwcprif_outmi(hwiosym, index, mask, val)
#define HWCPRIF_OUTMI2(hwiosym, index1, index2, mask, val)  __hwcprif_outmi2(hwiosym, index1, index2, mask, val)
#define HWCPRIF_ADDR(hwiosym)                               __hwcprif_addr(hwiosym)
#define HWCPRIF_ADDRI(hwiosym, index)                       __hwcprif_addri(hwiosym, index)
#define HWCPRIF_ADDRI2(hwiosym, index1, index2)             __hwcprif_addri2(hwiosym, index1, index2)
#define HWCPRIF_RMSK(hwiosym)                               __hwcprif_rmsk(hwiosym)
#define HWCPRIF_RMSKI(hwiosym, index)                       __hwcprif_rmski(hwiosym, index)
#define HWCPRIF_SHFT(hwio_regsym, hwio_fldsym)              __hwcprif_shft(hwio_regsym, hwio_fldsym)
#define HWCPRIF_FMSK(hwio_regsym, hwio_fldsym)              __hwcprif_fmsk(hwio_regsym, hwio_fldsym)
#define HWCPRIF_PHYS(hwiosym)                               __hwcprif_phys(hwiosym)
#define HWCPRIF_PHYSI(hwiosym, index)                       __hwcprif_physi(hwiosym, index)
#define HWCPRIF_PHYSI2(hwiosym, index1, index2)             __hwcprif_physi2(hwiosym, index1, index2)

#define HWCPRIF_INF(io, field)                              (HWCPRIF_INM(io, HWCPRIF_FMSK(io, field)) >> HWCPRIF_SHFT(io, field))
#define HWCPRIF_INFI(io, index, field)                      (HWCPRIF_INMI(io, index, HWCPRIF_FMSK(io, field)) >> HWCPRIF_SHFT(io, field))
#define HWCPRIF_INFI2(io, index1, index2, field)            (HWCPRIF_INMI2(io, index1, index2, HWCPRIF_FMSK(io, field)) >> HWCPRIF_SHFT(io, field))
#define HWCPRIF_OUTF(io, field, val)                        HWCPRIF_OUTM(io, HWCPRIF_FMSK(io, field), (uint32)(val) << HWCPRIF_SHFT(io, field))
#define HWCPRIF_OUTFI(io, index, field, val)                HWCPRIF_OUTMI(io, index, HWCPRIF_FMSK(io, field), (uint32)(val) << HWCPRIF_SHFT(io, field))
#define HWCPRIF_OUTFI2(io, index1, index2, field, val)      HWCPRIF_OUTMI2(io, index1, index2, HWCPRIF_FMSK(io, field), (uint32)(val) << HWCPRIF_SHFT(io, field))
#define HWCPRIF_FVAL(io, field, val)                        (((uint32)(val) << HWCPRIF_SHFT(io, field)) & HWCPRIF_FMSK(io, field))
#define HWCPRIF_SETFVAL(io, field, reg, val)                (((uint32)(reg) & ~HWCPRIF_FMSK(io, field)) | HWCPRIF_FVAL(io, field, val))   
#define HWCPRIF_EXTRACTFVAL(io, field, reg)                 (((uint32)(reg) & HWCPRIF_FMSK(io, field)) >> HWCPRIF_SHFT(io, field))
#define HWCPRIF_EXTRACT(reg, io, field)                     HWCPRIF_EXTRACTFVAL(io, field, reg)
#define HWCPRIF_INSERT(reg, io, field, val)                 HWCPRIF_SETFVAL(io, field, reg, val)

#define __hwcprif_in(hwiosym)                            HWCPRIF_##hwiosym##_IN
#define __hwcprif_ini(hwiosym, index)                    HWCPRIF_##hwiosym##_INI(index)
#define __hwcprif_ini2(hwiosym, index1, index2)          HWCPRIF_##hwiosym##_INI2(index1, index2)
#define __hwcprif_inm(hwiosym, mask)                     HWCPRIF_##hwiosym##_INM(mask)
#define __hwcprif_inmi(hwiosym, index, mask)             HWCPRIF_##hwiosym##_INMI(index, mask)
#define __hwcprif_inmi2(hwiosym, index1, index2, mask)   HWCPRIF_##hwiosym##_INMI2(index1, index2, mask)
#define __hwcprif_out(hwiosym, val)                      HWCPRIF_##hwiosym##_OUT(val)
#define __hwcprif_outi(hwiosym, index, val)              HWCPRIF_##hwiosym##_OUTI(index,val)
#define __hwcprif_outi2(hwiosym, index1, index2, val)    HWCPRIF_##hwiosym##_OUTI2(index1, index2, val)
#define __hwcprif_outm(hwiosym, mask, val)               HWCPRIF_##hwiosym##_OUTM(mask, val)
#define __hwcprif_outmi(hwiosym, index, mask, val)       HWCPRIF_##hwiosym##_OUTMI(index, mask, val)
#define __hwcprif_outmi2(hwiosym, index1, index2, mask, val) HWCPRIF_##hwiosym##_OUTMI2(index1, index2, mask, val)
#define __hwcprif_addr(hwiosym)                          HWCPRIF_##hwiosym##_ADDR
#define __hwcprif_addri(hwiosym, index)                  HWCPRIF_##hwiosym##_ADDR(index)
#define __hwcprif_addri2(hwiosym, index1, index2)        HWCPRIF_##hwiosym##_ADDR(index1, index2)
#define __hwcprif_rmsk(hwiosym)                          HWCPRIF_##hwiosym##_RMSK
#define __hwcprif_rmski(hwiosym, index)                  HWCPRIF_##hwiosym##_RMSK(index)
#define __hwcprif_fmsk(hwio_regsym, hwio_fldsym)         HWCPRIF_##hwio_regsym##_##hwio_fldsym##_BMSK
#define __hwcprif_shft(hwio_regsym, hwio_fldsym)         HWCPRIF_##hwio_regsym##_##hwio_fldsym##_SHFT
#define __hwcprif_phys(hwiosym)                          HWCPRIF_##hwiosym##_PHYS
#define __hwcprif_physi(hwiosym, index)                  HWCPRIF_##hwiosym##_PHYS(index)
#define __hwcprif_physi2(hwiosym, index1, index2)        HWCPRIF_##hwiosym##_PHYS(index1, index2)


#define in_cprif(addr)              (IU_R_mfcp_R(addr))
#define in_cprif_masked(addr, mask) (in_cprif(addr) & (mask))

/* Write macros with constant addresses. HWCPRIF_* macros use these */
#define out_cprif_const(addr, val)        IU_mtcpai_RI(val,addr)
#define out_cprif_const_masked_ns(io, mask, val, current_reg_content) \
  (void) out_cprif_const( io, ((current_reg_content & (uint32)(~(mask))) | ((uint32)((val) & (mask)))) )

/* Write macros with non-constant addresses, stored in registers */
#define out_cprif(addr, val)              IU_mtcp_RR(val,addr)
#define out_cprif_masked_ns(io, mask, val, current_reg_content) \
  (void) out_cprif( io, ((current_reg_content & (uint32)(~(mask))) | ((uint32)((val) & (mask)))) )



#endif /* IU_HW_H */
