#include "common.h"
#include "game.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "player.h"
#include "snd.h"
#include "em3b.h"
#include "em_life.h"

void Em3b_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Move_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Move_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Move_oya(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_mv_oya00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_mv_oya10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_mv_oya20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Move_wall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Move_loop(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Move_oya2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_mv_oya200(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_mv_oya220(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em3b_routine_0[] = {
    Em3b_Init,
    Em3b_Move,
    Em3b_Damage,
    Em3b_Die,
    Em3b_Scenario,
    NULL,
    NULL,
    Em3b_Dead,
};

u8 init_routine_tbl[] = {
    0, 1, 2, 3, 3, 3, 3, 4, 5, 0, 0, 0,
};

u8 set_max_tbl[] = {
    0x18, 0x14, 0xD, 0,
};

ObjMoveFunc em3b_move_tbl[] = {
    Em3b_Move_move,
    Em3b_Move_fall,
    Em3b_Move_oya,
    Em3b_Move_wall,
    Em3b_Move_oya2,
    Em3b_Move_loop,
};

ObjMoveFunc move_oya_tbl[] = {
    Em3b_mv_oya00,
    Em3b_mv_oya10,
    Em3b_mv_oya20,
};

u8 set_int_tbl[] = {
    0, 2, 0, 0, 0, 1, 2, 0,
};

ObjMoveFunc move_oya2_tbl[] = {
    Em3b_mv_oya200,
    Em3b_mv_oya10,
    Em3b_mv_oya220,
};

u8 dieblood_type_tbl_em3b[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 0, 0, 0, 0, 3,
    0, 0, 0, 0,
};

u8 die_time_tbl[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 5, 0xF, 5, 0x2D, 1, 0xF, 1, 0xF,
    1, 1, 1, 5,
};

EM3B_BLOOD_TBL blood_id_tbl_em3b[] = {
    { 0, 1, 8, 0x1800 },
    { 0, 1, 0, 0x1000 },
    { 0, 1, 8, 0x2000 },
    { 5, 4, 0, 0x1000 },
    { 4, 0xF, 0, 0xC00 },
};

/* The object's frame: its damage timer, its routine and its collision. */
void Em13b(ENEMY_WORK *pEm) {
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        Em3b_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    }
}

void Em3b_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3B_FREE *pFp = &pEm->Free.em3b;
    u32 i;

    *(s32 *)&pEm->Routine_0 = (init_routine_tbl[pEm->Type & EM3B_TYPE_KIND_MASK] << 16) + 0x1000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) {
        pEm->Free.w[i] = 0;
    }
    pEm->Life = 1;
    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_1 | EM_BE_THROUGH_CHARACTERS | EM_BE_HITTABLE_LOW;
    Kage_work_set(&pEm->pKage_work, 0, 0xC801F4, 0, &pEm->M.t);
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -200;
    pEm->Atd[0].At_w = 100;
    pEm->Atd[0].At_d = 100;
    pEm->Atd[0].At_h = 200;
    pEm->Atd[0].W = 200;
    pEm->Atd[0].D = 200;
    pEm->Eff_at_r = 200;
    pEm->Neck_flg = NECK_OFF;
    pEm->Neck_no = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->nFloor = 0;
    pFp->Set_cnt = 0;
    pFp->Ck_cnt = 15;
    pFp->No_atck = 0;
    pEm->anim.w = (Rnd() & 0xF) << 16;
    Joint_move(pEm, Kan, Seq, 0x80);
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_1;
    switch (pEm->Type) {
        case 1 | EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET:
            pEm->Be_flg |= EM_BE_NO_SHADOW;
            pEm->Cdir.z = 0;
            pEm->Cdir.x = 0;
            pEm->Old_x = pEm->Spd.uh[0];
            pEm->Old_z = pEm->Spd.uh[2];
            pEm->Cdir.y = Rnd() * 16;
            break;
        case 2 | EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET:
            pEm->Be_flg |= EM_BE_NO_SHADOW | EM_BE_HIDDEN;
            pFp->Set_max = set_max_tbl[Ck_em_id(pEm, NULL, 0x3A, 0)];
            break;
        case 3 | EM_TYPE_AIM_LAST:
            Em3b_Init_wall(pEm, Rnd() * 16, 0, 0x400);
            break;
        case 4 | EM_TYPE_AIM_LAST:
            Em3b_Init_wall(pEm, 0x400, Rnd() * 16 + 0x400, 0);
            break;
        case 5 | EM_TYPE_AIM_LAST:
            Em3b_Init_wall(pEm, Rnd() * 16, 0, -0x400);
            break;
        case 6 | EM_TYPE_AIM_LAST:
            Em3b_Init_wall(pEm, -0x400, Rnd() * 16 + 0x400, 0);
            break;
        case 8 | EM_TYPE_AIM_LAST:
            pEm->Free.em3b.Flgset = 1;
        default:
            pEm->Cdir.y = Rnd() * 16;
            break;
    }
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
}

/* Sets up one that sits on a wall (kinds 3 to 6, with EM_TYPE_AIM_LAST), turned by rx, ry and rz. */
void Em3b_Init_wall(ENEMY_WORK *pEm, s16 rx, s16 ry, s16 rz) {
    pEm->Be_flg |= EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS | EM_BE_NO_SHADOW | EM_BE_HITTABLE_MIDDLE;
    pEm->Eff_at_r = 400;
    pEm->Cdir.x = rx;
    pEm->Cdir.y = ry;
    pEm->Cdir.z = rz;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Free.em3b.Flgset = 1;
    if (G.Player.M.t.y - 3600 < pEm->M.t.y) {
        pEm->Be_flg |= EM_BE_HITTABLE_LOW;
    }
}

void Em3b_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3B_FREE *pFp = &pEm->Free.em3b;

    if (pFp->No_atck != 0) {
        if (--pFp->No_atck == 0) {
            G.Room_enemy_flg &= ~EM3B_ROOM_ATTACK_TAKEN;
        }
    }
    if (pFp->No_set != 0) {
        pFp->No_set--;
    }
    em3b_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Crawls (Em3b_mv_move00), or attacks (Em3b_mv_move10) with Routine_2 set. EM3B_ROOM_FLG_FREEZE stops it. */
void Em3b_Move_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Flg_ck(G.Room_flg, EM3B_ROOM_FLG_FREEZE) == 0) {
        if (pEm->Routine_2 == 0) {
            Em3b_mv_move00(pEm, Kan, Seq);
            return;
        }
        Em3b_mv_move10(pEm, Kan, Seq);
    }
}

