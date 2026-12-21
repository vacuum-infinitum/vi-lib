// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_MD5_H
#define __VI_MD5_H

#include "md-base.h"

/* MD5 - https://en.wikipedia.org/wiki/MD5
         https://www.rfc-editor.org/rfc/rfc1321.txt */

static inline void
md5_transform(u32       state[static MD_STATE_WORDS],
              u32 const block[static MD_BLOCK_WORDS])
{
  u32 const S11 = 7, S12 = 12, S13 = 17, S14 = 22,
            S21 = 5, S22 =  9, S23 = 14, S24 = 20,
            S31 = 4, S32 = 11, S33 = 16, S34 = 23,
            S41 = 6, S42 = 10, S43 = 15, S44 = 21;

  u32 a = state[0], b = state[1], c = state[2], d = state[3];

#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | (~(z) & (y)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))
#define STEP(op, a, b, c, d, mi, ki, s)       \
  ((a) += op(b, c, d) + (mi) + UINT32_C(ki),  \
   (a)  = ((a) << (s)) | ((a) >> (32 - (s))), \
   (a) += (b))

  STEP(F, a, b, c, d, block[ 0], 0xd76aa478, S11);
  STEP(F, d, a, b, c, block[ 1], 0xe8c7b756, S12);
  STEP(F, c, d, a, b, block[ 2], 0x242070db, S13);
  STEP(F, b, c, d, a, block[ 3], 0xc1bdceee, S14);
  STEP(F, a, b, c, d, block[ 4], 0xf57c0faf, S11);
  STEP(F, d, a, b, c, block[ 5], 0x4787c62a, S12);
  STEP(F, c, d, a, b, block[ 6], 0xa8304613, S13);
  STEP(F, b, c, d, a, block[ 7], 0xfd469501, S14);
  STEP(F, a, b, c, d, block[ 8], 0x698098d8, S11);
  STEP(F, d, a, b, c, block[ 9], 0x8b44f7af, S12);
  STEP(F, c, d, a, b, block[10], 0xffff5bb1, S13);
  STEP(F, b, c, d, a, block[11], 0x895cd7be, S14);
  STEP(F, a, b, c, d, block[12], 0x6b901122, S11);
  STEP(F, d, a, b, c, block[13], 0xfd987193, S12);
  STEP(F, c, d, a, b, block[14], 0xa679438e, S13);
  STEP(F, b, c, d, a, block[15], 0x49b40821, S14);

  STEP(G, a, b, c, d, block[ 1], 0xf61e2562, S21);
  STEP(G, d, a, b, c, block[ 6], 0xc040b340, S22);
  STEP(G, c, d, a, b, block[11], 0x265e5a51, S23);
  STEP(G, b, c, d, a, block[ 0], 0xe9b6c7aa, S24);
  STEP(G, a, b, c, d, block[ 5], 0xd62f105d, S21);
  STEP(G, d, a, b, c, block[10], 0x02441453, S22);
  STEP(G, c, d, a, b, block[15], 0xd8a1e681, S23);
  STEP(G, b, c, d, a, block[ 4], 0xe7d3fbc8, S24);
  STEP(G, a, b, c, d, block[ 9], 0x21e1cde6, S21);
  STEP(G, d, a, b, c, block[14], 0xc33707d6, S22);
  STEP(G, c, d, a, b, block[ 3], 0xf4d50d87, S23);
  STEP(G, b, c, d, a, block[ 8], 0x455a14ed, S24);
  STEP(G, a, b, c, d, block[13], 0xa9e3e905, S21);
  STEP(G, d, a, b, c, block[ 2], 0xfcefa3f8, S22);
  STEP(G, c, d, a, b, block[ 7], 0x676f02d9, S23);
  STEP(G, b, c, d, a, block[12], 0x8d2a4c8a, S24);

  STEP(H, a, b, c, d, block[ 5], 0xfffa3942, S31);
  STEP(H, d, a, b, c, block[ 8], 0x8771f681, S32);
  STEP(H, c, d, a, b, block[11], 0x6d9d6122, S33);
  STEP(H, b, c, d, a, block[14], 0xfde5380c, S34);
  STEP(H, a, b, c, d, block[ 1], 0xa4beea44, S31);
  STEP(H, d, a, b, c, block[ 4], 0x4bdecfa9, S32);
  STEP(H, c, d, a, b, block[ 7], 0xf6bb4b60, S33);
  STEP(H, b, c, d, a, block[10], 0xbebfbc70, S34);
  STEP(H, a, b, c, d, block[13], 0x289b7ec6, S31);
  STEP(H, d, a, b, c, block[ 0], 0xeaa127fa, S32);
  STEP(H, c, d, a, b, block[ 3], 0xd4ef3085, S33);
  STEP(H, b, c, d, a, block[ 6], 0x04881d05, S34);
  STEP(H, a, b, c, d, block[ 9], 0xd9d4d039, S31);
  STEP(H, d, a, b, c, block[12], 0xe6db99e5, S32);
  STEP(H, c, d, a, b, block[15], 0x1fa27cf8, S33);
  STEP(H, b, c, d, a, block[ 2], 0xc4ac5665, S34);

  STEP(I, a, b, c, d, block[ 0], 0xf4292244, S41);
  STEP(I, d, a, b, c, block[ 7], 0x432aff97, S42);
  STEP(I, c, d, a, b, block[14], 0xab9423a7, S43);
  STEP(I, b, c, d, a, block[ 5], 0xfc93a039, S44);
  STEP(I, a, b, c, d, block[12], 0x655b59c3, S41);
  STEP(I, d, a, b, c, block[ 3], 0x8f0ccc92, S42);
  STEP(I, c, d, a, b, block[10], 0xffeff47d, S43);
  STEP(I, b, c, d, a, block[ 1], 0x85845dd1, S44);
  STEP(I, a, b, c, d, block[ 8], 0x6fa87e4f, S41);
  STEP(I, d, a, b, c, block[15], 0xfe2ce6e0, S42);
  STEP(I, c, d, a, b, block[ 6], 0xa3014314, S43);
  STEP(I, b, c, d, a, block[13], 0x4e0811a1, S44);
  STEP(I, a, b, c, d, block[ 4], 0xf7537e82, S41);
  STEP(I, d, a, b, c, block[11], 0xbd3af235, S42);
  STEP(I, c, d, a, b, block[ 2], 0x2ad7d2bb, S43);
  STEP(I, b, c, d, a, block[ 9], 0xeb86d391, S44);

#undef STEP
#undef I
#undef H
#undef G
#undef F

  state[0] += a;
  state[1] += b;
  state[2] += c;
  state[3] += d;
}

