// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_TRAITS_H
#define __VI_COMPILER__TYPE_TRAITS_H

#include "expressions.h"
#include "type_of.h"
#include "size_of.h"
#include "types.h"
#include "type_generics.h"
#include "type_traits_primitives.h"
#include "type_compatibility.h"
#include "type_class.h"

/* returns true only if `px` is a constant-size array `T px[N];` (excludes pointers & VLAs)
   fails at compile-time on non-pointers */
#define is_bounded_array(px) \
  (!compatible(px, &*(px)) && is_constexpr(size_of(px)))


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


#define decay_type(T)                    \
  type_of(_Generic(null_v(T),            \
    void                *: zero_v(void), \
    void const          *: zero_v(void), \
    void       volatile *: zero_v(void), \
    void const volatile *: zero_v(void), \
    default              : (noop(), lval_v(T))))

#define decay_type_of(x) \
  decay_type(type_of(x))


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


#define __pointee_type(TPointer) \
  type_of(*nonnull_lval_v(TPointer))

#define __offset_if_pointee_to_const(TPointee) \
  (compatible_types(TPointee *, TPointee const *))

#define __offset_if_pointee_to_volatile(TPointee) \
  (compatible_types(TPointee *, TPointee volatile *) * 2)

#define ___copy_pointer_cv(__pointer_t, __pointee_t, __target_t, TPointer, TTarget) \
  type_of(*({                                                                       \
    typedef TPointer                    __pointer_t __unused;                       \
    typedef __pointee_type(__pointer_t) __pointee_t __unused;                       \
    typedef TTarget                     __target_t  __unused;                       \
    constexpr_switch(                                                               \
      (__offset_if_pointee_to_const(__pointee_t)                                    \
      +__offset_if_pointee_to_volatile(__pointee_t))                                \
      , constexpr_case(/* 0 + 2 * 0 */ 0): zero_v(__target_t                *)      \
      , constexpr_case(/* 1 + 2 * 0 */ 1): zero_v(__target_t const          *)      \
      , constexpr_case(/* 0 + 2 * 1 */ 2): zero_v(__target_t       volatile *)      \
      , constexpr_case(/* 1 + 2 * 1 */ 3): zero_v(__target_t const volatile *)      \
    );                                                                              \
  }))

#define __copy_pointer_cv(TPointer, TTarget) \
  ___copy_pointer_cv(UNITYPE, UNITYPE, UNITYPE, TPointer, TTarget)

#define __copy_pointer_cv_of(px, TTarget) \
  __copy_pointer_cv(type_of(px), TTarget)

#define invoke_result_type(fn, args...) \
  type_of(fn(args))

#define _invoke_preserve_pointer_cv(__fnr_t, __d_fnr_t, __dd_fnr_t,  \
                                    __cvd_fnr_t, fn, px, args...)    \
