#ifndef __VI_COMPILER__DIAGNOSTICS_H
#define __VI_COMPILER__DIAGNOSTICS_H

#include "preprocessor.h"

#if defined(__clang__)
# define __diag_compiler clang
#elif defined(__GNUC__)
# define __diag_compiler GCC
#else
# error "unknown compiler"
#endif

#define __diag_severity_ignore ignored
#define __diag_severity_warn   warning
#define __diag_severity_error  error

#define __diag_impl(string)                    _Pragma(STRFY(__diag_compiler diagnostic string))
#define __diag_push()                          __diag_impl(push)
#define __diag_pop()                           __diag_impl(pop)
#define __diag(severity, string)               __diag_impl(__diag_severity_##severity string)
#define __diag_ignore(warning_group, comment)  __diag(ignore, warning_group)
#define __diag_warn(message)                   __diag(warn,   message)
#define __diag_error(message)                  __diag(error,  message)

#endif // __VI_COMPILER__DIAGNOSTICS_H
