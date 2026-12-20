// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__EXPRESSIONS_H
#define __VI_COMPILER__EXPRESSIONS_H

#include "preprocessor.h"
#include "control_flow.h"
#include "type_of.h"
#include "size_of.h"
#include "assert.h"

#define zero_v(T)    ((T) 0)
#define one_v(T)     ((T) 1)
#define pos0_v(T)    ((T)+0)
#define neg0_v(T)    ((T)-0)
#define pos1_v(T)    ((T)+1)
#define neg1_v(T)    ((T)-1)
#define null_v(T)    zero_v(T *)
#define flag_v(T, v) (one_v(T) << (v))

#define noop()       zero_v(void)

/* https://en.cppreference.com/w/c/language/compound_literal.html */
#define make_v(T, init_list...) (T){ init_list }
#define make_v0(T)              make_v(T, 0)

#define _make_at(__px, px, init_list...)     \
({                                           \
  __auto __px = (px);                        \
  assert(__px != nullptr);                   \
  *__px = make_v(type_of(*__px), init_list); \
  __px;                                      \
})

#define make_at(px, init_list...) \
  _make_at(UNISYM, px, init_list)


#define constexpr_switch(expr, ...) \
  _Generic(&make_v0(char[1 + (INT_MAX / 2) + (expr)]), __VA_ARGS__)

#define constexpr_case(expr, ...) \
  char (*)[1 + (INT_MAX / 2) + (expr)]

#if __has_builtin(__builtin_choose_expr)
#define constexpr_if(cond, __then, __else) \
  __builtin_choose_expr((cond), (__then), (__else))
#else
#define constexpr_if(cond, __then, __else) \
  constexpr_switch(!!(cond),               \
    constexpr_case(1): (__then),           \
    constexpr_case(0): (__else))
#endif

#if __has_builtin(__builtin_constant_p)
#define is_constexpr(expr) \
  __builtin_constant_p((expr))
#else
#define is_constexpr(expr)                                       \
  _Generic((1 ? ((void *)((long)(expr) * 0l)) : &make_v0(char)), \
           char *: 1,                                            \
           void *: 0)
#endif

#define constexpr_or(expr, if_const, if_not) \
  constexpr_if(is_constexpr(expr), if_const, if_not)

#endif // __VI_COMPILER__EXPRESSIONS_H