/* Turns towards the player or a marked point; the game leaves dir unset for a step past 2. */
void Em3b_mv_move00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    Vec3i goal;
    EM3B_FREE *pFp;
    s16 dir;

    goal.x = pPl->M.t.x;
    goal.z = pPl->M.t.z;
    pFp = &pEm->Free.em3b;
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->Spd.v.x = 2;
            pEm->Timer2 = (Rnd() + 1) & 7;
        case 1:
            dir = 0;
            if (pEm->Timer2 == 0) {
                dir = Goto00_ck(pEm, goal.x, goal.z, 2);
                pEm->Timer2 = 4;
            }
            break;
        case 2:
            goal.y = 0;
            Root_ck(pEm, &goal, 0, 0);
            dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 2);
            if (--pEm->Timer0 == 0) {
                pEm->Routine_3 = 1;
            }
            break;
    }
    pEm->Timer2--;
    pEm->Cdir.y += pFp->No_atck == 0 ? dir : -dir;
    Add_speedXZ(pEm, 0);
    if (pEm->Free.em3b.No_atck == 0) {
        if (!(G.Room_enemy_flg & EM3B_ROOM_ATTACK_TAKEN)) {
            if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100) == 0) {
                if (pEm->L_pl < 0x708) {
                    if ((0x27E4 >> (Rnd() & 0xF)) & 1) {
                        G.Room_enemy_flg |= EM3B_ROOM_ATTACK_TAKEN;
                        pFp->No_atck = 0x5A;
                        *(s16 *)&pEm->Routine_2 = 0x100;
                    }
                }
            }
        }
    }
    Joint_move(pEm, Kan, Seq, 0x80);
}

