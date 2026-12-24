#include "common.h"
#include "PR/R4300.h"
#include "PR/rcp.h"
#include "boot_api.h"
#include "cont_thread.h"
#include "gfx.h"
#include "main.h"
#include "movie.h"
#include "musyx.h"
#include "sce.h"
#include "sched.h"
#include "stacks.h"

char *gSchedSlotAndStateNames[] = {
    "DRAW3DA",
    "DRAW3DB",
    "HUD",
    "BG",
    "AUDIO_A",
    "AUDIO_B",
    "DMOVE (CPU) / YIELDING (RSP)",
    "NDMOVE",
    "TASK0",
    "TASK1",
    "IDLE",
    "TODD'S FUCKIN' HUGE AMP TASK",
    "NOT STARTED",
    "IN PROGRESS CPU",
    "WAITING TO SWAP",
    "WAITING FOR SWAP",
    "WAITING FOR RSP",
    "WAITING FOR TASK",
    "IN PROGRESS RSP",
    "IN PROGRESS RDP",
    "COMPLETE",
    NULL,
};

void *gSchedMovieTask = NULL;

u8 gSchedMovieTaskState = 0xA;

u8 gSchedRdpSlot = 0xA;

u8 gSchedRspSlot = 0xA;

u8 gSchedYieldedSlot = 0xA;

volatile u8 gSchedBuildSlot = 0xA;

u8 gSchedCpuSlot = 0xA;

s32 gSchedHoldFrameTicks = 0;

s32 gSchedHeldTickCount = 0;

char *gSchedEventNames[] = {
    "DMOVE WARNING",
    "RSP DONE",
    "RDP DONE",
    "RETRACE",
    "INPUT RECEIVED",
    "RCP AUDIO CRITICAL",
    "AUDIO SWAP",
};

u8 gSchedRumbleMotor = 0;

s32 gSchedStartTaskDelay = 1131250;

s32 gSchedPriorityDelay = 1131250;

s32 gSchedSwapCutoffDelay = 745000;

s32 gSchedSwapEnabled = 1;

char *gSchedUnitNames[] = {
    "CPU",
    "RSP",
    "RDP",
};

s32 gSchedSlot4Enabled = 1;

s32 gSchedSlot4AlwaysFirst = 1;

s32 gSchedPriorityTimerEnabled = 1;

s32 gSchedStartTaskTimerEnabled = 1;

void (*gSchedSlot4Callback)(void) = NULL;

volatile s32 gSchedLastWaitVblank = 0;

volatile s32 gSchedFrameCount = 0;

volatile s32 gSchedSlot0DoneFrame = 0;

volatile s32 gSchedSlot1DoneFrame = 0;

volatile s32 gSchedSlot2DoneFrame = 0;

volatile s32 gSchedSlot3DoneFrame = 0;

u8 gViFeatureFlags = 0;

f32 gScreenScaleX = 1.0f;

f32 gScreenScaleY = 1.0f;

s32 gViModeIds[2][2][2][2] = {
    { { { 28, 29 }, { 30, 31 } }, { { 36, 37 }, { 38, 39 } } },
    { { { 0, 1 }, { 2, 3 } }, { { 8, 9 }, { 10, 11 } } },
};

s32 gSchedUnusedWords[6] = { 0, 0, 0, 0, 0, 0 };

u32 gSchedDpCounters[4];

OSTask gSchedTasks[4];

u8 gSchedSlotStates[7];

s32 gSchedUnusedWord;

u8 gRumbleLevels[2];

OSViMode gViMode;

OSViMode gViNextMode;

volatile u32 gSchedYieldRequested;

s32 gSchedVblankCount;

s32 gSchedSlot4Task;

OSMesgQueue gSchedSlot4StartQueue;

s32 gSchedUnusedWord2;

OSThread gSchedThread;

OSThread gGameLoopThread;

OSThread gSchedSlot4Thread;

OSThread gSchedIdleThread0;

OSThread gSchedIdleThread1;

OSThread gContThread;

OSContPad gContPads[4];

ContRequest gSchedContRequest;

ContReadRequest gSchedContReadRequest;

PerfTimer gSchedPerfTimers[5][3];

s32 gSchedPerfSampleMax;

volatile s32 gSchedSlot4TaskPending;

u32 gScreenWidth;

u32 gScreenHeight;

u32 gScreenBorderLeft;

u32 gScreenBorderTop;

u32 gScreenBorderRight;

