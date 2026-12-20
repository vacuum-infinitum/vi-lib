// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__THREAD_LOCAL_H
#define __VI_COMPILER__THREAD_LOCAL_H

#if (__STDC_VERSION__ < 202311L)
# ifndef thread_local
#  define thread_local _Thread_local
# endif
#endif

#endif // __VI_COMPILER__THREAD_LOCAL_H
