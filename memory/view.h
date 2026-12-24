// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY__VIEW_H
#define __VI_MEMORY__VIEW_H

#include "../compiler.h"
#include "operations.h"

#if 1  /*>> internals & predefined aliases */

#define __struct_mem_view(Tag, T) \
  struct Tag {                    \
    T     *__m_view_data;         \
    usize  __m_view_size;         \
  }

typedef __struct_mem_view(u8_const_mem_view, u8 const) u8_const_mem_view_t;
typedef __struct_mem_view(u8_mem_view,       u8)       u8_mem_view_t;

#define __mem_view(T) \
  __struct_mem_view(, T)

#define __mem_view_init(_data, _size) \
  {                                   \
    .__m_view_data = (_data),         \
    .__m_view_size = (_size),         \
  }

#define __mem_view_npos               __npos
#define __mem_view_data(mv)           (mv)->__m_view_data
#define __mem_view_size(mv)           (mv)->__m_view_size
#define __mem_view_entry_at(mv, i)    __mem_view_data(mv)[i]
#define __mem_view_entry_type(mv)     type_of(__mem_view_entry_at(mv, 0))
#define __mem_view_entry_size(mv)     size_of(__mem_view_entry_at(mv, 0))
#define __mem_view_bytesize(mv)       (__mem_view_size(mv) * __mem_view_entry_size(mv))

#define __mem_view_it_at(mv, i)       (__mem_view_data(mv) ? &__mem_view_entry_at(mv, i) : nullptr)
#define __mem_view_it_begin(mv)       __mem_view_it_at(mv, 0)
#define __mem_view_it_end(mv)         __mem_view_it_at(mv, __mem_view_size(mv))
#define __mem_view_it_penult(mv)      __mem_view_it_at(mv, __mem_view_size(mv) - 1)
#define __mem_view_it_index(mv, it)   as_usize((it) - __mem_view_it_begin(mv))

#define __mem_view_lclip(mv, count) \
do {                            \
  __mem_view_size(mv) -= (count);   \
  __mem_view_data(mv) += (count);   \
} while (0)

#define __mem_view_rclip(mv, count) \
do {                            \
  __mem_view_size(mv) -= (count);   \
} while (0)



#endif /*<< internals & predefined aliases */

#if 1  /*>> single-evaluation internals */

#define _mem_view_bytesize(__mv, mv) \
({                                   \
  auto_type __mv = (mv);             \
  assert(__mv != nullptr);           \
  __mem_view_bytesize(__mv);         \
})

#define _mem_view_at(__mv, __i, mv, i) \
(*({                                   \
  auto_type __mv = (mv);               \
  usize     __i  = (i);                \
  assert(__mv != nullptr);             \
  assert(__i < __mem_view_size(__mv)); \
  __mem_view_it_at(__mv, __i);         \
}))

#define _mem_view_last(__mv, mv)                        \
({                                                      \
  auto_type __mv = (mv);                                \
  assert(__mv != nullptr);                              \
  assert(__mem_view_size(__mv) > 0);                    \
  __mem_view_entry_at(__mv, __mem_view_size(__mv) - 1); \
})

#define _mem_view_it_at(__mv, __i, mv, i) \
({                                        \
  auto_type __mv = (mv);                  \
  usize     __i  = (i);                   \
  assert(__mv != nullptr);                \
  assert(__i <= __mem_view_size(__mv));   \
  __mem_view_it_at(__mv, __i);            \
})

#define _mem_view_it_end(__mv, mv) \
  _mem_view_it_at(__mv, UNISYM, mv, __mem_view_size(__mv))

#define _mem_view_it_penult(__mv, mv) \
({                                    \
  auto_type __mv = (mv);              \
  assert(__mv != nullptr);            \
  assert(__mem_view_size(__mv) > 0);  \
  (__mem_view_size(__mv) > 0)         \
    ? __mem_view_it_penult(__mv)      \
    : nullptr;                        \
})

