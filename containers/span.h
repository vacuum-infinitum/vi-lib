// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT
//
// Non-owning typed view over a contiguous sequence of objects, inspired by C++'s `std::span`.
//
// Features:
//  - Supports anonymous `span(T)` for local variables and named `struct_span(Tag, T)`
//    for function parameters, return types, and struct fields (including built-in
//    `struct u8_span` and `struct u8_const_span`).
//  - Bounds-checked element/iterator access (`span_at`, `span_it_*`), sub-span slicing
//    (`span_lsub`, `span_rsub`, `span_sub`), and in-place window clipping (`span_lclip*`,
//    `span_rclip*`, `span_clip`).
//  - Raw byte reinterpretation via `span_as_bytes` and `span_as_const_bytes`.
//
// Example:
//  typedef struct_span(i32_span, i32) i32_span_t;
//
//  i32 raw[] = { 0, 10, 20, 30, 40, 0 };
//  i32_span_t view = make_span_array_v(i32_span_t, raw);
//
//  // 1. Trim leading/trailing zeros in place
//  span_lclip_while(&view, it, *it == 0);
//  span_rclip_while(&view, it, *it == 0);
//
//  // 2. Take a non-owning sub-slice [1..3)
//  i32_span_t mid = span_sub(&view, 1, 2);
//
//  // 3. Iterate elements and inspect raw byte representation
//  i32 *val;
//  span_for_each(val, &mid)
//    pr_outln("val = %d", *val);
//
//  struct u8_const_span bytes = span_as_const_bytes(&mid);
//  pr_outln("byte size = %zu", span_bytesize(&bytes));

#ifndef __VI_CONTAINERS__SPAN_H
#define __VI_CONTAINERS__SPAN_H

#include "../compiler.h"
#include "../memory.h"

#if 1  /*>> internals `__*(...)` */

#define __struct_span(Tag, T) \
  struct Tag {                \
    T     *__m_view_data;     \
    usize  __m_view_size;     \
  }

#define __span(T) \
  __struct_span(, T)

#define __span_init(_data, _size) \
  {                               \
    .__m_view_data = (_data),     \
    .__m_view_size = (_size),     \
  }

#define __span_npos               __npos
#define __span_data(span)         (span)->__m_view_data
#define __span_size(span)         (span)->__m_view_size
#define __span_entry_at(span, i)  __span_data(span)[i]
#define __span_entry_type(span)   type_of(__span_entry_at(span, 0))
#define __span_entry_size(span)   size_of(__span_entry_at(span, 0))
#define __span_bytesize(span)     (__span_size(span) * __span_entry_size(span))

#define __span_it_at(span, i)     (__span_data(span) ? &__span_entry_at(span, i) : nullptr)
#define __span_it_begin(span)     __span_it_at(span, 0)
#define __span_it_end(span)       __span_it_at(span, __span_size(span))
#define __span_it_penult(span)    __span_it_at(span, __span_size(span) - 1)
#define __span_it_index(span, it) as_usize((it) - __span_it_begin(span))

#define __span_lclip(span, count) \
do {                              \
  __span_size(span) -= (count);   \
  __span_data(span) += (count);   \
} while (0)

#define __span_rclip(span, count) \
do {                              \
  __span_size(span) -= (count);   \
} while (0)

#endif /*<< internals `__*(...)` */
#if 1  /*>> single-evaluation internals `_*(...)` */

#define _span_bytesize(__span, span) \
({                                   \
  __auto __span = (span);            \
  __span_bytesize(__span);           \
})

#define _span_at(__span, __i, span, i) \
(*({                                   \
  __auto __span = (span);              \
  usize  __i    = (i);                 \
  assert(__i < __span_size(__span));   \
  __span_it_at(__span, __i);           \
}))

#define _span_last(__span, span)         \
({                                       \
  __auto __span = (span);                \
  assert(__span_size(__span) > 0);       \
  __span_entry_at(__span,                \
    __span_size(__span) - 1);            \
})

#define _span_it_at(__span, __i, span, i) \
({                                        \
  __auto __span = (span);                 \
  usize  __i    = (i);                    \
  assert(__i <= __span_size(__span));     \
  __span_it_at(__span, __i);              \
})

#define _span_it_end(__span, span) \
  _span_it_at(__span, UNISYM, span, __span_size(__span))