u32 gScreenBorderBottom;

u32 gFrameBufWidth;

u32 gFrameBufHeight;

static s32 gSchedFlags;
static OSTimer gSchedStartTaskTimer;
static OSTimer gSchedPriorityTimer;
static OSTimer gSchedUnusedTimers[2]; /* not read anywhere */
static OSTimer gSchedSwapCutoffTimer;
static OSMesgQueue gSchedEventQueue; /* message queue, the scheduler's event queue */
static OSMesgQueue gSchedSwapQueue;
static OSMesgQueue gSchedVblankQueue;
static OSMesgQueue gSchedSlot0DoneQueue;
static OSMesgQueue gSchedSlot1DoneQueue;
static OSMesgQueue gSchedSlot2DoneQueue;
static OSMesgQueue gSchedSlot4DoneQueue; /* message queue */
static OSMesg gSchedEventMesgs[20]; /* its 0x14 messages */
static OSMesg gSchedSwapMesg;
static OSMesg gSchedVblankMesg;
static OSMesg gSchedSlot0DoneMesg;
static OSMesg gSchedSlot1DoneMesg;
static OSMesg gSchedSlot2DoneMesg;
static OSMesg gSchedSlot4StartMesgs[20];
static OSMesg gSchedSlot4DoneMesgs[20];
static OSMesgQueue gSchedSlot3DoneQueue;
static OSMesg gSchedSlot3DoneMesg;

PerfTimer *sched_get_perf_slot(s32 task_slot, s32 unit) {
    return &gSchedPerfTimers[task_slot][unit];
}

/* The time from a to b, also when the counter has gone round once in between. */
s32 sched_time_diff(u32 a, u32 b) {
    if (a < b) {
        return b - a;
    }
    return (0xFFFFFFFF - a) + b + 1;
}

void sched_set_perf_sample_max(s32 max_samples) {
    gSchedPerfSampleMax = max_samples;
}

void sched_reset_perf_timers(void) {
    s32 task_slot;

    for (task_slot = 0; task_slot < 5; task_slot++) {
        s32 unit;

        for (unit = 0; unit < 3; unit++) {
            sched_perf_timer(task_slot, unit, 0);
        }
    }
}

/* Times something: action is 0 (arm), 1 (start) or 2 (stop) on task_slot's timer of unit (3 is
   units 1 and 2). Times are osGetTime()'s in microseconds; a stop adds to the sum and keeps the least
   and most. */
s32 sched_perf_timer(s32 task_slot, s32 unit, s32 action) {
    u64 d;
    u64 t;

    if (unit == 3) {
        sched_perf_timer(task_slot, 1, action);
        sched_perf_timer(task_slot, 2, action);
    }
    switch (action) {
    case 0:
        gSchedPerfTimers[task_slot][unit].state = 1;
        break;
    case 1:
        if (gSchedPerfTimers[task_slot][unit].state == 1) {
            gSchedPerfTimers[task_slot][unit].state = 2;
        }
        gSchedPerfTimers[task_slot][unit].start_time = osGetTime() * 64 / 3000;
        break;
    case 2:
        t = osGetTime() * 64;
        gSchedPerfTimers[task_slot][unit].stop_time = t / 3000;
        d = sched_time_diff(gSchedPerfTimers[task_slot][unit].start_time,
                                  gSchedPerfTimers[task_slot][unit].stop_time);
        if (gSchedPerfTimers[task_slot][unit].state == 2) {
            gSchedPerfTimers[task_slot][unit].total_time = d;
            gSchedPerfTimers[task_slot][unit].num_samples = 1;
            gSchedPerfTimers[task_slot][unit].min_time = d;
            gSchedPerfTimers[task_slot][unit].max_time = d;
            gSchedPerfTimers[task_slot][unit].state = 0;
        } else if (gSchedPerfTimers[task_slot][unit].num_samples < gSchedPerfSampleMax) {
            gSchedPerfTimers[task_slot][unit].total_time += d;
            if (gSchedPerfTimers[task_slot][unit].max_time < d) {
                gSchedPerfTimers[task_slot][unit].max_time = d;
            }
            if (d < gSchedPerfTimers[task_slot][unit].min_time) {
                gSchedPerfTimers[task_slot][unit].min_time = d;
            }
            gSchedPerfTimers[task_slot][unit].num_samples++;
        }
        break;
    }
}

