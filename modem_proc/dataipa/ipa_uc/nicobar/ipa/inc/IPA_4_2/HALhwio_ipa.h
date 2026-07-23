#ifndef HAL_HWIO_IPA_H
#define HAL_HWIO_IPA_H
/*
==============================================================================

FILE:         HALhwio_ipa.h

DESCRIPTION:  
  Hardware IO abstraction APIs.

==============================================================================

                             Edit History

$Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/inc/IPA_4_2/HALhwio_ipa.h#1 $

==============================================================================
          Copyright © 2016 Qualcomm Technologies Incorporated.
                    All Rights Reserved.
                  QUALCOMM Proprietary/GTDR
==============================================================================
*/


/* -----------------------------------------------------------------------
** Includes
** ----------------------------------------------------------------------- */

/*
 * Common types.
 */
#include "msmhwio.h"
#include "msmhwiobase.h"
#include "msmhwioreg.h"

/* ----------------------------------------------------------------------- 
**                     IPA MACRO'S ASSISTANT
** ----------------------------------------------------------------------- */

/*
* The following set provides the service to construct the name of a macro by concatenation of its parts. 
*/
#define IPA_UNITE_ASSIST(X,Y)  X ## _ ## Y                     /* uniting (concatenation) of two part of a name into the one whole */
#define IPA_UNITE(X,Y)         IPA_UNITE_ASSIST(X,Y)           /* = X_Y */
#define IPA_HWIO_UNITE(X,Y)    IPA_UNITE(IPA_UNITE(HWIO,X),Y)  /* = HWIO_X_Y */

/* ----------------------------------------------------------------------- 
**                              IPA MACROS
** ----------------------------------------------------------------------- */

#ifndef IPAH_SYM	/* allow redefinition in platform level */
#define IPAH_SYM(hwiosym)			IPA_##hwiosym
#endif

#define IPAH_ADDR                                           IPAH_OFFST
#define IPAH_ADDRn                                          IPAH_OFFSTn

#define IPA_HWIO_ADDR(hwiosym)                              IPA_HWIO_UNITE(IPAH_SYM(hwiosym),ADDR)
#define IPA_HWIO_ADDRI(hwiosym, index)                      IPA_HWIO_UNITE(IPAH_SYM(hwiosym),n_ADDR(index))
#define IPA_HWIO_ADDRI2(hwiosym, index1, index2)            IPA_HWIO_UNITE(IPAH_SYM(hwiosym),m_n_ADDR((index1), (index2)))
#define IPA_HWIO_PHYS(hwiosym)                              IPA_HWIO_ADDR(hwiosym)
#define IPA_HWIO_PHYSI(hwiosym, index)                      IPA_HWIO_ADDRI(hwiosym, index)
#define IPA_HWIO_PHYSI2(hwiosym, index1, index2)            IPA_HWIO_ADDRI2(hwiosym, index1, index2)
#define IPA_HWIO_POR(hwiosym)                               IPA_HWIO_UNITE(IPAH_SYM(hwiosym),POR)
#define IPA_HWIO_PORI(hwiosym)                              IPA_HWIO_UNITE(IPAH_SYM(hwiosym),n_POR)
#define IPA_HWIO_RMSK(hwiosym)                              IPA_HWIO_UNITE(IPAH_SYM(hwiosym),RMSK)
#define IPA_HWIO_RMSKI(hwiosym)                             IPA_HWIO_UNITE(IPAH_SYM(hwiosym),n_RMSK)

#define IPAH_OFFST(hwiosym)                                 ((IPA_HWIO_PHYS(hwiosym)) - IPA_BASE_ADDRESS)   
#define IPAH_OFFSTn(hwiosym, index)                         (IPA_HWIO_PHYSI(hwiosym, index) - IPA_BASE_ADDRESS)
#define IPAH_OFFSTn2(hwiosym, index1, index2)               (IPA_HWIO_PHYSI2(hwiosym, (index1), (index2)) - IPA_BASE_ADDRESS)

#define IPAH_BSMSK(hwiosym,field)                           IPA_HWIO_UNITE(IPAH_SYM(hwiosym),field##_BMSK) 
#define IPAH_SHFT(hwiosym,field)                            IPA_HWIO_UNITE(IPAH_SYM(hwiosym),field##_SHFT)
#define IPAH_BSMSKI(hwiosym,field)                          IPA_HWIO_UNITE(IPAH_SYM(hwiosym),n_##field##_BMSK) 
#define IPAH_SHFTI(hwiosym,field)                           IPA_HWIO_UNITE(IPAH_SYM(hwiosym),n_##field##_SHFT)

