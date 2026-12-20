// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__TYPES_H
#define __VI_COMPILER__TYPES_H

#if (__STDC_VERSION__ < 202311L)
# define __vi_need_bool
# define __vi_need_nullptr
#endif

#include <bits/types.h>
#include <bits/floatn.h>

#include <stdarg.h>

#include <stddef.h>
#include <linux/stddef.h>

#include <bits/types/FILE.h>
#include <bits/types/error_t.h>

typedef __uint8_t   u8;
typedef __uint16_t  u16;
typedef __uint32_t  u32;
typedef __uint64_t  u64;
typedef __uintmax_t umax;

typedef __int8_t    i8;
typedef __int16_t   i16;
typedef __int32_t   i32;
typedef __int64_t   i64;
typedef __intmax_t  imax;

typedef _Float32    f32;
typedef _Float64    f64;

#ifdef __vi_need_bool
#undef __vi_need_bool
# include <stdbool.h>
#endif

#ifdef __vi_need_nullptr
#undef __vi_need_nullptr
# include "type_of.h"
# define nullptr NULL
typedef type_of(nullptr) nullptr_t;
#endif

#define as_bytes(x)       ((u8       *)(x))
#define as_const_bytes(x) ((u8 const *)(x))

#define bytes_of(x)        as_bytes(&(x))
#define const_bytes_of(x)  as_const_bytes(&(x))

#define struct_group(name, members...) \
  __struct_group(/* no tag */, name, /* no attrs */, members)

#define struct_group_tagged(tag, name, members...) \
  __struct_group(tag, name, /* no attrs */, members)

#define bool2s(b) ((b) ? "true" : "false")
#define char2s(c) (char[]){(c)}

#define __npos    ((size_t)-1)

typedef void (* __dtor_t)(void *);

#endif // __VI_COMPILER__TYPES_H
