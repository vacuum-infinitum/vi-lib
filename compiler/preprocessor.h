// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__PREPROCESSOR_H
#define __VI_COMPILER__PREPROCESSOR_H

#if defined(__clang__)
# define COMPILER_CLANG  1
#elif defined(__GNUC__)
# define COMPILER_GCC    1
#endif

#ifndef COMPILER_CLANG
#define COMPILER_CLANG   0
#endif

#ifndef COMPILER_GCC
#define COMPILER_GCC     0
#endif


#define __STRFY(x)      #x
#define STRFY(x)        __STRFY(x)

#define __PASTE(a, b)   a##b
#define PASTE(a, b)     __PASTE(a, b)

#define __UNIQUE(name)  PASTE(PASTE(name, _), __COUNTER__)
#define UNIQUE(name)    __UNIQUE(PASTE(unique_, name))

#define UNISYM          UNIQUE(symbol)

#endif // __VI_COMPILER__PREPROCESSOR_H
