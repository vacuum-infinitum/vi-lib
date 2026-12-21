// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MD_BASE_H
#define __VI_MD_BASE_H

#include "../../compiler.h"
#include "../../memory.h"

#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__,
              "current MD4/MD5 implementation requires little-endian byte order");
#endif

#define MD_DIGEST_SIZE 16
#define MD_BLOCKS_SIZE 64
#define MD_STATE_WORDS 4
#define MD_BLOCK_WORDS 16

typedef void (* md_transform_fn)(u32       state[static MD_STATE_WORDS],
                                 u32 const block[static MD_BLOCK_WORDS]);

typedef struct {
  md_transform_fn transform;
  u32             state[MD_STATE_WORDS];
  u64             count;
  u32             block[MD_BLOCK_WORDS];
} md_ctx;
static_assert(size_of_member(md_ctx, state) == MD_DIGEST_SIZE, "");
static_assert(size_of_member(md_ctx, block) == MD_BLOCKS_SIZE, "");


static inline void
md_ctx_init(md_ctx *ctx, md_transform_fn transform)
{
  ctx->transform = transform;
  ctx->state[0]  = 0x67452301;
  ctx->state[1]  = 0xefcdab89;
  ctx->state[2]  = 0x98badcfe;
  ctx->state[3]  = 0x10325476;
  ctx->count     = 0;
}

static inline void
md_ctx_push(md_ctx *ctx, void const *data, usize const size)
{
  u8          *block;
  usize const  block_size = size_of(ctx->block);
  usize        block_used;
  usize        block_free;
  u8    const *bytes;
  usize        bytes_size;

  assert(ctx);
  assert(data || size == 0);

  if (unlikely(size == 0))
    return;

  block      = as_bytes(ctx->block);
  block_used = ctx->count & 0x3f;
  block_free = block_size - block_used;
  bytes      = data;
  bytes_size = size;

  ctx->count += bytes_size;
  if (block_free > bytes_size) {
    mem_copy(block + block_size - block_free, bytes, bytes_size);
    return;
  }

  mem_copy(block + block_size - block_free, bytes, block_free);
  ctx->transform(ctx->state, ctx->block);

  bytes      += block_free;
  bytes_size -= block_free;
  while (bytes_size >= block_size) {
    mem_copy(block, bytes, block_size);
    ctx->transform(ctx->state, ctx->block);

    bytes      += block_size;
    bytes_size -= block_size;
  }

  if (bytes_size > 0)
    mem_copy(block, bytes, bytes_size);
}

static inline void
md_ctx_fini(md_ctx *ctx, u8 digest[static MD_DIGEST_SIZE])
{
  usize const  state_size = size_of(ctx->state);
  usize const  count_size = size_of(ctx->count);
  u8          *block;
  usize const  block_size = size_of(ctx->block);
  usize        block_used;
  usize        block_free;
  u8          *pad;

  assert(ctx);
  assert(digest);

  block      = as_bytes(ctx->block);
  block_used = ctx->count & 0x3f;
  block_free = block_size - (block_used + 1);
  pad        = block + block_used;

  *pad++ = 0x80;
  if (block_free < count_size) {
    if (block_free > 0)
      mem_set(pad, 0x00, block_free);

    ctx->transform(ctx->state, ctx->block);
    pad        = block;
    block_free = block_size;
  }
  mem_set(pad, 0x00, block_free - count_size);

  ctx->block[14] = as_u32(ctx->count <<  3);
  ctx->block[15] = as_u32(ctx->count >> 29);
  ctx->transform(ctx->state, ctx->block);

  mem_copy(digest, ctx->state, state_size);
  mem_zero(ctx);
}


static inline void
md_hash(md_transform_fn transform, u8 digest[static MD_DIGEST_SIZE],
        void const *data, usize size)
{
  md_ctx ctx;
  md_ctx_init(&ctx, transform);
  md_ctx_push(&ctx, data, size);
  md_ctx_fini(&ctx, digest);
}

#include "../../__implementation/config.h"
#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#include "../../__implementation/embedded_test.h"

typedef struct {
  char const *data;
  usize       size;
  u8          digest[MD_DIGEST_SIZE];
} md_digest_test;

#define make_md_digest_test(_data, _digest...) \
  { (_data), (size_of(_data) - 1), { _digest } }

static void
__test_md_hex(u8 const digest[static MD_DIGEST_SIZE],
              char out[static MD_DIGEST_SIZE * 2 + 1])
{
  static char const hex[] __nonstring = "0123456789abcdef";

  for (usize i = 0; i < MD_DIGEST_SIZE; ++i) {
    out[i * 2 + 0] = hex[(digest[i] >> 4) & 0x0f];
    out[i * 2 + 1] = hex[(digest[i] >> 0) & 0x0f];
  }
  out[MD_DIGEST_SIZE * 2] = '\0';
}

static void
__test_md_verify(char const *mode, usize idx, md_digest_test const *test,
                 u8 const actual[static MD_DIGEST_SIZE])
{
  char got_hex[MD_DIGEST_SIZE * 2 + 1];
  char exp_hex[MD_DIGEST_SIZE * 2 + 1];

  if (likely(mem_compare(actual, test->digest, MD_DIGEST_SIZE) == 0))
    return;

  __test_md_hex(actual,       got_hex);
  __test_md_hex(test->digest, exp_hex);

  expect_fail("md_hash(vector)",
              "[%zu] (%s, len=%zu, \"%.*s%s\"): got %s, expected %s",
              idx, mode, test->size,
              as_i32(min(test->size, 24u)), test->data,
              (test->size > 24) ? "..." : "",
              got_hex, exp_hex);
}

static void
__test_md_hash(md_transform_fn transform, md_digest_test const *tests, usize count)
{
  u8     digest[MD_DIGEST_SIZE];
  md_ctx ctx;

  for (usize i = 0; i < count; ++i) {
    md_digest_test const *test = &tests[i];

    /* 1. single-shot `md_hash` */
    md_hash(transform, digest, test->data, test->size);
    __test_md_verify("single-shot", i, test, digest);

    /* 2. chunked streaming `md_ctx_push` */
    md_ctx_init(&ctx, transform);
    md_ctx_push(&ctx, nullptr, 0);

    u8    const *p    = as_const_bytes(test->data);
    usize        rem  = test->size;
    usize        step = 1;
    while (rem > 0) {
      usize chunk = min(rem, step);
      md_ctx_push(&ctx, p, chunk);
      p   += chunk;
      rem -= chunk;
      step = (step % 13) + 1;
    }

    md_ctx_fini(&ctx, digest);
    __test_md_verify("streaming", i, test, digest);
  }
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_MD_BASE_H
