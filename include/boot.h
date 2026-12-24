#ifndef BOOT_H
#define BOOT_H

#include "common.h"
#include "game.h"
#include "boot_api.h"

/* The game's own trap: `break 0` where a check fails (a one-instruction assert; gcc 2.8 has no __builtin_trap). */
#define BOOT_TRAP() __asm__ volatile("break 0")

/* A file table entry: the file's offset from the table's ROM base and its size in bytes. */
typedef struct BootPair {
    /* 0x0 */ s32 offset;
    /* 0x4 */ s32 size;
} BootPair;

/* One block of boot's allocator (boot_heap_alloc / boot_heap_free). */
typedef struct BootBlock {
    /* 0x0 */ s32 ptr;
    /* 0x4 */ u32 size;
    /* 0x8 */ s32 used;
} BootBlock;

/* data */
extern s32 rspbootTextStart;
extern BootPair *gAssetEntries;
extern s32 gVoiceGsmHandle;
extern s32 gVoiceState;
extern void (*gVoiceStateHandlers[])(void);
extern u16 *gBitstreamSrc;
extern u32 gBitstreamBits;
extern s32 gBitstreamBitCount;
extern s32 gAssetRomBase;
extern u32 gAssetScratchTop;

/* boot functions */
void boot_set_watchpoint(s32);
void boot_main(void);
void boot_load_main_overlay(void);
void boot_heap_init(s32 start);
s32 boot_heap_alloc(s32 size);
void boot_heap_free(s32 ptr);
void Xa_control(void);
void Xa_control_stop(void);
void Xa_control_init(void);
void Xa_control_play(void);
void Xa_control_end(void);
/* reads neither of the last two */
s32 asset_read_raw(s32 file_id, void *dst, s32 offset, s32 len, s32 unused, const char *error);
s32 rle_decode_u8(u8 *dst, s8 *src);
s32 rle_decode_u16(u16 *dst, s16 *src);
s32 rle_decode_u32(s32 *dst, s32 *src);
s32 asset_load_to_scratch_top(u16 file_id);
u32 asset_decode_composite(u16 file_id, s32 *dst); /* a composite file: its chunks loaded into dst */
void bitstream_open(u16 *src);
u32 asset_decode_bitpacked(u16 file_id, u32 dst);
#undef osInitialize /* a macro in the later SDK's os_host.h; the game's SDK has the function */
void osInitialize(void);

/* the main program's, which the boot code calls */
s32 snd_gsm_is_playing(s32 handle);

extern s32 gBootHeapBase; /* the heap's start: boot's .bss begins with it (entry.s) */

#endif
