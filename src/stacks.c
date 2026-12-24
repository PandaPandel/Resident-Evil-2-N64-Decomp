#include "stacks.h"

/* The threads' stacks. */
u64 gSchedThreadStack[0x800 / 8] = { 0 };

u64 gGameLoopThreadStack[0x2000 / 8] = { 0 };

u64 gSchedSlot4ThreadStack[0x800 / 8] = { 0 };

/* the task threads' (monitor.cpp); the two idle threads start on them too (sched.cpp) */
u64 gTask0Stack[0x2000 / 8] = { 0 };

u64 gTask1Stack[0x1000 / 8] = { 0 };

u64 gGameThreadStack[0x200 / 8] = { 0 };

u64 gContThreadStack[0x800 / 8] = { 0 };

u64 gDmaThreadStack[0x1000 / 8] = { 0 };