/* Attacks: plays animation 1 for 30 frames, starts effect 0x2B at part 2 with a sound, then crawls on. */
void Em3b_mv_move10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Ofs;
    SVECTOR Rot;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_3) {
        case 0:
            pEm->anim.w = 0x1003F00;
            pEm->Routine_3 = 1;
            pEm->Timer0 = 30;
        case 1:
            Joint_move(pEm, Kan, Seq, 0x40);
            if (--pEm->Timer0 == 0) {
                pEm->Routine_3 = 2;
            }
            break;
        case 2:
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pEm->Routine_3 = 3;
            Ofs.x = 0;
            Ofs.y = 0;
            Ofs.z = 0;
            Rot.x = 0;
            Rot.y = 0;
            Rot.z = 0;
            Esp_call3D(0x2B001000, pEm->Cdir.y, &pP_ptr->Workm, &Ofs, &Rot);
            pEm->anim.w = 0x3F00;
            Snd_se_enem(0, pEm);
        case 3:
            Joint_move(pEm, Kan, Seq, 0x40);
            if (((pEm->anim.w >> 8) & 0xFF) == 0) {
                *(s16 *)&pEm->Routine_2 = 0;
            }
            break;
    }
}

void Em3b_Move_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Flg_ck(G.Room_flg, EM3B_ROOM_FLG_FREEZE) == 0) {
        if (pEm->Routine_2 == 0) {
            pEm->Routine_2 = 1;
            pEm->Spd.v.y = 40;
            pEm->Cdir.z = 0x200;
            pEm->Spd.v.z = 0;
            pEm->Spd.v.x = 0;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Type &= ~EM_TYPE_NO_TARGET;
        }
        if (pEm->Spd.v.y < 600) {
            pEm->Spd.v.y += 40;
        }
        Add_speedXYZ(pEm, 0, -pEm->Cdir.z);
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->M.t.y = pEm->Ground;
            pEm->Cdir.z = 0;
            pEm->Routine_1 = 0;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            Snd_se_enem(1, pEm);
        }
        Joint_move(pEm, Kan, Seq, 0x80);
    }
}

/* One of kind 2, placed with EM_TYPE_NO_TARGET and _AIM_LAST, which makes young ones where the player stands: runs
   move_oya_tbl by Routine_2. */
void Em3b_Move_oya(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_oya_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Ck_total(pEm);
}

/* Once Sce_free0 is set, counts down some 300 frames, 11 at a time while the player walks and 16 while they run,
   then makes 2 or 5 young where they stand. */
void Em3b_mv_oya00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    EM3B_FREE *pFp = &pEm->Free.em3b;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Timer0 = 300 - (Rnd() & 0x1F);
    }
    if (pEm->Sce_free0 != 0) {
        if ((*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x01010000 ||
            (*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x01030000) {
            pEm->Timer0 -= 10;
        } else if ((*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x01020000) {
            pEm->Timer0 -= 15;
        }
        if (--pEm->Timer0 <= 0 || pTg->Life < 0) {
            if ((0x5335 >> (Rnd() & 0xF)) & 1) {
                pFp->Em_keep = ((0x990 >> (Rnd() & 0xF)) & 1) ? 5 : 2;
                pFp->Keep_x = pTg->M.t.x;
                pFp->Keep_z = pTg->M.t.z;
                *(s16 *)&pEm->Routine_2 = 0x100;
            }
            pEm->Timer0 = 0;
        }
    }
}

/* Makes Em_keep young ones (kind 1, with EM_TYPE_NO_TARGET and _AIM_LAST) around Keep_x, Keep_z, some with a frame
   or two between them, then goes on to the next step. */
void Em3b_mv_oya10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3B_FREE *pFp = &pEm->Free.em3b;
    ENEMY_WORK *pWk;
    s32 x;

    if (pEm->Routine_3 == 0) {
        while ((u8)--pFp->Em_keep != 0xFF) {
            x = pFp->Keep_x + ((Rnd() & 0xF) - 7) * 16;
            pWk = Set_child(pEm, 0x6001, x, pFp->Keep_z + ((Rnd() & 0xF) - 7) * 16);
            if (pWk == NULL) {
                break;
            }
            pWk->Spd.v.x = pFp->Keep_x;
            pWk->Spd.v.z = pFp->Keep_z;
            pEm->Timer0 = set_int_tbl[Rnd() & 7];
            if (pEm->Timer0 != 0) {
                pEm->Routine_3 = 1;
                return;
            }
        }
        pEm->Routine_3 = 0;
        pEm->Routine_2++;
    } else if (--pEm->Timer0 == 0) {
        pEm->Routine_3 = 0;
    }
}

/* The last step of move_oya_tbl: back to the wait (Em3b_mv_oya00). */
void Em3b_mv_oya20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    *(s16 *)&pEm->Routine_2 = 0;
}