extern void *gSchedMovieTask;
extern u8 gSchedMovieTaskState;
extern u8 gSchedRdpSlot;
extern u8 gSchedRspSlot;

/* Inlined: starts the RSP on slot's task. */
static inline void sched_start_task(s32 slot) {
    gSchedSlotStates[slot] = 6;
    gSchedRspSlot = slot;
    osWritebackDCacheAll();
    osSpTaskLoad(&gSchedTasks[slot]);
    osSpTaskStartGo(&gSchedTasks[slot]);
    sched_perf_timer(slot, 3, 1);
}

/* When the RSP is free: starts the movie's task, the audio task or the next graphics task that is ready. */
void sched_start_next_task(void) {
    s32 mask = __osDisableInt();
    u8 audio;
    u8 next;

    if (gSchedRspSlot == 5) {
        __osRestoreInt(mask);
        return;
    }
    audio = 10;
    if (gSchedSlotStates[4] == 4) {
        audio = 4;
    }
    if (gSchedMovieTaskState == 4) {
        next = 11;
    } else if (gSchedSlotStates[3] == 4) {
        next = 3;
    } else if (gSchedSlotStates[0] == 4) {
        next = 0;
    } else if (gSchedSlotStates[1] == 4) {
        next = 1;
    } else if (gSchedSlotStates[2] == 4) {
        next = 2;
    } else {
        next = 10;
    }
    if (gSchedSlotStates[gSchedRdpSlot] == 4) {
        next = gSchedRdpSlot;
    }
    if (gSchedRspSlot != 10) {
        __osRestoreInt(mask);
        return;
    }
    if (next == 11) {
        osSpTaskLoad(gSchedMovieTask);
        osSpTaskStartGo(gSchedMovieTask);
        gSchedMovieTaskState = 6;
        gSchedRspSlot = 11;
    } else if (audio != 10) {
        gSchedSlotStates[4] = 6;
        gSchedRspSlot = 4;
        osWritebackDCacheAll();
        osSpTaskLoad((void *) gSchedSlot4Task);
        osSpTaskStartGo((void *) gSchedSlot4Task);
        sched_perf_timer(audio, 1, 1);
    } else if (next != 10 && (gSchedRdpSlot == 10 || next == gSchedRdpSlot)) {
            sched_start_task(next);
            gSchedRdpSlot = next;
            osDpSetStatus(DPC_CLR_TMEM_CTR | DPC_CLR_PIPE_CTR | DPC_CLR_CMD_CTR | DPC_CLR_CLOCK_CTR);
    }
    __osRestoreInt(mask);
}

extern s32 gSchedSlot4Enabled;
extern s32 gSchedSlot4AlwaysFirst;

void sched_update_thread_priorities(void) {
    if (gSchedSlot4Enabled == 0) {
        osStopThread(&gSchedSlot4Thread);
    } else {
        osStartThread(&gSchedSlot4Thread);
    }
    if (gSchedSlot4AlwaysFirst != 0) {
        osSetThreadPri(&gSchedSlot4Thread, 0x1E);
        osSetThreadPri(&gGameLoopThread, 0x14);
        osSetThreadPri(&gSchedIdleThread0, 0x15);
        osSetThreadPri(&gSchedIdleThread1, 0x15);
    } else if (gSchedFlags & SCHED_SLOT4_FIRST) {
        osSetThreadPri(&gSchedSlot4Thread, 0x1E);
        osSetThreadPri(&gGameLoopThread, 0x14);
        osSetThreadPri(&gSchedIdleThread0, 0x15);
        osSetThreadPri(&gSchedIdleThread1, 0x15);
    } else {
        osSetThreadPri(&gGameLoopThread, 0x1E);
        osSetThreadPri(&gSchedIdleThread0, 0x1F);
        osSetThreadPri(&gSchedIdleThread1, 0x1F);
        osSetThreadPri(&gSchedSlot4Thread, 0x14);
    }
}

void sched_set_slot4_callback(void (*func)(void)) {
    gSchedSlot4Callback = func;
}

void sched_clear_slot4_callback(void (*func)(void)) {
    gSchedSlot4Callback = NULL;
}

void sched_set_slot4_task(OSTask *task) {
    gSchedSlot4Task = task;
    gSchedSlot4TaskPending = 1;
}

void sched_wait_slot4_done(void) {
    s32 msg;

    osRecvMesg(&gSchedSlot4DoneQueue, (OSMesg *) &msg, 1);
}

