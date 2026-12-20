// Copyright (c) 2026 vacuum-infinitum
// SPDX-License-Identifier: MIT

#ifndef __VI_COMPILER__SIZE_OF_H
#define __VI_COMPILER__SIZE_OF_H

#define size_of(x)          sizeof(x)
#define size_of_at(x)       size_of(0[x])

#define bitsize_of(x)       (size_of(x) * __CHAR_BIT__)
#define bitsize_of_at(x)    bitsize_of(0[x])

#endif // __VI_COMPILER__SIZE_OF_H
