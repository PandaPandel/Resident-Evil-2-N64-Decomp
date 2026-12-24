#ifndef INFLATER_H
#define INFLATER_H

#include "common.h"
#include "zlib_game/zlib.h"

/* The game's inflater: zlib 1.0.4's z_stream with an input buffer of its own (0x8000 bytes, from boot's
   allocator) and the place in the caller's destination where the next output goes. A class: the ROM has its two
   constructors, its destructor and the destructor's calls where a local one ends. The names are ours. */
extern "C++" { /* canon.py wraps a C++ file in extern "C"; a class is outside it */

class Inflater {
public:
    /* 0x00 */ z_stream z;
    /* 0x38 */ s32 stop; /* nonzero: stop (checked before each step) */
    /* 0x3C */ s32 src_size; /* the input size (inflate_all's src_size) */
    /* 0x40 */ s32 result; /* zlib's last result */
    /* 0x44 */ s32 src; /* where the next input is, in the ROM (0x30000000 bits) or in memory */
    /* 0x48 */ s32 src_left; /* the input that is still to be read */
    /* 0x4C */ u8 *in_buf; /* the input buffer: the compressed bytes, 0x8000 at a time */
    /* 0x50 */ u8 *dst; /* where the next output goes: advanced by what was written */

    Inflater(); /* its memory comes from gBootHeapStart */
    Inflater(s32 heap); /* its memory comes from heap */
    ~Inflater();

    /* inflates src_size bytes from src into dst; returns how many it wrote */
    s32 inflate_all(s32 src, void *dst, s32 src_size);

private:
    s32 fill_input(); /* refills the input; returns how many bytes it holds */
    s32 drain_output(); /* how many bytes zlib wrote since the last call */
};

} /* extern "C++" */

#endif