void sched_set_swap_enabled(s32 enabled) {
    gSchedSwapEnabled = enabled;
}

void sched_slot4_thread_step(void) {
    osRecvMesg(&gSchedSlot4StartQueue, 0, 1);
    if (gSchedSlotStates[4] == 0) {
        gSchedSlot4TaskPending = 0;
        sched_perf_timer(4, 0, 1);
        gSchedCpuSlot = 4;
        gSchedSlotStates[4] = 1;
        if (gSchedSlot4Callback != NULL) {
            gSchedSlot4Callback();
        }
        gSchedSlotStates[4] = 4;
        if (gSchedSlot4TaskPending == 0) {
            gSchedSlotStates[4] = 8;
        }
        gSchedCpuSlot = 10;
        sched_start_next_task();
        sched_update_thread_priorities();
        sched_perf_timer(4, 0, 2);
    }
}

void sched_slot4_thread(void *arg) {
    while (1) {
        sched_slot4_thread_step();
    }
}

/* Waits n retraces: n == 1 returns 0 at once, n < 0 returns gSchedVblankCount, n == 0 waits 1 from now;
   then waits on gSchedVblankQueue until the count reaches gSchedLastWaitVblank + n, and marks the time.
   (gSchedLastWaitVblank not volatile: 1 instruction differs.) */
s32 sched_wait_frames(s32 n) {
    s32 msg;
    s32 wait;

    if (n == 1) {
        return 0;
    }
    if (n < 0) {
        return gSchedVblankCount;
    }
    wait = n;
    if (wait == 0) {
        gSchedLastWaitVblank = gSchedVblankCount;
        wait = 1;
    }
    do {
        osRecvMesg(&gSchedVblankQueue, (OSMesg *) &msg, 1);
    } while (msg < wait + gSchedLastWaitVblank);
    gSchedLastWaitVblank = gSchedVblankCount;
}

void sched_wait_swap(void) {
    osRecvMesg(&gSchedSwapQueue, 0, 1);
}

void sched_wait_slot0_done(void) {
    while (1) {
        if (gSchedSlot0DoneFrame == gSchedFrameCount) {
            break;
        }
        osRecvMesg(&gSchedSlot0DoneQueue, (void *)&gSchedSlot0DoneFrame, 1);
    }
}

s32 sched_wait_slot1_done(s32 no_wait) {
    if (no_wait != 0) {
        return 0;
    }
    if (gSchedSlot1DoneFrame == gSchedFrameCount) {
        return 1;
    }
    while (gSchedSlot1DoneFrame != gSchedFrameCount) {
        osRecvMesg(&gSchedSlot1DoneQueue, (void *)&gSchedSlot1DoneFrame, 1);
    }
    return 1;
}

void sched_wait_slot2_done(s32 n) {
    while (1) {
        if (gSchedSlot2DoneFrame == gSchedFrameCount + n) {
            break;
        }
        osRecvMesg(&gSchedSlot2DoneQueue, (void *)&gSchedSlot2DoneFrame, 1);
    }
}

void sched_wait_slot3_done(s32 n) {
    while (1) {
        if (gSchedSlot3DoneFrame == gSchedFrameCount + n) {
            break;
        }
        osRecvMesg(&gSchedSlot3DoneQueue, (void *)&gSchedSlot3DoneFrame, 1);
    }
}

void sched_init_state(void) {
    gSchedSlotStates[0] = 8;
    gSchedSlotStates[1] = 8;
    gSchedSlotStates[2] = 8;
    gSchedSlotStates[3] = 8;
    gSchedSlotStates[6] = 8;
    gSchedSlotStates[4] = 0;
    gSchedSlotStates[5] = 0;
    gSchedVblankCount = 0;
    gSchedFlags |= SCHED_START_DELAY_OVER;
    gSchedFlags &= ~SCHED_SLOT4_FREE_AT_END;
    gSchedFlags &= ~0x10;
    gSchedFlags &= ~0x20;
    gViFeatureFlags &= ~VI_FEATURE_DITHER_FILTER;
}

