// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_LIMITS_H
#define __VI_COMPILER__TYPE_LIMITS_H

#include "expressions.h"
#include "type_generics.h"

#include <limits.h> /* limits for integral       */
#include <float.h>  /* limits for floating point */

/* If <limits.h> didn't provide SIZE_MAX
   it must be in <stdint.h> */
#ifndef SIZE_MAX
# include <stdint.h>
#endif

#ifndef BOOL_MIN
#define BOOL_MIN 0
#endif

#ifndef UCHAR_MIN
#define UCHAR_MIN 0U
#endif

#ifndef USHRT_MIN
#define USHRT_MIN 0U
#endif

#ifndef UINT_MIN
#define UINT_MIN 0U
#endif

#ifndef ULONG_MIN
#define ULONG_MIN 0UL
#endif

#ifndef ULONG_LONG_MIN
#define ULONG_LONG_MIN 0ULL
#endif

#define _GenericArithemtic(T, b, c, sc, ss, si, sl, sll, uc, us, ui, ul, ull, f, d, ld) \
  _GenericTypeGroup(GTG_ARITHMETIC, emplace_v0(T), b, c, sc, ss, si, sl, sll, uc, us, ui, ul, ull, f, d, ld)

#define type_radix_v(T)                                      \
  _GenericArithemtic(T,                                      \
    /* integral       */ 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, \
    /* floating point */ FLT_RADIX, FLT_RADIX, FLT_RADIX)

#define type_min_v(T)                                           \
  _GenericArithemtic(T,                                         \
     BOOL_MIN,                                                  \
     CHAR_MIN,                                                  \
    SCHAR_MIN,  SHRT_MIN,  INT_MIN,  LONG_MIN,  LONG_LONG_MIN,  \
    UCHAR_MIN, USHRT_MIN, UINT_MIN, ULONG_MIN, ULONG_LONG_MIN,  \
      FLT_MIN,   DBL_MIN, LDBL_MIN)

#define type_max_v(T)                                           \
  _GenericArithemtic(T,                                         \
     BOOL_MAX,                                                  \
     CHAR_MAX,                                                  \
    SCHAR_MAX,  SHRT_MAX,  INT_MAX,  LONG_MAX,  LONG_LONG_MAX,  \
    UCHAR_MAX, USHRT_MAX, UINT_MAX, ULONG_MAX, ULONG_LONG_MAX,  \
      FLT_MAX,   DBL_MAX, LDBL_MAX)


#define _GenericFloatingPoint(T, f, l, ld) \
  _GenericTypeGroup(GTG_FLOATING_POINT, emplace_v0(T), f, l, ld)

#define fp_infinity()        INFINITY
#define fp_nan()             NAN
#define fp_epsilon(T)        _GenericFloatingPoint(T, FLT_EPSILON,     DBL_EPSILON,     LDBL_EPSILON)
#define fp_digits(T)         _GenericFloatingPoint(T, FLT_MANT_DIG,    DBL_MANT_DIG,    LDBL_MANT_DIG)
#define fp_digits10(T)       _GenericFloatingPoint(T, FLT_DIG,         DBL_DIG,         LDBL_DIG)
#define fp_max_digits10(T)   _GenericFloatingPoint(T, FLT_DECIMAL_DIG, DBL_DECIMAL_DIG, LDBL_DECIMAL_DIG)
#define fp_min_exponent(T)   _GenericFloatingPoint(T, FLT_MIN_EXP,     DBL_MIN_EXP,     LDBL_MIN_EXP)
#define fp_max_exponent(T)   _GenericFloatingPoint(T, FLT_MAX_EXP,     DBL_MAX_EXP,     LDBL_MAX_EXP)
#define fp_min_exponent10(T) _GenericFloatingPoint(T, FLT_MIN_10_EXP,  DBL_MIN_10_EXP,  LDBL_MIN_10_EXP)
#define fp_max_exponent10(T) _GenericFloatingPoint(T, FLT_MAX_10_EXP,  DBL_MAX_10_EXP,  LDBL_MAX_10_EXP)

#endif // __VI_COMPILER__TYPE_LIMITS_H
