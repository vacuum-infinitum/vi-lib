// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__PREPROCESSOR_H
#define __VI_COMPILER__PREPROCESSOR_H

#if defined(__clang__)
# ifndef COMPILER_CLANG
#  define COMPILER_CLANG (__clang_major__ * 10000 + __clang_minor__ * 100 + __clang_patchlevel__)
# endif
#elif defined(__GNUC__)
# ifndef COMPILER_GCC
#  define COMPILER_GCC   (__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__)
# endif
#endif

#ifndef COMPILER_CLANG
# define COMPILER_CLANG  0
#endif

#ifndef COMPILER_GCC
# define COMPILER_GCC    0
#endif

#define __STRFY(x)      #x
#define STRFY(x)        __STRFY(x)

#define __PASTE(a, b)   a##b
#define PASTE(a, b)     __PASTE(a, b)

#define __UNIQUE(name)  PASTE(PASTE(name, _), __COUNTER__)
#define UNIQUE(name)    __UNIQUE(PASTE(__vi_, name))
#define UNIQUE_T(name)  __UNIQUE(PASTE(PASTE(__vi_, name), _t))
#define UNIQUE_V(name)  __UNIQUE(PASTE(PASTE(__vi_, name), _v))

#define UNISYM          UNIQUE_V(unique)
#define UNITYPE         UNIQUE_T(unique)

#endif // __VI_COMPILER__PREPROCESSOR_H
