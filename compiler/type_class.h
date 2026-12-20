// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_CLASS_H
#define __VI_COMPILER__TYPE_CLASS_H

#include "preprocessor.h"
#include "type_of.h"

/* Returns the compiler's internal type-class integer for expression `x` */
#define type_class_of(x) \
  __builtin_classify_type(x)

/* Returns the type-class integer for non-void type `T` */
#define type_class(T) \
  type_class_of(*((type_of(T) *)((void *)1)))

/* Return values of `__builtin_classify_type`
    based on ./gcc/typeclass.h from https://gcc.gnu.org/git/gcc.git
    Commented out values are not returned for standard/GNU C types. */
typedef enum {
  type_class_none      = -1, /* Unclassified types (e.g., C23 `nullptr_t` on Clang, which maps to 5 on GCC) */
  type_class_void      =  0,
  type_class_integer   =  1,
//type_class_char      =  2, /* Pascal/Ada char; C `char` uses `type_class_integer` */
  type_class_enumeral  =  3, /* Returned for unpromoted `enum` values */
  type_class_boolean   =  4, /* Returned for `_Bool` / `bool` */
  type_class_pointer   =  5,
//type_class_reference =  6, /* C++ reference */
//type_class_offset    =  7, /* C++ pointer-to-member */
  type_class_real      =  8, /* `float`, `double`, `long double`, `_FloatN`, `_DecimalN` */
  type_class_complex   =  9, /* `_Complex` types */
  type_class_function  = 10, /* Clang returns 10 for functions; GCC decays to 5 (`pointer`) */
//type_class_method    = 11, /* C++ member function */
  type_class_record    = 12, /* `struct` */
  type_class_union     = 13, /* `union` */
  type_class_array     = 14, /* Clang may return 14 for arrays; GCC decays to 5 (`pointer`) */
//type_class_string    = 15, /* Fortran/Ada string; C string literals decay to 5 or 14 */
//type_class_lang      = 16, /* Language-specific internal type */
//type_class_opaque    = 17, /* Target-specific opaque type (e.g. PowerPC MMA) */
  type_class_bitint    = 18, /* C23 `_BitInt(N)` (also supported as extension in C17) */
#if (COMPILER_GCC >= 140000) || COMPILER_CLANG
  type_class_vector    = 19, /* GNU `__attribute__((vector_size(N)))` SIMD vectors */
#endif
} type_class_t;


#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS
#include "../tests/static_test.h"

