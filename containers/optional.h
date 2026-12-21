// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Type-safe C17 optional value wrapper inspired by C++'s `std::optional`.
//
// Features:
//  - Supports anonymous `opt(T)` for local variables and named `struct_opt(Tag, T)`
//    for function parameters, return types, and struct fields.
//  - Safe checked access (`opt_try_get`, `opt_get_or`, `opt_get_or_emplace`) alongside
//    fail-fast unchecked access (`opt_get`, which asserts in debug and aborts in release).
//  - In-place assignment/construction (`opt_assign`, `opt_emplace`), type-checked
//    swapping (`opt_swap`), and optional custom destruction (`opt_reset_custom`).
//
// Example:
//  typedef struct entry {
//    i32   code;
//    char *name;
//  } entry_t;
//
//  typedef struct_opt(entry_opt, entry_t) entry_opt_t;
//
//  static void entry_dtor(entry_t *e) { mem_free(e->name); }
//
//  static entry_opt_t
//  find_entry(bool found)
//  {
//    if (!found)
//      return null_opt_v(entry_opt_t);
//
//    return make_opt_v(entry_opt_t, .code = 42, .name = strfmt("answer"));
//  }
//
//  // 1. Checked pointer access via `opt_try_get`
//  entry_opt_t res = find_entry(true);
//  entry_t *p;
//  if ((p = opt_try_get(&res)))
//    pr_outln("found: %d - %s", p->code, p->name);
//
//  // 2. Populate on demand if empty via `opt_get_or_emplace`
//  entry_opt_t empty = null_opt();
//  entry_t fallback = opt_get_or_emplace(&empty, .code = 0, .name = "none");
//  pr_outln("fallback: %d - %s", fallback.code, fallback.name);
//
//  // 3. Re-populate in place and destroy cleanly via custom destructor
//  opt_reset_custom(&res, entry_dtor);
//  opt_emplace(&res, .code = 7, .name = strfmt("lucky"));
//  opt_reset_custom(&res, entry_dtor);


#ifndef __VI_CONTAINERS__OPTIONAL_H
#define __VI_CONTAINERS__OPTIONAL_H

#include "../compiler.h"
#include "../memory.h"

#include <stdlib.h> /* abort */

#if 1  /*>> internals `__*(...)` */

#define __struct_opt(Tag, T) \
  struct Tag {               \
    T    __m_opt_value;      \
    bool __m_opt_engaged;    \
  }

#define __opt(T) \
  __struct_opt(, T)

#define __opt_init_engaged(init_list...) \
  {                                      \
    .__m_opt_value   = { init_list },    \
    .__m_opt_engaged = true,             \
  }

#define __opt_init_empty()    \
  {                           \
    .__m_opt_engaged = false, \
  }

#define __opt_value(opt)      (opt)->__m_opt_value
#define __opt_value_type(opt) type_of(__opt_value(opt))
#define __opt_value_size(opt) size_of(__opt_value(opt))
#define __opt_value_null(opt) null_v(__opt_value_type(opt))
#define __opt_value_dtor(opt) dtor_fn_type(__opt_value_type(opt))
#define __opt_engaged(opt)    (opt)->__m_opt_engaged

#define __make_opt_value(opt, init_list...) \
  make_v(__opt_value_type(opt), init_list)

#endif /*<< internals `__*(...)` */
#if 1  /*>> single-evaluation internals `_*(...)` */

#define _opt_try_get(__opt, opt) \
({                               \
  __auto __opt = (opt);          \
  __opt_engaged(__opt)           \
    ? &__opt_value(__opt)        \
    :  __opt_value_null(__opt);  \
})

#define _opt_get(__opt, opt)                                  \
({                                                            \
  __auto __opt = (opt);                                       \
  __opt_engaged(__opt)                                        \
    ? __opt_value(__opt)                                      \
    : (assert(false && "opt_get() called on empty optional"), \
       abort(),                                               \
       lval_v(__opt_value_type(__opt)));                      \
})

#define _opt_get_or(__opt, opt, value) \
({                                     \
  __auto __opt = (opt);                \
  __opt_engaged(__opt)                 \
    ? __opt_value(__opt)               \
    : (value);                         \
})


#define _opt_assign(__opt, __value, opt, value)              \
do {                                                         \
  __auto __opt   = (opt);                                    \
  __auto __value = (value);                                  \
  static_assert(is_compatible_types(__opt_value_type(__opt), \
                                    type_of(*__value)),      \
                "type mismatch in opt_assign()");            \
  __opt_value(__opt)   = *(__value);                         \
  __opt_engaged(__opt) = true;                               \
} while (0)

#define _opt_emplace(__opt, opt, init_list...)               \
do {                                                         \
  __auto __opt = (opt);                                      \
  __opt_value(__opt)   = __make_opt_value(__opt, init_list); \
  __opt_engaged(__opt) = true;                               \
} while (0)

#define _opt_get_or_emplace(__opt, opt, init_list...) \
({                                                    \
  __auto __opt = (opt);                               \
  if (!__opt_engaged(__opt))                          \
    _opt_emplace(__opt, __opt, init_list);            \
  __opt_value(__opt);                                 \
})

#define _opt_swap(__opt1, __opt2, opt1, opt2)                  \
do {                                                           \
  __auto __opt1 = (opt1);                                      \
  __auto __opt2 = (opt2);                                      \
  static_assert(is_compatible_types(__opt_value_type(__opt1),  \
                                    __opt_value_type(__opt2)), \
                "type mismatch in opt_swap()");                \
  mem_swap(__opt1, __opt2, size_of(*__opt1));                  \
} while (0)

#define _opt_reset_custom(__opt, __value_dtor, opt, value_dtor) \
do {                                                            \
  __auto                  __opt        = (opt);                 \
  __opt_value_dtor(__opt) __value_dtor = (value_dtor);          \
  if (__opt_engaged(__opt)) {                                   \
    if (__value_dtor)                                           \
      __value_dtor(&__opt_value(__opt));                        \
    mem_zero(&__opt_value(__opt));                              \
    __opt_engaged(__opt) = false;                               \
  }                                                             \
} while (0)

#endif /*<< single-evaluation internals `_*(...)` */
#if 1  /*>> public `opt_*(...)` */

#define struct_opt(Tag, T)                    __struct_opt(Tag, T)
#define opt(T)                                __opt(T)

#define opt_empty(opt)                        (__opt_engaged(opt) == false)

#define opt_init(init_list...)                __opt_init_engaged(init_list)
#define make_opt_v(T, init_list...)           (T) opt_init(init_list)

#define null_opt()                            __opt_init_empty()
#define null_opt_v(T)                         (T) null_opt()

#define opt_try_get(opt)                      _opt_try_get(UNISYM, opt)
#define opt_get(opt)                          _opt_get(UNISYM, opt)
#define opt_get_or(opt, value)                _opt_get_or(UNISYM, opt, value)
#define opt_get_or_emplace(opt, init_list...) _opt_get_or_emplace(UNISYM, opt, init_list)

#define opt_assign(opt, value)                _opt_assign(UNISYM, UNISYM, opt, value)
#define opt_emplace(opt, init_list...)        _opt_emplace(UNISYM, opt, init_list)
#define opt_swap(opt1, opt2)                  _opt_swap(UNISYM, UNISYM, opt1, opt2)

#define opt_reset_custom(opt, value_dtor)     _opt_reset_custom(UNISYM, UNISYM, opt, value_dtor)
#define opt_reset(opt)                        opt_reset_custom(opt, nullptr)

#endif /*<< public `opt_*(...)` */
#endif // __VI_CONTAINERS__OPTIONAL_H
