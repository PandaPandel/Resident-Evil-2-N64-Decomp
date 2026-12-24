#include "common.h"
#include "boot_api.h"
#include "main.h"
#include "sched.h"
#include "stacks.h"
#include "devmenu.h"

extern u8 gStaticRamEnd[];

s32 gFrameBuffer0;
s32 gSecondFramebuffer;
u32 *gBgImageBuffer0;
u32 *gBgImageBuffer1;
s32 gTopMemEnd;
s32 gTopMemStart;
s32 gBgDepthImage;
s32 gDepthBuffer;
OSThread gGameThread;

void game_thread_main(void *arg) {
    s32 size;

    if (osMemSize > 0x400000) {
        gFrameBufWidth = 0x280;
        gFrameBufHeight = 0x1E0;
        gFrameBuffer0 = 0x8076A000;
        gBgDepthImage = 0x806D4000;
        gSecondFramebuffer = 0x8063E000;
        gTopMemEnd = 0x8063E000;
        gDepthBuffer = (s32) gStaticRamEnd;
        if ((s32) gStaticRamEnd & 0x3F) {
            gDepthBuffer = ((s32) gStaticRamEnd + 0x3F) & ~0x3F;
        }
        gBgImageBuffer0 = (u32 *) (gDepthBuffer + 0x96000);
        gBgImageBuffer1 = (u32 *) ((s32) gBgImageBuffer0 + 0x96000);
        gTopMemStart = (s32) gBgImageBuffer1 + 0x96000;
    } else {
        size = 0x25800;
        gFrameBufWidth = 0x140;
        gFrameBufHeight = 0xF0;
        gFrameBuffer0 = 0x803DA800;
        gBgDepthImage = 0x803B5000;
        gSecondFramebuffer = 0x8038F800;
        gTopMemEnd = 0x8038F800;
        gDepthBuffer = (s32) gStaticRamEnd;
        if ((s32) gStaticRamEnd & 0x3F) {
            gDepthBuffer = ((s32) gStaticRamEnd + 0x3F) & ~0x3F;
        }
        gBgImageBuffer1 = NULL;
        gBgImageBuffer0 = (u32 *) (gDepthBuffer + size);
        gTopMemStart = (s32) gBgImageBuffer0 + size;
    }
    topmem_reset();
    dma_start_thread();
    sched_init();
    boot_idle_loop();
}

s32 game_thread_take_idle_count(void) {
    OSThread *p = &gGameThread;
    s32 ret = p->context.a0;

    p->context.a0 = 0;
    return ret;
}

/* Starts the thread gGameThread running game_thread_main. */
void game_thread_start(void) {
    osCreateThread(&gGameThread, 7, game_thread_main, NULL, STACK_TOP(gGameThreadStack), 0);
    osStartThread(&gGameThread);
}
