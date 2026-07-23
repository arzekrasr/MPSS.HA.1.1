/*!
  @file
  iu_types.h

  @brief
  Modem IU type definitions.
  This file should not be included standalone - use iu.h instead,
  which includes this file.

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
#error "Don't include iu_types.h directly - include iu.h instead."
#endif

#ifndef IU_TYPES_H
#define IU_TYPES_H


/*===========================================================================

                   EXTERNAL DEFINITIONS AND TYPES

===========================================================================*/

#ifdef __cplusplus
// This shouldn't matter, as there are no function prototypes in this file.
// But Lint gets confused when mixing C and C++ otherwise.
extern "C" {
#endif

/*! @brief Standard types.
*/
typedef  unsigned char      boolean;     /* Boolean value type. */
typedef  signed char        int8;        /* Signed 8  bit value */
typedef  unsigned char      uint8;       /* Unsigned 8  bit value */
typedef  signed short       int16;       /* Signed 16 bit value */
typedef  unsigned short     uint16;      /* Unsigned 16 bit value */
typedef  signed long        int32;       /* Signed 32 bit value */
typedef  unsigned long      uint32;      /* Unsigned 32 bit value */
typedef  signed long long   int64;       /* Signed 64 bit value */
typedef  unsigned long long uint64;      /* Unsigned 64 bit value */


/*! @brief Signed complex 8-bit real and imag */
typedef union 
{
  struct
  {
    int8 re;
    int8 im;
  };
  uint16 uh;
} sc8;

/*! @brief Signed complex 16-bit real and imag */
typedef union 
{
  struct
  {
    int16 re;
    int16 im;
  };
  uint32 uw;
} sc16;

/*! @brief Signed complex 32-bit real and imag */
typedef union 
{
  struct
  {
    int32 re;
    int32 im;
  };
  uint64 ud;
} sc32;

/*! @brief Signed complex 64-bit real and imag */
typedef struct
{
  int64 re;
  int64 im;
} sc64;

/*! @brief Packed dual int16 type. This is common enough to separate from vect32. */
typedef union
{
  struct
  {
    int16 h[2];
  };
  uint32 uw;
} int16x2;


/*! @brief PCFL16 packed complex, 4-bit exponent and 6-bit real and imag mantissas */
typedef uint16    pcfl16;



/*! @brief Range of standard types.
*/
#define MAX_INT8            (0x7F)
#define MIN_INT8            (-MAX_INT8 - 1)
#define MAX_UINT8           (0xFF)
#define MAX_INT16           (0x7FFF)
#define MIN_INT16           (-MAX_INT16 - 1)
#define MAX_UINT16          (0xFFFF)
#define MAX_INT32           (0x7FFFFFFF)
#define MIN_INT32           (-MAX_INT32 - 1)
#define MAX_UINT32          (0xFFFFFFFF)
#define MAX_INT64           (0x7FFFFFFFFFFFFFFFLL)
#define MIN_INT64           (-MAX_INT64 - 1)
#define MAX_UINT64          (0xFFFFFFFFFFFFFFFFuLL)


/*! @brief IU 32-bit vector type.
*/
typedef union ALIGN(4) {
  int8    b[4];
  uint8  ub[4];
  int16   h[2];
  uint16 uh[2];
  int32   w;
  uint32 uw;
  /* Aliases for halfwords */
  struct {
    int16 I;
    int16 Q;
  }; 
  struct {
    int16 re;
    int16 im;
  };
  struct {
    int16 real;
    int16 imag;
  };
  struct {
    int16 Real;
    int16 Imag;
  };
} vect32;


/*! @brief vect32 arrays are often accessed as vect64, but functions taking
    (vect32 *) don't have alignment information. Use this type to provide that.

    Do NOT use this as the type of your array, or padding will be inserted
    between each vect32. 
    e.g.
    // aligned_vect32 myarray[16];  // WRONG! Will pad between array items
    vect32 myarray[16] ALIGN(8);  // Correct - align only start of array.
    func((aligned_vect32 *) myarray);  // Cast on call

    void func(aligned_vect32 *buf32) {
       vect64 *buf = (vect64 *) buf;  // Cast before using
       *buf++ = ...;
    }
*/
typedef vect32 aligned_vect32 ALIGN(8);


/*! @brief QDSP6 64-bit vector type.
*/
typedef union ALIGN(8) {
  int8    b[8];
  uint8  ub[8];
  int16   h[4];
  uint16 uh[4];
  int32   w[2];
  uint32 uw[2];
  int64   d;
  uint64 ud;
  vect32  v[2]; /* Access each half as a 32-bit vector */
  /* Aliases for words */
  struct {
    int32 I;
    int32 Q;
  };
  struct {
    int32 re;
    int32 im;
  };
  struct {
    int32 real;
    int32 imag;
  };
  struct {
    int32 Real;
    int32 Imag;
  };
  struct {
    float freal;
    float fimag;
  };
} vect64;


#ifdef __cplusplus
} // extern "C"
#endif

#endif /* IU_TYPES_H */