/* Counts the objects 0x3B into Set_cnt, every 16 frames. */
void Ck_total(ENEMY_WORK *pEm) {
    EM3B_FREE *pFp = &pEm->Free.em3b;

    if (pFp->Ck_cnt == 0) {
        pFp->Set_cnt = Ck_em_id(pEm, 0, 0x3B, 0);
        pFp->Ck_cnt = 15;
    } else {
        pFp->Ck_cnt--;
    }
}

/* Only plays its animation, for one that sits on a wall. */
void Em3b_Move_wall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Joint_move(pEm, Kan, Seq, 0x80);
}

/* Crawls one full circle to one side, then one to the other, and so on. */
void Em3b_Move_loop(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3B_FREE *pFp = &pEm->Free.em3b;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 2;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        pFp->Keep_x = (Rnd() & 1) ? 2 : -2;
        pEm->Timer0 = 0x1000;
    }
    pEm->Cdir.y += pFp->Keep_x;
    Add_speedXZ(pEm, 0);
    Joint_move(pEm, Kan, Seq, 0x80);
    pEm->Timer0 -= 2;
    if (pEm->Timer0 < 0) {
        pFp->Keep_x *= -1;
        pEm->Timer0 = 0x1000;
    }
    if (G.Player.Type == ITEM_R_LAUNCHER) {
        pEm->Atd[0].Ofs_y = pEm->M.t.y;
        pEm->Atd[0].At_h = -pEm->M.t.y;
    } else {
        pEm->Atd[0].Ofs_y = -200;
        pEm->Atd[0].At_h = 200;
    }
}

/* For kind 7: runs move_oya2_tbl by Routine_2, to make young ones at its own place. Its Set_max stays 0, so
   Set_child makes none. */
void Em3b_Move_oya2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_oya2_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Ck_total(pEm);
}

/* Waits until the script sets Sce_free0, clears it and asks for five young ones at its own place. */
void Em3b_mv_oya200(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3B_FREE *pFp = &pEm->Free.em3b;

    if (pEm->Sce_free0 != 0) {
        pEm->Sce_free0 = 0;
        pFp->Em_keep = 5;
        pFp->Keep_x = pEm->M.t.x;
        pFp->Keep_z = pEm->M.t.z;
        *(s16 *)&pEm->Routine_2 = 0x100;
    }
}

/* The last step of move_oya2_tbl: back to the wait (Em3b_mv_oya200). */
void Em3b_mv_oya220(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    *(s16 *)&pEm->Routine_2 = 0;
}

void Em3b_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em3b_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    KAGE_WORK *pKage = pEm->pKage_work;
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0;
        Joint_move(pEm, Kan, Seq, 0x80);
        Set_blood_em3b(pEm, 0, dieblood_type_tbl_em3b[pEm->Routine_1 - 1]);
        Kage_work_color_set(pKage, 0xAF4FAF00);
        if (pEm->Free.em3b.Flgset != 0) {
            Em_dead_flg_on(pEm);
        }
        pEm->Timer0 = 0x1000;
        for (i = 0; i < 3; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr->Free.color.Color1 = 0x400000;
            pP_ptr->Free.color.Color2 = 0x10101000;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH | PARTS_BE_SCALE;
        }
    } else {
        for (i = 0; i < 3; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Size.y = pEm->Timer0;
        }
        pEm->Timer0 -= 0x200;
        pKage->Half_z += 0x20;
        pKage->Half_x += 0x10;
        if (pEm->Timer0 < 0x100) {
            pEm->Timer0 = 0x1000;
            *(s32 *)&pEm->Routine_0 = (pEm->Routine_1 << 16) + 0x7000000;
        }
    }
}

