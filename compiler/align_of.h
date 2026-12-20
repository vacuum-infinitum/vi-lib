// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__ALIGN_OF_H
#define __VI_COMPILER__ALIGN_OF_H

#if (__STDC_VERSION__ < 202311L)
# define align_of(x) _Alignof(x)
#else
# define align_of(x) alignof(x)
#endif

#endif // __VI_COMPILER__ALIGN_OF_H
