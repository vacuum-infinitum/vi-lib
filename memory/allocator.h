// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MEMORY__ALLOCATOR_H
#define __VI_MEMORY__ALLOCATOR_H

#include "../compiler.h"

#include <stdlib.h>

__nodiscard static always_inline void *
__mem_alloc(usize size)
{ return malloc(size); }

__nodiscard static always_inline void *
__mem_zalloc(usize size)
{ return calloc(1, size); }

static always_inline void
__mem_free(void *ptr)
{ free(ptr); }

__nodiscard void *
__mem_zalloc_via_alloc(usize size);

#if defined(mem_alloc)
# define __vi_has_custom_mem_alloc 1
#else
# define __vi_has_custom_mem_alloc 0
# define mem_alloc(size) __mem_alloc(size)
#endif

#ifndef mem_zalloc
# if __vi_has_custom_mem_alloc
#  define mem_zalloc(size) __mem_zalloc_via_alloc(size)
# else
#  define mem_zalloc(size) __mem_zalloc(size)
# endif
#endif
#undef __vi_has_custom_mem_alloc

#ifndef mem_free
# define mem_free(ptr) __mem_free(ptr)
#endif

void *
mem_alloc_n(usize count, usize size);

void *
mem_zalloc_n(usize count, usize size);

#define _mem_alloc_n_at(__ppx, ppx, n)          \
({                                              \
  __auto __ppx = (ppx);                         \
  assert(__ppx != nullptr);                     \
  *__ppx = mem_alloc_n_v(type_of(**__ppx), n);  \
})

#define _mem_zalloc_n_at(__ppx, ppx, n)         \
({                                              \
  __auto __ppx = (ppx);                         \
  assert(__ppx != nullptr);                     \
  *__ppx = mem_zalloc_n_v(type_of(**__ppx), n); \
})

#define _mem_free_at(__ppx, ppx)           \
({                                         \
  __auto __ppx = (ppx);                    \
  assert(__ppx != nullptr);                \
  (likely(*__ppx != nullptr))              \
    ? (mem_free(*__ppx), *__ppx = nullptr) \
    : (*__ppx);                            \
})

#define _mem_make_v(__px, T, init_list...)  \
({                                          \
  __auto __px = mem_alloc_v(T);             \
  if (__px != nullptr)                      \
    make_at(__px, init_list);               \
  __px;                                     \
})

#define _mem_make_at(__px, ppx, init_list...) \
({                                            \
  __auto __px = mem_alloc_at(ppx);            \
  if (__px != nullptr)                        \
    make_at(__px, init_list);                 \
  __px;                                       \
})


#define mem_alloc_n_v(T, n)             as(T *, mem_alloc_n(as_usize(n), size_of(T)))
#define mem_alloc_v(T)                  as(T *, mem_alloc(size_of(T)))
#define mem_alloc_n_at(ppx, n)          _mem_alloc_n_at(UNISYM, ppx, n)
#define mem_alloc_at(ppx)               mem_alloc_n_at(ppx, 1)

#define mem_zalloc_n_v(T, n)            as(T *, mem_zalloc_n(as_usize(n), size_of(T)))
#define mem_zalloc_v(T)                 as(T *, mem_zalloc(size_of(T)))
#define mem_zalloc_n_at(ppx, n)         _mem_zalloc_n_at(UNISYM, ppx, n)
#define mem_zalloc_at(ppx)              mem_zalloc_n_at(ppx, 1)

#define mem_free_at(ppx)                _mem_free_at(UNISYM, ppx)

#define mem_make_v(T, init_list...)     _mem_make_v(UNISYM, T, init_list)
#define mem_make_at(ppx, init_list...)  _mem_make_at(UNISYM, ppx, init_list)


#include "../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION
#include "operations.h"
#include <errno.h>

void *
__mem_zalloc_via_alloc(usize size)
{
  void *ptr = mem_alloc(size);
  if (likely(ptr != nullptr))
    mem_set(ptr, 0, size);
  return ptr;
}

void *
mem_alloc_n(usize count, usize size)
{
  usize bytes;
  if (unlikely(__builtin_mul_overflow(count, size, &bytes))) {
    errno = ENOMEM;
    return nullptr;
  }
  return mem_alloc(bytes);
}

void *
mem_zalloc_n(usize count, usize size)
{
  usize bytes;
  if (unlikely(__builtin_mul_overflow(count, size, &bytes))) {
    errno = ENOMEM;
    return nullptr;
  }
  return mem_zalloc(bytes);
}

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../__implementation/embedded_test.h"

