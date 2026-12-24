// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPES_H
#define __VI_COMPILER__TYPES_H

#include "preprocessor.h"
#include "type_of.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

/* C23 keywords & standard library types compatibility for C17 (`< 202311L`):
   - `bool`, `true`, `false` are native keywords in C23, requiring `<stdbool.h>`
     in earlier standards.
   - `nullptr_t` is provided by `<stddef.h>` in C23, whereas Clang and GCC < 13
     omit it in `< C23` modes. GCC 13-15 (`[13.0, 16.0)`) prematurely exposed
     `typedef typeof(nullptr) nullptr_t` in `<stddef.h>` under `-std=gnu17`,
     causing `-Wshadow` redefinition errors if defined unconditionally, before
     GCC 16+ reverted `<stddef.h>` in `< C23` to match Clang.
   - Defining `nullptr` as `((nullptr_t)0)` after `nullptr_t` is resolved ensures
     `nullptr` and `nullptr_t` share the exact same underlying type and
     type class across all compilers and standards. */
#if (__STDC_VERSION__ < 202311L)
# include <stdbool.h>
# if COMPILER_CLANG || (COMPILER_GCC && ((COMPILER_GCC < 130000) || (COMPILER_GCC >= 160000))) \
     || (defined(__clang__) /* this is a clangd workaround, for the case when COMPILER_CLANG & COMPILER_GCC
                               are not resolved via preprocessor.h but passed via command-line */)
typedef type_of((void *)0) nullptr_t;
# endif
# ifndef nullptr
#  define nullptr ((nullptr_t)0)
# endif
#endif

typedef uint8_t           u8;
typedef uint16_t          u16;
typedef uint32_t          u32;
typedef uint64_t          u64;
typedef uintmax_t         umax;
typedef uintptr_t         uptr;
typedef size_t            usize;

typedef int8_t            i8;
typedef int16_t           i16;
typedef int32_t           i32;
typedef int64_t           i64;
typedef intmax_t          imax;
typedef intptr_t          iptr;
typedef ptrdiff_t         isize;

typedef float             f32;
typedef double            f64;


#define __u8_c(x)         UINT8_C(x)
#define __u16_c(x)        UINT16_C(x)
#define __u32_c(x)        UINT32_C(x)
#define __u64_c(x)        UINT64_C(x)
#define __umax_c(x)       UINTMAX_C(x)

#define __i8_c(x)         INT8_C(x)
#define __i16_c(x)        INT16_C(x)
#define __i32_c(x)        INT32_C(x)
#define __i64_c(x)        INT64_C(x)
#define __imax_c(x)       INTMAX_C(x)

#define __f32_c(x)        x##f
#define __f64_c(x)        x

#define u8_c(x)           __u8_c(x)
#define u16_c(x)          __u16_c(x)
#define u32_c(x)          __u32_c(x)
#define u64_c(x)          __u64_c(x)
#define umax_c(x)         __umax_c(x)

#define i8_c(x)           __i8_c(x)
#define i16_c(x)          __i16_c(x)
#define i32_c(x)          __i32_c(x)
#define i64_c(x)          __i64_c(x)
#define imax_c(x)         __imax_c(x)

#define f32_c(x)          __f32_c(x)
#define f64_c(x)          __f64_c(x)


#define as(T, x)          ((T)(x))
#define as_u8(x)          as(u8, x)
#define as_u16(x)         as(u16, x)
#define as_u32(x)         as(u32, x)
#define as_u64(x)         as(u64, x)
#define as_umax(x)        as(umax, x)
#define as_uptr(x)        as(uptr, x)
#define as_usize(x)       as(usize, x)

#define as_i8(x)          as(i8, x)
#define as_i16(x)         as(i16, x)
#define as_i32(x)         as(i32, x)
#define as_i64(x)         as(i64, x)
#define as_imax(x)        as(imax, x)
#define as_iptr(x)        as(iptr, x)
#define as_isize(x)       as(isize, x)

#define as_f32(x)         as(f32, x)
#define as_f64(x)         as(f64, x)

#define as_bytes(x)         as(u8         *, x)
#define as_const_bytes(x)   as(u8   const *, x)
#define as_opaque(x)        as(void       *, x)
#define as_const_opaque(x)  as(void const *, x)

#ifndef __union_group
#define __union_group(tag, name, attrs, members...) \
  union {                                           \
    struct     { members } attrs;                   \
    struct tag { members } attrs name;              \
  } attrs
#endif

#define union_group(name, members...) \
  __union_group(/* no tag */, name, /* no attrs */, members)

#define union_group_tagged(tag, name, members...) \
  __union_group(tag, name, /* no attrs */, members)


#define bool2s(b) ((b) ? "true" : "false")
#define char2s(c) ((char[]){(c)})
#define __npos    as_usize(-1)

#define ctor_fn_type(T)       type_of(i32 (*)(T *))
#define ctor_fn_type_of(x)    ctor_fn_type(type_of(x))
typedef ctor_fn_type(void)    opaque_ctor_fn;
#define as_opaque_ctor_fn(fn) as(opaque_ctor_fn, fn)

#define dtor_fn_type(T)       type_of(void (*)(T *))
#define dtor_fn_type_of(x)    dtor_fn_type(type_of(x))
typedef dtor_fn_type(void)    opaque_dtor_fn;
#define as_opaque_dtor_fn(fn) as(opaque_dtor_fn, fn)

#endif // __VI_COMPILER__TYPES_H