#define _span_it_penult(__span, span)    \
({                                       \
  __auto __span = (span);                \
  assert(__span_size(__span) > 0);       \
  (__span_size(__span) > 0)              \
    ? __span_it_penult(__span)           \
    : nullptr;                           \
})

#define _span_it_index(__span, __it, span, it)      \
({                                                  \
  __auto                           __span = (span); \
  __span_entry_type(__span) const *__it   = (it);   \
  assert(__it >= __span_it_begin(__span));          \
  (__it < __span_it_end(__span))                    \
    ? __span_it_index(__span, __it)                 \
    : __span_npos;                                  \
})

#define _span_as_bytes(__span, span)         \
({                                           \
  __auto __span = (span);                    \
  (struct u8_span) __span_init(              \
    as_bytes(__span_data(__span)),           \
    __span_bytesize(__span));                \
})

#define _span_as_const_bytes(__span, span)   \
({                                           \
  __auto __span = (span);                    \
  (struct u8_const_span) __span_init(        \
    as_const_bytes(__span_data(__span)),     \
    __span_bytesize(__span));                \
})

#define _span_assign(__span, __data, __size, span, data, size) \
do {                                                           \
  __auto              __span = (span);                         \
  decay_type_of(data) __data = (data);                         \
  usize               __size = (size);                         \
  static_assert(is_compatible_types(__span_entry_type(__span), \
                                    type_of(*__data)),         \
                "type mismatch in span_assign()");             \
  __span_data(__span) = (__data);                              \
  __span_size(__span) = (__size);                              \
} while (0)

#define _span_assign_range(__span, __begin, __end, span, begin, end) \
do {                                                                 \
  __auto __begin = (begin);                                          \
  __auto __end   = (end);                                            \
  _span_assign(__span, UNISYM, UNISYM,                               \
               span, __begin, as_usize(__end - __begin));            \
} while (0)

#define _span_assign_other(__span, __other, span, other)          \
do {                                                              \
  __auto __other = (other);                                       \
  _span_assign(__span, UNISYM, UNISYM,                            \
               span, __span_data(__other), __span_size(__other)); \
} while (0)

#define _span_lsub(__span, __count, span, count) \
({                                               \
  __auto __span  = (span);                       \
  usize  __count = (count);                      \
  assert(__count <= __span_size(__span));        \
  (type_of(*__span)) __span_init(                \
    __span_it_begin(__span),                     \
    __count);                                    \
})

#define _span_rsub(__span, __count, span, count) \
({                                               \
  __auto __span  = (span);                       \
  usize  __count = (count);                      \
  assert(__count <= __span_size(__span));        \
  (type_of(*__span)) __span_init(                \
    __span_it_end(__span) - __count,             \
    __count);                                    \
})

#define _span_sub(__span, __offset, __count,         \
                  span, offset, count)               \
({                                                   \
  __auto __span   = (span);                          \
  usize  __offset = (offset);                        \
  usize  __count  = (count);                         \
  assert(__offset <= __span_size(__span));           \
  assert(__count == __span_npos                      \
      || __count <= __span_size(__span) - __offset); \
  (type_of(*__span)) __span_init(                    \
    __span_it_begin(__span) + __offset,              \
    __count == __span_npos                           \
      ? __span_size(__span) - __offset               \
      : __count);                                    \
})

#define _span_lclip(__span, __count, span, count) \
do {                                              \
  __auto __span  = (span);                        \
  usize  __count = (count);                       \
  assert(__count <= __span_size(__span));         \
  __span_lclip(__span, __count);                  \
} while (0)

#define _span_rclip(__span, __count, span, count) \
do {                                              \
  __auto __span  = (span);                        \
  usize  __count = (count);                       \
  assert(__count <= __span_size(__span));         \
  __span_rclip(__span, __count);                  \
} while (0)

#define _span_clip(__span, __count, span, count)    \
do {                                                \
  __auto __span  = (span);                          \
  usize  __count = (count);                         \
  assert(__count <= __span_size(__span) / 2);       \
  __span_lclip(__span, __count);                    \
  __span_rclip(__span, __count);                    \
} while (0)

