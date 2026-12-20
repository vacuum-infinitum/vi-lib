#ifndef __VI_COMPILER__SIZE_OF_H
#define __VI_COMPILER__SIZE_OF_H

#include <limits.h> /* CHAR_BIT */

#define size_of(x)          sizeof(x)
#define size_of_at(x)       size_of(0[x])

#define bitsize_of(x)       (size_of(x) * CHAR_BIT)
#define bitsize_of_at(x)    bitsize_of(0[x])

#endif // __VI_COMPILER__SIZE_OF_H
