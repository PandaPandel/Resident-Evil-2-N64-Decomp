#include "common.h"
#include "game.h"
#include "main.h"
#include "enemy.h"
#include "model.h"
#include "ovl_entries.h"
#include "em3f.h"
#include "em_life.h"

ObjFunc Em3f_routine_0[] = {
    Em3f_init,
    Em3f_main,
    Em3f_wait,
    em3f_update_skip_to_end,
};

void Em13f(ENEMY_WORK *pEm) {
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        Em3f_routine_0[pEm->Routine_0](pEm);
        if (pEm->Sce_free0 == EM3F_SCE_SKIP_TO_END) {
            *(s32 *)&pEm->Routine_0 = 0x3000000;
            pEm->Sce_free0 = 0;
        }
    }
}

void Em3f_init(ENEMY_WORK *pEm) {
    *(s32 *)&pEm->Routine_0 = 0x2000000;
    pEm->anim.w = 0;
    Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
    pEm->Neck_no = 0;
    pEm->nOba = 0;
    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->M.t);
    pEm->pKage_work->Be_flg = 0;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
    pEm->Type |= EM_TYPE_NO_TARGET;
}

void Em3f_main(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    switch (pEm->Routine_1) {
        case 0:
            pEm->anim.w = 0;
            pEm->Routine_1++;
        case 1:
            pP_ptr = pEm->pSin_parts_ptr;
            if (pEm->anim.b[1] < 10) {
                pP_ptr[1].M.t.y += 11;
            }
            if (pEm->anim.b[1] >= 10 && pEm->anim.b[1] < 23) {
                pP_ptr[1].M.t.y += 12;
            }
            if (pEm->anim.b[1] >= 23 && pEm->anim.b[1] < 30) {
                pP_ptr[1].M.t.y += 11;
            }
            if (pEm->anim.b[1] == 40) {
                pP_ptr[2].M.t.y -= 12;
            }
            if (pEm->anim.b[1] > 40 && pEm->anim.b[1] < 48) {
                pP_ptr[2].M.t.y -= 13;
            }
            if (pEm->anim.b[1] >= 47 && pEm->anim.b[1] < 54) {
                pP_ptr[4].M.t.y += 12;
                pP_ptr[6].M.t.y += 12;
                pP_ptr[8].M.t.y += 12;
                pP_ptr[10].M.t.y += 12;
            }
            if (pEm->anim.b[1] >= 54 && pEm->anim.b[1] < 60) {
                pP_ptr[4].M.t.y += 11;
                pP_ptr[6].M.t.y += 11;
                pP_ptr[8].M.t.y += 11;
                pP_ptr[10].M.t.y += 11;
            }
            if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0)) {
                *(s32 *)&pEm->Routine_0 = 0x2000000;
            }
            break;
    }
}

void Em3f_wait(ENEMY_WORK *pEm) {

}

void em3f_update_skip_to_end(ENEMY_WORK *pEm) {
    PARTS_W *p;

    switch (pEm->Routine_1) {
        case 0:
            p = pEm->pSin_parts_ptr;
            pEm->anim.w = 0x3B0000;
            p[1].M.t.y = 94;
            p[2].M.t.y = -103;
            p[4].M.t.y = 112;
            p[6].M.t.y = 112;
            p[8].M.t.y = 112;
            p[10].M.t.y = 112;
            pEm->Routine_1++;
        case 1:
            if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0)) {
                *(s32 *)&pEm->Routine_0 = 0x2000000;
            }
            break;
    }
}
