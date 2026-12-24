#include "common.h"
#include "game.h"
#include "main.h"
#include "draw.h"
#include "effect.h"
#include "model.h"
#include "player.h"
#include "spl.h"
#include "tm_rt.h"

void Spl_sp40_00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sp44_00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#include "subpl_tbl.h"

ObjMoveFunc Spl_sp[][8] = {
    { Spl_sp40_00, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { Spl_sp44_00, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { Spl_sp44_00, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
};

/* Routine_0 8, a character's own scene: the entry of Spl_sp for Id and Routine_1. */
void Spl_Sp_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sp[pEm->Id - 0x40][pEm->Routine_1](pEm, Kan, Seq);
}

/* Id 0x40's scene: the room's animation 0, then 150 frames more, with blood from part 0. Shape key 4 grows by fits
   (with OPTION_VIOLENCE_HIGH), texture row 1 comes in (unless OPTION_VIOLENCE_LOW), and G.pEnemy[3] is stepped on at
   fixed frames. */
void Spl_sp40_00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr;

    Kan = pEm->pRoom_kan_t_ptr;
    Seq = pEm->pRoom_seq_t_ptr;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 1;
        if (G.options & OPTION_VIOLENCE_HIGH) {
            pEm->pSin_parts_ptr[16].Be_flg |= PARTS_BE_ACTIVE;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->pSa_dat_head[4].weight = 0x200;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[16];
            pP_ptr->pSa_dat_head[4].weight = 0x200;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.x = 200;
        Sv0.y = -400;
        Sv0.z = -200;
        Esp_call(0x1770, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        Sv0.x = 150;
        Sv0.y = -350;
        Sv0.z = -200;
        Esp_call(0x1770, pEm->Cdir.y + 0x800, &pP_ptr->Workm, &Sv0);
        pEm->Timer0 = 0;
        pEm->Timer2 = 5;
        pEm->Timer3 = 0;
        pEm->pSin_parts_ptr[9].Be_flg |= PARTS_BE_OWN_VIEW;
        pEm->pSin_parts_ptr[10].Be_flg |= PARTS_BE_OWN_VIEW;
        pEm->pSin_parts_ptr[11].Be_flg |= PARTS_BE_OWN_VIEW;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] < 0x2A) {
            if (!(pEm->anim.b[1] & 3)) {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv0.x = 200;
                Sv0.y = pEm->Timer0 * 30 - 400;
                Sv0.z = pEm->Timer0 * 15 - 200;
                Esp_call(0x10BB8, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.x = 100;
                Sv0.y = pEm->Timer0 * 25 - 350;
                Sv0.z = pEm->Timer0 * 15 - 200;
                Esp_call(0x1388, pEm->Cdir.y + 0x800, &pP_ptr->Workm, &Sv0);
                pEm->Timer0++;
            }
            if (pEm->anim.b[1] < 0x2A) {
                if (G.options & OPTION_VIOLENCE_HIGH) {
                    if (pEm->Timer2 >= 4) {
                        pP_ptr = pEm->pSin_parts_ptr;
                        pP_ptr->pSa_dat_head[4].weight += 200;
                        Sa_parts_allmv(pEm, pP_ptr);
                        pP_ptr = &pEm->pSin_parts_ptr[16];
                        pP_ptr->pSa_dat_head[4].weight += 200;
                        Sa_parts_allmv(pEm, pP_ptr);
                    } else {
                        pP_ptr = pEm->pSin_parts_ptr;
                        pP_ptr->pSa_dat_head[4].weight -= 80;
                        Sa_parts_allmv(pEm, pP_ptr);
                        pP_ptr = &pEm->pSin_parts_ptr[16];
                        pP_ptr->pSa_dat_head[4].weight -= 80;
                        Sa_parts_allmv(pEm, pP_ptr);
                    }
                }
                if (--pEm->Timer2 == -1) {
                    pEm->Timer2 = 5;
                }
            }
        }
        if (pEm->anim.b[1] == 0x28 && (G.options & OPTION_VIOLENCE_MASK)) {
            part_select_tex_row(pEm, pEm->pSin_parts_ptr, 1);
        }
        if (pEm->anim.b[1] == 0x32 && (G.options & OPTION_VIOLENCE_MASK)) {
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 1);
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[10], 1);
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 1);
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[13], 1);
        }
        if (pEm->anim.b[1] >= 0x33 && pEm->Timer3 == 0 && (G.options & OPTION_VIOLENCE_HIGH)) {
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->pSa_dat_head[4].weight += 200;
            if (pP_ptr->pSa_dat_head[4].weight > 0x1000) {
                pP_ptr->pSa_dat_head[4].weight = 0x1000;
                pEm->Timer3 = 1;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[16];
            pP_ptr->pSa_dat_head[4].weight += 200;
            if (pP_ptr->pSa_dat_head[4].weight > 0x1000) {
                pP_ptr->pSa_dat_head[4].weight = 0x1000;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if (pEm->anim.b[1] >= 0x24 && pEm->anim.b[1] < 0x37 && !(pEm->anim.b[1] & 3)) {
            Esp_call(0x21770, pEm->Cdir.y, &pEm->pSin_parts_ptr[0].Workm, NULL);
        }
        if (pEm->anim.b[1] == 0x46) {
            G.pEnemy[3]->Routine_2 = 5;
        }
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 2:
        pEm->Timer0 = 150;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        if (pEm->Timer0 == 130) {
            G.pEnemy[3]->Routine_2++;
        }
        if (G.options & OPTION_VIOLENCE_HIGH) {
            if (pEm->Timer0 >= 120 && pEm->Timer0 < 130) {
                pP_ptr = pEm->pSin_parts_ptr;
                pP_ptr->pSa_dat_head[4].weight += 100;
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr = &pEm->pSin_parts_ptr[16];
                pP_ptr->pSa_dat_head[4].weight += 100;
                Sa_parts_allmv(pEm, pP_ptr);
            }
            if (pEm->Timer0 >= 114 && pEm->Timer0 < 119) {
                pP_ptr = pEm->pSin_parts_ptr;
                pP_ptr->pSa_dat_head[4].weight -= 200;
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr = &pEm->pSin_parts_ptr[16];
                pP_ptr->pSa_dat_head[4].weight -= 200;
                Sa_parts_allmv(pEm, pP_ptr);
            }
            if (pEm->Timer0 >= 103 && pEm->Timer0 < 113) {
                pP_ptr = pEm->pSin_parts_ptr;
                pP_ptr->pSa_dat_head[4].weight += 80;
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr = &pEm->pSin_parts_ptr[16];
                pP_ptr->pSa_dat_head[4].weight += 80;
                Sa_parts_allmv(pEm, pP_ptr);
            }
            if (pEm->Timer0 >= 97 && pEm->Timer0 < 102) {
                pP_ptr = pEm->pSin_parts_ptr;
                pP_ptr->pSa_dat_head[4].weight -= 160;
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr = &pEm->pSin_parts_ptr[16];
                pP_ptr->pSa_dat_head[4].weight -= 160;
                Sa_parts_allmv(pEm, pP_ptr);
            }
        }
        if (pEm->Timer0 >= 116 && pEm->Timer0 < 140 && !(pEm->Timer0 & 7)) {
            Esp_call(0x20FA0, pEm->Cdir.y, &pEm->pSin_parts_ptr[0].Workm, NULL);
        }
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 4;
            G.pEnemy[3]->Routine_2++;
        }
        break;
    case 4:
        break;
    }
}

