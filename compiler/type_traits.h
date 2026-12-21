// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_TRAITS_H
#define __VI_COMPILER__TYPE_TRAITS_H

#include "expressions.h"
#include "type_of.h"
#include "size_of.h"
#include "values.h"
#include "types.h"
#include "type_class.h"
#include "type_generics.h"

#if __has_builtin(__builtin_types_compatible_p)
/* Not named as `is_same_types(T1, T2)` because `compatible types != same types`.
   Read this: https://en.cppreference.com/w/c/language/compatible_type.html */
# define is_compatible_types(T1, T2) \
  __builtin_types_compatible_p(T1, T2)
#else
/* Compares pointers `(T1 *)0` and `T2 *` so top-level cv-qualifiers,
   array bounds, function types, incomplete structs, and `void` are all
   preserved without lvalue conversion or compound-literal instantiation */
# define is_compatible_types(T1, T2) \
    _Generic((T1 *)0, T2 *: 1, default: 0)
#endif

#define is_compatible(x, y) \
  is_compatible_types(type_of(x), type_of(y))


/* True only when `T` is a constant-size array `T[N]` (excludes pointers, VLAs, and `void`) */
#define is_bounded_array_type(T) \
  constexpr_if( \
    is_compatible_types(type_of(T) *, void const volatile *), \
      false, \
      constexpr_if( \
        type_class(T) == type_class_pointer, \
          is_constexpr(size_of(T)) && \
            !is_compatible_types(T, type_of(&*lval_pointer_v(T))), \
          false))

#define is_bounded_array(x) \
  is_bounded_array_type(type_of(x))


#define __is_type_in_generic_group(group, T) \
  in_generic_typegroup(group, lval_v(T))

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


#define __is_signed_type(T)       (((T)(-1)) < ((T)(1)))
#define __is_unsigned_type(T)     (((T)(-1)) > ((T)(1)))
#define __is_signed(x)            __is_signed_type(type_of(x))
#define __is_unsigned(x)          __is_unsigned_type(type_of(x))


#define decay_type(T)             type_of((noop(), lval_v(T)))
#define decay_type_of(x)          decay_type(type_of(x))


#define make_unsigned_type(T)         \
  type_of(_Generic(                   \
    lval_v(decay_type(T)),            \
      default: lval_v(decay_type(T)), \
      bool:    zero_v(unsigned char), \
      char:    zero_v(unsigned char), \
      __generic_typegroup_signed(,    \
        zero_v(unsigned char),        \
        zero_v(unsigned short),       \
        zero_v(unsigned int),         \
        zero_v(unsigned long),        \
        zero_v(unsigned long long))))

#define make_unsigned_type_of(x) \
  make_unsigned_type(type_of(x))

#define make_signed_type(T)           \
  type_of(_Generic(                   \
    lval_v(decay_type(T)),            \
      default: lval_v(decay_type(T)), \
      bool:    zero_v(signed char),   \
      char:    zero_v(signed char),   \
      __generic_typegroup_unsigned(,  \
        zero_v(signed char),          \
        zero_v(signed short),         \
        zero_v(signed int),           \
        zero_v(signed long),          \
        zero_v(signed long long))))

#define make_signed_type_of(x) \
  make_signed_type(type_of(x))


#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(decay_type)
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

#define __sa_decay_type_of(x, T) \
  static_assert(                 \
    is_compatible_types(         \
      decay_type_of(x) *,        \
      type_of(T) *),             \
    #x " expected " #T)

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

declare_implementation_static_test(make_unsigned_signed_type_of)
{
  bool                     _b    = {0};
  char                     _c    = {0};
  signed char              _sc   = {0};
  unsigned char            _uc   = {0};
  signed short int         _ss   = {0};
  unsigned short int       _us   = {0};
  signed int               _si   = {0};
  unsigned int             _ui   = {0};
  signed long int          _sl   = {0};
  unsigned long int        _ul   = {0};
  signed long long int     _sll  = {0};
  unsigned long long int   _ull  = {0};

  signed int const         _sic  = {0};
  unsigned int const       _uic  = {0};

#define __sa_make_unsigned_type_of(x, T) \
  static_assert(                         \
    is_compatible_types(                 \
      make_unsigned_type_of(x),          \
      T),                                \
    #x " expected " #T)

#define __sa_make_signed_type_of(x, T) \
  static_assert(                       \
    is_compatible_types(               \
      make_signed_type_of(x),          \
      T),                              \
    #x " expected " #T)

  __sa_make_unsigned_type_of(_b,   unsigned char);
  __sa_make_unsigned_type_of(_c,   unsigned char);
  __sa_make_unsigned_type_of(_sc,  unsigned char);
  __sa_make_unsigned_type_of(_uc,  unsigned char);
  __sa_make_unsigned_type_of(_ss,  unsigned short int);
  __sa_make_unsigned_type_of(_us,  unsigned short int);
  __sa_make_unsigned_type_of(_si,  unsigned int);
  __sa_make_unsigned_type_of(_ui,  unsigned int);
  __sa_make_unsigned_type_of(_sl,  unsigned long int);
  __sa_make_unsigned_type_of(_ul,  unsigned long int);
  __sa_make_unsigned_type_of(_sll, unsigned long long int);
  __sa_make_unsigned_type_of(_ull, unsigned long long int);
  __sa_make_unsigned_type_of(_sic, unsigned int);
  __sa_make_unsigned_type_of(_uic, unsigned int);

  __sa_make_signed_type_of(_b,   signed char);
  __sa_make_signed_type_of(_c,   signed char);
  __sa_make_signed_type_of(_sc,  signed char);
  __sa_make_signed_type_of(_uc,  signed char);
  __sa_make_signed_type_of(_ss,  signed short int);
  __sa_make_signed_type_of(_us,  signed short int);
  __sa_make_signed_type_of(_si,  signed int);
  __sa_make_signed_type_of(_ui,  signed int);
  __sa_make_signed_type_of(_sl,  signed long int);
  __sa_make_signed_type_of(_ul,  signed long int);
  __sa_make_signed_type_of(_sll, signed long long int);
  __sa_make_signed_type_of(_ull, signed long long int);
  __sa_make_signed_type_of(_sic, signed int);
  __sa_make_signed_type_of(_uic, signed int);

#undef __sa_make_signed_type_of
#undef __sa_make_unsigned_type_of
}

#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__TYPE_TRAITS_H
