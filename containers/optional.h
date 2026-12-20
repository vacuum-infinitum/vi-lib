// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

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

#define __opt_value_emplace(opt, init_list...) \
  emplace_v(__opt_value_type(opt), init_list)

#define struct_opt(Tag, T) __struct_opt(Tag, T)
#define opt(T)             __opt(T)

#define opt_empty(opt) \
  (__opt_engaged(opt) == false)

#define opt_init(init_value...) \
  __opt_init(true, init_value)

#define emplace_opt_v(T, init_value...) \
  (T) opt_init(init_value)

#define emplace_opt_of(opt, init_value...) \
  (type_of(opt)) opt_init(init_value)

#define null_opt() \
  __opt_init(false, {})

#define null_opt_v(T) \
  emplace_v(T, .engaged = false)

#define null_opt_of(opt) \
  emplace_of(opt, .engaged = false)

#define opt_try_get(opt)      \
  (__opt_engaged(opt)         \
    ? &__opt_value(opt)       \
    :  __opt_value_null(opt))

#define opt_get(opt)                          \
  (__opt_engaged(opt)                         \
    ? __opt_value(opt)                        \
    : (abort(), __opt_value_emplace(opt, 0)))

#define opt_get_or(opt, value) \
  (__opt_engaged(opt)          \
    ? __opt_value(opt)         \
    : (value))

#define opt_get_or_emplace(opt, init_list...) \
  opt_get_or(opt, __opt_value_emplace(opt, init_list))


#define _opt_assign(__pvalue, opt, pvalue)                 \
do {                                                       \
  __auto __pvalue = (pvalue);                              \
  static_assert(is_compatible_types(__opt_value_type(opt), \
                                    type_of_at(__pvalue)), \
                "type mismatch in opt_assign()");          \
  __opt_value(opt)   = *(__pvalue);                        \
  __opt_engaged(opt) = true;                               \
} while (0)

#define opt_assign(opt, pvalue) \
  _opt_assign(UNISYM, opt, pvalue)

#define opt_emplace(opt, init_list...)                      \
do {                                                        \
  __opt_value(opt)   = __opt_value_emplace(opt, init_list); \
  __opt_engaged(opt) = true;                                \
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
  if (__value_dtor)                                              \
    __value_dtor(&__opt_value(opt));                             \
  else                                                           \
    memzero(&__opt_value(opt));                                  \
  __opt_engaged(opt) = false;                                    \
} while (0)

#define opt_reset_custom(opt, value_dtor) \
  _opt_reset_custom(UNISYM, opt, value_dtor)

#define opt_reset(opt) \
  opt_reset_custom(opt, nullptr)

#endif // __VI_CONTAINERS__OPTIONAL_H
