/* See stddef.h: declarations zlib's zutil.h includes (zmemcpy is memcpy, boot's 0x8000DE9C). */
#ifndef _STRING_H
#define _STRING_H
#include <stddef.h>
void *memcpy(void *s1, const void *s2, size_t n);
void *memset(void *dst, int byte, size_t len);
int memcmp(const void *, const void *, size_t);
size_t strlen(const char *s);
char *strcpy(char *dst, const char *src);
#endif
