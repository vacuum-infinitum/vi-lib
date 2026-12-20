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
//  struct entry {
//    i32   code;
//    char *name;
//  };
//
//  typedef struct_opt(entry_opt, struct entry) entry_opt_t;
//
//  static void entry_dtor(struct entry *e) { free(e->name); }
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
//  struct entry *p;
//  if ((p = opt_try_get(&res)))
//    pr_outln("found: %d - %s", p->code, p->name);
//
//  // 2. Fallback access on an empty optional
//  entry_opt_t empty = null_opt();
//  struct entry fallback = opt_get_or_emplace(&empty, .code = 0, .name = "none");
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


#define __struct_opt(Tag, T) \
  struct Tag {               \
    T    value;              \
    bool engaged;            \
  }

#define __opt(T) \
  __struct_opt(, T)

#define __opt_init(_engaged, _value...) \
  {                                     \
    .value   = _value,                  \
    .engaged = _engaged,                \
  }

#define __opt_value(opt)      (opt)->value
#define __opt_value_type(opt) type_of(__opt_value(opt))
#define __opt_value_size(opt) size_of(__opt_value(opt))
#define __opt_value_null(opt) null_v(__opt_value_type(opt))
#define __opt_engaged(opt)    (opt)->engaged

#define __make_opt_value(opt, init_list...) \
  make_v(__opt_value_type(opt), init_list)

#define struct_opt(Tag, T) __struct_opt(Tag, T)
#define opt(T)             __opt(T)

#define opt_empty(opt) \
  (__opt_engaged(opt) == false)

#define opt_init(init_list...) \
  __opt_init(true, init_list)

#define make_opt_v(T, init_list...) \
  (T) opt_init(init_list)

#define make_opt_of(opt, init_list...) \
  (type_of(opt)) opt_init(init_list)

#define null_opt() \
  __opt_init(false, {})

#define null_opt_v(T) \
  make_v(T, .engaged = false)

#define null_opt_of(opt) \
  make_of(opt, .engaged = false)

#define opt_try_get(opt)      \
  (__opt_engaged(opt)         \
    ? &__opt_value(opt)       \
    :  __opt_value_null(opt))

#define opt_get(opt)                                          \
  (__opt_engaged(opt)                                         \
    ? __opt_value(opt)                                        \
    : (assert(false && "opt_get() called on empty optional"), \
       abort(),                                               \
       __make_opt_value(opt, )))

#define opt_get_or(opt, value) \
  (__opt_engaged(opt)          \
    ? __opt_value(opt)         \
    : (value))

#define opt_get_or_emplace(opt, init_list...) \
  opt_get_or(opt, __make_opt_value(opt, init_list))


#define _opt_assign(__value, opt, value)                   \
do {                                                       \
  __auto __value = (value);                                \
  static_assert(is_compatible_types(__opt_value_type(opt), \
                                    type_of_at(__value)),  \
                "type mismatch in opt_assign()");          \
  __opt_value(opt)   = *(__value);                         \
  __opt_engaged(opt) = true;                               \
} while (0)

#define opt_assign(opt, value) \
  _opt_assign(UNISYM, opt, value)

#define opt_emplace(opt, init_list...)                   \
do {                                                     \
  __opt_value(opt)   = __make_opt_value(opt, init_list); \
  __opt_engaged(opt) = true;                             \
} while (0)

#define opt_swap(opt1, opt2)                                 \
do {                                                         \
  static_assert(is_compatible_types(__opt_value_type(opt1),  \
                                    __opt_value_type(opt2)), \
                "type mismatch in opt_swap()");              \
  memswap(opt1, opt2, size_of_at(opt1));                     \
} while (0)


#define _opt_reset_custom(__value_dtor, opt, value_dtor)         \
do {                                                             \
  void (* __value_dtor)(__opt_value_type(opt) *) = (value_dtor); \
  if (__opt_engaged(opt)) {                                      \
    if (__value_dtor)                                            \
      __value_dtor(&__opt_value(opt));                           \
    memzero(&__opt_value(opt));                                  \
    __opt_engaged(opt) = false;                                  \
  }                                                              \
} while (0)

#define opt_reset_custom(opt, value_dtor) \
  _opt_reset_custom(UNISYM, opt, value_dtor)

#define opt_reset(opt) \
  opt_reset_custom(opt, nullptr)

#endif // __VI_CONTAINERS__OPTIONAL_H
