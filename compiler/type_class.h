// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPE_CLASS_H
#define __VI_COMPILER__TYPE_CLASS_H

#include "expressions.h"

#define type_class_of(x) __builtin_classify_type(x)
#define type_class(T)    type_class_of(emplace_v0(T))

/* Return values of `__builtin_classify_type`
   based on ./gcc/typeclass.h from https://gcc.gnu.org/git/gcc.git
   Commented out values are not used by C language. */
typedef enum {
  type_class_none      = -1,
  type_class_void      =  0,
  type_class_integer   =  1,
//type_class_char      =  2,
//type_class_enumeral  =  3,
  type_class_boolean   =  4,
  type_class_pointer   =  5,
//type_class_reference =  6,
//type_class_offset    =  7,
  type_class_real      =  8,
  type_class_complex   =  9,
//type_class_function  = 10,
//type_class_method    = 11,
  type_class_record    = 12,
  type_class_union     = 13,
//type_class_array     = 14,
//type_class_string    = 15,
//type_class_lang      = 16,
//type_class_opaque    = 17,
#if (__STDC_VERSION__ >= 202311L)
  type_class_bitint    = 18,
#endif
//type_class_vector    = 19, // TODO: investigate
} type_class_t;


#include "../__implementation_config.h"
#if USE_VI_LIB_STATIC_TESTS
#include "preprocessor.h" /* UNIQUE() */

static inline void
__test_type_class_of()
{
  int                         _int            __unused;
  char                        _char           __unused;
  enum { _enum_e }            _enum_v         __unused;
  _Bool                       _bool           __unused;
  int                        *_int_pointer    __unused;
  float                       _float          __unused;
  extern void                 _function(void) __unused;
  struct { int a; float b; }  _struct         __unused;
  union  { int a; float b; }  _union          __unused;
  int                         _int_array[42]  __unused;
  int    _Atomic              _int_Atomic     __unused;
  double _Atomic              _double_Atomic  __unused;
  double _Complex             _double_Complex __unused;

#define __tco_test_case(x, tc) \
  int UNIQUE(test)[type_class_of(x) == tc ? 1 : -1] __unused

#if COMPILER_CLANG
  __tco_test_case(noop(),           type_class_void);
#endif
  __tco_test_case(_int,             type_class_integer);
  __tco_test_case(_char,            type_class_integer); /* not typeclass_char     */
  __tco_test_case(_enum_v,          type_class_integer); /* not typeclass_enumeral */
  __tco_test_case(_bool, 
#if COMPILER_CLANG
    type_class_boolean
#elif COMPILER_GCC
    type_class_integer
#endif
  );
  __tco_test_case(_int_pointer,     type_class_pointer);
  __tco_test_case(_float,           type_class_real);
  __tco_test_case(_function,        type_class_pointer); /* not typeclass_function */
  __tco_test_case(_struct,          type_class_record);
  __tco_test_case(_union,           type_class_union);
  __tco_test_case(_int_array,       type_class_pointer);
  __tco_test_case(_int_Atomic,      type_class_integer);
  __tco_test_case(_double_Atomic,   type_class_real);
  __tco_test_case(_double_Complex,  type_class_complex);

#undef __tco_test_case
}
#endif // USE_VI_LIB_STATIC_TESTS
#endif // __VI_COMPILER__TYPE_CLASS_H
