#include "common.h"
#include "game.h"
#include "main.h"
#include "enemy.h"
#include "model.h"
#include "ovl_entries.h"
#include "em3e.h"
#include "em_life.h"

ObjMoveFunc Em3e_routine_0[] = {
    Em3e_init,
    Em3e_move,
    Em3e_wait,
    Em3e_sce,
};

void Em13e(ENEMY_WORK *pEm) {
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        Em3e_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    }
}

void Em3e_init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    *(s32 *)&pEm->Routine_0 = 0x2000000;
    pEm->anim.w = 0;
    Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
    pEm->Neck_no = 0;
    pEm->nOba = 0;
    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->M.t);
    pEm->pKage_work->Be_flg = 0;
    pEm->Free.em3e.reverse = 0;
    pEm->Free.em3e.next_anim = 0;
    pEm->Free.em3e.unused[0] = 0;
    pEm->Free.em3e.unused[1] = 0;
    pEm->Free.em3e.unused[2] = 0;
    pEm->Free.em3e.unused[3] = 0;
    pEm->Free.em3e.unused[4] = 0;
    pEm->Free.em3e.unused[5] = 0;
    pEm->Free.em3e.unused[6] = 0;
    pEm->Free.em3e.unused[7] = 0;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
    pEm->Type |= EM_TYPE_NO_TARGET;
}

void Em3e_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_1) {
        case 10:
            pEm->Free.em3e.next_anim = 1;
            pEm->anim.w = 0x700;
            pEm->Free.em3e.reverse = 0;
            pEm->Routine_1 = 12;
            goto case12;
        case 11:
            pEm->Free.em3e.reverse = 1;
            pEm->anim.w = 0x1000700;
            pEm->Free.em3e.next_anim = 0;
            pEm->Routine_1 = 12;
        case 12:
        case12:
            if (Joint_move(pEm, Kan, Seq, (pEm->Free.em3e.reverse << 16) | 0x200) == 0) {
                break;
            }
            pEm->Routine_1 = 13;
            pEm->anim.w = (pEm->Free.em3e.next_anim << 24) + 0x700;
        case 13:
        case13:
            if (Joint_move(pEm, Kan, Seq, (pEm->Free.em3e.reverse << 16) | 0x200) != 0) {
                pEm->Routine_0 = 2;
            }
            break;
        default:
            pEm->Free.em3e.reverse = pEm->Routine_1 % 2;
            pEm->anim.w = ((pEm->Routine_1 / 2) << 24) + 0x700;
            pEm->Routine_1 = 13;
            goto case13;
    }
}

void Em3e_wait(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em3e_sce(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}