#define _mem_view_it_index(__mv, __it, mv, it)    \
({                                                \
  auto_type                          __mv = (mv); \
  __mem_view_entry_type(__mv) const *__it = (it); \
  assert(__mv != nullptr);                        \
  assert(__it >= __mem_view_it_begin(__mv));      \
  (__it < __mem_view_it_end(__mv))                \
    ? __mem_view_it_index(__mv, __it)             \
    : __mem_view_npos;                            \
})

#define _mem_view_as_bytes(__mv, mv) \
({                                   \
  auto_type __mv = (mv);             \
  assert(__mv != nullptr);           \
  (u8_mem_view_t) __mem_view_init(   \
    as_bytes(__mem_view_data(__mv)), \
    __mem_view_bytesize(__mv)        \
  );                                 \
})

#define _mem_view_as_const_bytes(__mv, mv) \
({                                         \
  auto_type __mv = (mv);                   \
  assert(__mv != nullptr);                 \
  (u8_const_mem_view_t) __mem_view_init(   \
    as_const_bytes(__mem_view_data(__mv)), \
    __mem_view_bytesize(__mv)              \
  );                                       \
})

#define _mem_view_assign(__mv, __data, __size, mv, data, size) \
do {                                                           \
  auto_type           __mv   = (mv);                           \
  decay_type_of(data) __data = (data);                         \
  usize               __size = (size);                         \
  assert(__mv != nullptr);                                     \
  static_assert(compatible_types(__mem_view_entry_type(__mv),  \
                                 type_of(*__data)),            \
                "type mismatch in mem_view_assign()");         \
  __mem_view_data(__mv) = (__data);                            \
  __mem_view_size(__mv) = (__size);                            \
} while (0)

#define _mem_view_assign_range(__mv, __b, __e, mv, b, e) \
do {                                                     \
  auto_type __b = (b);                                   \
  auto_type __e = (e);                                   \
  assert(__b <= __e);                                    \
  _mem_view_assign(__mv, UNISYM, UNISYM,                 \
                   mv, __b, as_usize(__e - __b));        \
} while (0)

#define _mem_view_assign_other(__mv, __other, mv, other)                    \
do {                                                                        \
  auto_type __other = (other);                                              \
  assert(__other != nullptr);                                               \
  _mem_view_assign(__mv, UNISYM, UNISYM,                                    \
                   mv, __mem_view_data(__other), __mem_view_size(__other)); \
} while (0)

#define _mem_view_lsub(__mv, __count, mv, count) \
({                                               \
  auto_type __mv    = (mv);                      \
  usize     __count = (count);                   \
  assert(__mv != nullptr);                       \
  assert(__count <= __mem_view_size(__mv));      \
  (type_of(*__mv)) __mem_view_init(              \
    __mem_view_it_begin(__mv),                   \
    __count                                      \
  );                                             \
})

#define _mem_view_rsub(__mv, __count, mv, count) \
({                                               \
  auto_type __mv = (mv);                         \
  usize __count = (count);                       \
  assert(__mv != nullptr);                       \
  assert(__count <= __mem_view_size(__mv));      \
  (type_of(*__mv)) __mem_view_init(              \
    __mem_view_it_end(__mv) - __count,           \
    __count                                      \
  );                                             \
})

#define _mem_view_sub(__mv, __offset, __count,         \
                        mv,   offset,   count)         \
({                                                     \
  auto_type __mv     = (mv);                           \
  usize     __offset = (offset);                       \
  usize     __count  = (count);                        \
  assert(__mv != nullptr);                             \
  assert(__offset <= __mem_view_size(__mv));           \
  assert(__count == __mem_view_npos                    \
      || __count <= __mem_view_size(__mv) - __offset); \
  (type_of(*__mv)) __mem_view_init(                    \
    __mem_view_it_begin(__mv) + __offset,              \
    (__count == __mem_view_npos)                       \
      ? __mem_view_size(__mv) - __offset               \
      : __count                                        \
    );                                                 \
})

