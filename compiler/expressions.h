// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__EXPRESSIONS_H
#define __VI_COMPILER__EXPRESSIONS_H

/* evaluates to a no-op `void` expression (useful as a placeholder branch in
   ternary operators, comma expressions, or macro expansions). */
#define noop() \
  ((void)0)

/* maps every 32-bit `int` in [INT_MIN, INT_MAX] to a strictly positive array
   dimension [1, 2^32] via well-defined unsigned modulo-2^32 conversion.
   limitations:
    - values outside 32-bit `int` range are truncated modulo 2^32 (do not mix
      values that differ by a multiple of 2^32, such as `-1` and `UINT32_MAX`).
    - negative values map to [2^31 + 1, 2^32], which requires a 64-bit target
      (`SIZE_MAX >= 2^32`; on 32-bit targets, bounds >= 2^31 exceed `SIZE_MAX`). */
#define __constexpr_case_size(expr) \
  (1ull + (unsigned int)(int)(expr))

/* compile-time constant switch using `_Generic` pointer-to-array matching.
   `expr` must be an Integer Constant Expression (ICE) in `int` range.
   usage:
     constexpr_switch(<ICE-expression>,
       constexpr_case(-1): bar,
       constexpr_case( 0): foo,
       default:            baz) */
#define constexpr_switch(expr, ...) \
  _Generic((char (*)[__constexpr_case_size(expr)])0, __VA_ARGS__)

#define constexpr_case(expr) \
  char (*)[__constexpr_case_size(expr)]


#define constexpr_if(cond, then_expr, else_expr) \
  __builtin_choose_expr((cond), (then_expr), (else_expr))


/* evaluates to 1 if `expr` is a true C Integer Constant Expression (ICE), or 0 otherwise.
   why `__builtin_constant_p` is NOT used:
     1. Optimizer deferral: At -O1 and above, GCC defers resolving `__builtin_constant_p`
        on local variables until optimization passes (in case inlining or constant
        propagation later folds them). Because its value is unknown during frontend
        parsing, using it inside `static_assert` or file-scope initializers fails in
        release builds ("expression in static assertion is not constant") even when it
        passed at -O0.
     2. Semantic mismatch: `__builtin_constant_p` accepts non-ICE values (such as
        floating-point literals or optimizer-folded variables), whereas C constant
        contexts strictly require an Integer Constant Expression.

   how this `_Generic` idiom works (Martin Uecker's null-pointer-constant trick):
     - `((long long)(expr)) * 0ll`: Casts `expr` to the widest standard signed integer,
       avoiding 64-to-32 truncation warnings on LLP64/32-bit targets) and multiplies by 0ll.
       If `expr` is a true ICE, this expression is itself an ICE with value 0 - which C
              defines as a valid null pointer constant when cast to `(void *)`.
       If `expr` is a runtime variable, `(void *)0ll` is NOT a null pointer constant; it
              is merely a runtime `void *` expression that happens to evaluate to zero.
     - Ternary type resolution (`1 ? (void *)... : (char *)1`):
       Per C11 6.5.15p6, if one branch of `?:` is a null pointer constant and the other
       is a pointer to an object type (`char *`), the result takes the object pointer
       type (`char *`). Otherwise, `void *` dominates and the result type is `void *`.
     - `_Generic` dispatch: Inspects the static type of the ternary expression at parse
       time without evaluating it—returning 1 for `char *` (ICE) and 0 for `void *`
       (non-ICE) identically across all optimization levels (-O0 through -O3).

   constraint: `expr` must be an integer type (passing floats or pointers is a syntax error). */
#define is_constexpr(expr) \
  _Generic((1 ? ((void *)(((long long)(expr)) * 0ll)) : ((char *)1)), \
           void *: 0, char *: 1)

#endif // __VI_COMPILER__EXPRESSIONS_H
