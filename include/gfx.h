#ifndef GFX_H
#define GFX_H

#include "sched.h"
#include "draw.h"

/* The frame's display lists and their tasks (gfx.cpp, C++). Its uninitialised variables are declared here in the
   order the game has them: the compiler places each where it is first declared. */

extern s32 gRoomHeap; /* the room's files (0xAF800 bytes) */
extern u8 *gWorkHeap; /* a large work block: records at fixed offsets (+0x3B800 ...) */
extern u64 gRspDramStack[128]; /* the RSP's DRAM stack */
extern s32 gReapplyScreenMode;
extern u8 *gRdpOutputBufferEnd; /* gRdpOutputBuffer's end */
extern s32 gBgPictureAddr;
extern OSTask_t *gGfxTask1;
extern OSTask_t *gGfxTask2;
extern u8 gIsDrawingToFrameBuffer0; /* which frame buffer: gFrameBuffer0 when set */
extern u64 gGfxTask1Dl[300];
extern u64 gGfxTask2Dl[100];
extern u64 gGfxTask3Dl[200];
extern u64 gGfxTask4Dl[400];
extern s32 gSndHeap;
extern OSTask_t *gGfxTask4;
extern s32 gScreenMode; /* the screen mode in use */
extern s32 gGfxUnusedBss;
extern OSTask_t *gGfxTask3;
/* the ten words of the current ScreenMode, as ten globals (screen_store_mode saves them in gScreenModes[gScreenMode]) */
extern s32 gScreenModeWidth;
extern s32 gScreenModeHeight;
extern s32 gScreenModeBorderLeft;
extern s32 gScreenModeBorderRight;
extern s32 gScreenModeBorderTop;
extern s32 gScreenModeBorderBottom;
extern s32 gScreenModeHStart;
extern s32 gScreenModeHEnd;
extern s32 gScreenModeVStart;
extern s32 gScreenModeVEnd;
extern s32 gGfxPerfSampleMax;
/* the controllers' and rumble's requests at the start */
extern ContRequest gFixedPadContRequest;
extern PakInitRequest gFixedPadInitRequest;
extern RumblePulseRequest gFixedPadRumbleRequest;

/* 0x28-byte record of gScreenModes: vi_build_mode's first ten arguments (the last two
   are gIsViAntialiased and gIsViDeflickered in screen_apply_vi_mode). */
typedef struct ScreenMode {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 border_left;
    /* 0x0C */ s32 border_right;
    /* 0x10 */ s32 border_top;
    /* 0x14 */ s32 border_bottom;
    /* 0x18 */ s32 h_start;
    /* 0x1C */ s32 h_end;
    /* 0x20 */ s32 v_start;
    /* 0x24 */ s32 v_end;
} ScreenMode;

/* gfx.cpp */
extern s32 gIsDebugInfoShown;
extern s32 gIsFrameTimeShown;
extern s32 gBgRedrawRequested; /* set: the first pass runs (and is cleared after) */
extern s32 gSramEnabled;
extern s32 gSaveCopyUnformatted;
s32 screen_get_mode(void);
void screen_apply_vi_mode(s32 mode);
void bg_set_frame_image(void *pos); /* takes the loaded config (Config_lrgb) */
void gfx_build_task1_dl(void);
void gfx_build_task2_dl(void);
void gfx_build_task3_dl(void);
void gfx_build_task4_dl(void);
void screen_select_mode(s32 mode);
extern ScreenMode gScreenModes[];
extern s32 gIsViAntialiased;
extern s32 gIsViDeflickered;
Gfx *dl_clear_both_framebuffers(Gfx *gdl);
void gfx_skip_bg_pass(void);
void bg_set_image(u16 use_second, u16 image_fmt, TexImageHeader *tim);
extern u8 *gRdpOutputBuffer;       /* the RDP output buffer */
extern s32 gRdpOutputBufferSize;
extern s32 gFixedPadChannel;
void gfx_init(OSTask_t *task0, OSTask_t *task1, OSTask_t *task2, OSTask_t *task3);
void bg_init_screens(void);
void bg_reset_screens(void);

#endif