void vi_apply_special_features(void) {
    s32 gamma;
    s32 gamma_dither;
    s32 divot;
    s32 dither_filter;

    gamma = OS_VI_GAMMA_OFF;
    if (gViFeatureFlags & VI_FEATURE_GAMMA) {
        gamma = OS_VI_GAMMA_ON;
    }
    osViSetSpecialFeatures(gamma);
    gamma_dither = OS_VI_GAMMA_DITHER_OFF;
    if (gViFeatureFlags & VI_FEATURE_GAMMA_DITHER) {
        gamma_dither = OS_VI_GAMMA_DITHER_ON;
    }
    osViSetSpecialFeatures(gamma_dither);
    divot = OS_VI_DIVOT_OFF;
    if (gViFeatureFlags & VI_FEATURE_DIVOT) {
        divot = OS_VI_DIVOT_ON;
    }
    osViSetSpecialFeatures(divot);
    dither_filter = OS_VI_DITHER_FILTER_OFF;
    if (gViFeatureFlags & VI_FEATURE_DITHER_FILTER) {
        dither_filter = OS_VI_DITHER_FILTER_ON;
    }
    osViSetSpecialFeatures(dither_filter);
}

s32 sched_test_flags_60(void) {
    return (gSchedFlags & 0x60) != 0;
}

void sched_idle_thread(void *arg) {
    while (1) {
    }
}

void vi_set_mode_and_swap(s32 framebuffer) {
    gViMode = gViNextMode;
    osViSetMode(&gViMode);
    vi_apply_special_features();
    if (gSchedSwapEnabled != 0) {
        osViSwapBuffer((void *) framebuffer);
    }
}

void sched_swap_buffer(s32 framebuffer) {
    s32 mask = __osDisableInt();

    if (gSchedSlotStates[1] == 2) {
        if (~gSchedFlags & SCHED_SWAP_CUTOFF) {
            gSchedSlotStates[1] = 3;
        } else {
            gSchedFlags |= SCHED_SWAP_LATE;
        }
        vi_set_mode_and_swap(framebuffer);
    }
    __osRestoreInt(mask);
}

void sched_vblank_swap_done(void) {
    s32 mask = __osDisableInt();

    if (gSchedSlotStates[1] != 3) {
        if (gSchedFlags & SCHED_SWAP_LATE) {
            gSchedSlotStates[1] = 3;
            gSchedFlags &= ~SCHED_SWAP_LATE;
        }
        __osRestoreInt(mask);
    } else {
        __osRestoreInt(mask);
        osSendMesg(&gSchedSwapQueue, 0, 0);
    }
}

void sched_queue_movie_task(void *task, s32 after_slot4) {
    gSchedMovieTask = task;
    if (after_slot4 != 0) {
        gSchedMovieTaskState = 5;
        return;
    }
    gSchedMovieTaskState = 4;
}

void sched_hold_frame_ticks(s32 hold) {
    gSchedHoldFrameTicks = hold;
    if (hold == 0) {
        while (gSchedHeldTickCount != 0) {
            osSendMesg(&gSchedSlot4StartQueue, 0, 0);
            gSchedHeldTickCount--;
        }
    }
}

extern u8 gSchedYieldedSlot;
extern u8 gSchedRumbleMotor;
extern s32 gSchedStartTaskDelay;
extern s32 gSchedPriorityDelay;
extern s32 gSchedSwapCutoffDelay;
extern s32 gSchedPriorityTimerEnabled;
extern s32 gSchedStartTaskTimerEnabled;

/* Empties a one-message queue. */
#define DRAIN(queue)                                  \
    do {                                              \
        while (osRecvMesg(queue, NULL, 0) != -1) {    \
        }                                             \
    } while (0)

