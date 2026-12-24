#ifndef SCHED_H
#define SCHED_H

#include "common.h"
#include "boot_api.h"
#include "cont_thread.h"

/* The scheduler (sched, C++): the game's threads, their queues and the RSP's tasks. Its uninitialised variables are
   declared here in the order the game has them: the compiler places each where it is first declared. */

/* How long one kind of work takes (sched_perf_timer). */
typedef struct PerfTimer {
    /* 0x00 */ u8 state; /* 1 then 2 while being timed, 0 when done (sched_perf_timer) */
    /* 0x01 */ u8 pad1[8 - 1];
    /* 0x08 */ u64 start_time;
    /* 0x10 */ u64 stop_time;
    /* 0x18 */ u64 total_time;
    /* 0x20 */ u64 min_time;
    /* 0x28 */ u64 max_time;
    /* 0x30 */ u32 num_samples;
    /* 0x34 */ u8 pad34[0x38 - 0x34];
} PerfTimer; /* size = 0x38 */

extern u32 gSchedDpCounters[4];
extern OSTask gSchedTasks[4]; /* the four display lists' tasks */
extern u8 gSchedSlotStates[7];
extern s32 gSchedUnusedWord;
extern u8 gRumbleLevels[2];
extern OSViMode gViMode; /* the mode given to osViSetMode */
extern OSViMode gViNextMode; /* the mode being built, copied whole into gViMode */
/* set by the scheduler: boot's inflater, while the door scene runs, then sleeps a frame and clears it */
extern volatile u32 gSchedYieldRequested;
extern s32 gSchedVblankCount;
extern s32 gSchedSlot4Task;
extern OSMesgQueue gSchedSlot4StartQueue;
extern s32 gSchedUnusedWord2;
extern OSThread gSchedThread; /* sched_thread_main */
extern OSThread gGameLoopThread; /* game_loop_thread */
extern OSThread gSchedSlot4Thread; /* sched_slot4_thread */
extern OSThread gSchedIdleThread0; /* sched_idle_thread */
extern OSThread gSchedIdleThread1; /* sched_idle_thread */
extern OSThread gContThread; /* cont_thread_main */
extern OSContPad gContPads[4];
extern ContRequest gSchedContRequest;
extern ContReadRequest gSchedContReadRequest;
extern PerfTimer gSchedPerfTimers[5][3]; /* by task slot */
extern s32 gSchedPerfSampleMax;
/* volatile: sched_set_slot4_task's jr keeps an empty delay slot after the store of 1 here, and the compiler's
   delay-slot filler refuses only a volatile memory access there */
extern volatile s32 gSchedSlot4TaskPending;
extern u32 gScreenWidth; /* the frame's width (u32: dl_clear_framebuffer converts it unsigned) */
extern u32 gScreenHeight; /* and height */
extern u32 gScreenBorderLeft;
extern u32 gScreenBorderTop;
extern u32 gScreenBorderRight;
extern u32 gScreenBorderBottom;

/* sched.cpp */
void sched_init(void);
void sched_reset_perf_timers(void);
extern s32 gSchedHeldTickCount;
s32 sched_wait_slot1_done(s32 no_wait);
s32 sched_wait_frames(s32 n);
s32 sched_perf_timer(s32 task_slot, s32 unit, s32 action);
void sched_start_next_task(void);
void sched_wait_swap(void);
void sched_wait_slot2_done(s32 n);
void sched_wait_slot3_done(s32 n);
void sched_set_swap_enabled(s32 enabled);
extern u32 gFrameBufWidth; /* the width of the two buffers at gFrameBuffer0/gSecondFramebuffer */
extern u32 gFrameBufHeight; /* and their height */
void vi_build_mode(s32 width, s32 height, s32 border_left, s32 border_right, s32 border_top, s32 border_bottom,
                   s32 h_start, s32 h_end,
                          s32 v_start, s32 v_end, s32 antialiased, s32 deflickered);
extern s32 gSchedHoldFrameTicks; /* sched_hold_frame_ticks's argument */
void sched_hold_frame_ticks(s32 hold);
void sched_queue_movie_task(void *task, s32 after_slot4);
extern f32 gScreenScaleX; /* the x scale from 320 to the screen (set by set_screen_scale) */
extern f32 gScreenScaleY; /* the y scale from 240 */
extern volatile u8 gSchedBuildSlot; /* unsigned: frame_build_display_list indexes with it (lbu) */
void sched_set_perf_sample_max(s32 max_samples);
void sched_swap_buffer(s32 framebuffer);
PerfTimer *sched_get_perf_slot(s32 task_slot, s32 unit);
void vi_mode_shift_hstart(OSViMode *mode, s32 d);
void vi_mode_shift_vstart(OSViMode *mode, s32 d);
/* Counters other threads advance, so volatile. */
extern volatile s32 gSchedFrameCount;
extern volatile s32 gSchedSlot0DoneFrame;
extern volatile s32 gSchedSlot1DoneFrame;
extern volatile s32 gSchedSlot2DoneFrame;
extern volatile s32 gSchedSlot3DoneFrame;
extern u8 gViFeatureFlags;
void sched_thread_main(void *arg);
extern s32 gSchedSwapEnabled;
void vi_apply_special_features(void);
void vi_set_mode_and_swap(s32 framebuffer);
extern volatile s32 gSchedLastWaitVblank;
extern u8 gSchedCpuSlot;
extern void (*gSchedSlot4Callback)(void);
void sched_update_thread_priorities(void);
void sched_wait_slot4_done(void);
void sched_set_slot4_callback(void (*func)(void));
void sched_clear_slot4_callback(void (*func)(void)); /* clears it whatever func is */
void sched_set_slot4_task(OSTask *task);

/* cont_thread.cpp */
extern u8 gContBitPattern; /* one bit per controller that is there (osContInit) */

#endif