declare_implementation_embedded_test(mem_alloc_raw)
{
  /* `mem_alloc` & `mem_free` */
  u8 *raw = mem_alloc(16);
  assert_ne(raw, nullptr);
  mem_set(raw, 0xAA, 16);
  expect_eq(raw[0],  0xAAu);
  expect_eq(raw[15], 0xAAu);
  mem_free(raw);

  /* `mem_zalloc` */
  u8 *zraw = mem_zalloc(16);
  assert_ne(zraw, nullptr);
  for (usize i = 0; i < 16; ++i)
    expect_eq(zraw[i], 0u);
  mem_free(zraw);

  /* `mem_alloc_n` & `mem_zalloc_n` */
  u32 *arr = mem_alloc_n(4, size_of(u32));
  assert_ne(arr, nullptr);
  for (usize i = 0; i < 4; ++i)
    arr[i] = as_u32(i + 1);
  expect_eq(arr[3], 4u);
  mem_free(arr);

  u32 *zarr = mem_zalloc_n(4, size_of(u32));
  assert_ne(zarr, nullptr);
  for (usize i = 0; i < 4; ++i)
    expect_eq(zarr[i], 0u);
  mem_free(zarr);

  /* multiplication overflow in `mem_alloc_n` fails with `ENOMEM` */
  errno = 0;
  void *ovf = mem_alloc_n((SIZE_MAX / 2) + 1, 4);
  expect_eq(ovf,   nullptr);
  expect_eq(errno, ENOMEM);
}

declare_implementation_embedded_test(mem_alloc_typed)
{
  typedef struct {
    i32 a;
    u64 b;
  } item_t;

  /* `mem_alloc_v` & `mem_zalloc_v` */
  item_t *single = mem_alloc_v(item_t);
  assert_ne(single, nullptr);
  single->a = 123;
  single->b = 456ull;
  expect_eq(single->a, 123);
  expect_eq(single->b, 456ull);
  mem_free(single);

  item_t *zsingle = mem_zalloc_v(item_t);
  assert_ne(zsingle, nullptr);
  expect_eq(zsingle->a, 0);
  expect_eq(zsingle->b, 0ull);
  mem_free(zsingle);

  /* `mem_alloc_n_v` & `mem_zalloc_n_v` */
  item_t *items = mem_alloc_n_v(item_t, 3);
  assert_ne(items, nullptr);
  for (usize i = 0; i < 3; ++i) {
    items[i].a = as_i32(i);
    items[i].b = as_u64(i * 10);
  }
  expect_eq(items[2].a, 2);
  expect_eq(items[2].b, 20ull);
  mem_free(items);

  item_t *zitems = mem_zalloc_n_v(item_t, 3);
  assert_ne(zitems, nullptr);
  for (usize i = 0; i < 3; ++i) {
    expect_eq(zitems[i].a, 0);
    expect_eq(zitems[i].b, 0ull);
  }
  mem_free(zitems);
}

declare_implementation_embedded_test(mem_alloc_at)
{
  typedef struct {
    i32 a;
    u64 b;
  } item_t;

  /* `mem_alloc_at`, `mem_zalloc_at` & `mem_free_at` */
  item_t *p = nullptr;
  mem_alloc_at(&p);
  assert_ne(p, nullptr);
  p->a = 10;
  p->b = 20ull;
  expect_eq(p->a, 10);
  expect_eq(p->b, 20ull);
  mem_free_at(&p);
  expect_eq(p, nullptr);

  /* `mem_free_at` on already-null pointer is a safe no-op */
  mem_free_at(&p);
  expect_eq(p, nullptr);

  mem_zalloc_at(&p);
  assert_ne(p, nullptr);
  expect_eq(p->a, 0);
  expect_eq(p->b, 0ull);
  mem_free_at(&p);
  expect_eq(p, nullptr);

  /* `mem_alloc_n_at` & `mem_zalloc_n_at` */
  u64 *nums = nullptr;
  mem_alloc_n_at(&nums, 4);
  assert_ne(nums, nullptr);
  for (usize i = 0; i < 4; ++i)
    nums[i] = as_u64(i + 1);
  expect_eq(nums[3], 4ull);
  mem_free_at(&nums);
  expect_eq(nums, nullptr);

  mem_zalloc_n_at(&nums, 4);
  assert_ne(nums, nullptr);
  for (usize i = 0; i < 4; ++i)
    expect_eq(nums[i], 0ull);
  mem_free_at(&nums);
  expect_eq(nums, nullptr);
}

declare_implementation_embedded_test(mem_make)
{
  typedef struct {
    i32 a;
    u64 b;
  } item_t;

  /* `mem_make_v` */
  item_t *made = mem_make_v(item_t, .a = -42, .b = 0xdeadbeefull);
  assert_ne(made, nullptr);
  expect_eq(made->a, -42);
  expect_eq(made->b, 0xdeadbeefull);
  mem_free_at(&made);
  expect_eq(made, nullptr);

  /* `mem_make_at` */
  mem_make_at(&made, .a = 7, .b = 99ull);
  assert_ne(made, nullptr);
  expect_eq(made->a, 7);
  expect_eq(made->b, 99ull);
  mem_free_at(&made);
  expect_eq(made, nullptr);
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // USE_VI_LIB_IMPLEMENTATION
#endif // __VI_MEMORY__ALLOCATOR_H
