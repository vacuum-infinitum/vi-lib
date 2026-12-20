// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MD4_H
#define __VI_MD4_H

#include "md-base.h"

/* MD4 - https://en.wikipedia.org/wiki/MD4
         https://www.rfc-editor.org/rfc/rfc1320.txt */

static inline void
md4_transform(u32       state[static MD_STATE_WORDS],
              u32 const block[static MD_BLOCK_WORDS])
{
  u32 const S11 = 3, S12 = 7, S13 = 11, S14 = 19,
            S21 = 3, S22 = 5, S23 =  9, S24 = 13,
            S31 = 3, S32 = 9, S33 = 11, S34 = 15;

  u32 a = state[0], b = state[1], c = state[2], d = state[3];

#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define STEP(op, a, b, c, d, mi, ki, s)       \
  ((a) += op(b, c, d) + (mi) + UINT32_C(ki),  \
   (a)  = ((a) << (s)) | ((a) >> (32 - (s))))

  STEP(F, a, b, c, d, block[ 0], 0x00000000, S11);
  STEP(F, d, a, b, c, block[ 1], 0x00000000, S12);
  STEP(F, c, d, a, b, block[ 2], 0x00000000, S13);
  STEP(F, b, c, d, a, block[ 3], 0x00000000, S14);
  STEP(F, a, b, c, d, block[ 4], 0x00000000, S11);
  STEP(F, d, a, b, c, block[ 5], 0x00000000, S12);
  STEP(F, c, d, a, b, block[ 6], 0x00000000, S13);
  STEP(F, b, c, d, a, block[ 7], 0x00000000, S14);
  STEP(F, a, b, c, d, block[ 8], 0x00000000, S11);
  STEP(F, d, a, b, c, block[ 9], 0x00000000, S12);
  STEP(F, c, d, a, b, block[10], 0x00000000, S13);
  STEP(F, b, c, d, a, block[11], 0x00000000, S14);
  STEP(F, a, b, c, d, block[12], 0x00000000, S11);
  STEP(F, d, a, b, c, block[13], 0x00000000, S12);
  STEP(F, c, d, a, b, block[14], 0x00000000, S13);
  STEP(F, b, c, d, a, block[15], 0x00000000, S14);

  STEP(G, a, b, c, d, block[ 0], 0x5a827999, S21);
  STEP(G, d, a, b, c, block[ 4], 0x5a827999, S22);
  STEP(G, c, d, a, b, block[ 8], 0x5a827999, S23);
  STEP(G, b, c, d, a, block[12], 0x5a827999, S24);
  STEP(G, a, b, c, d, block[ 1], 0x5a827999, S21);
  STEP(G, d, a, b, c, block[ 5], 0x5a827999, S22);
  STEP(G, c, d, a, b, block[ 9], 0x5a827999, S23);
  STEP(G, b, c, d, a, block[13], 0x5a827999, S24);
  STEP(G, a, b, c, d, block[ 2], 0x5a827999, S21);
  STEP(G, d, a, b, c, block[ 6], 0x5a827999, S22);
  STEP(G, c, d, a, b, block[10], 0x5a827999, S23);
  STEP(G, b, c, d, a, block[14], 0x5a827999, S24);
  STEP(G, a, b, c, d, block[ 3], 0x5a827999, S21);
  STEP(G, d, a, b, c, block[ 7], 0x5a827999, S22);
  STEP(G, c, d, a, b, block[11], 0x5a827999, S23);
  STEP(G, b, c, d, a, block[15], 0x5a827999, S24);

  STEP(H, a, b, c, d, block[ 0], 0x6ed9eba1, S31);
  STEP(H, d, a, b, c, block[ 8], 0x6ed9eba1, S32);
  STEP(H, c, d, a, b, block[ 4], 0x6ed9eba1, S33);
  STEP(H, b, c, d, a, block[12], 0x6ed9eba1, S34);
  STEP(H, a, b, c, d, block[ 2], 0x6ed9eba1, S31);
  STEP(H, d, a, b, c, block[10], 0x6ed9eba1, S32);
  STEP(H, c, d, a, b, block[ 6], 0x6ed9eba1, S33);
  STEP(H, b, c, d, a, block[14], 0x6ed9eba1, S34);
  STEP(H, a, b, c, d, block[ 1], 0x6ed9eba1, S31);
  STEP(H, d, a, b, c, block[ 9], 0x6ed9eba1, S32);
  STEP(H, c, d, a, b, block[ 5], 0x6ed9eba1, S33);
  STEP(H, b, c, d, a, block[13], 0x6ed9eba1, S34);
  STEP(H, a, b, c, d, block[ 3], 0x6ed9eba1, S31);
  STEP(H, d, a, b, c, block[11], 0x6ed9eba1, S32);
  STEP(H, c, d, a, b, block[ 7], 0x6ed9eba1, S33);
  STEP(H, b, c, d, a, block[15], 0x6ed9eba1, S34);

#undef STEP
#undef H
#undef G
#undef F

  state[0] += a;
  state[1] += b;
  state[2] += c;
  state[3] += d;
}

