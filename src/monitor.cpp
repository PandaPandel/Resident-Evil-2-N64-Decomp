#include "common.h"
#include "boot_api.h"
#include "config.h"
#include "diedemo.h"
#include "ending.h"
#include "inflater.h"
#include "main.h"
#include "mem_card.h"
#include "monitor.h"
#include "movie.h"
#include "room.h"
#include "sched.h"
#include "title.h"
#include "stacks.h"
#include "status.h"

static OSMesg gTaskYieldMesg; /* the message buffer of gTaskYieldQueue */
static OSMesgQueue gTaskYieldQueue; /* a message queue (osJamMesg sends on it) */
static u8 gTaskUnused[0x40]; /* not read anywhere: this file's, pad_history.cpp's or game_thread.cpp's */

volatile OverlayEntry Ld_task_tbl[9] = {
    { 2, movie_play_list },
    { 3, Title },
    { 4, Mem_card },
    { 10, Die_demo },
    { 5, Config_screen },
    { 8, picture_scene_task },
    { 7, ending_main },
    { 6, Game_loop },
    { 9, Status_screen },
};

volatile MONITOR Monitor;

void idle_loop_forever(void) {
    while (1) {
    }
}

void Init_scheduler(void) {
    osCreateMesgQueue(&gTaskYieldQueue, &gTaskYieldMesg, 1);
    Monitor.Task[0].thread_id = 4;
    Monitor.Task[1].thread_id = 5;
    Monitor.Task[0].stack = STACK_TOP(gTask0Stack);
    Monitor.Task[1].stack = STACK_TOP(gTask1Stack);
    Monitor.Task[0].Tcb_status = TASK_NONE;
    Monitor.Task[1].Tcb_status = TASK_NONE;
    Monitor.Task[0].unused1C4 = 0;
    Monitor.Task[1].unused1C4 = 0;
}

/* Creates the current task's thread. Inline (with the call written in Scheduler: 15 instructions differ). */
static inline void task_create_thread(const s32 id, void (*const entry)(), void *const stack, const s32 pri) {
    osCreateThread(&Monitor.pCtcb->thread, id, entry, 0, stack, pri);
}

/* Runs both tasks' pending requests: 2 creates the task's thread one priority above
   gGameLoopThread and starts it, 1 counts down a sleep, 4 starts it; each start waits for the task's
   message on gTaskYieldQueue. */
void Scheduler(void) {
    s32 mask;
    s32 i;

    for (i = 0; i < 2; i++) {
        OSMesg msg;

        Monitor.pCtcb = &Monitor.Task[i];
        switch (Monitor.pCtcb->Tcb_status) {
        case TASK_STARTS:
            mask = __osDisableInt();
            task_create_thread(Monitor.pCtcb->thread_id, (void (*)()) Monitor.pCtcb->entry, Monitor.pCtcb->stack,
                               osGetThreadPri(&gGameLoopThread) + 1);
            __osRestoreInt(mask);
            Monitor.pCtcb->Tcb_status = TASK_RUNS;
            osStartThread(&Monitor.pCtcb->thread);
            osRecvMesg(&gTaskYieldQueue, &msg, 1);
            break;
        case TASK_SLEEPS:
            if (--Monitor.pCtcb->Tcb_sleep_ctr > 0) {
                break;
            }
        case 4: /* nothing sets it */
            Monitor.pCtcb->Tcb_status = TASK_RUNS;
            osStartThread(&Monitor.pCtcb->thread);
            osRecvMesg(&gTaskYieldQueue, &msg, 1);
            break;
        }
    }
}

s32 rom_inflate(OverlayRecord *entry) {
    if (entry->size != 0) {
        Inflater inflater(gDepthBuffer);

        inflater.inflate_all(entry->rom, (void *) entry->start, entry->size);
        return inflater.z.total_out;
    }
    return 0;
}

void ovl_load_and_call(s32 entry_no) {
    rom_inflate(get_overlay_table_entry(Ld_task_tbl[entry_no].overlay));
    Ld_task_tbl[entry_no].entry();
}

/* Loads the overlay of entry Task_no of Ld_task_tbl and starts its function on task Level. Returns the bytes
   unpacked, 0 for an entry with no overlay. */
s32 Task_lexecute(u32 Level, u32 Task_no) {
    s32 r = rom_inflate(get_overlay_table_entry(Ld_task_tbl[Task_no].overlay));

    Task_execute(Level, (void *) Ld_task_tbl[Task_no].entry);
    return r;
}

/* Loads the overlay of entry Task_no of Ld_task_tbl and goes on in its function on the same task. */
void Task_lchain(u32 Task_no) {
    rom_inflate(get_overlay_table_entry(Ld_task_tbl[Task_no].overlay));
    Task_chain((void *) Ld_task_tbl[Task_no].entry);
}

/* Sets pFuncall to start on task Level (0 or 1); Scheduler makes the thread. What ran there is dropped. */
void Task_execute(u32 Level, void *pFuncall) {
    Monitor.Task[Level].entry = pFuncall;
    Monitor.Task[Level].Tcb_status = TASK_STARTS;
}

void Task_sleep(u32 Sleep_counter) {
    Monitor.pCtcb->Tcb_sleep_ctr = Sleep_counter;
    Monitor.pCtcb->Tcb_status = TASK_SLEEPS;
    osJamMesg(&gTaskYieldQueue, 0, 0);
    osStopThread(0);
}

void Task_exit(void) {
    Monitor.pCtcb->Tcb_status = TASK_NONE;
    osJamMesg(&gTaskYieldQueue, 0, 0);
    osStopThread(0);
}

void Task_kill(u32 Level) {
    Monitor.Task[Level].Tcb_status = TASK_NONE;
}

void Task_chain(void *pFuncall) {
    TASK *pCt = Monitor.pCtcb;

    if (pCt != NULL) {
        pCt->entry = pFuncall;
        pCt->Tcb_status = TASK_STARTS;
        osJamMesg(&gTaskYieldQueue, 0, 0);
        osStopThread(0);
    }
}

/* Holds task Level: Scheduler passes over it, and its sleep does not count, until Task_signal. */
void Task_suspend(u32 Level) {
    Monitor.Task[Level].Tcb_status |= TASK_SUSPENDED;
}

/* Lets a task held by Task_suspend run again. */
void Task_signal(u32 Level) {
    Monitor.Task[Level].Tcb_status &= ~TASK_SUSPENDED;
}

s32 Task_status(u32 Level) {
    return Monitor.Task[Level].Tcb_status;
}