/* Spl_sp40_00's first half, for part 15 and joint 3. */
void Spl_sp44_00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr;

    Kan = pEm->pRoom_kan_t_ptr;
    Seq = pEm->pRoom_seq_t_ptr;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 1;
        if (G.options & OPTION_VIOLENCE_HIGH) {
            pEm->pSin_parts_ptr[15].Be_flg |= PARTS_BE_ACTIVE;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->pSa_dat_head[3].weight = 0x200;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[15];
            pP_ptr->pSa_dat_head[3].weight = 0x200;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.x = 200;
        Sv0.y = -400;
        Sv0.z = -200;
        Esp_call(0x1770, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        Sv0.x = 150;
        Sv0.y = -350;
        Sv0.z = -200;
        Esp_call(0x1770, pEm->Cdir.y + 0x800, &pP_ptr->Workm, &Sv0);
        pEm->Timer0 = 0;
        pEm->Timer2 = 5;
        pEm->Timer3 = 0;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] < 0x2A) {
            if (!(pEm->anim.b[1] & 3)) {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv0.x = 200;
                Sv0.y = pEm->Timer0 * 30 - 400;
                Sv0.z = pEm->Timer0 * 15 - 200;
                Esp_call(0x10BB8, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.x = 100;
                Sv0.y = pEm->Timer0 * 25 - 350;
                Sv0.z = pEm->Timer0 * 15 - 200;
                Esp_call(0x1388, pEm->Cdir.y + 0x800, &pP_ptr->Workm, &Sv0);
                pEm->Timer0++;
            }
            if (pEm->anim.b[1] < 0x2A) {
                if (G.options & OPTION_VIOLENCE_HIGH) {
                    if (pEm->Timer2 >= 4) {
                        pP_ptr = pEm->pSin_parts_ptr;
                        pP_ptr->pSa_dat_head[3].weight += 200;
                        Sa_parts_allmv(pEm, pP_ptr);
                        pP_ptr = &pEm->pSin_parts_ptr[15];
                        pP_ptr->pSa_dat_head[3].weight += 200;
                        Sa_parts_allmv(pEm, pP_ptr);
                    } else {
                        pP_ptr = pEm->pSin_parts_ptr;
                        pP_ptr->pSa_dat_head[3].weight -= 80;
                        Sa_parts_allmv(pEm, pP_ptr);
                        pP_ptr = &pEm->pSin_parts_ptr[15];
                        pP_ptr->pSa_dat_head[3].weight -= 80;
                        Sa_parts_allmv(pEm, pP_ptr);
                    }
                }
                if (--pEm->Timer2 == -1) {
                    pEm->Timer2 = 5;
                }
            }
        }
        if (pEm->anim.b[1] == 0x28 && (G.options & OPTION_VIOLENCE_MASK)) {
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 1);
            part_select_tex_row(pEm, pEm->pSin_parts_ptr, 1);
        }
        if (pEm->anim.b[1] == 0x32 && (G.options & OPTION_VIOLENCE_MASK)) {
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
            part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 1);
        }
        if (pEm->anim.b[1] >= 0x33 && pEm->Timer3 == 0 && (G.options & OPTION_VIOLENCE_HIGH)) {
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->pSa_dat_head[3].weight += 200;
            if (pP_ptr->pSa_dat_head[3].weight > 0x1000) {
                pP_ptr->pSa_dat_head[3].weight = 0x1000;
                pEm->Timer3 = 1;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[15];
            pP_ptr->pSa_dat_head[3].weight += 200;
            if (pP_ptr->pSa_dat_head[3].weight > 0x1000) {
                pP_ptr->pSa_dat_head[3].weight = 0x1000;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if (pEm->anim.b[1] >= 0x24 && pEm->anim.b[1] < 0x37 && !(pEm->anim.b[1] & 3)) {
            Esp_call(0x21770, pEm->Cdir.y, &pEm->pSin_parts_ptr[0].Workm, NULL);
        }
        if (pEm->anim.b[1] == 0x46) {
            G.pEnemy[3]->Routine_2 = 5;
        }
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 2:
        pEm->Timer0 = 150;
        pEm->Routine_2 = 3;
        break;
    case 3:
    case 4:
        break;
    }
}