static always_inline void
md5_hash(u8 digest[static MD_DIGEST_SIZE],
         void const *data, usize size)
{
  md_hash(md5_transform, digest, data, size);
}

#if USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS

declare_implementation_embedded_test(md5_hash)
{
  md_digest_test md5_test_data[] = {
    make_md_digest_test(
      "",
      0xd4, 0x1d, 0x8c, 0xd9, 0x8f, 0x00, 0xb2, 0x04,
      0xe9, 0x80, 0x09, 0x98, 0xec, 0xf8, 0x42, 0x7e),
    make_md_digest_test(
      "a",
      0x0c, 0xc1, 0x75, 0xb9, 0xc0, 0xf1, 0xb6, 0xa8,
      0x31, 0xc3, 0x99, 0xe2, 0x69, 0x77, 0x26, 0x61),
    make_md_digest_test(
      "abc",
      0x90, 0x01, 0x50, 0x98, 0x3c, 0xd2, 0x4f, 0xb0,
      0xd6, 0x96, 0x3f, 0x7d, 0x28, 0xe1, 0x7f, 0x72),
    make_md_digest_test(
      "message digest",
      0xf9, 0x6b, 0x69, 0x7d, 0x7c, 0xb7, 0x93, 0x8d,
      0x52, 0x5a, 0x2f, 0x31, 0xaa, 0xf1, 0x61, 0xd0),
    make_md_digest_test(
      "abcdefghijklmnopqrstuvwxyz",
      0xc3, 0xfc, 0xd3, 0xd7, 0x61, 0x92, 0xe4, 0x00,
      0x7d, 0xfb, 0x49, 0x6c, 0xca, 0x67, 0xe1, 0x3b),
    make_md_digest_test(
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789",
      0xd1, 0x74, 0xab, 0x98, 0xd2, 0x77, 0xd9, 0xf5,
      0xa5, 0x61, 0x1c, 0x2c, 0x9f, 0x41, 0x9d, 0x9f),
    make_md_digest_test(
      "12345678901234567890123456789012345678901234567890123456789012345678901234567890",
      0x57, 0xed, 0xf4, 0xa2, 0x2b, 0xe3, 0xc9, 0x55,
      0xac, 0x49, 0xda, 0x2e, 0x21, 0x07, 0xb6, 0x7a),
    make_md_digest_test(
      "The quick brown fox jumps over the lazy dog",
      0x9e, 0x10, 0x7d, 0x9d, 0x37, 0x2b, 0xb6, 0x82,
      0x6b, 0xd8, 0x1d, 0x35, 0x42, 0xa4, 0x19, 0xd6),
  };
  __test_md_hash(md5_transform, md5_test_data, count_of(md5_test_data));
}

#endif // USE_VI_LIB_IMPLEMENTATION_EMBEDDED_TESTS
#endif // __VI_MD5_H
