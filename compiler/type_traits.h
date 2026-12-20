// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_TRAITS_H
#define __VI_COMPILER__TYPE_TRAITS_H

#include "types.h"
#include "type_class.h"
#include "type_generics.h"

#if __has_builtin(__builtin_types_compatible_p)
/* Not named as `is_same_types(T1, T2)`
   because `compatible types != same types`.
   Read this: https://en.cppreference.com/w/c/language/compatible_type.html */
# define is_compatible_types(T1, T2) __builtin_types_compatible_p(T1, T2)
#else
# include "expressions.h"
# define is_compatible_types(T1, T2) \
    _Generic(emplace_v0(T1), T2:     \
    _Generic(emplace_v0(T2), T1: 1,  \
             default: 0),            \
             default: 0)
#endif

#define is_compatible(x, y)       is_compatible_types(type_of(x), type_of(y))

#define is_static_array(x)        !is_compatible(x, &0[x])
#define is_static_array_type(T)   is_static_array(emplace_v0(T))

#define __is_type_in_generic_group(group, T) \
  in_generic_typegroup(group, emplace_v0(T))

#define is_signed_type(T)         __is_type_in_generic_group(GTG_SIGNED,         T)
#define is_unsigned_type(T)       __is_type_in_generic_group(GTG_UNSIGNED,       T)
#define is_integral_type(T)       __is_type_in_generic_group(GTG_INTEGRAL,       T)
#define is_floating_point_type(T) __is_type_in_generic_group(GTG_FLOATING_POINT, T)
#define is_arithmetic_type(T)     __is_type_in_generic_group(GTG_ARITHMETIC,     T)

#define is_signed(x)              is_signed_type(type_of(x))
#define is_unsigned(x)            is_unsigned_type(type_of(x))
#define is_integral(x)            is_integral_type(type_of(x))
#define is_floating_point(x)      is_floating_point_type(type_of(x))
#define is_arithmetic(x)          is_arithmetic_type(type_of(x))

#define decay_type(T)             type_of((noop(), emplace_v0(T)))
#define decay_type_of(x)          decay_type(type_of(x))

#define emplace_pointer_v0(T)                                \
  constexpr_if(type_class(T) == type_class_pointer,          \
                emplace_v0(T), /* pointer unchanged      */  \
               &emplace_v0(T)  /* address of not pointer */)

#define emplace_pointer_of(x) \
  emplace_pointer_v0(type_of(x))

#define unsigned_alias_type_of(x)                           \
  type_of(constexpr_switch(size_of(x),                      \
            constexpr_case(size_of(u8)):  emplace_v0(u8),   \
            constexpr_case(size_of(u16)): emplace_v0(u16),  \
            constexpr_case(size_of(u32)): emplace_v0(u32),  \
            constexpr_case(size_of(u64)): emplace_v0(u64)))


#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS
#include "assert.h"

static inline void
__test_decay_type_of()
{
  unsigned char            v                 = {0};
  type_of(v) const         vc                = {0};
  type_of(v)       *       v_p               = {0};
  type_of(v) const *       vc_p              = {0};
  type_of(v)       * const v_pc              = {0};
  type_of(v) const * const vc_pc             = {0};
  type_of(v)               v_a      [42]     = {0};
  type_of(v) const         vc_a     [42]     = {0};
  type_of(v)               v_a_a    [42][42] = {0};
  type_of(v) const         vc_a_a   [42][42] = {0};
  type_of(v)      (*       v_p_a)   [42]     = {0};
  type_of(v) const(*       vc_p_a)  [42]     = {0};
  type_of(v)      (* const v_pc_a)  [42]     = {0};
  type_of(v) const(* const vc_pc_a) [42]     = {0};

  struct { type_of(v) v; } s                 = {0};
  type_of(s) const         sc                = {0};
  type_of(s)       *       s_p               = {0};
  type_of(s) const *       sc_p              = {0};
  type_of(s)       * const s_pc              = {0};
  type_of(s) const * const sc_pc             = {0};
  type_of(s)               s_a      [42]     = {0};
  type_of(s) const         sc_a     [42]     = {0};
  type_of(s)               s_a_a    [42][42] = {0};
  type_of(s) const         sc_a_a   [42][42] = {0};
  type_of(s)      (*       s_p_a)   [42]     = {0};
  type_of(s) const(*       sc_p_a)  [42]     = {0};
  type_of(s)      (* const s_pc_a)  [42]     = {0};
  type_of(s) const(* const sc_pc_a) [42]     = {0};

#define __sa_decay_type_of(x, T)               \
  static_assert(is_compatible(                 \
                &emplace_v0(decay_type_of(x)), \
                &emplace_v0(T)), "")

  __sa_decay_type_of(v,        type_of(v)           );
  __sa_decay_type_of(vc,       type_of(v)           );
  __sa_decay_type_of(v_p,      type_of(v)       *   );
  __sa_decay_type_of(vc_p,     type_of(v) const *   );
  __sa_decay_type_of(v_pc,     type_of(v)       *   );
  __sa_decay_type_of(vc_pc,    type_of(v) const *   );
  __sa_decay_type_of(v_a,      type_of(v)       *   );
  __sa_decay_type_of(vc_a,     type_of(v) const *   );
  __sa_decay_type_of(v_a_a,    type_of(v)      (*)[]);
  __sa_decay_type_of(vc_a_a,   type_of(v) const(*)[]);
  __sa_decay_type_of(v_p_a,    type_of(v)      (*)[]);
  __sa_decay_type_of(vc_p_a,   type_of(v) const(*)[]);
  __sa_decay_type_of(v_pc_a,   type_of(v)      (*)[]);
  __sa_decay_type_of(vc_pc_a,  type_of(v) const(*)[]);

  __sa_decay_type_of(s,        type_of(s)           );
  __sa_decay_type_of(sc,       type_of(s)           );
  __sa_decay_type_of(s_p,      type_of(s)       *   );
  __sa_decay_type_of(sc_p,     type_of(s) const *   );
  __sa_decay_type_of(s_pc,     type_of(s)       *   );
  __sa_decay_type_of(sc_pc,    type_of(s) const *   );
  __sa_decay_type_of(s_a,      type_of(s)       *   );
  __sa_decay_type_of(sc_a,     type_of(s) const *   );
  __sa_decay_type_of(s_a_a,    type_of(s)      (*)[]);
  __sa_decay_type_of(sc_a_a,   type_of(s) const(*)[]);
  __sa_decay_type_of(s_p_a,    type_of(s)      (*)[]);
  __sa_decay_type_of(sc_p_a,   type_of(s) const(*)[]);
  __sa_decay_type_of(s_pc_a,   type_of(s)      (*)[]);
  __sa_decay_type_of(sc_pc_a,  type_of(s) const(*)[]);

#undef __sa_decay_type_of
}
#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__TYPE_TRAITS_H
