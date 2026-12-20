// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__MINMAX_H
#define __VI_COMPILER__MINMAX_H

#include "preprocessor.h"
#include "expressions.h"
#include "type_of.h"

#define __minmax_op_min <
#define __minmax_op_max >

#define __minmax(op, x, y) \
  ((x) __minmax_op_##op (y) ? (x) : (y))

#define __minmax_once(op, __x, x, __y, y) \
({                                        \
  __auto __x = (x);                       \
  __auto __y = (y);                       \
  __minmax(op, __x, __y);                 \
})

#define __minmax_constexpr(op, x, y) \
  constexpr_or((x) - (y),            \
               __minmax(op, x, y),   \
               __minmax_once(op, UNISYM, x, UNISYM, y))

#define min(x, y) __minmax_constexpr(min, x, y)
#define max(x, y) __minmax_constexpr(max, x, y)


#define __clamp(v, l, h) \
  ((v) >= (h) ? (h) : ((v) <= (l) ? (l) : (v)))

#define __clamp_once(__v, v, __l, l, __h, h) \
({                                           \
  __auto __v = (v);                          \
  __auto __l = (l);                          \
  __auto __h = (h);                          \
  __clamp(__v, __l, __h);                    \
})

#define __clamp_constexpr(v, l, h) \
  constexpr_or((v) - (l) + (h),    \
               __clamp(v, l, h),   \
               __clamp_once(UNISYM, v, UNISYM, l, UNISYM, h))

#define clamp(v, l, h) __clamp_constexpr(v, l, h)

#endif // __VI_COMPILER__MINMAX_H