/* The scheduler thread: makes its queues and threads, then waits on gSchedEventQueue for good. */
void sched_thread_main(void *arg) {
    s32 msg;
    s32 mask;
    s32 mask2;
    u32 level;
    u32 phase;

    sched_init_state();
    heap_init_for_sound();
    gfx_init(&gSchedTasks[0].t, &gSchedTasks[1].t, &gSchedTasks[2].t, &gSchedTasks[3].t);
    osViSetEvent(&gSchedEventQueue, (void *) 3, 1);
    osRecvMesg(&gSchedEventQueue, (OSMesg *) &msg, 1);
    osSendMesg(&gSchedEventQueue, NULL, 0);
    osCreateMesgQueue(&gSchedSwapQueue, &gSchedSwapMesg, 1);
    osCreateMesgQueue(&gSchedVblankQueue, &gSchedVblankMesg, 1);
    osCreateMesgQueue(&gSchedSlot0DoneQueue, &gSchedSlot0DoneMesg, 1);
    osCreateMesgQueue(&gSchedSlot1DoneQueue, &gSchedSlot1DoneMesg, 1);
    osCreateMesgQueue(&gSchedSlot3DoneQueue, &gSchedSlot3DoneMesg, 1);
    osCreateMesgQueue(&gSchedSlot2DoneQueue, &gSchedSlot2DoneMesg, 1);
    gGameLoopThread.context.fpcsr |= FPCSR_EZ;
    osCreateThread(&gGameLoopThread, 2, game_loop_thread, NULL, STACK_TOP(gGameLoopThreadStack), 0x1E);
    osStartThread(&gGameLoopThread);
    osSetTimer(&gSchedSwapCutoffTimer, gSchedSwapCutoffDelay, 0, &gSchedEventQueue, (void *) 0xF);
    gSchedFlags &= ~SCHED_SWAP_CUTOFF;
    osCreateMesgQueue(&gSchedSlot4StartQueue, gSchedSlot4StartMesgs, 0x14);
    osCreateMesgQueue(&gSchedSlot4DoneQueue, gSchedSlot4DoneMesgs, 0x14);
    osCreateThread(&gSchedSlot4Thread, 3, sched_slot4_thread, NULL, STACK_TOP(gSchedSlot4ThreadStack), 0x14);
    if (gSchedSlot4Enabled != 0) {
        osStartThread(&gSchedSlot4Thread);
    }
    osCreateThread(&gSchedIdleThread0, 4, sched_idle_thread, NULL, STACK_TOP(gTask0Stack), 0x1F);
    osCreateThread(&gSchedIdleThread1, 5, sched_idle_thread, NULL, STACK_TOP(gTask1Stack), 0x1F);
    osCreateThread(&gContThread, 8, cont_thread_main, NULL, STACK_TOP(gContThreadStack), 0x32);
    osStartThread(&gContThread);
    gSchedContRequest.kind = 1;
    gSchedContRequest.args = &gSchedContReadRequest;
    gSchedContReadRequest.done_msg = (OSMesg) 4;
    gSchedContReadRequest.done_queue = &gSchedEventQueue;
    for (;;) {
        osRecvMesg(&gSchedEventQueue, (OSMesg *) &msg, 1);
        switch (msg) {
        case 0:
            mask = __osDisableInt();
            cont_send_request(&gSchedContRequest);
            __osRestoreInt(mask);
            break;
        case 15:
            gSchedYieldRequested = 1;
            mask2 = __osDisableInt();
            gSchedFlags |= SCHED_SWAP_CUTOFF;
            __osRestoreInt(mask2);
            break;
        case 5:
            mask = __osDisableInt();
            gSchedFlags |= SCHED_START_DELAY_OVER;
            sched_start_next_task();
            sched_update_thread_priorities();
            __osRestoreInt(mask);
            break;
        case 6:
            mask = __osDisableInt();
            gSchedFlags |= SCHED_SLOT4_FIRST;
            sched_start_next_task();
            sched_update_thread_priorities();
            __osRestoreInt(mask);
            break;
        case 1:
            mask = __osDisableInt();
            if (gSchedRspSlot == 5) {
                if (osSpTaskYielded(&gSchedTasks[gSchedYieldedSlot]) == 0) {
                    gSchedRspSlot = gSchedYieldedSlot;
                    gSchedSlotStates[gSchedRspSlot] = 6;
                }
                gSchedYieldedSlot = 10;
            }
            sched_perf_timer(gSchedRspSlot, 1, 2);
            switch (gSchedRspSlot) {
            case 0:
                gSchedSlotStates[0] = 7;
                break;
            case 1:
                gSchedSlotStates[1] = 7;
                break;
            case 2:
                gSchedSlotStates[2] = 7;
                break;
            case 3:
                gSchedSlotStates[3] = 7;
                gSchedFlags |= SCHED_SLOT3_RSP_DONE;
                break;
            case 11:
                gSchedMovieTaskState = 8;
                movie_rsp_task_done();
                break;
            case 4:
                if (gSchedMovieTaskState == 5) {
                    gSchedMovieTaskState = 4;
                }
                osSendMesg(&gSchedSlot4DoneQueue, (void *) 1, 0);
                gSchedFlags &= ~SCHED_SLOT3_RSP_DONE;
                if (~gSchedFlags & SCHED_SLOT4_FREE_AT_END) {
                    gSchedSlotStates[4] = 8;
                } else {
                    gSchedSlotStates[4] = 0;
                    gSchedFlags &= ~SCHED_SLOT4_FREE_AT_END;
                }
                break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                break;
            }
            gSchedRspSlot = 10;
            sched_start_next_task();
            sched_update_thread_priorities();
            __osRestoreInt(mask);
            break;
        case 2:
            mask = __osDisableInt();
            sched_perf_timer(gSchedRdpSlot, 2, 2);
            switch (gSchedRdpSlot) {
            case 0:
                if (gSchedYieldedSlot == 0) {
                    gSchedYieldedSlot = 10;
                }
                gSchedSlotStates[0] = 8;
                DRAIN(&gSchedSlot0DoneQueue);
                osSendMesg(&gSchedSlot0DoneQueue, (void *) gSchedFrameCount, 0);
                request_framebuffer_swap();
                break;
            case 1:
                if (gSchedYieldedSlot == 1) {
                    gSchedYieldedSlot = 10;
                }
                gSchedSlotStates[1] = 2;
                DRAIN(&gSchedSlot1DoneQueue);
                osSendMesg(&gSchedSlot1DoneQueue, (void *) gSchedFrameCount, 0);
                request_framebuffer_swap();
                break;
            case 2:
                osDpGetCounters(gSchedDpCounters);
                if (gSchedYieldedSlot == 2) {
                    gSchedYieldedSlot = 10;
                }
                gSchedSlotStates[2] = 8;
                DRAIN(&gSchedSlot2DoneQueue);
                osSendMesg(&gSchedSlot2DoneQueue, (void *) gSchedFrameCount, 0);
                break;
            case 3:
                if (gSchedYieldedSlot == 3) {
                    gSchedYieldedSlot = 10;
                }
                gSchedSlotStates[3] = 8;
                DRAIN(&gSchedSlot3DoneQueue);
                osSendMesg(&gSchedSlot3DoneQueue, (void *) gSchedFrameCount, 0);
                break;
            }
            gSchedRdpSlot = 10;
            sched_start_next_task();
            sched_update_thread_priorities();
            __osRestoreInt(mask);
            break;
        case 3:
            mask = __osDisableInt();
            gSchedVblankCount++;
            level = gRumbleLevels[gSchedRumbleMotor] * 0xBEBC2 / 127;
            if (level > 0xBEBC2) {
                level = 0xBEBC2;
            }
            rumble_request_pulses(0, 0, level, 0xBEBC2 - level, 2);
            gSchedRumbleMotor ^= 1;
            osStopTimer(&gSchedSwapCutoffTimer);
            osSetTimer(&gSchedSwapCutoffTimer, gSchedSwapCutoffDelay, 0, &gSchedEventQueue, (void *) 0xF);
            gSchedFlags &= ~SCHED_SWAP_CUTOFF;
            if (gSchedVblankCount & 1) {
                if (gSchedPriorityTimerEnabled != 0) {
                    osStopTimer(&gSchedPriorityTimer);
                    osSetTimer(&gSchedPriorityTimer, gSchedPriorityDelay, 0, &gSchedEventQueue, (void *) 6);
                    gSchedFlags &= ~SCHED_SLOT4_FIRST;
                } else {
                    gSchedFlags |= SCHED_SLOT4_FIRST;
                }
                if (gSchedStartTaskTimerEnabled != 0) {
                    osStopTimer(&gSchedStartTaskTimer);
                    osSetTimer(&gSchedStartTaskTimer, gSchedStartTaskDelay, 0, &gSchedEventQueue, (void *) 5);
                    gSchedFlags &= ~SCHED_START_DELAY_OVER;
                } else {
                    gSchedFlags |= SCHED_START_DELAY_OVER;
                }
                if (gSchedSlotStates[4] == 8) {
                    gSchedSlotStates[4] = 0;
                } else {
                    gSchedFlags |= SCHED_SLOT4_FREE_AT_END;
                }
                if (gSchedHoldFrameTicks == 0) {
                    osSendMesg(&gSchedSlot4StartQueue, NULL, 0);
                } else {
                    gSchedHeldTickCount++;
                }
            }
            osSendMesg(&gSchedEventQueue, NULL, 0);
            phase = gMoviePhase;
            if (phase >= 2) {
                if (phase == 3) {
                    movie_frame_step();
                    sched_start_next_task();
                    sched_update_thread_priorities();
                }
            } else {
                sched_start_next_task();
                sched_update_thread_priorities();
                DRAIN(&gSchedVblankQueue);
                osSendMesg(&gSchedVblankQueue, (void *) gSchedVblankCount, 0);
                __osRestoreInt(mask);
                sched_vblank_swap_done();
                request_framebuffer_swap_if_slot1_done();
            }
            break;
        case 4:
            osContGetReadData(gContPads);
            break;
        case 8:
            mask = __osDisableInt();
            osViSetYScale(1.0f);
            osViSetXScale(1.0f);
            osViSetMode(osTvType == 2 ? &osViModeTable[OS_VI_MPAL_LAN1] : &osViModeTable[OS_VI_NTSC_LAN1]);
            osViBlack(1);
            osStopThread(&gGameLoopThread);
            osStopThread(&gSchedIdleThread0);
            osStopThread(&gSchedIdleThread1);
            osStopThread(&gSchedSlot4Thread);
            snd_halt_output();
            __osRestoreInt(mask);
            rumble_request_stop(0);
            osStopThread(&gSchedThread);
            break;
        }
    }
}

