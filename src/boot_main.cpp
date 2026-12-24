#include "common.h"
#include "PR/rcp.h"
#include "boot_api.h"
#include "inflater.h"
#include "main.h"
#include "room.h"
#include "sched.h"
#include "boot.h"

/* The build stamp: September 20 1999, 23:10. Game_loop prints it when the debug information is on. */
char *gBuildStamp = "RE.092099.2310";

/* The game's main, which entry.s's entry point calls. */
void boot_main(void) {
    s32 *p = &gBootHeapBase;
    s32 n = &rspbootTextStart - &gBootHeapBase;

    while (n--) {
        *p++ = 0;
    }
    boot_set_watchpoint(0);
    osInitialize();
    if (osTvType == 0) {
        while (1) {
        }
    }
    boot_load_main_overlay();
}

/* boot's last step: DMAs the main overlay (overlay table entry 1: ROM address, size, load
   address) from ROM to just past its bss, inflates it into place, clears its bss
   (gGameBssStart..gGameBssEnd) and enters it (game_thread_start). The alignment is a helper on
   one variable (ALIGN8 instead: 15 instructions differ; set in one step: 4). */

static inline s32 boot_align8(s32 x) {
    return (x + 7) & ~7;
}

void boot_load_main_overlay(void) {
    s32 buf;
    OverlayRecord *entry;
    s32 size;
    s32 *p;
    s32 n;

    entry = get_overlay_table_entry(1);
    buf = (s32) gGameBssEnd;
    buf = boot_align8(buf);
    gIsDoorSceneActive = 0;
    gSchedYieldRequested = 0;
    size = entry->size + (entry->size & 1);
    while (osPiGetStatus() & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY | PI_STATUS_ERROR)) {
    }
    __osPiRawStartDma(0, entry->rom & 0x0FFFFFFF, (void *)buf, size);
    while (osPiGetStatus() & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY | PI_STATUS_ERROR)) {
    }
    {
        Inflater inflater(boot_align8(buf + size));

        inflater.inflate_all(buf, (void *) entry->start, entry->size);
    }
    p = gGameBssStart;
    n = gGameBssEnd - gGameBssStart;
    while (n--) {
        *p++ = 0;
    }
    game_thread_start();
}