#define IPA_HWIO_IN(hwiosym)                      in_dword(IPA_BASE_ADDRESS + IPAH_OFFST(hwiosym))                          
#define IPA_HWIO_OUT(hwiosym, val)                out_dword(IPA_BASE_ADDRESS + IPAH_OFFST(hwiosym), (val))         
#define IPA_HWIO_INI(hwiosym, index)              in_dword(IPA_BASE_ADDRESS + IPAH_OFFSTn(hwiosym,index))
#define IPA_HWIO_OUTI(hwiosym, index, val)        out_dword(IPA_BASE_ADDRESS + IPAH_OFFSTn(hwiosym,index), (val))
#define IPA_HWIO_OUTI2(hwiosym, idx1, idx2, val)  out_dword(IPA_BASE_ADDRESS + IPAH_OFFSTn2(hwiosym, (idx1), (idx2)), (val))

#define IPA_HWIO_INM(hwiosym, mask)               ( IPA_HWIO_IN(hwiosym) & (mask))
#define IPA_HWIO_OUTM(hwiosym, mask, val)         IPA_HWIO_OUT(hwiosym, ((IPA_HWIO_IN(hwiosym) & (~(mask))) | ((val) & (mask))))
#define IPA_HWIO_INMI(hwiosym, index, mask)       ( IPA_HWIO_INI(hwiosym, index) & (mask))
#define IPA_HWIO_OUTMI(hwiosym, index, mask, val) IPA_HWIO_OUTI(hwiosym, index, ((IPA_HWIO_INI(hwiosym, index) & (~(mask))) | ((val) & (mask))))

#define IPA_HWIO_INF(hwiosym, field)               ( (IPA_HWIO_IN(hwiosym) & IPAH_BSMSK(hwiosym,field))>>IPAH_SHFT(hwiosym,field))
#define IPA_HWIO_OUTF(hwiosym, field, val)         IPA_HWIO_OUT(hwiosym, ((IPA_HWIO_IN(hwiosym) & (~(IPAH_BSMSK(hwiosym,field)))) | ((val<<IPAH_SHFT(hwiosym,field)) & (IPAH_BSMSK(hwiosym,field)))))
#define IPA_HWIO_INFI(hwiosym, index, field)       ( (IPA_HWIO_INI(hwiosym , index) & IPAH_BSMSKI(hwiosym,field))>>IPAH_SHFTI(hwiosym,field))
#define IPA_HWIO_OUTFI(hwiosym, index, field, val) IPA_HWIO_OUTI(hwiosym, index, \
   ((IPA_HWIO_INI(hwiosym,index) & (~(IPAH_BSMSKI(hwiosym,field)))) | \
   ((val<<IPAH_SHFTI(hwiosym,field)) & (IPAH_BSMSKI(hwiosym,field)))))

#define IPA_HWIO_OUTF2I(hwiosym, index, field1, field2, val1, val2) \
    IPA_HWIO_OUTI(hwiosym, index, \
        ((IPA_HWIO_INI(hwiosym,index) & (~(IPAH_BSMSKI(hwiosym,field1) | IPAH_BSMSKI(hwiosym,field2)))) | \
        ((((val1) << IPAH_SHFTI(hwiosym, field1)) & IPAH_BSMSKI(hwiosym, field1)) | \
        (((val2) << IPAH_SHFTI(hwiosym, field2)) & IPAH_BSMSKI(hwiosym, field2)))))

#define HAL_DEBUG_COUNTER_CTRL   DEBUG_CNT_CTRL
#define HAL_DEBUG_COUNTER_REG    DEBUG_CNT_REG

/* ----------------------------------------------------------------------- 
**                              IPA BAM MACROS
** ----------------------------------------------------------------------- */
#ifndef IPA_BAMH_SYM	/* allow redefinition in platform level */
#define IPA_BAMH_SYM(hwiosym)			 BAM_##hwiosym
#endif

#define IPA_BAM_REG_BASE_PHYS                IPA_BAMH_SYM(REG_BASE_PHYS)

#define BAM_HWIO_PHYS(hwiosym)               IPA_HWIO_UNITE(IPA_BAMH_SYM(hwiosym),PHYS)
#define BAM_HWIO_PHYSI(hwiosym, index)       IPA_HWIO_UNITE(IPA_BAMH_SYM(hwiosym##n),PHYS(index))
#define BAM_HWIO_PHYS_I(hwiosym, index)      IPA_HWIO_UNITE(IPA_BAMH_SYM(hwiosym),n_PHYS(index))

#define BAM_OFFST(hwiosym)         ((BAM_HWIO_PHYS(hwiosym)) - IPA_BAM_REG_BASE_PHYS)
#define BAM_OFFSTn(hwiosym, index) (BAM_HWIO_PHYSI(hwiosym, index) - IPA_BAM_REG_BASE_PHYS)
#define BAM_OFFST_n(hwiosym, index) (BAM_HWIO_PHYS_I(hwiosym, index) - IPA_BAM_REG_BASE_PHYS)

#endif /* HAL_HWIO_IPA_H */