#define _mem_view_lclip(__mv, __count, mv, count) \
do {                                              \
  auto_type __mv = (mv);                          \
  usize     __count = (count);                    \
  assert(__mv != nullptr);                        \
  assert(__count <= __mem_view_size(__mv));       \
  __mem_view_lclip(__mv, __count);                \
} while (0)

#define _mem_view_rclip(__mv, __count, mv, count) \
do {                                              \
  auto_type __mv    = (mv);                       \
  usize     __count = (count);                    \
  assert(__mv != nullptr);                        \
  assert(__count <= __mem_view_size(__mv));       \
  __mem_view_rclip(__mv, __count);                \
} while (0)

#define _mem_view_clip(__mv, __count, mv, count) \
do {                                             \
  auto_type __mv = (mv);                         \
  usize     __count = (count);                   \
  assert(__mv != nullptr);                       \
  assert(__count <= __mem_view_size(__mv) / 2);  \
  __mem_view_lclip(__mv, __count);               \
  __mem_view_rclip(__mv, __count);               \
} while (0)

#define _mem_view_lclip_while(__mv, mv, x_it, cond) \
({                                                  \
  auto_type                    __mv = (mv);         \
  __mem_view_entry_type(__mv) *x_it = nullptr;      \
  assert(__mv != nullptr);                          \
  while (__mem_view_size(__mv) != 0) {              \
    x_it = __mem_view_it_begin(__mv);               \
    if (!(cond))                                    \
      break;                                        \
    __mem_view_lclip(__mv, 1);                      \
  }                                                 \
})

#define _mem_view_rclip_while(__mv, mv, x_it, cond) \
({                                                  \
  auto_type                    __mv = (mv);         \
  __mem_view_entry_type(__mv) *x_it = nullptr;      \
  assert(__mv != nullptr);                          \
  while (__mem_view_size(__mv) != 0) {              \
    x_it = __mem_view_it_penult(__mv);              \
    if (!(cond))                                    \
      break;                                        \
    __mem_view_rclip(__mv, 1);                      \
  }                                                 \
})

#endif /*<< single-evaluation internals */

#if 1  /*>> public API */

#define struct_mem_view(Tag, T)               __struct_mem_view(Tag, T)
#define mem_view(T)                           __mem_view(T)

#define mem_view_npos                         __mem_view_npos
#define mem_view_data(mv)                     __mem_view_data(mv)
#define mem_view_size(mv)                     __mem_view_size(mv)
#define mem_view_empty(mv)                    (__mem_view_size(mv) == 0)
#define mem_view_bytesize(mv)                 _mem_view_bytesize(UNISYM, mv)

#define mem_view_at(mv, i)                    _mem_view_at(UNISYM, UNISYM, mv, i)
#define mem_view_first(mv)                    mem_view_at(mv, 0)
#define mem_view_last(mv)                     _mem_view_last(UNISYM, mv)

#define mem_view_it_at(mv, i)                 _mem_view_it_at(UNISYM, UNISYM, mv, i)
#define mem_view_it_begin(mv)                 mem_view_it_at(mv, 0)
#define mem_view_it_end(mv)                   _mem_view_it_end(UNISYM, mv)
#define mem_view_it_penult(mv)                _mem_view_it_penult(UNISYM, mv)
#define mem_view_it_index(mv, it)             _mem_view_it_index(UNISYM, UNISYM, mv, it)

#define mem_view_init(data, size)             __mem_view_init(data, size)
#define mem_view_init_array(array)            __mem_view_init(array, count_of(array))
#define mem_view_init_range(begin, end)       __mem_view_init(begin, (as_usize((end) - (begin))))
#define mem_view_init_other(other)            __mem_view_init(__mem_view_data(other), __mem_view_size(other))