({                                                                   \
  typedef invoke_result_type(fn, px, ##args)   __fnr_t     __unused; \
  typedef type_of(*lval_v(__fnr_t))            __d_fnr_t   __unused; \
  typedef decay_type(__d_fnr_t)                __dd_fnr_t  __unused; \
  typedef __copy_pointer_cv_of(px, __dd_fnr_t) __cvd_fnr_t __unused; \
  as(__cvd_fnr_t *, fn(px, ##args));                                 \
})

#define invoke_preserve_pointer_cv(fn, px, args...) \
  _invoke_preserve_pointer_cv(UNITYPE, UNITYPE, UNITYPE, \
                              UNITYPE, fn, px, ##args)


#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(decay_type)
{
  typedef int                                _test_primitive_t;
  typedef struct { _test_primitive_t x, y; } _test_composite_t;

#define __sa_decay_type_of(x, TExpected) \
  static_assert(compatible_types(decay_type_of(x) *, type_of(TExpected) *), "")

  /* `void` CV variants */
  static_assert(compatible_types(decay_type(void), void), "");
  static_assert(compatible_types(decay_type(void const), void), "");
  static_assert(compatible_types(decay_type(void volatile), void), "");
  static_assert(compatible_types(decay_type(void const volatile), void), "");

  /* values, pointers, top-level const pointers & arrays (`v`: void, `x`: primitive, `y`: composite) */
  __unused void                    *       vp = nullptr;
  __unused void              const *       vcp = nullptr;
  __unused _test_primitive_t               x = 0;
  __unused _test_primitive_t const         xc = 0;
  __unused _test_primitive_t       *       xp = nullptr;
  __unused _test_primitive_t const *       xcp = nullptr;
  __unused _test_primitive_t       * const xpc = nullptr;
  __unused _test_primitive_t const * const xcpc = nullptr;
  __unused _test_primitive_t               xa[4] = {0};
  __unused _test_primitive_t const         xca[4] = {0};
  __unused _test_primitive_t               xaa[2][4] = {0};
  __unused _test_primitive_t      (*       xpa)[4] = nullptr;
  __unused _test_composite_t               ya[2] = {0};
  __unused _test_composite_t const         yca[2] = {0};

  __sa_decay_type_of(vp,  void       *);
  __sa_decay_type_of(vcp, void const *);
  __sa_decay_type_of(x,   _test_primitive_t);
  __sa_decay_type_of(xc,  _test_primitive_t);
  __sa_decay_type_of(xp,  _test_primitive_t       *);
  __sa_decay_type_of(xcp, _test_primitive_t const *);
  __sa_decay_type_of(xpc, _test_primitive_t       *);
  __sa_decay_type_of(xcpc,_test_primitive_t const *);
  __sa_decay_type_of(xa,  _test_primitive_t       *);
  __sa_decay_type_of(xca, _test_primitive_t const *);
  __sa_decay_type_of(xaa, _test_primitive_t      (*)[]);
  __sa_decay_type_of(xpa, _test_primitive_t      (*)[]);
  __sa_decay_type_of(ya,  _test_composite_t       *);
  __sa_decay_type_of(yca, _test_composite_t const *);

#undef __sa_decay_type_of
}

declare_implementation_static_test(make_unsigned_signed_type_of)
{
#define __sa_signedness_pair(T, TUnsigned, TSigned) \
  do { \
    __unused T _v = {0}; \
    static_assert(compatible_types(make_unsigned_type_of(_v), TUnsigned), ""); \
    static_assert(compatible_types(make_signed_type_of(_v), TSigned), ""); \
  } while (0)

  __sa_signedness_pair(bool,                   unsigned char,          signed char);
  __sa_signedness_pair(char,                   unsigned char,          signed char);
  __sa_signedness_pair(signed char,            unsigned char,          signed char);
  __sa_signedness_pair(unsigned char,          unsigned char,          signed char);
  __sa_signedness_pair(signed int,             unsigned int,           signed int);
  __sa_signedness_pair(unsigned int,           unsigned int,           signed int);
  __sa_signedness_pair(signed long long int,   unsigned long long int, signed long long int);
  __sa_signedness_pair(unsigned long long int, unsigned long long int, signed long long int);
  __sa_signedness_pair(signed int const,       unsigned int,           signed int);
  __sa_signedness_pair(unsigned int const,     unsigned int,           signed int);

#undef __sa_signedness_pair
}


static inline void const volatile *
__tippc_fn_void(void const volatile *p, i32 a)
{ discard(a); return p; }

static inline char const volatile *
__tippc_fn_char(char const volatile *p)
{ return p; }

declare_implementation_static_test(invoke_preserve_pointer_cv)
{
  __unused void                * vp    = nullptr;
  __unused void const          * vpc   = nullptr;
  __unused void       volatile * vpv   = nullptr;
  __unused void const volatile * vpcv  = nullptr;

  __unused char                * cp    = nullptr;
  __unused char const          * cpc   = nullptr;
  __unused char       volatile * cpv   = nullptr;
  __unused char const volatile * cpcv  = nullptr;

  __unused char                  ca[2]  = {0};
  __unused char const            cac[2] = {0};

#define __sa_preserve_cv(fn, px, TExpected, args...) \
  static_assert(compatible_types(type_of(invoke_preserve_pointer_cv(fn, px, ##args)), TExpected), "")

  /* `nullptr` */
  __sa_preserve_cv(__tippc_fn_void, nullptr, void *,       0);
  __sa_preserve_cv(__tippc_fn_char, nullptr, char *);

  /* `void *` variants -> `void *` */
  __sa_preserve_cv(__tippc_fn_void, vp,      void                *, 0);
  __sa_preserve_cv(__tippc_fn_void, vpc,     void const          *, 0);
  __sa_preserve_cv(__tippc_fn_void, vpv,     void       volatile *, 0);
  __sa_preserve_cv(__tippc_fn_void, vpcv,    void const volatile *, 0);

  /* `char *` variants -> `char *` */
  __sa_preserve_cv(__tippc_fn_char, cp,      char                *);
  __sa_preserve_cv(__tippc_fn_char, cpc,     char const          *);
  __sa_preserve_cv(__tippc_fn_char, cpv,     char       volatile *);
  __sa_preserve_cv(__tippc_fn_char, cpcv,    char const volatile *);

  /* 1D arrays -> decayed pointer preserving CV */
  __sa_preserve_cv(__tippc_fn_void, ca,      void                *, 0);
  __sa_preserve_cv(__tippc_fn_void, cac,     void const          *, 0);
  __sa_preserve_cv(__tippc_fn_char, ca,      char                *);
  __sa_preserve_cv(__tippc_fn_char, cac,     char const          *);

#undef __sa_preserve_cv
}


#endif // USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#endif // __VI_COMPILER__TYPE_TRAITS_H
