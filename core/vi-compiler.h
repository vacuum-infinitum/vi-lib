#ifndef __VI_COMPILER_H
#define __VI_COMPILER_H

#include "vi-compiler-attributes.h"

#define vi_likely(cond)           __builtin_expect(!!(cond), 1)
#define vi_unlikely(cond)         __builtin_expect(!!(cond), 0)

#define vi_unreachable()          __builtin_unreachable()

#define vi_same_type(a, b)        __builtin_types_compatible_p(typeof(a), typeof(b))
#define vi_is_signed_type(type)   (((type)(-1)) < (type)(1))
#define vi_is_unsigned_type(type) (!vi_is_signed_type(type))

static vi_always_inline int
__vi_discard(int x, ...)
{
  return x;
}
#define vi_discard(...) __vi_discard(0, __VA_ARGS__)

#endif//__VI_COMPILER_H
