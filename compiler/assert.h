// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__ASSERT_H
#define __VI_COMPILER__ASSERT_H

#include "attributes.h"
#include "size_of.h"
#include <assert.h>

#define __decl_error_function(name, message) \
  extern void name (void) __attr_error(message) __noreturn

#ifndef __OPTIMIZE__
# define __compile_time_assert(cond, message, name) \
  do {                                              \
    __decl_error_function(name, message);           \
    if (!(cond)) name();                            \
  } while(0)
#else
# define __compile_time_assert(cond, message, name) \
  do {} while(0)
#endif

#define _compile_time_assert(cond, message, prefix, suffix) \
  __compile_time_assert(cond, message, prefix ## suffix)

#define compile_time_assert(cond, message) \
  _compile_time_assert(cond, message, __compile_time_assert_, __COUNTER__)

#ifdef __OPTIMIZE__
# define static_assert_expr(cond, message) (0)
#else
# define static_assert_expr(cond, message) \
  ((int)(size_of(struct{ static_assert((cond), "" message); })))
#endif

#endif // __VI_COMPILER__ASSERT_H