#define make_mem_view_v(T, data, size)        (T) mem_view_init(data, size)
#define make_mem_view_array_v(T, array)       (T) mem_view_init_array(array)
#define make_mem_view_range_v(T, begin, end)  (T) mem_view_init_range(begin, end)
#define make_mem_view_other_v(T, other)       (T) mem_view_init_other(other)

#define mem_view_as_bytes(mv)                 _mem_view_as_bytes(UNISYM, mv)
#define mem_view_as_const_bytes(mv)           _mem_view_as_const_bytes(UNISYM, mv)

#define mem_view_assign(mv, data, size)       _mem_view_assign(UNISYM, UNISYM, UNISYM, mv, data, size)
#define mem_view_assign_array(mv, array)      mem_view_assign(mv, array, count_of(array))
#define mem_view_assign_range(mv, begin, end) _mem_view_assign_range(UNISYM, UNISYM, UNISYM, mv, begin, end)
#define mem_view_assign_other(mv, other)      _mem_view_assign_other(UNISYM, UNISYM, mv, other)

#define mem_view_lsub(mv, count)              _mem_view_lsub(UNISYM, UNISYM, mv, count)
#define mem_view_rsub(mv, count)              _mem_view_rsub(UNISYM, UNISYM, mv, count)
#define mem_view_sub(mv, offset, count)       _mem_view_sub(UNISYM, UNISYM, UNISYM, mv, offset, count)

#define mem_view_lclip(mv, count)             _mem_view_lclip(UNISYM, UNISYM, mv, count)
#define mem_view_rclip(mv, count)             _mem_view_rclip(UNISYM, UNISYM, mv, count)
#define mem_view_clip(mv, count)              _mem_view_clip(UNISYM, UNISYM, mv, count)

#define mem_view_lclip_while(mv, x_i, cond)   _mem_view_lclip_while(UNISYM, mv, x_i, cond)
#define mem_view_rclip_while(mv, x_i, cond)   _mem_view_rclip_while(UNISYM, mv, x_i, cond)

#define mem_view_for_each(entry, mv)    \
  for ((entry) = mem_view_it_begin(mv); \
       (entry) < mem_view_it_end(mv);   \
       (entry)++)

#define mem_view_idx_each(index, entry, mv) \
  for ((index) = 0,                         \
       (entry) = mem_view_it_begin(mv);     \
       (index) < mem_view_size(mv);         \
       (index)++,                           \
       (entry)++)

#endif /*<< public API */

#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(mem_view_basics)
{
  typedef struct_mem_view(_test_i32_mem_view, i32) _test_i32_mem_view_t;

  /* `make_mem_view_empty_v` & `mem_view_init_empty` */
  _test_i32_mem_view_t empty = make_v0(_test_i32_mem_view_t);
  expect_true(mem_view_empty(&empty));
  expect_eq(mem_view_size(&empty),     0u);
  expect_eq(mem_view_bytesize(&empty), 0u);
  expect_eq(mem_view_data(&empty),     nullptr);

  /* `make_mem_view_array_v`, accessors & iterators */
  i32 raw[] = { 10, 20, 30, 40, 50 };
  _test_i32_mem_view_t mv = make_mem_view_array_v(_test_i32_mem_view_t, raw);
  expect_false(mem_view_empty(&mv));
  expect_eq(mem_view_size(&mv),     5u);
  expect_eq(mem_view_bytesize(&mv), 5u * size_of(i32));
  expect_eq(mem_view_first(&mv),    10);
  expect_eq(mem_view_last(&mv),     50);
  expect_eq(mem_view_at(&mv, 2),    30);

  expect_eq(mem_view_it_begin(&mv),  &raw[0]);
  expect_eq(mem_view_it_end(&mv),    &raw[5]);
  expect_eq(mem_view_it_penult(&mv), &raw[4]);
  expect_eq(mem_view_it_at(&mv, 3),  &raw[3]);
  expect_eq(mem_view_it_index(&mv,   &raw[3]), 3u);
  expect_eq(mem_view_it_index(&mv,   &raw[5]), mem_view_npos);

  /* `make_mem_view_range_v`, `make_mem_view_other_v` & `mem_view_assign*` */
  _test_i32_mem_view_t rng = make_mem_view_range_v(_test_i32_mem_view_t, &raw[1], &raw[4]);
  expect_eq(mem_view_size(&rng), 3u);
  expect_eq(mem_view_first(&rng), 20);
  expect_eq(mem_view_last(&rng), 40);

  _test_i32_mem_view_t copy = make_mem_view_other_v(_test_i32_mem_view_t, &rng);
  expect_eq(mem_view_size(&copy), 3u);
  expect_eq(mem_view_data(&copy), &raw[1]);

  mem_view_assign_range(&copy, &raw[0], &raw[2]);
  expect_eq(mem_view_size(&copy), 2u);
  expect_eq(mem_view_last(&copy), 20);

  mem_view_assign_array(&copy, raw);
  expect_eq(mem_view_size(&copy), 5u);

  mem_view_assign_other(&copy, &rng);
  expect_eq(mem_view_size(&copy), 3u);
}

