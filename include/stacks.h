#ifndef STACKS_H
#define STACKS_H

#include "common.h"

/* A thread starts at the end of its stack. */
#define STACK_TOP(stack) ((u8 *) (stack) + sizeof(stack))

extern u64 gSchedThreadStack[0x800 / 8];
extern u64 gGameLoopThreadStack[0x2000 / 8];
extern u64 gSchedSlot4ThreadStack[0x800 / 8];
extern u64 gTask0Stack[0x2000 / 8];
extern u64 gTask1Stack[0x1000 / 8];
extern u64 gGameThreadStack[0x200 / 8];
extern u64 gContThreadStack[0x800 / 8];
extern u64 gDmaThreadStack[0x1000 / 8];

#endif
