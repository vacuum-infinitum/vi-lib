#ifndef __VI_COMPILER__PREPROCESSOR_H
#define __VI_COMPILER__PREPROCESSOR_H

#define __STRFY(x)      #x
#define STRFY(x)        __STRFY(x)

#define __PASTE(a, b)   a##b
#define PASTE(a, b)     __PASTE(a, b)

#define __UNIQUE(name)  PASTE(name, __COUNTER__)
#define UNIQUE(name)    __UNIQUE(PASTE(PASTE(unique_, name), _))

#define UNISYM          UNIQUE(symbol)

#endif // __VI_COMPILER__PREPROCESSOR_H
