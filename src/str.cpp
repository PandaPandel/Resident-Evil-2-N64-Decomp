#include "common.h"
#include "boot_api.h"
#include "main.h"

/* the C library's string functions, the game's own copies */

void memset(void *dst, s8 byte, s32 len) {
    s32 left;
    s8 *out;

    out = dst;
    left = len - 1;
    if (len != 0) {
        do {
            *out = byte;
            left -= 1;
            out += 1;
        } while (left != -1);
    }
}

u8 *strncpy(u8 *dst, u8 *src, u32 n) {
    u32 i;
    u8 *in;
    u8 *out;

    in = src;
    out = dst;
    i = 0;
    if (n != 0) {
        do {
            *out = *in;
            if (*in != 0) {
                in += 1;
            }
            i += 1;
            out += 1;
        } while (i < n);
    }
    return dst;
}

/* memcpy, returning where the copy ends */
u8 *mem_copy_end(u8 *dst, u8 *src, s32 len) {
    memcpy(dst, src, len);
    return dst + len;
}

/* a new copy of the string s; NULL for NULL */
u8 *strdup(u8 *s) {
    s32 n;
    s32 i;
    u8 *p;

    if (s == NULL) {
        return NULL;
    }
    n = str_len(s);
    p = new u8[n + 1];
    for (i = 0; i <= n; i++) {
        p[i] = s[i];
    }
    return p;
}

s32 strcmp(u8 *a, u8 *b) {
    s32 d = *a - *b;

    if (d == 0) {
        while (*a != 0 && *b != 0) {
            d = *a++ - *b++;
            if (d != 0) {
                break;
            }
        }
        if (d == 0) {
            if (*a != 0) {
                return *a;
            }
            if (*b != 0) {
                return -*b;
            }
            return 0;
        }
    }
    return d;
}

s32 str_len(u8 *str) {
    s32 n;

    if (str == NULL) {
        return 0;
    }
    n = 0;
    while (*str++ != 0) {
        n++;
    }
    return n;
}

char *strcpy(char *dst, const char *src) {
    u8 *start;
    u8 *out;
    u8 *in;
    u8 ch;

    out = (u8 *) dst;
    in = (u8 *) src;
    ch = *in;
    start = out;
    if (ch != 0) {
        do {
            in += 1;
            *out = ch;
            ch = *in;
            out += 1;
        } while (ch != 0);
    }
    *out = 0;
    return (char *) start;
}
