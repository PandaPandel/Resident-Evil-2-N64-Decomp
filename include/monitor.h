#ifndef MONITOR_H
#define MONITOR_H

/* The game's own task list (monitor.cpp). */

#include "common.h"
#include "game.h"
#include "boot_api.h"

typedef struct {
    /* 0x000 */ u16 Tcb_status; /* a request code */
    /* 0x002 */ s16 Tcb_sleep_ctr;
    /* 0x004 */ u8 pad4[4];
    /* 0x008 */ OSThread thread;
    /* 0x1B8 */ void *entry;
    /* 0x1BC */ s32 thread_id;
    /* 0x1C0 */ void *stack;
    /* 0x1C4 */ s16 unused1C4; /* set to 0, never read */
    /* 0x1C6 */ u8 pad1C6[0x1C8 - 0x1C6];
} TASK; /* size 0x1C8 */

typedef struct {
    /* 0x000 */ TASK Task[2];
    /* 0x390 */ TASK *pCtcb; /* the current one; a request is posted on gTaskYieldQueue */
} MONITOR;

typedef struct {
    /* 0x0 */ u8 overlay;
    /* 0x4 */ void (*entry)(void);
} OverlayEntry;

/* monitor.cpp */
void Task_lchain(u32 Task_no);
void Task_sleep(u32 Sleep_counter);
void Task_exit(void);
void Task_suspend(u32 Level);
void Task_signal(u32 Level);
void Init_scheduler(void);
s32 Task_lexecute(u32 Level, u32 Task_no);
void Task_kill(u32 Level);
void ovl_load_and_call(s32 entry_no);
void Scheduler(void);
/* Both volatile: the bytes of ovl_load_and_call and Task_exit need it. */
extern volatile OverlayEntry Ld_task_tbl[];
extern volatile MONITOR Monitor;
s32 rom_inflate(OverlayRecord *entry);
void Task_execute(u32 Level, void *pFuncall);
void Task_chain(void *pFuncall);
s32 Task_status(u32 Level);

#endif