void Em3b_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em3b_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    KAGE_WORK *pKage = pEm->pKage_work;
    u32 i;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = die_time_tbl[pEm->Routine_1 - 1];
    case 1:
        if (!(G.Stop_flg & STOP_PLAYER)) {
            if (--pEm->Timer0 == 0) {
                pEm->Routine_2 = 2;
                pEm->Timer0 = 0x1000;
            }
        }
        break;
    case 2:
        if (!(G.Stop_flg & STOP_PLAYER)) {
            for (i = 0; i < 3; i++) {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Size.x = pP_ptr->Size.z = pEm->Timer0;
            }
            pEm->Timer0 -= 0x80;
            if (pEm->Timer0 < 0) {
                pEm->Timer0 = 0;
            }
            if (pKage->Half_z != 0) {
                pKage->Half_z -= 4;
                if (pKage->Half_z <= 0) {
                    pKage->Half_z = 0;
                }
            }
            if (pKage->Half_x != 0) {
                pKage->Half_x -= 12;
                if (pKage->Half_x <= 0) {
                    if (pEm->Free.em3b.No_atck != 0) {
                        G.Room_enemy_flg &= ~EM3B_ROOM_ATTACK_TAKEN;
                    }
                    pKage->Be_flg = 0;
                    Kill_enemy_work(pEm);
                }
            }
        }
        break;
    }
}

/* Starts effect blood_id_tbl_em3b[type] at a part's place, facing the player. */
void Set_blood_em3b(ENEMY_WORK *pEm, u8 parts, u8 type) {
    EM3B_BLOOD_TBL *tbl = &blood_id_tbl_em3b[type];
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    SVECTOR Sv;
    s32 dir;
    PARTS_W *pP_ptr;
    s32 Id;

    dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
    pP_ptr = &pEm->pSin_parts_ptr[parts];
    Id = tbl->Id & BLOOD_ESP_NO_MASK;
    Sv.x = pP_ptr->Workm.t.x;
    Sv.y = pP_ptr->Workm.t.y;
    Sv.z = pP_ptr->Workm.t.z;
    Esp_call((Id << 24) | ((tbl->Type + tbl->Pal) << 16) | tbl->Zoom, dir,
                         &gIdentityMatrix, &Sv);
}

/* Called by nothing. Puts the player (pl 0) or the partner into routine 2, entry dir. */
void Em3b_Pl_to_dmg(u32 pl, u8 dir) {
    ENEMY_WORK *pPl;

    if (pl != 0) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
    pPl->Damage_cnt |= DAMAGE_NO_HIT;
}

/* Makes one more enemy 0x3B at Px, Pz with its own height; NULL when Set_max of them are out or no slot is free. */
ENEMY_WORK *Set_child(ENEMY_WORK *pEm, u32 Type, s32 Px, s32 Pz) {
    EM3B_FREE *pFp = &pEm->Free.em3b;
    ENEMY_WORK *pWk;

    if (pFp->Set_cnt < pFp->Set_max) {
        pWk = Set_enemy_work(0x3B);
        if (pWk != NULL) {
            if (pEm->Be_flg & EM_BE_SE_SECOND_HALF) {
                pWk->Be_flg |= EM_BE_SE_SECOND_HALF;
            }
            pWk->Type = Type;
            pWk->M.t.x = Px;
            pWk->M.t.y = pEm->M.t.y;
            pWk->M.t.z = Pz;
            pFp->Set_cnt++;
            return pWk;
        }
    }
    return NULL;
}