void sched_init(void) {
    osCreateViManager(0xFE);
    osCreateMesgQueue(&gSchedEventQueue, gSchedEventMesgs, 0x14);
    osSetEventMesg(4, &gSchedEventQueue, (void *) 1);
    osSetEventMesg(9, &gSchedEventQueue, (void *) 2);
    osSetEventMesg(6, &gSchedEventQueue, (void *) 0xA);
    osSetEventMesg(0xE, &gSchedEventQueue, (void *) 8);
    osCreateThread(&gSchedThread, 1, sched_thread_main, NULL, STACK_TOP(gSchedThreadStack), 0x28);
    osStartThread(&gSchedThread);
}

void sched_unused_stub(void) {

}

void vi_mode_shift_hstart(OSViMode *mode, s32 d) {
    mode->comRegs.hStart = SCROLL_ADD(mode->comRegs.hStart, d);
}

void vi_mode_shift_vstart(OSViMode *mode, s32 d) {
    u32 v;

    v = mode->fldRegs[0].vStart;
    mode->fldRegs[0].vStart = SCROLL_ADD(v, d);
    v = mode->fldRegs[1].vStart;
    mode->fldRegs[1].vStart = SCROLL_ADD(v, d);
}

void vi_mode_shift_screen(OSViMode *mode, s32 d1, s32 d2) {
    if (d1 != 0) {
        vi_mode_shift_hstart(mode, d1);
    }
    if (d2 != 0) {
        vi_mode_shift_vstart(mode, d2);
    }
}

