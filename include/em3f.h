#ifndef EM3F_H
#define EM3F_H

#include "common.h"
#include "game.h"

/* The object, its parts and light, and G are game.h's. */

extern ObjFunc Em3f_routine_0[];
void Em3f_init(ENEMY_WORK *pEm);
void Em3f_main(ENEMY_WORK *pEm);
void Em3f_wait(ENEMY_WORK *pEm);
void em3f_update_skip_to_end(ENEMY_WORK *pEm);

#endif
