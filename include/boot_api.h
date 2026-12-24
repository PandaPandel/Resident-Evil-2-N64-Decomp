#ifndef BOOT_API_H
#define BOOT_API_H

#include "common.h"
#include "libc/stddef.h"
#include "PR/os.h" /* libultra's own headers */
#include "PR/os_internal_reg.h" /* __osDisableInt, __osRestoreInt */
#include "PR/sptask.h"

/* What the rest of the game calls in boot: each declared once, here (boot.h includes it). */

/* One overlay: its place in the cartridge, its size there (0: it has none; the same as in RAM: it is not packed), and
   where it goes in RAM, start to end. */
typedef struct OverlayRecord {
    /* 0x0 */ u32 rom;
    /* 0x4 */ u32 size;
    /* 0x8 */ u32 start;
    /* 0xC */ u32 end;
} OverlayRecord; /* size = 0x10 */

extern OverlayRecord gOverlayTable[];
OverlayRecord *get_overlay_table_entry(s32 overlay_id);
void zcfree(s32 opaque, s32 ptr);
void Cd_system_control(void);
void asset_load_directory(void);
void Xa_play(u32 mode, u32 no);
s32 asset_get_decoded_size(s32 file_id); /* opens a file: takes its index */
void Cd_init(void); /* stops the voice line (Init_system) */
/* loads a file; Mess, the caller's label ("ITP", "DIE EDH"), is not used */
s32 Cd_read(u32 File_no, void *Address, u32 Mode, const char *Mess);
s32 asset_load_pair_list(s32 id, s32 dest); /* loads file id at dest; returns the next free address */
void *memcpy(void *s1, const void *s2, size_t n);

extern volatile s32 gBootHeapStart; /* volatile: the bytes of game_restart need it so */
extern u8 gVoiceVolume;
s32 __osPiRawStartDma(s32 direction, u32 devAddr, void *dramAddr, u32 size);
void Cd_set_stereo(u32 mode); /* empty */
void voice_stop(void);

s32 asset_get_rom_addr(s32 file_id);
s32 asset_load_file_wrapper(s32 file_id, void *dst, s32 Mode, const char *tag);
u32 asset_load_bitpacked(u16 file_id, u32 dst);
u32 asset_load_composite(u16 file_id, u32 dst);
extern s32 gGameBssStart[]; /* the linker's: where the main program's .bss begins */
extern s32 gGameBssEnd[]; /* and where it ends */
void boot_idle_loop(void); /* entry.s: it never returns */

#endif