static __always_inline void
md4_hash(u8 digest[static MD_DIGEST_SIZE],
         void const *data, size_t size)
{
  md_hash(md4_transform, digest, data, size);
}


#if USE_VI_LIB_IMPLEMENTATION_TESTS

static void
__test_md4_hash()
{
  md_digest_test md4_test_data[] = {
    make_md_digest_test(
      "",
      0x31, 0xd6, 0xcf, 0xe0, 0xd1, 0x6a, 0xe9, 0x31,
      0xb7, 0x3c, 0x59, 0xd7, 0xe0, 0xc0, 0x89, 0xc0),
    make_md_digest_test(
      "a",
      0xbd, 0xe5, 0x2c, 0xb3, 0x1d, 0xe3, 0x3e, 0x46,
      0x24, 0x5e, 0x05, 0xfb, 0xdb, 0xd6, 0xfb, 0x24),
    make_md_digest_test(
      "abc",
      0xa4, 0x48, 0x01, 0x7a, 0xaf, 0x21, 0xd8, 0x52,
      0x5f, 0xc1, 0x0a, 0xe8, 0x7a, 0xa6, 0x72, 0x9d),
    make_md_digest_test(
      "message digest",
      0xd9, 0x13, 0x0a, 0x81, 0x64, 0x54, 0x9f, 0xe8,
      0x18, 0x87, 0x48, 0x06, 0xe1, 0xc7, 0x01, 0x4b),
    make_md_digest_test(
      "abcdefghijklmnopqrstuvwxyz",
      0xd7, 0x9e, 0x1c, 0x30, 0x8a, 0xa5, 0xbb, 0xcd,
      0xee, 0xa8, 0xed, 0x63, 0xdf, 0x41, 0x2d, 0xa9),
    make_md_digest_test(
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789",
      0x04, 0x3f, 0x85, 0x82, 0xf2, 0x41, 0xdb, 0x35,
      0x1c, 0xe6, 0x27, 0xe1, 0x53, 0xe7, 0xf0, 0xe4),
    make_md_digest_test(
      "12345678901234567890123456789012345678901234567890123456789012345678901234567890",
      0xe3, 0x3b, 0x4d, 0xdc, 0x9c, 0x38, 0xf2, 0x19,
      0x9c, 0x3e, 0x7b, 0x16, 0x4f, 0xcc, 0x05, 0x36),
    make_md_digest_test(
      "The quick brown fox jumps over the lazy dog",
      0x1b, 0xee, 0x69, 0xa4, 0x6b, 0xa8, 0x11, 0x18,
      0x5c, 0x19, 0x47, 0x62, 0xab, 0xae, 0xae, 0x90),
  };
  __test_md_hash(md4_transform, md4_test_data, count_of(md4_test_data));
}
implementation_test(__test_md4_hash);

#endif // USE_VI_LIB_IMPLEMENTATION_TESTS
#endif // __VI_MD4_H
