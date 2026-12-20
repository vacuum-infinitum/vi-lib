// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Portable type-deduction and qualifier-stripping primitives bridging C17 and C23.
//
// Features:
//  - `type_of(x)` / `type_of_at(x)` map to C23 `typeof` or GNU `__typeof__`, accepting
//    both type names and expressions while preserving cvr and `_Atomic` qualifiers.
//  - `type_of_unqual(x)` / `type_of_unqual_at(x)` map to C23 `typeof_unqual` or
//    `__typeof_unqual__` (GCC 14+ / Clang 19+) to strip top-level qualifiers without
//    decaying arrays; older C17 compilers fall back to comma-expression lvalue
//    conversion (`__typeof__((void)0, (x))`), which also decays arrays/functions.
//  - `__auto` maps to C23 `auto` when `__STDC_VERSION__ >= 202311L` and GNU
//    `__auto_type` on C17/C2x; note that C23 `auto` decays arrays and drops top-level
//    qualifiers on rvalues, whereas `__auto_type` retains array/qualifier semantics
//    in some edge cases.

#ifndef __VI_COMPILER__TYPE_OF_H
#define __VI_COMPILER__TYPE_OF_H

#if (__STDC_VERSION__ < 202311L)
# define type_of(x)          __typeof__(x)
# if defined(__clang__) && (__clang_major__ >= 19)
#  define type_of_unqual(x)  __typeof_unqual__(x)
# elif defined(__GNUC__) && !defined(__clang__) && (__GNUC__ >= 14)
#  define type_of_unqual(x)  __typeof_unqual__(x)
# else
#  define type_of_unqual(x)  __typeof__((void)0, (x))
# endif
# define __auto              __auto_type
#else
# define type_of(x)          typeof(x)
# define type_of_unqual(x)   typeof_unqual(x)
# define __auto              auto
#endif

#define type_of_at(x)        type_of(0[(x)])
#define type_of_unqual_at(x) type_of_unqual(0[(x)])

#endif // __VI_COMPILER__TYPE_OF_H
