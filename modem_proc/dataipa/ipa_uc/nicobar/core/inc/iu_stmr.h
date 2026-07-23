/*!
  @file
  iu_stmr.h

  @brief
  Modem IU STMR inline functions.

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

#ifndef IU_STMR_H
#define IU_STMR_H

/*===========================================================================

                           INCLUDE FILES

===========================================================================*/

#include "iu.h"
#include "iu_hw.h"

/*===========================================================================

                   EXTERNAL DEFINITIONS AND TYPES

===========================================================================*/

/*! @brief Number of significant bits in IU USTMR, and its mask. */
#define IU_STMR_BITS               24
#define IU_STMR_MASK               ((1<<IU_STMR_BITS)-1)    

COMPILE_ASSERT(IU_STMR_MASK == HWCPRIF_RMSK(IU_SCP_UNIV_STMR_CNT));   

/*! @brief Left shift value to convert UNIV_STMR to IU time format. */
#define IU_TIME_SHFT               (32-IU_STMR_BITS)        

/*! @brief Read the IU UNIV_STMR time register. */
#define IU_READ_USTMR()            (HWCPRIF_IN(IU_SCP_UNIV_STMR_CNT))

/*! @brief Hz tick rate of the STMR */
#define IU_STMR_RATE_HZ            19200000

/*! @brief STMR rate in MHz, Q16 */
#define IU_STMR_RATE_MHZ_Q8       ((uint32)((IU_STMR_RATE_HZ/1000000.0)*(1<<8)))

/*! @brief Convert microseconds to number of XO ticks (rounded up). */
#define IU_STMR_USEC_TO_TICKS(_usec) \
  ( ( (_usec) * IU_STMR_RATE_MHZ_Q8 + 255) / 256 )


/*! @brief IU time value.
    This is an MSb-aligned UNIV_STMR value, for easier handling of wraparound
    compares.
    It should only be accessed inside the iu_time* functions. */
typedef union
{
  uint32 _time;  /*!< MSb aligned time */
  struct {
    uint32           : IU_TIME_SHFT;
    uint32 _time_lsb : IU_STMR_BITS;
  };
} iu_time_t;

COMPILE_ASSERT(sizeof(iu_time_t) == sizeof(uint32));


/*===========================================================================

                    EXTERNAL FUNCTION PROTOTYPES

===========================================================================*/


/*===========================================================================

  FUNCTION:  iu_time_from_ustmr

===========================================================================*/
/*!
    @brief
    Convert a UNIV_STMR time to MSb-aligned iu_time_t format.
    Least significant bits will be padded with zeros.

    @return
    iu_time_t value.
*/
/*=========================================================================*/
INLINE iu_time_t iu_time_from_ustmr(uint32 ustmr)
{
  iu_time_t iu_time;
  iu_time._time = ustmr << IU_TIME_SHFT;
  return iu_time;
} /* iu_time_from_ustmr() */


/*===========================================================================

  FUNCTION:  iu_time_to_ustmr

===========================================================================*/
/*!
    @brief
    Convert a iu_time_t format to UNIV_STMR.
    Most significant bits will be zero.

    @return
    UNIV_STMR value.
*/
/*=========================================================================*/
INLINE uint32 iu_time_to_ustmr(iu_time_t iu_time)
{
  return (iu_time._time >> IU_TIME_SHFT); 
} /* iu_time_to_ustmr() */


/*===========================================================================

  FUNCTION:  iu_time_add

===========================================================================*/
/*!
    @brief
    Add two IU time counts, return the result in IU time units.

    @return
    a+b with wraparound, in IU time units.
*/
/*=========================================================================*/
INLINE iu_time_t iu_time_add
(
  iu_time_t a,  /*!< First counter */
  iu_time_t b   /*!< Second counter */
)
{
  iu_time_t sum;
  sum._time = a._time + b._time;
  return sum;
} /* iu_time_add() */


