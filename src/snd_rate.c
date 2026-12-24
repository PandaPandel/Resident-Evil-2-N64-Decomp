#include "common.h"
#include "musyx.h"

/* s32 snd_cache_create_dirty(s32 from, s32 to): gives the data cache a dirty line for every 16 bytes from `from` up to
   `to` without reading them from RAM (cache op Create Dirty Exclusive: the caller fills them all), and returns where it
   stopped. The game has it here, in the data. No C compiles to a cache instruction. */
__asm__(
    ".section .data\n"
    "    .set push\n"
    "    .set noreorder\n"
    "    .set noat\n"
    "    .globl snd_cache_create_dirty\n"
    "snd_cache_create_dirty:\n"
    "    or      $2, $0, $4\n"
    "1:\n"
    "    addiu   $2, $2, 0x10\n"
    "    sltu    $1, $2, $5\n"
    "    bne     $1, $0, 1b\n"
    "     cache  0x0D, -0x10($2)\n"
    "    jr      $31\n"
    "     nop\n"
    "    .set pop\n"
    ".section .text"
);

/* right before the release string; no code reads it */
u32 gSndReleaseMarker[2] = { 0x47112010, 0x20011234 };

/* "Nintendo Release 06/21/99", each word XORed with 0xC7A7780B */
u32 gSndReleaseString[9] = {
    0x89CE167F, 0xA2C91C64, 0xE7F51D67, 0xA2C60B6E, 0xE7974E24, 0xF5965732, 0xFEA7780B, 0xC7A7780B, 0xC7A7780B,
};

/* frq * 4096 / gSndSynthRate, in float (the u32 conversions both ways) */
u32 hwFrq2Pitch(u32 frq) {
    return (f32)frq * 4096.0f / gSndSynthRate;
}

u32 *snd_get_release_string(void) {
    return gSndReleaseString;
}
