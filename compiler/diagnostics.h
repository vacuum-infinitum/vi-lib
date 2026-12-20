// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__DIAGNOSTICS_H
#define __VI_COMPILER__DIAGNOSTICS_H

#include "preprocessor.h"

#define __diag_impl(compiler, string) _Pragma(STRFY(compiler diagnostic string))
#define __diag_severity_ignored       ignored
#define __diag_severity_warning       warning
#define __diag_severity_error         error

#if COMPILER_CLANG
# define __diag(string)                __diag_impl(clang, string)
# define __diag_clang(severity, flag)  __diag(__diag_severity_##severity flag)
# define __diag_all(severity, flag)    __diag_clang(severity, flag)
#elif COMPILER_GCC
# define __diag(string)                __diag_impl(GCC, string)
# define __diag_gcc(severity, flag)    __diag(__diag_severity_##severity flag)
# define __diag_all(severity, flag)    __diag_gcc(severity, flag)
#endif

#ifndef __diag
#define __diag(string)
#endif

#ifndef __diag_gcc
#define __diag_gcc(severity, flag)
#endif

#ifndef __diag_clang
#define __diag_clang(severity, flag)
#endif

#ifndef __diag_all
#define __diag_all(severity, flag)
#endif

#define __diag_push() __diag(push)
#define __diag_pop()  __diag(pop)

#define __diag_ignore(compiler, flag, ...)  __diag_##compiler(ignored, flag)
#define __diag_warn(compiler, flag, ...)    __diag_##compiler(warning, flag)
#define __diag_error(compiler, flag, ...)   __diag_##compiler(error,   flag)

#endif // __VI_COMPILER__DIAGNOSTICS_H
