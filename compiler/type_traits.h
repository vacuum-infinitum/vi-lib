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

/* produces an unevaluated lvalue of pointer/array type `T` if `T` already decays
   to `type_class_pointer` (`U *` or `U[N]`), or `type_of(T) *` otherwise. */
#define promote_to_lval_pointer_v(T) \
  constexpr_if( \
    type_classified_as(T, type_class_pointer) \
    , lval_v(T) \
    , lval_pointer_v(T) \
  )

#define promote_to_lval_pointer_of(x) \
  promote_to_lval_pointer_v(type_of(x))

#define __is_bounded_array_type(T) \
  (!compatible_types(T, type_of(&*promote_to_lval_pointer_v(T))))

/* True only when `T` is a constant-size array `T[N]` (excludes pointers, VLAs, and `void`) */
#define is_bounded_array_type(T) \
  constexpr_if( \
    compatible_types(T, void) \
    , false \
    , constexpr_if( \
        type_classified_as(T, type_class_pointer) \
        , is_constexpr(size_of(T)) \
          && __is_bounded_array_type(T) \
        , false \
      ) \
  )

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

#define _invoke_preserve_pointer_cv(__fnr_t, __dd_fnr_t, __cvd_fnr_t,  \
                                    __fn, __px, fn, px, args...)       \