declare_static_test(type_class)
{
  typedef int                                  _ttc_int_t;
  typedef char                                 _ttc_char_t;
  typedef enum { _enum_e }                     _ttc_enum_t;
  typedef _Bool                                _ttc_bool_t;
  typedef int *                                _ttc_int_pointer_t;
  typedef float                                _ttc_float_t;
  typedef void                                 _ttc_func_t(void);
  typedef struct { int a; float b; }           _ttc_struct_t;
  typedef union  { int a; float b; }           _ttc_union_t;
  typedef int                                  _ttc_int_array_t[42];
  typedef int _Atomic                          _ttc_int_atomic_t;
  typedef double _Atomic                       _ttc_double_atomic_t;
  typedef double _Complex                      _ttc_double_complex_t;
  typedef int __attribute__((vector_size(16))) _ttc_int_vector_t;
#if defined (__BITINT_MAXWIDTH__)
  typedef _BitInt(17)                          _ttc_bitint17_t;
#endif

  __unused _ttc_int_t            _int;
  __unused _ttc_char_t           _char;
  __unused _ttc_enum_t           _enum;
  __unused _ttc_bool_t           _bool;
  __unused _ttc_int_pointer_t    _int_pointer;
  __unused _ttc_float_t          _float;
  __unused extern _ttc_func_t    _function;
  __unused _ttc_struct_t         _struct;
  __unused _ttc_union_t          _union;
  __unused _ttc_int_array_t      _int_array;
  __unused _ttc_int_atomic_t     _int_atomic;
  __unused _ttc_double_atomic_t  _double_atomic;
  __unused _ttc_double_complex_t _double_complex;
  __unused _ttc_int_vector_t     _int_vector;
#if defined(__BITINT_MAXWIDTH__)
  __unused _ttc_bitint17_t       _bitint17;
#endif

/* type_class(T) via `lval_v(T)` (excludes `void` due to `*null_v(void)`) */
#define __sa_type_class(T, tc) \
  static_assert(type_class(T) == (tc), #T " expected " #tc)

  __sa_type_class(_ttc_int_t,             type_class_integer);
  __sa_type_class(_ttc_char_t,            type_class_integer);
  __sa_type_class(_ttc_enum_t,            type_class_integer);
  __sa_type_class(_ttc_bool_t,
#if COMPILER_CLANG
    type_class_boolean
#elif COMPILER_GCC
    type_class_integer
#endif
  );
  __sa_type_class(_ttc_int_pointer_t,     type_class_pointer);
  __sa_type_class(_ttc_float_t,           type_class_real);
  __sa_type_class(_ttc_double_complex_t,  type_class_complex);
  __sa_type_class(_ttc_func_t,            type_class_pointer);
  __sa_type_class(_ttc_struct_t,          type_class_record);
  __sa_type_class(_ttc_union_t,           type_class_union);
  __sa_type_class(_ttc_int_array_t,       type_class_pointer);
  __sa_type_class(_ttc_int_atomic_t,      type_class_integer);
  __sa_type_class(_ttc_double_atomic_t,   type_class_real);
  __sa_type_class(_ttc_int_vector_t,
#if (COMPILER_GCC >= 140000) || COMPILER_CLANG
    type_class_vector
#else
    type_class_none
#endif
  );
#if defined(__BITINT_MAXWIDTH__)
  __sa_type_class(_ttc_bitint17_t,        type_class_bitint);
#endif
#if (__STDC_VERSION__ >= 202311L)
  __sa_type_class(nullptr_t,
# if COMPILER_CLANG
    type_class_none
# elif COMPILER_GCC
    type_class_pointer
# endif
  );
#endif
#undef __sa_type_class

/* type_class_of(x) on expressions */
#define __sa_type_class_of(x, tc) \
  static_assert(type_class_of(x) == (tc), #x " expected " #tc)

#if COMPILER_CLANG
  __sa_type_class_of((void)0,         type_class_void);
#endif
  __sa_type_class_of(_int,            type_class_integer);
  __sa_type_class_of(_char,           type_class_integer);
  __sa_type_class_of(_enum,           type_class_integer);
  __sa_type_class_of(_bool,
#if COMPILER_CLANG
    type_class_boolean
#elif COMPILER_GCC
    type_class_integer
#endif
  );
  __sa_type_class_of(_int_pointer,    type_class_pointer);
  __sa_type_class_of(_float,          type_class_real);
  __sa_type_class_of(_function,       type_class_pointer);
  __sa_type_class_of(_struct,         type_class_record);
  __sa_type_class_of(_union,          type_class_union);
  __sa_type_class_of(_int_array,      type_class_pointer);
  __sa_type_class_of(_int_atomic,     type_class_integer);
  __sa_type_class_of(_double_atomic,  type_class_real);
  __sa_type_class_of(_double_complex, type_class_complex);
  __sa_type_class_of(_int_vector,
#if (COMPILER_GCC >= 140000) || COMPILER_CLANG
    type_class_vector
#else
    type_class_none
#endif
  );
#if defined(__BITINT_MAXWIDTH__)
  __sa_type_class_of(_bitint17,         type_class_bitint);
#endif
#if (__STDC_VERSION__ >= 202311L)
  __sa_type_class_of(nullptr,
# if COMPILER_CLANG
    type_class_none
# elif COMPILER_GCC
    type_class_pointer
# endif
  );
#endif
#undef __sa_type_class_of
}

#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__TYPE_CLASS_H
