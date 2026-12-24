#include "common.h"
#include "game.h"
#include "effect.h"
#include "enemy.h"
#include "model.h"
#include "ovl_entries.h"
#include "em2c.h"

void Em12c(ENEMY_WORK *pEm) {
    switch (pEm->Routine_0) {
        case 0:
            Em2c_Init(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
            break;
        case 1:
            Em2c_Move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
            break;
    }
}

void Em2c_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    *(s32 *)&pEm->Routine_0 = 0x1000000;
    Joint_move(pEm, Kan, Seq, 0x1000);
    pEm->Damage_cnt = DAMAGE_NO_HIT;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_THROUGH_OBJECTS | EM_BE_NO_SHADOW;
    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->M.t);
    em2c_spawn_part_effects(pEm);
}

void Em2c_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_1) {
        case 0:
            if (pEm->Sce_free0 == 0) {
                break;
            }
            pEm->Routine_1 = 1;
            pEm->anim.w = 0;
        case 1:
            pEm->Routine_1 += Joint_move(pEm, Kan, Seq, 0x1000);
            break;
        case 2:
            break;
    }
}

void em2c_spawn_part_effects(ENEMY_WORK *pEm) {
    PARTS_W *p = pEm->pSin_parts_ptr;
    SVECTOR v;

    v.x = 0;
    v.y = 0;
    v.z = 0;
    Esp_call(0x5011600, 0, &p[0].Workm, &v);
    v.x = 0;
    v.y = 500;
    v.z = 0;
    v.x = 0;
    v.y = 200;
    v.z = 0;
    Esp_call(0x5011600, 0, &p[1].Workm, &v);
    v.x = 0;
    v.y = 0;
    v.z = -100;
    Esp_call(0x5011200, 0, &p[2].Workm, &v);
}