/*===========================================================================

  FUNCTION:  iu_ustmr_add

===========================================================================*/
/*!
    @brief
    Add two IU USTMR counts, return the result in IU USMTR units.

    @return
    a+b with wraparound, in IU USTMR units.
*/
/*=========================================================================*/
INLINE uint32 iu_ustmr_add
(
  uint32 a,  /*!< First counter */
  uint32 b   /*!< Second counter */
)
{
  uint32 sum;
  sum = (a + b)&IU_STMR_MASK;
  return sum;
} /* iu_ustmr_add() */


/*===========================================================================

  FUNCTION:  iu_time_add_ustmr

===========================================================================*/
/*!
    @brief
    Add an IU and a USTMR time count, return the result in IU time units.

    @return
    a+b with wraparound, in IU time units.
*/
/*=========================================================================*/
INLINE iu_time_t iu_time_add_ustmr
(
  iu_time_t a,      /*!< First counter, in IU time */
  uint32 b          /*!< Second counter, in USTMR */
)
{
  return iu_time_add(a, iu_time_from_ustmr(b));
} /* iu_time_add_ustmr() */



/*===========================================================================

  FUNCTION:  iu_time_diff

===========================================================================*/
/*!
    @brief
    Return wraparound difference between two IU times.

    @detail
    With two MSb-aligned IU times a and b, this calculates the wraparound
    difference diff=(a - b).
    Wraparound is modulo half the IU time range.

    Positive values mean that a is larger than b, negative means that a is
    less than b.
    The effective range of comparison must be less than half the range of 
    IU timestamps or the result will be ambiguous. 
    
    To compare (a {op} b), use (diff {op} 0).
    For example, to check if (a < b) with wraparound, check
    (iu_time_diff(a,b) < 0). 

    @return
    Time difference, in IU time units.
    Positive if a > b, negative if a < b, zero if a == b.
*/
/*=========================================================================*/
INLINE int32 iu_time_diff
(
  iu_time_t a,  /*!< First time count */
  iu_time_t b   /*!< Second time count */
)
{
  return ((int32) (a._time - b._time)) >> IU_TIME_SHFT;
} /* iu_time_diff() */


/*===========================================================================

  FUNCTION:  iu_ustmr_diff

===========================================================================*/
/*!
    @brief
    Return wraparound difference between two USTMR times.

    @detail
    Convert IU USTMR a and b to MSb-aligned IU times, then alculates the wraparound
    difference diff=(a - b).
    Wraparound is modulo half the IU USTMR range.

    Positive values mean that a is larger than b, negative means that a is
    less than b.
    The effective range of comparison must be less than half the range of 
    IU timestamps or the result will be ambiguous. 
    
    To compare (a {op} b), use (diff {op} 0).
    For example, to check if (a < b) with wraparound, check
    (iu_ustmr_diff(a,b) < 0). 

    @return
    Time difference, in IU time units.
    Positive if a > b, negative if a < b, zero if a == b.
*/
/*=========================================================================*/
INLINE int32 iu_ustmr_diff
(
  uint32 a,  /*!< First time count */
  uint32 b   /*!< Second time count */
)
{
  /* Calculate IU time delta between two USTMR time */
  int32 iu_time_delta =
    iu_time_diff(iu_time_from_ustmr(a),
                 iu_time_from_ustmr(b));

  return iu_time_delta;

} /* iu_ustmr_diff() */


/*===========================================================================

  FUNCTION:  iu_stmr_wait_ticks

===========================================================================*/
/*!
    @brief
    Wait a specified number of XO ticks.

    @detail
    Spin until at least the given number of XO ticks have elapsed.
    The actual wait period may be longer, due to XO quantization or if
    this function is interrupted.

    @return
    None.
*/
/*=========================================================================*/
INLINE void iu_stmr_wait_ticks
(
  uint32 xo_ticks   /*!< Number of XO ticks to wait */
) 
{
  iu_time_t start = iu_time_from_ustmr(IU_READ_USTMR());
  iu_time_t now;

  /* Using <= comparison to round up the current partial XO time */
  do {
    now = iu_time_from_ustmr(IU_READ_USTMR());

  } while (iu_time_diff(now,start) <= (int32)xo_ticks);
  
} /* iu_stmr_wait_ticks() */



#endif /* IU_STMR_H */
