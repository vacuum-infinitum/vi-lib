// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_GENERICS_H
#define __VI_COMPILER__TYPE_GENERICS_H

#include "preprocessor.h"
#include "types.h"

#define __generic_select(T, expr)       T: (expr)
#define __generic_default(expr)   default: (expr)

#define __generic_select_nullptr(expr)            __generic_select(             nullptr_t, expr)
#define __generic_select_bool(expr)               __generic_select(                  bool, expr)
#define __generic_select_char(expr)               __generic_select(                  char, expr)
#define __generic_select_signed_char(expr)        __generic_select(           signed char, expr)
#define __generic_select_unsigned_char(expr)      __generic_select(         unsigned char, expr)
#define __generic_select_signed_short(expr)       __generic_select(      signed short int, expr)
#define __generic_select_unsigned_short(expr)     __generic_select(    unsigned short int, expr)
#define __generic_select_signed_int(expr)         __generic_select(            signed int, expr)
#define __generic_select_unsigned_int(expr)       __generic_select(          unsigned int, expr)
#define __generic_select_signed_long(expr)        __generic_select(       signed long int, expr)
#define __generic_select_unsigned_long(expr)      __generic_select(     unsigned long int, expr)
#define __generic_select_signed_long_long(expr)   __generic_select(  signed long long int, expr)
#define __generic_select_unsigned_long_long(expr) __generic_select(unsigned long long int, expr)
#define __generic_select_float(expr)              __generic_select(                 float, expr)
#define __generic_select_double(expr)             __generic_select(                double, expr)
#define __generic_select_long_double(expr)        __generic_select(           long double, expr)

// TODO:
// #define __generic_select_pointer(ctrl, expr)      __generic_select(type_of(*(ctrl)) *,      expr)
// #define __generic_select_array(ctrl, expr)        __generic_select(type_of(*(ctrl))(*)[],   expr)
// #define __generic_select_function(ctrl, expr)     __generic_select(type_of(ctrl) *,         expr)

#if 1  //<< type group definitions
#define GTG_SIGNED          signed
#define __generic_typegroup_signed(ctrl, sc, ss, si, sl, sll) \
  __generic_select_signed_char(sc),                           \
  __generic_select_signed_short(ss),                          \
  __generic_select_signed_int(si),                            \
  __generic_select_signed_long(sl),                           \
  __generic_select_signed_long_long(sll)
#define __generic_typegroup_signed_expand(ctrl, e) \
  __generic_typegroup_signed(ctrl, e, e, e, e, e)

#define GTG_UNSIGNED        unsigned
#define __generic_typegroup_unsigned(ctrl, uc, us, ui, ul, ull) \
  __generic_select_unsigned_char(uc),                           \
  __generic_select_unsigned_short(us),                          \
  __generic_select_unsigned_int(ui),                            \
  __generic_select_unsigned_long(ul),                           \
  __generic_select_unsigned_long_long(ull)
#define __generic_typegroup_unsigned_expand(ctrl, e) \
  __generic_typegroup_unsigned(ctrl, e, e, e, e, e)

#define GTG_INTEGRAL        integral
#define __generic_typegroup_integral(ctrl, b, c, sc, ss, si, sl, sll, uc, us, ui, ul, ull) \
  __generic_select_bool(b),                                                                \
  __generic_select_char(c),                                                                \
  __generic_typegroup_signed(ctrl, sc, ss, si, sl, sll),                                   \
  __generic_typegroup_unsigned(ctrl, uc, us, ui, ul, ull)
#define __generic_typegroup_integral_expand(ctrl, e) \
  __generic_typegroup_integral(ctrl, e, e, e, e, e, e, e, e, e, e, e, e)

#define GTG_FLOATING_POINT  floating_point
#define __generic_typegroup_floating_point(ctrl, f, d, ld) \
  __generic_select_float(f),                               \
  __generic_select_double(d),                              \
  __generic_select_long_double(ld)
#define __generic_typegroup_floating_point_expand(ctrl, e) \
  __generic_typegroup_floating_point(ctrl, e, e, e)

#define GTG_ARITHMETIC      arithmetic
#define __generic_typegroup_arithmetic(ctrl, b, c, sc, ss, si, sl, sll, uc, us, ui, ul, ull, f, d, ld) \
  __generic_typegroup_integral(ctrl, b, c, sc, ss, si, sl, sll, uc, us, ui, ul, ull),                  \
  __generic_typegroup_floating_point(ctrl, f, d, ld)
#define __generic_typegroup_arithmetic_expand(ctrl, e) \
  __generic_typegroup_arithmetic(ctrl, e, e, e, e, e, e, e, e, e, e, e, e, e, e, e)

#endif //<< type group definitions

#if 1  //>> _Generic wrappers for type groups
#define _GenericTypeGroup(group, ctrl, exprs...) \
  _Generic((ctrl),                               \
           PASTE(__generic_typegroup_, group)(ctrl, exprs))

#define _GenericTypeGroupOr(group, ctrl, dflt, exprs...) \
  _Generic((ctrl),                                       \
           __generic_default(dflt),                      \
           PASTE(__generic_typegroup_, group)(ctrl, exprs))

#define _GenericTypeGroupExpand(group, ctrl, expr) \
  _GenericTypeGroup(PASTE(group, _expand), ctrl, expr)

#define _GenericTypeGroupExpandOr(group, ctrl, dflt, expr) \
  _GenericTypeGroupOr(PASTE(group, _expand), ctrl, dflt, expr)

#endif //<< _Generic wrappers for type groups

#define in_generic_typegroup(group, ctrl) \
  _GenericTypeGroupExpandOr(group, ctrl, false, true)

#endif // __VI_COMPILER__TYPE_GENERICS_H
