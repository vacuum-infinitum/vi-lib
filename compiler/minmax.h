// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__MINMAX_H
#define __VI_COMPILER__MINMAX_H

#include "preprocessor.h"
#include "type_of.h"
#include "size_of.h"
#include "expressions.h"
#include "assert.h"

/* TODO: simplify macro expansions */

#define __is_signed_positive_constexpr(x) \
  (is_constexpr(x) && \
    (_Generic((x) + 0, \
      signed       int: (x), \
      signed      long: (x), \
      signed long long: (x), \
               default: -1) >= 0))

#define __cmp_classify(x) \
  (_Generic((x) + 0, \
    unsigned       int: (1), \
    unsigned      long: (1), \
    unsigned long long: (1), \
      signed       int: (__is_signed_positive_constexpr(x) ? 2 : -1), \
      signed      long: (__is_signed_positive_constexpr(x) ? 2 : -1), \
      signed long long: (__is_signed_positive_constexpr(x) ? 2 : -1), \
               default: (4)))

#define __cmp_typecheck(x, y) \
  ((__cmp_classify(x) + __cmp_classify(y)) != 0)

#define __cmp_op_lt <
#define __cmp_op_gt >

#define __minmax(op, x, y) \
  ((x) __cmp_op_##op (y) ? (x) : (y))


#define _minmax(__x, __y, T, op, x, y) \
({ \
  static_assert(__cmp_typecheck(x, y), \
                #op"("#x", "#y") signedness error"); \
  T __x = (x); T __y = (y); \
  __minmax(op, __x, __y); \
})

#define minmax(op, x, y) \
  _minmax(UNISYM, UNISYM, type_of(1 ? (x) : (y)), op, x, y)

#ifndef min
#define min(x, y) minmax(lt, x, y)
#endif

#ifndef max
#define max(x, y) minmax(gt, x, y)
#endif

#define _minmax_as(T, __x, __y, op, x, y) \
({                                        \
  T __x = (x); T __y = (y);               \
  __minmax(op, __x, __y);                 \
})

#define minmax_as(T, op, x, y) \
  _minmax_as(T, UNISYM, UNISYM, op, x, y)

#define min_as(T, x, y) minmax_as(T, lt, x, y)
#define max_as(T, x, y) minmax_as(T, gt, x, y)

#endif // __VI_COMPILER__MINMAX_H