#define _span_lclip_while(__span, span, x_i, cond) \
({                                                 \
  __auto                     __span = (span);      \
  __span_entry_type(__span) *x_i    = nullptr;     \
  while (__span_size(__span) != 0) {               \
    x_i = __span_it_begin(__span);                 \
    if (!(cond))                                   \
      break;                                       \
    __span_lclip(__span, 1);                       \
  }                                                \
})

#define _span_rclip_while(__span, span, x_i, cond) \
({                                                 \
  __auto                     __span = (span);      \
  __span_entry_type(__span) *x_i    = nullptr;     \
  while (__span_size(__span) != 0) {               \
    x_i = __span_it_penult(__span);                \
    if (!(cond))                                   \
      break;                                       \
    __span_rclip(__span, 1);                       \
  }                                                \
})

#endif /*<< single-evaluation internals `_*(...)` */
#if 1  /*>> public `span_*(...)` */

#define struct_span(Tag, T)                   __struct_span(Tag, T)
#define span(T)                               __span(T)

struct_span(u8_const_span, u8 const);
struct_span(u8_span,       u8);

#define span_npos                             __span_npos
#define span_data(span)                       __span_data(span)
#define span_size(span)                       __span_size(span)
#define span_empty(span)                      (__span_size(span) == 0)
#define span_bytesize(span)                   _span_bytesize(UNISYM, span)

#define span_at(span, i)                      _span_at(UNISYM, UNISYM, span, i)
#define span_first(span)                      span_at(span, 0)
#define span_last(span)                       _span_last(UNISYM, span)

#define span_it_at(span, i)                   _span_it_at(UNISYM, UNISYM, span, i)
#define span_it_begin(span)                   span_it_at(span, 0)
#define span_it_end(span)                     _span_it_end(UNISYM, span)
#define span_it_penult(span)                  _span_it_penult(UNISYM, span)
#define span_it_index(span, it)               _span_it_index(UNISYM, UNISYM, span, it)

#define span_init(data, size)                 __span_init(data, size)
#define span_init_empty()                     __span_init(nullptr, 0)
#define span_init_array(array)                __span_init(array, count_of(array))
#define span_init_range(begin, end)           __span_init(begin, (as_usize((end) - (begin))))
#define span_init_other(other)                __span_init(__span_data(other), __span_size(other))

#define make_span_v(T, data, size)            (T) span_init(data, size)
#define make_span_empty_v(T)                  (T) span_init_empty()
#define make_span_array_v(T, array)           (T) span_init_array(array)
#define make_span_range_v(T, begin, end)      (T) span_init_range(begin, end)
#define make_span_other_v(T, other)           (T) span_init_other(other)

#define span_as_bytes(span)                   _span_as_bytes(UNISYM, span)
#define span_as_const_bytes(span)             _span_as_const_bytes(UNISYM, span)

#define span_assign(span, data, size)         _span_assign(UNISYM, UNISYM, UNISYM, span, data, size)
#define span_assign_array(span, array)        span_assign(span, array, count_of(array))
#define span_assign_range(span, begin, end)   _span_assign_range(UNISYM, UNISYM, UNISYM, span, begin, end)
#define span_assign_other(span, other)        _span_assign_other(UNISYM, UNISYM, span, other)

#define span_lsub(span, count)                _span_lsub(UNISYM, UNISYM, span, count)
#define span_rsub(span, count)                _span_rsub(UNISYM, UNISYM, span, count)
#define span_sub(span, offset, count)         _span_sub(UNISYM, UNISYM, UNISYM, span, offset, count)

#define span_lclip(span, count)               _span_lclip(UNISYM, UNISYM, span, count)
#define span_rclip(span, count)               _span_rclip(UNISYM, UNISYM, span, count)
#define span_clip(span, count)                _span_clip(UNISYM, UNISYM, span, count)

#define span_lclip_while(span, x_i, cond)     _span_lclip_while(UNISYM, span, x_i, cond)
#define span_rclip_while(span, x_i, cond)     _span_rclip_while(UNISYM, span, x_i, cond)

#define span_for_each(entry, span)    \
  for ((entry) = span_it_begin(span); \
       (entry) < span_it_end(span);   \
       (entry)++)

#define span_idx_each(index, entry, span) \
  for ((index) = 0,                       \
       (entry) = span_it_begin(span);     \
       (index) < span_size(span);         \
       (index)++,                         \
       (entry)++)

#endif /*<< public `span_*(...)` */
#endif // __VI_CONTAINERS__SPAN_H