({                                                                     \
  __auto __fn = (fn);                                                  \
  __auto __px = (px);                                                  \
  typedef invoke_result_type(__fn, __px, ##args) __fnr_t     __unused; \
  typedef decay_type_of(*lval_v(__fnr_t))        __dd_fnr_t  __unused; \
  typedef __copy_pointer_cv_of(__px, __dd_fnr_t) __cvd_fnr_t __unused; \
  as(__cvd_fnr_t *, __fn(__px, ##args));                               \
})

#define invoke_preserve_pointer_cv(fn, px, args...) \
  _invoke_preserve_pointer_cv(UNITYPE, UNITYPE, UNITYPE, \
                              UNISYM, UNISYM, fn, px, ##args)


#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#include "../__implementation/static_test.h"

declare_implementation_static_test(decay_type)
{
  typedef unsigned short                 _tdt_primitive_t;
  typedef struct { _tdt_primitive_t x;
                   _tdt_primitive_t y; } _tdt_composite_t;

#define __sa_decay_type_of(x, TExpected) \
  static_assert(compatible_types(decay_type_of(x) *, type_of(TExpected) *), "")

#define __sa_decay_type_group(T)                      \
  do {                                                \
    __unused T               v                 = {0}; \
    __unused T const         vc                = {0}; \
    __unused T       *       v_p               = {0}; \
    __unused T const *       vc_p              = {0}; \
    __unused T       * const v_pc              = {0}; \
    __unused T const * const vc_pc             = {0}; \
    __unused T               v_a      [42]     = {0}; \
    __unused T const         vc_a     [42]     = {0}; \
    __unused T               v_a_a    [42][42] = {0}; \
    __unused T const         vc_a_a   [42][42] = {0}; \
    __unused T      (*       v_p_a)   [42]     = {0}; \
    __unused T const(*       vc_p_a)  [42]     = {0}; \
    __unused T      (* const v_pc_a)  [42]     = {0}; \
    __unused T const(* const vc_pc_a) [42]     = {0}; \
    \
    __sa_decay_type_of(v,       T           );        \
    __sa_decay_type_of(vc,      T           );        \
    __sa_decay_type_of(v_p,     T       *   );        \
    __sa_decay_type_of(vc_p,    T const *   );        \
    __sa_decay_type_of(v_pc,    T       *   );        \
    __sa_decay_type_of(vc_pc,   T const *   );        \
    __sa_decay_type_of(v_a,     T       *   );        \
    __sa_decay_type_of(vc_a,    T const *   );        \
    __sa_decay_type_of(v_a_a,   T      (*)[]);        \
    __sa_decay_type_of(vc_a_a,  T const(*)[]);        \
    __sa_decay_type_of(v_p_a,   T      (*)[]);        \
    __sa_decay_type_of(vc_p_a,  T const(*)[]);        \
    __sa_decay_type_of(v_pc_a,  T      (*)[]);        \
    __sa_decay_type_of(vc_pc_a, T const(*)[]);        \
  } while (0)

  __sa_decay_type_group(_tdt_primitive_t);
  __sa_decay_type_group(_tdt_composite_t);

#undef __sa_decay_type_group
#undef __sa_decay_type_of
}

declare_implementation_static_test(make_unsigned_signed_type_of)
{
#define __sa_signedness_pair(T, TUnsigned, TSigned)                            \
  do {                                                                         \
    __unused T _v = {0};                                                       \
    static_assert(compatible_types(make_unsigned_type_of(_v), TUnsigned), ""); \
    static_assert(compatible_types(make_signed_type_of(_v),   TSigned),   ""); \
  } while (0)

  __sa_signedness_pair(bool,                   unsigned char,          signed char);
  __sa_signedness_pair(char,                   unsigned char,          signed char);
  __sa_signedness_pair(signed char,            unsigned char,          signed char);
  __sa_signedness_pair(unsigned char,          unsigned char,          signed char);
  __sa_signedness_pair(signed short int,       unsigned short int,     signed short int);
  __sa_signedness_pair(unsigned short int,     unsigned short int,     signed short int);
  __sa_signedness_pair(signed int,             unsigned int,           signed int);
  __sa_signedness_pair(unsigned int,           unsigned int,           signed int);
  __sa_signedness_pair(signed long int,        unsigned long int,      signed long int);
  __sa_signedness_pair(unsigned long int,      unsigned long int,      signed long int);
  __sa_signedness_pair(signed long long int,   unsigned long long int, signed long long int);
  __sa_signedness_pair(unsigned long long int, unsigned long long int, signed long long int);

  __sa_signedness_pair(signed int const,       unsigned int,           signed int);
  __sa_signedness_pair(unsigned int const,     unsigned int,           signed int);

#undef __sa_signedness_pair
}

declare_implementation_static_test(copy_pointer_cv)
{
  typedef unsigned short                     _test_primitive_t __unused;
  typedef struct { _test_primitive_t x, y; } _test_composite_t __unused;

  __unused void                             * vp          = nullptr;
  __unused void              const          * vpc         = nullptr;
  __unused void                    volatile * vpv         = nullptr;
  __unused void              const volatile * vpcv        = nullptr;

  __unused _test_primitive_t                * xp          = nullptr;
  __unused _test_primitive_t const          * xpc         = nullptr;
  __unused _test_primitive_t       volatile * xpv         = nullptr;
  __unused _test_primitive_t const volatile * xpcv        = nullptr;
  __unused _test_primitive_t                  xa[2]       = {0};
  __unused _test_primitive_t const            xac[2]      = {0};
  __unused _test_primitive_t       volatile   xav[2]      = {0};
  __unused _test_primitive_t const volatile   xacv[2]     = {0};
  __unused _test_primitive_t                  xaa[2][2]   = {0};
  __unused _test_primitive_t const            xaac[2][2]  = {0};
  __unused _test_primitive_t       volatile   xaav[2][2]  = {0};
  __unused _test_primitive_t const volatile   xaacv[2][2] = {0};

  __unused _test_composite_t                * yp          = nullptr;
  __unused _test_composite_t const          * ypc         = nullptr;
  __unused _test_composite_t       volatile * ypv         = nullptr;
  __unused _test_composite_t const volatile * ypcv        = nullptr;
  __unused _test_composite_t                  ya[2]       = {0};
  __unused _test_composite_t const            yac[2]      = {0};
  __unused _test_composite_t       volatile   yav[2]      = {0};
  __unused _test_composite_t const volatile   yacv[2]     = {0};
  __unused _test_composite_t                  yaa[2][2]   = {0};
  __unused _test_composite_t const            yaac[2][2]  = {0};
  __unused _test_composite_t       volatile   yaav[2][2]  = {0};
  __unused _test_composite_t const volatile   yaacv[2][2] = {0};

#define __sa_copy_ptr_qual(px, TTo, TExpected) \
  static_assert(compatible_types(__copy_pointer_cv_of(px, TTo) *, TExpected *), "")

  /* `nullptr` */
  __sa_copy_ptr_qual(nullptr, u8,                u8);
  __sa_copy_ptr_qual(nullptr, void,              void);
  __sa_copy_ptr_qual(nullptr, _test_composite_t, _test_composite_t);

  /* `void *` variants */
  __sa_copy_ptr_qual(vp,      u8,                u8);
  __sa_copy_ptr_qual(vpc,     u8,                u8 const);
  __sa_copy_ptr_qual(vpv,     u8,                u8       volatile);
  __sa_copy_ptr_qual(vpcv,    u8,                u8 const volatile);

  /* primitive pointers */
  __sa_copy_ptr_qual(xp,      void,              void);
  __sa_copy_ptr_qual(xpc,     void,              void const);
  __sa_copy_ptr_qual(xpv,     void,              void       volatile);
  __sa_copy_ptr_qual(xpcv,    void,              void const volatile);

  /* primitive 1D arrays */
  __sa_copy_ptr_qual(xa,      u8,                u8);
  __sa_copy_ptr_qual(xac,     u8,                u8 const);
  __sa_copy_ptr_qual(xav,     u8,                u8       volatile);
  __sa_copy_ptr_qual(xacv,    u8,                u8 const volatile);

  /* primitive 2D arrays */
  __sa_copy_ptr_qual(xaa,     u8,                u8);
  __sa_copy_ptr_qual(xaac,    u8,                u8 const);
  __sa_copy_ptr_qual(xaav,    u8,                u8       volatile);
  __sa_copy_ptr_qual(xaacv,   u8,                u8 const volatile);

  /* composite pointers */
  __sa_copy_ptr_qual(yp,      _test_primitive_t, _test_primitive_t);
  __sa_copy_ptr_qual(ypc,     _test_primitive_t, _test_primitive_t const);
  __sa_copy_ptr_qual(ypv,     _test_primitive_t, _test_primitive_t       volatile);
  __sa_copy_ptr_qual(ypcv,    _test_primitive_t, _test_primitive_t const volatile);

  /* composite 1D arrays */
  __sa_copy_ptr_qual(ya,      void,              void);
  __sa_copy_ptr_qual(yac,     void,              void const);
  __sa_copy_ptr_qual(yav,     void,              void       volatile);
  __sa_copy_ptr_qual(yacv,    void,              void const volatile);

  /* composite 2D arrays */
  __sa_copy_ptr_qual(yaa,     _test_primitive_t, _test_primitive_t);
  __sa_copy_ptr_qual(yaac,    _test_primitive_t, _test_primitive_t const);
  __sa_copy_ptr_qual(yaav,    _test_primitive_t, _test_primitive_t       volatile);
  __sa_copy_ptr_qual(yaacv,   _test_primitive_t, _test_primitive_t const volatile);

#undef __sa_copy_ptr_qual
}

#endif // USE_VI_LIB_IMPLEMENTATION_STATIC_TESTS
#endif // __VI_COMPILER__TYPE_TRAITS_H
