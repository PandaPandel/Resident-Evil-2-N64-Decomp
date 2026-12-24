/* size_t, for memcpy and the libraries (zlib, libjpeg). SN64's release has no headers. */
#ifndef _STDDEF_H
#define _STDDEF_H
typedef unsigned int size_t;
typedef int ptrdiff_t;
#ifndef NULL
#define NULL 0
#endif
#define offsetof(t, m) ((size_t)&((t *)0)->m)
#endif
