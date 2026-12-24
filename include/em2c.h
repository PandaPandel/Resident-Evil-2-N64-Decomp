#ifndef EM2C_H
#define EM2C_H

#include "common.h"
#include "game.h"

/* The object and its parts are game.h's. */

void Em2c_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2c_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em2c_spawn_part_effects(ENEMY_WORK *pEm);

#endif