void vi_build_mode(s32 width, s32 height, s32 border_left, s32 border_right, s32 border_top, s32 border_bottom,
                   s32 h_start, s32 h_end,
                          s32 v_start, s32 v_end, s32 antialiased, s32 deflickered) {
    OSViMode mode;
    s32 i;
    u32 left;
    u32 right;
    u32 top;
    u32 bottom;
    s32 scale;

    gScreenBorderLeft = border_left;
    gScreenBorderRight = border_right;
    gScreenWidth = width - border_left - border_right;
    gScreenBorderTop = border_top;
    gScreenBorderBottom = border_bottom;
    gScreenHeight = height - border_top - border_bottom;
    i = gViModeIds[osTvType != 2][height > 240][antialiased][deflickered];
    mode = osViModeTable[i];
    mode.comRegs.width = gScreenWidth;
    mode.fldRegs[0].origin = gScreenWidth * 2 - 8;
    if (height > 240) {
        mode.fldRegs[1].origin = gScreenWidth * 4 - 8;
    } else {
        mode.fldRegs[1].origin = gScreenWidth * 2 - 8;
    }
    left = gScreenBorderLeft * 640 / width;
    right = gScreenBorderRight * 640 / width;
    top = gScreenBorderTop * 480 / height;
    bottom = gScreenBorderBottom * 480 / height;
    mode.comRegs.xScale = (width << 10) / 640;
    scale = (height << 10) / 240;
    mode.fldRegs[0].yScale = scale;
    mode.fldRegs[1].yScale = scale;
    mode.comRegs.hStart = ((h_start + left) << 16) | (h_end - right);
    mode.fldRegs[0].vStart = ((v_start + top) << 16) | (v_end - bottom);
    top += 2;
    bottom -= 2;
    mode.fldRegs[1].vStart = ((v_start + top) << 16) | (v_end - bottom);
    gViNextMode = mode;
}
