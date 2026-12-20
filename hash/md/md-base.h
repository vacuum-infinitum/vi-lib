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
md_ctx_push(md_ctx *ctx, u8 const *data, usize size)
{
  u32 const used = ctx->count & 0x3f;
  u32 const free = size_of(ctx->block) - used;

  ctx->count += size;

  if (free > size) {
    memcpy(&as_bytes(ctx->block)[size_of(ctx->block) - free],
           data, size);
    return;
  }

  memcpy(&as_bytes(ctx->block)[size_of(ctx->block) - free],
         data, free);
  ctx->transform(ctx->state, ctx->block);

  data += free;
  size -= free;
  while (size >= size_of(ctx->block)) {
    memcpy(ctx->block, data, size_of(ctx->block));
    ctx->transform(ctx->state, ctx->block);
    data += size_of(ctx->block);
    size -= size_of(ctx->block);
  }

  memcpy(ctx->block, data, size);
}

static inline void
md_ctx_fini(md_ctx *ctx, u8 digest[static MD_DIGEST_SIZE])
{
  u32 const  used = ctx->count & 0x3f;
  u32        free = size_of(ctx->block) - (used + 1);
  u8        *padd = &as_bytes(ctx->block)[used];

  *padd++ = 0x80;
  if (free < size_of(ctx->count)) {
    memset(padd, 0x00, free);
    ctx->transform(ctx->state, ctx->block);
    padd = as_bytes(ctx->block);
    free = size_of(ctx->block);
  }
  memset(padd, 0x00, free - size_of(ctx->count));

  ctx->block[14] = as_u32(ctx->count <<  3);
  ctx->block[15] = as_u32(ctx->count >> 29);
  ctx->transform(ctx->state, ctx->block);

  memcpy(digest, ctx->state, size_of(ctx->state));
  memzero(ctx);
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

#include "../../__implementation_config.h"
#if USE_VI_LIB_IMPLEMENTATION_TESTS
#include "../../tests/implementation_test.h"

typedef struct {
  char const *data;
  usize       size;
  u8          digest[MD_DIGEST_SIZE];
} md_digest_test;

#define make_md_digest_test(_data, _digest...) \
  { (_data), (size_of(_data) - 1), { _digest } }

static void
__test_md_hash(md_transform_fn transform, md_digest_test *tests, usize count)
{
  md_digest_test *test;
  u8              digest[MD_DIGEST_SIZE];
  usize           i;

  for (i = 0; i < count; ++i) {
    test = &tests[i];
    md_hash(transform, digest, test->data, test->size);
    assert(mem_eq(digest, test->digest) == true);
  }
}

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_MD_BASE_H
