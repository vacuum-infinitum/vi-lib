// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Portable type-deduction and qualifier-stripping primitives bridging C17 and C23.
//
// Features:
//  - `type_of(x)` maps to C23 `typeof` or GNU `__typeof__`, accepting both
//    type names and expressions while preserving cvr and `_Atomic` qualifiers.
//  - `type_of_unqual(x)` maps to C23 `typeof_unqual` or GNU `__typeof_unqual__`
//    (GCC 14+ / Clang 19+) to strip top-level cvr and `_Atomic` qualifiers
//    without decaying arrays; older C17 compilers fall back to comma-expression
//    lvalue conversion (`__typeof__((void)0, (x))`), which also decays
//    arrays/functions and leaves `void` qualifiers intact.
//  - `auto_type` maps unconditionally to GNU `__auto_type` across C17 and C23.


#ifndef __VI_COMPILER__TYPE_OF_H
#define __VI_COMPILER__TYPE_OF_H

#if (__STDC_VERSION__ < 202311L)
# define type_of(x)          __typeof__(x)
# if (COMPILER_CLANG >= 190000) || (COMPILER_GCC >= 140000)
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

/* `auto_type` maps unconditionally to GNU `__auto_type` rather than C23 `auto`:
   - C23 `auto` is a storage-class specifier (like `static`/`register`), which
     forbids east-const qualifiers (`auto const x = ...;`), whereas `__auto_type`
     is a true type specifier (`auto_type const x = ...;`).
   - C23 `auto` rejects bit-field initializers and anonymous struct/union types
     defined inside compound-literal initializers, while `__auto_type` supports
     both across all `-std=gnu17` and `-std=gnu23` modes in GCC and Clang. */
#define auto_type __auto_type

#endif // __VI_COMPILER__TYPE_OF_H