declare_implementation_embedded_test(mem_view_slicing_clipping_and_bytes)
{
  typedef struct_mem_view(_test_i32_mem_view, i32) _test_i32_mem_view_t;

  i32 raw[] = { 0, 0, 10, 20, 30, 40, 0 };
  _test_i32_mem_view_t mv = make_mem_view_array_v(_test_i32_mem_view_t, raw);

  /* `mem_view_lsub`, `mem_view_rsub`, `mem_view_sub` */
  _test_i32_mem_view_t lsub = mem_view_lsub(&mv, 3);
  expect_eq(mem_view_size(&lsub), 3u);
  expect_eq(mem_view_last(&lsub), 10);

  _test_i32_mem_view_t rsub = mem_view_rsub(&mv, 2);
  expect_eq(mem_view_size(&rsub),  2u);
  expect_eq(mem_view_first(&rsub), 40);

  _test_i32_mem_view_t sub = mem_view_sub(&mv, 2, 4);
  expect_eq(mem_view_size(&sub),  4u);
  expect_eq(mem_view_first(&sub), 10);
  expect_eq(mem_view_last(&sub),  40);

  _test_i32_mem_view_t tail = mem_view_sub(&mv, 4, mem_view_npos);
  expect_eq(mem_view_size(&tail),  3u);
  expect_eq(mem_view_first(&tail), 30);

  /* `mem_view_lclip`, `mem_view_rclip`, `mem_view_clip`, `mem_view_*clip_while` */
  mem_view_lclip_while(&mv, it, *it == 0);
  mem_view_rclip_while(&mv, it, *it == 0);
  expect_eq(mem_view_size(&mv),  4u);
  expect_eq(mem_view_first(&mv), 10);
  expect_eq(mem_view_last(&mv),  40);

  mem_view_clip(&mv, 1);
  expect_eq(mem_view_size(&mv),  2u);
  expect_eq(mem_view_first(&mv), 20);
  expect_eq(mem_view_last(&mv),  30);

  mem_view_lclip(&mv, 1);
  mem_view_rclip(&mv, 1);
  expect_true(mem_view_empty(&mv));

  /* `mem_view_for_each`, `mem_view_idx_each`, `mem_view_as_bytes` & `mem_view_as_const_bytes` */
  i32   sum = 0;
  usize idx = 0;
  i32  *it = nullptr;
  mem_view_for_each(it, &sub)
    sum += *it;
  expect_eq(sum, 100);

  mem_view_idx_each(idx, it, &sub)
    expect_eq(*it, as_i32((idx + 1) * 10));

  u8_mem_view_t bytes = mem_view_as_bytes(&sub);
  expect_eq(mem_view_size(&bytes), 4u * size_of(i32));

  u8_const_mem_view_t cbytes = mem_view_as_const_bytes(&sub);
  expect_eq(mem_view_size(&cbytes), 4u * size_of(i32));
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_MEMORY__VIEW_H
