#include "common.h"
#include "game.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "em31.h"
#include "em_life.h"

void Em31_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Move_type02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv00_br(ENEMY_WORK *pEm);
void Em31_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv01_br(ENEMY_WORK *pEm);
void Em31_mv01_br1(ENEMY_WORK *pEm);
void Em31_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv02_br(ENEMY_WORK *pEm);
void Em31_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv03_br(ENEMY_WORK *pEm);
void Em31_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv04_br(ENEMY_WORK *pEm);
void Em31_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv05_br(ENEMY_WORK *pEm);
void Em31_mv05_br1(ENEMY_WORK *pEm);
void Em31_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv06_br(ENEMY_WORK *pEm);
void Em31_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv07_br(ENEMY_WORK *pEm);
void Em31_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv08_br(ENEMY_WORK *pEm);
void Em31_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv09_br(ENEMY_WORK *pEm);
void Em31_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv0a_br(ENEMY_WORK *pEm);
void Em31_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv0b_br(ENEMY_WORK *pEm);
void Em31_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_mv0c_br(ENEMY_WORK *pEm);
void Em31_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_core_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em31_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em31_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

ObjMoveFunc Em31_routine_0[] = {
    Em31_Init,
    Em31_Move,
    Em31_Damage,
    Em31_Die,
    Em31_Scenario,
    NULL,
    NULL,
    Em31_Dead,
};

s8 Em31_iki[] = {
    12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96,
    97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85, 83, 80, 78,
    75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7,
    0, -6, -15, -11, -26, -30, -32, -34, -35, -35, -34, -31, -25, -20, -10, 0,
};

s8 Em31_me_tate = 0;

s8 Em31_me_yoko = 0;

s16 Em31_me_tate_mv = 0;

s16 Em31_me_yoko_mv = 0;

s16 Em31_me_tate_a = 0;

s16 Em31_me_yoko_a = 0;

s8 Em31_me_tate_d = 0;

s8 Em31_me_yoko_d = 0;

ObjMoveFunc Em31_Move_type[] = {
    Em31_Move_type00,
    Em31_Move_type01,
    Em31_Move_type02,
    Em31_Move_type00,
};

ObjFunc Em31_mv_br_type00[] = {
    Em31_mv00_br,
    Em31_mv01_br,
    Em31_mv02_br,
    Em31_mv03_br,
    Em31_mv04_br,
    Em31_mv05_br,
    Em31_mv07_br,
    Em31_mv0a_br,
    Em31_mv0b_br,
    Em31_mv0c_br,
};

ObjMoveFunc Em31_mv_type00[] = {
    Em31_mv00,
    Em31_mv01,
    Em31_mv02,
    Em31_mv03,
    Em31_mv04,
    Em31_mv05,
    Em31_mv07,
    Em31_mv0a,
    Em31_mv0b,
    Em31_mv0c,
};

ObjFunc Em31_mv_br_type01[] = {
    Em31_mv00_br,
    Em31_mv01_br1,
    Em31_mv06_br,
    NULL,
    Em31_mv06_br,
    Em31_mv05_br1,
    Em31_mv07_br,
};

ObjMoveFunc Em31_mv_type01[] = {
    Em31_mv00,
    Em31_mv01,
    Em31_mv06,
    NULL,
    Em31_mv06,
    Em31_mv05,
    Em31_mv07,
};

ObjFunc Em31_mv_br_type02[] = {
    Em31_mv08_br,
    Em31_mv09_br,
};

ObjMoveFunc Em31_mv_type02[] = {
    Em31_mv08,
    Em31_mv09,
};

s16 Em31_mv08_pod[][2] = {
    { -25056, -22878 },
    { -20574, -23130 },
    { -16020, -23040 },
    { -25020, -25344 },
    { -22014, -25200 },
    { -15948, -25596 },
};

/* never read */
u8 Em31_mv08_no[2][4] = {
    { 0, 1, 2, 3 },
    { 0, 2, 1, 3 },
};

u8 Em31_Dm_cnt[] = {
    1, 4, 4, 3, 0xA, 0x14, 6, 0xA, 8, 0x14, 8, 3, 2, 0x14, 1, 0,
    0x14, 2, 0, 0,
};

ObjMoveFunc Pldamage_Em31_tbl[] = {
    Em31_pldm00,
    Em31_pldm00,
};

ObjMoveFunc Pldie_Em31_tbl[] = {
    Em31_pldie00,
};

void (*Em31_core_me_sa_tbl[])(ENEMY_WORK *pEm, PARTS_W *pP_ptr) = {
    Em31_core_mv00,
    Em31_core_mv01,
    Em31_core_mv02,
};

/* The object's frame: its timers, its life coming back a point every 8 frames while life_timer lasts, the breathing
   (EM31_ETC_BREATHING), its routine, the turn of part 3 to the player, the eye, its sounds and its collision. */
void Em131(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR Dv;
    s16 Max_life[2] = { 0x1F4, 0 };
    s16 Dir;
    PARTS_W *pP_ptr;

    Dv = *(VECTOR *)&G.Player.M.t;
    Root_ck(pEm, &Dv.v, 0, 0);
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Free.em31.Etc_flg & EM31_ETC_DM_DECAY) {
            if (--pEm->Free.em31.Dm_timer0 == 0xFF) {
                if (pEm->Free.em31.Dm_cnt != 0) {
                    pEm->Free.em31.Dm_cnt--;
                }
                pEm->Free.em31.Dm_timer0 = 0xF;
                if (pEm->Free.em31.Dm_cnt == 0) {
                    pEm->Free.em31.Etc_flg &= ~EM31_ETC_DM_DECAY;
                }
            }
        }
        if (pEm->Life <= 500 && pEm->Free.em31.life_timer != 0) {
            pEm->Free.em31.life_timer--;
        }
        if (!(G.System_flg & SYS_EASY)) {
            if (--pEm->Free.em31.plus_life == 0xFF && pEm->Free.em31.life_timer != 0) {
                pEm->Free.em31.plus_life = 7;
                if (pEm->Life > 0 && pEm->Life < Max_life[pEm->Type & EM31_TYPE_SHAPE_2]) {
                    pEm->Life++;
                }
            }
        }
        if (pEm->Free.em31.At_timer != 0) {
            pEm->Free.em31.At_timer--;
        }
        if (pEm->Free.em31.Fire_c != 0) {
            pEm->Free.em31.Fire_c--;
        }
        if (pEm->Free.em31.Etc_flg & EM31_ETC_BREATHING) {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em31_iki[pEm->Free.em31.Iki_timer] * 0x10;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->pSa_dat_head[3].weight -= (1 - (pEm->Free.em31.Iki_timer & 1) * 2) << 7;
            pP_ptr->pSa_dat_head[4].weight += (1 - (pEm->Free.em31.Iki_timer & 1) * 2) << 7;
            Sa_parts_allmv(pEm, pP_ptr);
            pEm->Free.em31.Iki_timer = (pEm->Free.em31.Iki_timer + 1) & 0x3F;
            if (pEm->Free.em31.Iki_timer & 0x10) {
                Em31_me_tate_d = 7 - Rnd() % 15;
                Em31_me_yoko_d = 7 - Rnd() % 15;
            }
        }
        Em31_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Em31_mgdm(pEm);
        pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
        Rot_neck_em_n(pEm, pEm->Cdir.y, &Dir);
        Dir &= 0xFFF;
        if (Dir > 0x800) {
            Dir -= 0xFFF;
        }
        pP_ptr = &pEm->pSin_parts_ptr[3];
        pP_ptr->Cdir.y += Dir;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr->Cdir.y -= Dir;
        Em31_core_me_mv(pEm, &pEm->pSin_parts_ptr[4]);
        Em31_core_me_sa(pEm, &pEm->pSin_parts_ptr[4]);
        Em_seq_sound(pEm);
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    }
}

void Em31_after(void) {

}

void Pldamege_Em231(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em131(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* Sets the object up: life, eye, hit box, shadow and the poses of its parts, then the first routine by its kind
   (Type & EM_TYPE_NUMBER_MASK): 2 and 3 start hidden. */
void Em31_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    /* the function never reads it */
    u8 tmp[15] = { 0xE, 0x13, 0x16, 0x18, 0x19, 0x1A, 0x1B, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x2A, 0x32 };
    PARTS_W *pP_ptr;
    u32 i;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Life = 700;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = 600;
    }
    pEm->Neck_no = 3;
    pEm->D_life_u = 0;
    pEm->D_life_c = 0;
    pEm->D_life_d = 0;
    pEm->Neck_flg = 0;
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Free.neck.Add_dir_y = 0x20;
    pP_ptr->Free.neck.Add_dir_z = 0x20;
    pP_ptr->Free.neck.L_rot_y = 0x264;
    pP_ptr->Free.neck.L_rot_z = 0x138;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pEm->Free.em31.plus_life = 5;
    pEm->Free.em31.life_timer = 2000;
    pEm->Free.em31.Dm_timer0 = 0;
    pEm->Free.em31.Dm_cnt = 0;
    pEm->Free.em31.At_timer = 0;
    pEm->Free.em31.Iki_timer = 0;
    pEm->Free.em31.Me_r_0 = 0;
    pEm->Free.em31.Me_r_1 = 0;
    pEm->Free.em31.Yane_cnt = 0;
    pEm->Free.em31.Yane_no = 0;
    pEm->Free.em31.ikaku_num = 0;
    Em31_me_tate = 0;
    Em31_me_yoko = 0;
    Em31_me_tate_mv = 0;
    Em31_me_yoko_mv = 0;
    Em31_me_tate_a = 0;
    Em31_me_yoko_a = 0;
    Em31_me_tate_d = 0;
    Em31_me_yoko_d = 0;
    pEm->nOba = 1;
    pEm->Free.em31.Etc_flg = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].At_h = 1500;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    pEm->Atd[0].At_w = 900;
    pEm->Eff_at_r = 800;
    pEm->Atd[0].At_d = 900;
    pEm->Atd[0].W = 900;
    pEm->Atd[0].D = 900;
    pEm->Atd[0].Ofs_z = 0;
    pEm->anim.w = 0;
    Joint_move(pEm, Kan, Seq, 0x100);
    Kage_work_set(&pEm->pKage_work, 0, 0x03200384, 0, &pEm->pSin_parts_ptr->Workm.t);
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em231;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em131;
    pEm->Be_flg |= EM_BE_NOT_PUSHED;
    pP_ptr = pEm->pSin_parts_ptr;
    i = 18;
    do {
        pP_ptr->Poly_rgb.w = 0x808080;
        pP_ptr++;
    } while (--i != 0);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head[3].weight = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head[3].weight = 0;
    pP_ptr->pSa_dat_head[4].weight = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pEm->Routine_1 = 7;
    pEm->anim.w = 0x13000000;
    Joint_move(pEm, Kan, Seq, 0x100);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head[3].weight = 0x1000;
    pP_ptr->pSa_dat_head[4].weight = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->pSa_dat_head[3].weight = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[6];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0x800, 0x200, 0x800);
    pP_ptr = &pEm->pSin_parts_ptr[7];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0x800, 0x200, 0x800);
    pP_ptr = &pEm->pSin_parts_ptr[8];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0x800, 0x200, 0x800);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0x1000, 0x200, 0x1000);
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == EM31_TYPE_ARM_FROM_ABOVE) {
        pEm->Timer0 = 60;
        pEm->Life = 5000;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pEm->Free.em31.Yane_no |= (Rnd() & 1) << 4;
        pEm->pKage_work->Be_flg = 0;
        pEm->Routine_1 = 0;
        pEm->Routine_2 = 3;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 18;
        do {
            pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pP_ptr++;
        } while (--i != 0);
        pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_SCALE;
        pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_BE_SCALE;
        pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_SCALE;
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == 3) {
        pEm->Life = 5000;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->pKage_work->Be_flg = 0;
        pEm->Routine_1 = 9;
        pEm->Routine_2 = 0;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 18;
        do {
            pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pP_ptr++;
        } while (--i != 0);
        pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_SCALE;
        pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_BE_SCALE;
        pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_SCALE;
    }
}

void Em31_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em31_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
}

void Em31_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em31_mv_br_type00[pEm->Routine_1](pEm);
    Em31_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

void Em31_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em31_mv_br_type01[pEm->Routine_1](pEm);
    Em31_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

void Em31_Move_type02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em31_mv_br_type02[pEm->Routine_1](pEm);
    Em31_mv_type02[pEm->Routine_1](pEm, Kan, Seq);
}

/* Goes straight to the walk (Routine_1 1). */
void Em31_mv00_br(ENEMY_WORK *pEm) {
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x320);
    pEm->Routine_1 = 1;
}

/* Stands and plays animation 0. Em31_mv00_br leaves it before its first frame. */
void Em31_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x1F00;
        pEm->Routine_2 = 1;
        pEm->Timer3 = 1;
        pEm->Timer2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x80);
        break;
    }
}

/* Before Em31_mv01: changes shape (6) when Life is under 100 or life_timer is out. Else steps back (5), swings (2,
   8) or grabs (4) by distance; a weak player is threatened first (3), twice at most. */
void Em31_mv01_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 Ck = 0;
    u32 LL = pEm->L_pl;
    s16 Dir0 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x4C8);
    s16 Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x270);
    s16 Dir2 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);

    if (pEm->Free.em31.life_timer == 0 || pEm->Life < 100) {
        pEm->Type = EM31_TYPE_SHAPE_2;
        *(s32 *)&pEm->Routine_0 = 0x01060000;
        return;
    }
    if (Dir2 == 0 && LL < 1500) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
        pEm->Timer0 = 40;
        return;
    }
    if (pEm->Free.em31.At_timer == 0 && G.Player.Damage_cnt == 0 && Dir2 == 0 && LL < 3400 && LL > 2500) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
        Ck = 1;
    }
    if (LL < 2500 && Dir0 == 0 && G.Player.Damage_cnt == 0 && pEm->Free.em31.At_timer < 10) {
        *(s32 *)&pEm->Routine_0 = 0x01040000;
        Ck = 1;
    }
    if (pEm->Free.em31.At_timer != 0 && G.Player.Damage_cnt == 0 && Dir1 == 0 && LL < 3400 &&
        (G.Room_player_flg & ROOM_PL_LOUD_STEP) && !(Rnd() & 3)) {
        *(s32 *)&pEm->Routine_0 = 0x01080000;
        Ck = 1;
    }
    if (G.Player.Life != 0 && G.Player.Life < 60 && Ck == 1) {
        if (++pEm->Free.em31.ikaku_num < 3) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
            return;
        }
        pEm->Free.em31.ikaku_num = 0;
    }
}

/* The same for the second shape (Type 1): steps back (5) from a player within 1500, slashes (2) at one ahead within
   3000. */
void Em31_mv01_br1(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;
    s16 Dir1;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x270);
    if ((s16)Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) == 0 && LL < 1500) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
    }
    if (pEm->Free.em31.At_timer == 0 && G.Player.Damage_cnt == 0 && Dir1 == 0 && LL < 3000) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
    }
}

/* Walks to Dest_x/z, a little faster outside the area of the current cut. The second shape (Type 1) has another
   walk and turns more slowly. */
void Em31_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01001F00;
        if (pEm->Type & EM31_TYPE_SHAPE_2) {
            pEm->anim.w = 0x02001F00;
        }
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        /* fallthrough */
    case 1:
        if (!(pEm->Type & EM31_TYPE_SHAPE_2)) {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338) != 0) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x30);
            }
        } else {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338) != 0) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            }
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (pEm->anim.b[2] >= 0x10) {
            pEm->Spd.v.x >>= 1;
        }
        if (Hit_ck_point4(&pEm->M.t, G.Cccut) == 0) {
            pEm->Spd.v.x += 0x14;
        }
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            pEm->Timer0++;
            if ((pEm->Type & EM31_TYPE_SHAPE_2) && (Rnd() & 1)) {
                Snd_se_enem(9, pEm);
            }
            if (!(pEm->Type & EM31_TYPE_SHAPE_2) && !(pEm->Timer0 & 1)) {
                Snd_se_enem(0xD, pEm);
            }
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

void Em31_mv02_br(ENEMY_WORK *pEm) {

}

/* Swings the claws, a second time when the player is still within 3000: Pl_life_down 20 each. Broken off when the
   player gets away early; claws in a wall give sparks (effect 1). */
void Em31_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    s16 Dir;
    u8 Ck;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x06000F00;
        pEm->Routine_2 = 1;
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Timer3 = 0;
        pEm->Timer2 = 0;
        pEm->Timer1 = 0;
        if (G.Player.Life > 60) {
            pEm->anim.b[1] = 0xF;
            Spd_get(pEm, Kan, Seq, 0);
        }
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (pEm->anim.b[2] != 0) {
            pEm->Spd.v.x >>= 1;
            pEm->Spd.v.z >>= 1;
        }
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em31.At_timer = 0x14;
            pEm->Free.em31.Etc_flg &= ~EM31_ETC_NO_FLINCH;
        }
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] >= 6 && pEm->anim.b[1] <= 18 && pEm->Timer3 == 0) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
            if (pEm->L_pl >= 0xED9 ||
                Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x590) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Free.em31.At_timer = 0xA;
            }
        }
        if (pEm->anim.b[1] == 0x28 && pEm->L_pl < 3000 && pEm->Timer3 == 0) {
            pEm->anim.w = 0x07000F00;
            pEm->Timer3 = 1;
            if ((G.Player.Damage_cnt & DAMAGE_NO_HIT) && G.Player.Life > 0) {
                G.Player.Damage_cnt = 0;
            }
        }
        if (*pEm->pNow_seq & EM31_SEQ_HIT_MASK) {
            pEm->Free.em31.Etc_flg |= EM31_ETC_NO_FLINCH;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            if (pEm->Timer3 != 0) {
                if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) != 0) {
                    pEm->Cdir.y += 0x80;
                }
            }
            Sv0.y = -0x12C;
            Sv0.x = 0;
            Sv0.z = 0;
            Sv1.x = 0;
            Sv1.y = 0x190;
            Sv1.z = 0;
            Em31_hand(pEm, &M);
            if (L_pos_ckXZM(&M, &G.Player.M.t, 0x4B0U, &Sv0) != 0 ||
                L_pos_ckXZM(&M, &G.Player.M.t, 0x4B0U, &Sv1) != 0) {
                if (G.Player.Damage_cnt == 0) {
                    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z) - 0x400;
                    Ck = ((G.Player.Cdir.y - Dir + 0x400) & 0xFFF) < 0x800;
                    if (pEm->Timer3 != 0) {
                        Ck ^= 1;
                    }
                    Pl_life_down(0x14, 1);
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(s32 *)&G.Player.Routine_0 = ((Ck | 2) << 16) + 0x02000000;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer2 = 6;
                    pEm->Free.em31.Etc_flg &= ~EM31_ETC_DM_NOT_COUNTED;
                    Snd_se_enem(3, pEm);
                    Em31_Tume_color(pEm);
                    rumble_add_motor0(8, 0);
                    rumble_add_motor1(8, 0xFA, 4);
                }
            }
            Sv0.x = 0;
            Sv0.y = 0x3E8;
            Sv0.z = 0;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            M.t.x += Sv0.x;
            M.t.y += Sv0.y;
            M.t.z += Sv0.z;
            Sca_get_ground(&M.t, 0x258, SCA_ID_STOPS_PLAYER, 1);
            if (Ground_in_flg != 0) {
                pP_ptr = &pEm->pSin_parts_ptr[6];
                Sv0.x = 0;
                Sv0.y = 0x3E8;
                Sv0.z = 0;
                pP_ptr->Workm = M;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.x -= (Rnd() & 0x7F) - 0x40;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.y -= Rnd() - 0x80;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.z -= (Rnd() & 0x7F) - 0x40;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                if (pEm->Timer1 == 0) {
                    Snd_se_enem(7, pEm);
                    pEm->Timer1 = 7;
                }
            }
        }
        G.Status_flg &= ~STATUS_QUAKE_SMALL;
        if (pEm->Timer1 != 0) {
            pEm->Timer1--;
            G.Status_flg |= STATUS_QUAKE_SMALL;
        }
        if (pEm->Timer2 != 0) {
            pEm->Timer2--;
            Em31_hand(pEm, &M);
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0x4E8 - Rnd() * 2;
            Sv0.z = 0x100 - Rnd() * 2;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Workm = M;
            Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0;
            Sv0.z = 0x100 - Rnd() * 2;
            Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
        }
        break;
    }
}

/* Before Em31_mv03: the change of shape comes first (6). Grabs (4) a player who comes at it within 1500, and walks
   (1) when the player is gone. */
void Em31_mv03_br(ENEMY_WORK *pEm) {
    u32 LL;
    s16 Dir2;

    if (pEm->Free.em31.life_timer == 0 || pEm->Life < 100) {
        pEm->Type = EM31_TYPE_SHAPE_2;
        *(s32 *)&pEm->Routine_0 = 0x01060000;
        return;
    }
    LL = pEm->L_pl;
    Dir2 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    if (G.Player.Damage_cnt == 0 && pEm->anim.b[1] > 10 && Dir2 == 0 && LL < 1500) {
        if (G.Player.Spd.v.x > 0 && !Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
            pEm->Free.em31.ikaku_num = 0;
        }
        if (G.Player.Spd.v.x < 0 && Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
            pEm->Free.em31.ikaku_num = 0;
        }
    }
    if ((Dir2 != 0 || LL > 5000) && pEm->anim.b[1] > 25) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        pEm->Free.em31.At_timer = 0xA;
    }
}

/* Threatens the player. At the end, with the player within 3400, it swings (Em31_mv02) three times in four;
   otherwise it only starts the swing and walks on. */
void Em31_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0; // never used
    SVECTOR Sv1;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x17000F00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x3C;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[2] != 0) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            if (pEm->L_pl < 3400) {
                if (!(Rnd() & 3)) {
                    pEm->anim.w = 0x06000F00;
                    pEm->Routine_2 = 3;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01020000;
                }
                return;
            }
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em31.At_timer = 0xF;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 3:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] == 0x12) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em31.At_timer = 0xF;
        }
        break;
    }
}

void Em31_mv04_br(ENEMY_WORK *pEm) {

}

/* Grabs the player with the left hand and moves them with it. With Life 20 or less they are killed there; otherwise
   they are let go and get the claws (Pl_life_down 15), or a swing (Em31_mv02) one time in four. */
void Em31_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    PARTS_W *pP_ptr;

    pEm->Free.em31.Etc_flg |= EM31_ETC_NO_FLINCH;
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x5000F00;
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 = 1;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            pEm->Timer3 = 0;
            pEm->Timer2 = 0;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Routine_2 = 2;
                if (G.Player.Life > 20) {
                    pEm->Routine_2 = 5;
                    pEm->Timer2 = 0;
                    if (((Rnd() >> (Rnd() & 3)) & 3) == 0) {
                        *(s32 *)&pEm->Routine_0 = 0x01020000;
                    }
                }
                if (pEm->Timer3 == 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                    pEm->Free.em31.At_timer = 15;
                }
            }
            Add_speedXZ(pEm, 0);
            Em31_hand_left(pEm, &M);
            pEm->pSin_parts_ptr[9].Workm = M;
            if ((*pEm->pNow_seq & EM31_SEQ_HIT_MASK) && pEm->Timer3 == 0) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);
                Sv0.x = 0;
                Sv0.y = 0;
                Sv0.z = 0;
                if (L_pos_ckXZM(&M, &G.Player.M.t, 800, &Sv0) && G.Player.Damage_cnt == 0) {
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(s32 *)&G.Player.Routine_0 = 0x5000000;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer3 = 1;
                    pEm->Free.em31.Etc_flg &= ~EM31_ETC_DM_NOT_COUNTED;
                    Snd_se_enem(8, pEm);
                    rumble_add_motor0(2, 0);
                    rumble_add_motor1(15, 120, 0);
                }
            }
            if (pEm->Timer3 != 0 && (*pEm->pNow_seq & EM31_SEQ_HIT_MASK)) {
                G.Player.M.t.x = M.t.x;
                G.Player.M.t.z = M.t.z;
                if (!(pEm->anim.b[1] & 3)) {
                    Esp_call(0x30B17D0, pEm->Cdir.y, &G.Player.pSin_parts_ptr[4].Workm, NULL);
                    Esp_call(0x30B17D0, pEm->Cdir.y, &G.Player.pSin_parts_ptr[7].Workm, NULL);
                }
            }
            if (!(*pEm->pNow_seq & EM31_SEQ_HIT_MASK) && pEm->Timer3 != 0 && pEm->Timer2 == 0) {
                G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Be_flg &= ~EM_BE_PASS_EACH_OTHER;
                *(s32 *)&G.Player.Routine_0 = 0x1000000;
                G.Player.Be_flg &= ~EM_BE_PASS_EACH_OTHER;
            }
            if (!(*pEm->pNow_seq & EM31_SEQ_HIT_MASK) && pEm->Timer3 != 0) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x40);
            }
            break;
        case 2:
            pEm->anim.w = 0x9000700;
            pEm->Routine_2 = 3;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x800);
            G.Player.pEnemy_ptr = pEm;
            Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
            *(s32 *)&G.Player.Routine_0 = 0x6000000;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Be_flg |= EM_BE_PASS_EACH_OTHER;
            G.Player.Be_flg |= EM_BE_PASS_EACH_OTHER;
            G.Player.Cdir.y = pEm->Cdir.y + 0x800;
            G.System_flg |= SYS_CRITICAL_DEATH;
            Pl_life_down(500, 0);
        case 3:
            Null_pos_set(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                pEm->anim.w = 0x17000F00;
                pEm->Routine_2 = 4;
            }
            if (pEm->anim.b[1] == 6) {
                Snd_se_enem(5, pEm);
                Em31_Tume_color(pEm);
            }
            Em31_hand(pEm, &M);
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Workm = M;
            if (pEm->anim.b[1] >= 7 && !(pEm->anim.b[1] & 3)) {
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0x148 - Rnd();
                Sv0.z = 0x100 - Rnd() * 2;
                Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            }
            break;
        case 4:
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->anim.b[2] = 15;
            }
            break;
        case 5:
            pEm->anim.w = 0x9010700;
            pEm->Routine_2 = 6;
            pEm->Timer3 = 0;
            Spd_get(pEm, Kan, Seq, 0);
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            pEm->Timer2 = 0;
            pEm->Timer1 = 0;
        case 6:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Free.em31.At_timer = 30;
                pEm->Free.em31.Etc_flg &= ~EM31_ETC_NO_FLINCH;
                if (pEm->Timer3 != 0) {
                    pEm->Free.em31.At_timer = (Rnd() & 7) + 10;
                }
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            }
            Add_speedXZ(pEm, 0);
            Em31_hand(pEm, &M);
            if (*pEm->pNow_seq & EM31_SEQ_HIT_MASK) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
                Sv0.x = 0;
                Sv0.y = 0;
                Sv0.z = 0;
                Sv1.x = 0;
                Sv1.y = 500;
                Sv1.z = 0;
                if ((L_pos_ckXZM(&M, &G.Player.M.t, 800, &Sv0) ||
                    L_pos_ckXZM(&M, &G.Player.M.t, 800, &Sv1)) && G.Player.Damage_cnt == 0) {
                    Pl_life_down(15, 1);
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(s32 *)&G.Player.Routine_0 = 0x2020000;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer2 = 5;
                    pEm->Free.em31.Etc_flg &= ~EM31_ETC_DM_NOT_COUNTED;
                    Snd_se_enem(4, pEm);
                    Em31_Tume_color(pEm);
                    pEm->Timer3 = 1;
                    rumble_add_motor0(8, 0);
                    rumble_add_motor1(8, 250, 4);
                }
                Sv0.x = 0;
                Sv0.y = 1000;
                Sv0.z = 0;
                ApplyMatrixSV(&M, &Sv0, &Sv0);
                M.t.x += Sv0.x;
                M.t.y += Sv0.y;
                M.t.z += Sv0.z;
                Sca_get_ground(&M.t, 600, SCA_ID_STOPS_PLAYER, 1);
                if (Ground_in_flg != 0) {
                    pP_ptr = &pEm->pSin_parts_ptr[6];
                    Sv0.x = 0;
                    Sv0.y = 1000;
                    Sv0.z = 0;
                    pP_ptr->Workm = M;
                    Esp_call(0x1061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.x -= (Rnd() & 0x7F) - 0x40;
                    Esp_call(0x1061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.y -= Rnd() - 0x80;
                    Esp_call(0x1061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.z -= (Rnd() & 0x7F) - 0x40;
                    Esp_call(0x1061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    if (pEm->Timer1 == 0) {
                        Snd_se_enem(7, pEm);
                        pEm->Timer1 = 7;
                    }
                }
            }
            G.Status_flg &= ~STATUS_QUAKE_SMALL;
            if (pEm->Timer1 != 0) {
                pEm->Timer1--;
                G.Status_flg |= STATUS_QUAKE_SMALL;
            }
            if (pEm->Timer2 != 0) {
                pEm->Timer2--;
                Em31_hand(pEm, &M);
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0x4E8 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                pP_ptr = &pEm->pSin_parts_ptr[6];
                pP_ptr->Workm = M;
                Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                pP_ptr = G.Player.pSin_parts_ptr;
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0;
                Sv0.z = 0x100 - Rnd() * 2;
                Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
            }
            if (pEm->anim.b[1] == 10 && pEm->Timer3 == 0) {
                pEm->anim.w = 0xB000700;
                pEm->Timer3 = 1;
            }
            break;
    }
}

/* Before Em31_mv05: the change of shape comes first (6). Back to the walk (1) when the player is over 2500 away, a
   grab (4) at one who runs in the last frames. */
void Em31_mv05_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;
    s16 Dir2;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338);
    Dir2 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    if (pEm->Free.em31.life_timer == 0) {
        pEm->Type = EM31_TYPE_SHAPE_2;
        *(s32 *)&pEm->Routine_0 = 0x01060000;
        return;
    }
    if (pEm->Life < 100) {
        pEm->Type = EM31_TYPE_SHAPE_2;
        *(s32 *)&pEm->Routine_0 = 0x01060000;
        return;
    }
    if (Dir2 == 0 && LL > 2500) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
    if (G.Player.Damage_cnt == 0 && pEm->Timer0 < 10 && Dir2 == 0 && LL < 2500 &&
        (G.Room_player_flg & ROOM_PL_LOUD_STEP)) {
        *(s32 *)&pEm->Routine_0 = 0x01040000;
    }
}

/* The same for the second shape (Type 1): back to the walk (1) once the player is ahead and over 2500 away. */
void Em31_mv05_br1(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;

    if ((s16)Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) == 0 && LL > 2500) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
}

/* Steps back from the player, facing them: the walk in reverse for 40 frames. Then it swings (2) or grabs (4) when
   the player is ahead within 3000. */
void Em31_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01001F00;
        if (pEm->Type & EM31_TYPE_SHAPE_2) {
            pEm->anim.w = 0x02001F00;
        }
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x28;
        /* fallthrough */
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
        Spd_get(pEm, Kan, Seq, 1);
        if (pEm->anim.b[2] > 20) {
            pEm->Spd.v.x >>= 1;
        }
        Joint_move(pEm, Kan, Seq, 0x80 | LATE_BACKWARD);
        Add_speedXZ(pEm, 0);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) == 0 &&
                pEm->L_pl < 3000) {
                *(s32 *)&pEm->Routine_0 = 0x01020000;
                if ((Rnd() & 1) || G.Player.Life <= 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01040000;
                }
            }
        }
        break;
    }
}

void Em31_mv06_br(ENEMY_WORK *pEm) {

}

/* The second shape's attack: one of two slashes at random (Pl_life_down 5, called twice). */
void Em31_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (((Rnd() & 1) + 0xC) << 0x18) + 0xF00;
        pEm->Routine_2 = 1;
        pEm->Timer2 = 0;
        /* fallthrough */
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em31.At_timer = 0x14;
            pEm->Free.em31.Etc_flg &= ~EM31_ETC_NO_FLINCH;
        }
        Add_speedXZ(pEm, 0);
        if (*pEm->pNow_seq & EM31_SEQ_HIT_MASK) {
            pEm->Free.em31.Etc_flg |= EM31_ETC_NO_FLINCH;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
            Sv0.x = 0;
            Sv0.y = 0;
            Sv0.z = 0;
            Sv1.x = 0;
            Sv1.y = 0x1F4;
            Sv1.z = 0;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            if ((L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 0x320, &Sv0) != 0 ||
                 L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 0x320, &Sv1) != 0) && G.Player.Damage_cnt == 0) {
                /* sic: life is taken twice, and only the second answer is looked at */
                Pl_life_down(5, 0);
                if (Pl_life_down(5, 0) == PL_LIFE_DEAD) {
                    *(s32 *)&G.Player.Routine_0 = 0x03000000;
                } else {
                    *(s32 *)&G.Player.Routine_0 = 0x02000000;
                }
                G.Player.pEnemy_ptr = pEm;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                pEm->Timer2 = 2;
                Snd_se_enem(6, pEm);
                Em31_Tume_color(pEm);
                rumble_add_motor0(6, 0);
                rumble_add_motor1(8, 0x96, 4);
            }
        }
        if (pEm->Timer2 != 0) {
            pEm->Timer2--;
            Em31_hand(pEm, &M);
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0x274 - Rnd();
            Sv0.z = 0x100 - Rnd() * 2;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Workm = M;
            Esp_call(Rnd() * 4 + 0xC18, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0;
            Sv0.z = 0x100 - Rnd() * 2;
            Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
        }
        break;
    }
}

void Em31_mv07_br(ENEMY_WORK *pEm) {

}

/* Move: mutate. Effects and part poses by anim.b[1], the frame. Its health waits in Timer1 meanwhile and
   comes back as 100 at most. */
void Em31_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    pEm->Free.em31.Dm_cnt = 0;
    pEm->Free.em31.Etc_flg |= EM31_ETC_NO_FLINCH;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x0E000F00;
        pEm->Routine_2 = 1;
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv.x = 0x190;
        Sv.y = 0x64;
        Sv.z = 0;
        Esp_call(0x13D0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        pEm->Neck_flg |= NECK_AHEAD_Y;
        pEm->Timer1 = pEm->Life;
        Snd_se_enem(0xC, pEm);
        G.Status_flg &= ~STATUS_QUAKE_SMALL;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] == 0x1E || pEm->anim.b[1] == 0x23 || pEm->anim.b[1] == 0x32) {
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.x = 0x12C;
            Sv.y = 0;
            Sv.z = 0;
            Esp_call(0x13D0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
        if (pEm->anim.b[1] >= 6 && pEm->anim.b[1] <= 0x18) {
            pP_ptr = &pEm->pSin_parts_ptr[2];
            Sv.x = 0x190;
            Sv.y = -0x2C - Rnd() * 2;
            Sv.z = 0x80 - Rnd();
            Esp_call(0x17B8, Rnd() << 4, &pP_ptr->Workm, &Sv);
            Sv.y = -0x2C - Rnd() * 2;
            Sv.z = 0x80 - Rnd();
            Esp_call(0x117B8, Rnd() << 4, &pP_ptr->Workm, &Sv);
            if (pEm->anim.b[1] == 0xF) {
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x101030;
                pP_ptr->Free.color.Color2 = 0x101020;
            }
        }
        if (pEm->Atd[0].At_w < 0x44C) {
            pEm->Atd[0].At_w += 5;
            pEm->Atd[0].At_d += 5;
            pEm->Atd[0].W += 5;
            pEm->Atd[0].D += 5;
        }
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->pSa_dat_head[4].weight -= (pEm->anim.b[1] & 1) << 7;
        if (pEm->anim.b[1] >= 0x3D && pEm->anim.b[1] <= 0x5B) {
            pP_ptr->pSa_dat_head[4].weight += 0x40;
            pP_ptr->pSa_dat_head[3].weight += 0x80;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr->pSa_dat_head[4].weight += (pEm->anim.b[1] & 1) << 7;
        if (pEm->anim.b[1] >= 0x15) {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->pSa_dat_head[3].weight += 0x40;
            if (pP_ptr->pSa_dat_head[3].weight > 0x1000) {
                pP_ptr->pSa_dat_head[3].weight = 0x1000;
                pEm->Free.em31.Etc_flg |= EM31_ETC_BREATHING;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }
        if (pEm->anim.b[1] >= 0x15 && pEm->anim.b[1] <= 0x3D && !(pEm->anim.b[1] & 3)) {
            pP_ptr = &pEm->pSin_parts_ptr[2];
            Sv.x = 0x16C - (Rnd() & 0x7F);
            Sv.y = 0xC8;
            Sv.z = 0x16C - (Rnd() & 0x7F);
            Esp_call(0x13D0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            Sv.z = -0xEC - (Rnd() & 0x7F);
            Esp_call(0x13D0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
        if (pEm->anim.b[1] == 0x28) {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            pP_ptr->Free.color.Color1 = 0x101040;
            pP_ptr->Free.color.Color2 = 0x101020;
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em31.At_timer = 0xA;
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
            pEm->Free.em31.Etc_flg &= ~EM31_ETC_NO_FLINCH;
            pEm->Free.em31.Etc_flg |= EM31_ETC_SHAPE_CHANGED;
            pEm->Life = pEm->Timer1;
            if (pEm->Life > 0x64) {
                pEm->Life = 0x64;
            }
            return;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
    pEm->Life = 0x2328;
}

/* Before Em31_mv08: EM31_SCE_ATTACK in Sce_free0 puts it at the point of Em31_mv08_pod that the bits of
   EM31_SCE_POINT_MASK number, and starts the attack (Em31_mv09). */
void Em31_mv08_br(ENEMY_WORK *pEm) {
    s16 i;

    if (pEm->Sce_free0 & EM31_SCE_ATTACK) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        i = pEm->Sce_free0 & EM31_SCE_POINT_MASK;
        pEm->M.t.x = Em31_mv08_pod[i][0];
        pEm->M.t.z = Em31_mv08_pod[i][1];
    }
}

/* Hidden and out of reach: moves every 15 to 30 frames to one of the first three points of Em31_mv08_pod, with a
   random heading, until the script calls it. */
void Em31_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 i;

    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x10000000;
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Timer1 = 5;
        pEm->Routine_2 = 1;
        pEm->Free.em31.Etc_flg |= EM31_ETC_DM_NOT_COUNTED;
        pEm->Type &= ~EM_TYPE_NO_TARGET;
        /* fallthrough */
    case 1:
        if (--pEm->Timer1 == -1) {
            i = Rnd() % 3;
            pEm->M.t.x = Em31_mv08_pod[i][0];
            pEm->M.t.z = Em31_mv08_pod[i][1];
            pEm->Timer1 = (Rnd() & 0xF) + 0xF;
            pEm->Cdir.y = Rnd() * 0x10;
        }
        break;
    case 2:
        pEm->Life = -1;
        pEm->Type |= EM_TYPE_NO_TARGET;
        break;
    case 3:
        pEm->Timer0 = 0xA;
        break;
    }
}

void Em31_mv09_br(ENEMY_WORK *pEm) {

}

/* Move: attack out of hiding: comes down, swings at the player twice and goes back up. */
void Em31_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    MATRIX M;
    PARTS_W *pP_ptr;
    PARTS_W *pO_ptr;

    if ((pEm->Damage_cnt & DAMAGE_TIMER_MASK) && pEm->Routine_2 < 4 && pEm->Routine_2 >= 2) {
        pEm->Routine_2 = 4;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x10000000;
        pEm->Routine_2 = 1;
        pEm->Timer2 = 0;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        Snd_se_enem(3, pEm);
        pEm->pSin_parts_ptr[4].Poly_rgb.w = 0x404040;
        pEm->pSin_parts_ptr[5].Poly_rgb.w = 0x606060;
        /* fallthrough */
    case 1:
        pEm->Cdir.y -= 0x800;
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);
        pEm->Cdir.y += 0x800;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        if (pEm->anim.b[1] == 4) {
            pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        }
        if (pEm->anim.b[1] >= 5 && pEm->anim.b[1] <= 9) {
            pEm->M.t.y += 0x12C;
        }
        if (pEm->anim.b[1] == 8) {
            Snd_se_enem(1, pEm);
        }
        Em31_hand(pEm, &M);
        if (*pEm->pNow_seq & EM31_SEQ_HIT_MASK) {
            Sv0.x = 0;
            Sv0.y = 0;
            Sv0.z = 0;
            if (L_pos_ckXZM(&M, &G.Player.M.t, 0x320U, &Sv0) != 0 && G.Player.Damage_cnt == 0) {
                /* sic: life is taken twice, as in Em31_mv06 */
                Pl_life_down(5, 0);
                if (Pl_life_down(5, 0) == PL_LIFE_DEAD) {
                    *(s32 *)&G.Player.Routine_0 = 0x03000000;
                } else {
                    *(s32 *)&G.Player.Routine_0 = 0x02020000;
                }
                G.Player.pEnemy_ptr = pEm;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                pEm->Timer2 = 5;
                Em31_Tume_color(pEm);
                Snd_se_enem(2, pEm);
                rumble_add_motor0(8, 0);
                rumble_add_motor1(6, 0x96, 4);
            }
        }
        if (pEm->Timer2 != 0) {
            pEm->Timer2--;
            Em31_hand(pEm, &M);
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0x274 - Rnd();
            Sv0.z = 0x100 - Rnd() * 2;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Workm = M;
            Esp_call(Rnd() * 4 + 0xC18, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            pO_ptr = &G.Player.pSin_parts_ptr[8];
            Sv0.x = 0x40 - (Rnd() >> 1);
            Sv0.y = 0x40 - (Rnd() >> 1);
            Sv0.z = 0x40 - (Rnd() >> 1);
            Esp_call((Rnd() * 4) | 0x1000, 0, &pO_ptr->Workm, &Sv0);
        }
        break;
    case 2:
        pEm->Timer0 = 0x14;
        pEm->Routine_2 = 3;
        pEm->anim.w = 0x12000000;
        pEm->Timer2 = 0;
        /* fallthrough */
    case 3:
        if (pEm->anim.b[1] > 20 && pEm->anim.b[1] <= 33) {
            pEm->Cdir.y -= 0x800;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
            pEm->Cdir.y += 0x800;
        }
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            pEm->Routine_2 = 4;
            if (pEm->Sce_free0 & EM31_SCE_LAST_ATTACK) {
                pEm->Routine_2 = 7;
            }
        }
        Em31_hand(pEm, &M);
        if (*pEm->pNow_seq & EM31_SEQ_HIT_MASK) {
            Sv0.x = 0;
            Sv0.y = 0;
            Sv0.z = 0;
            if (L_pos_ckXZM(&M, &G.Player.M.t, 0x1F4U, &Sv0) != 0 && G.Player.Damage_cnt == 0) {
                Pl_life_down(5, 0);
                if (Pl_life_down(2, 0) == PL_LIFE_DEAD) {
                    *(s32 *)&G.Player.Routine_0 = 0x03000000;
                } else {
                    *(s32 *)&G.Player.Routine_0 = 0x02020000;
                }
                G.Player.pEnemy_ptr = pEm;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                pEm->Timer2 = 5;
                Em31_Tume_color(pEm);
                Snd_se_enem(2, pEm);
                rumble_add_motor0(8, 0);
                rumble_add_motor1(6, 0x96, 4);
            }
        }
        if (pEm->Timer2 != 0) {
            pEm->Timer2--;
            Em31_hand(pEm, &M);
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0x274 - Rnd();
            Sv0.z = 0x100 - Rnd() * 2;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Workm = M;
            Esp_call(Rnd() * 4 + 0xC18, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            pO_ptr = &G.Player.pSin_parts_ptr[8];
            Sv0.x = 0x40 - (Rnd() >> 1);
            Sv0.y = 0x40 - (Rnd() >> 1);
            Sv0.z = 0x40 - (Rnd() >> 1);
            Esp_call((Rnd() * 4) | 0x1000, 0, &pO_ptr->Workm, &Sv0);
        }
        break;
    case 4:
        pEm->anim.w = 0x11000000;
        pEm->Routine_2 = 5;
        pEm->Timer3 = 5;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        /* fallthrough */
    case 5:
        if (pEm->Timer3 != 0) {
            pEm->Timer3--;
            if (!(pEm->Sce_free0 & EM31_SCE_LAST_ATTACK)) {
                pEm->M.t.y -= 0x12C;
            }
        }
        if (pEm->Sce_free0 & EM31_SCE_LAST_ATTACK) {
            pEm->M.t.y -= 0xA;
        }
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 6:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Sce_free0 &= ~EM31_SCE_ATTACK;
        if (pEm->Sce_free0 & EM31_SCE_LAST_ATTACK) {
            *(s32 *)&pEm->Routine_0 = 0x01000200;
        }
        pEm->Timer0 = 0x3C;
        pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[5].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[6].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[7].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        break;
    case 7:
        pEm->Routine_2 = 8;
        pEm->Timer0 = 0x14;
        /* fallthrough */
    case 8:
        Joint_move(pEm, Kan, Seq, 0x100);
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 4;
        }
        break;
    }
}

void Em31_mv0a_br(ENEMY_WORK *pEm) {

}

/* Timer3 in Em31_mv0a: how far a shape key has come */
#define EM31_KEY_THERE 1 /* step 3: part 2's key 4 has its full weight; step 5: part 4's key 3 has none left */
#define EM31_KEY_BACK  4 /* step 3: and part 2's key 4 has gone back to 0 */

/* The scene where it takes this shape, started by EM31_SCE_START in Sce_free0: the body swells, a new head (part 3),
   the eye and the claws (parts 6 to 8) grow. On EM31_SCE_JUMP_DOWN it jumps down and fights. */
void Em31_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x13000000;
            pEm->Routine_2 = 1;
            pEm->Timer3 = 0;
            pEm->Neck_flg |= NECK_AHEAD_Y;
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_SCALE_POS;
            pEm->pSin_parts_ptr[3].Be_flg |= PARTS_BE_SCALE_POS | PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[9].Be_flg |= PARTS_BE_SCALE_POS;
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pEm->Timer0 = 150;
            pEm->Timer2 = 0;
        case 1:
            if (pEm->Sce_free0 & EM31_SCE_START) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            pP_ptr = &pEm->pSin_parts_ptr[2];
            if (pEm->anim.b[1] >= 6 && pEm->anim.b[1] < 35) {
                pP_ptr->pSa_dat_head[3].weight -= (pEm->anim.b[1] - 10) * 8;
                pP_ptr->pSa_dat_head[4].weight += (pEm->anim.b[1] - 10) * 8;
            }
            if (pEm->anim.b[1] >= 36 && pEm->anim.b[1] < 60) {
                pP_ptr->pSa_dat_head[3].weight += (pEm->anim.b[1] - 35) * 4;
                pP_ptr->pSa_dat_head[4].weight -= (pEm->anim.b[1] - 35) * 4;
            }
            if (pEm->anim.b[1] > 60 && pEm->anim.b[1] < 75) {
                pP_ptr->pSa_dat_head[3].weight -= (pEm->anim.b[1] - 60) * 8;
                pP_ptr->pSa_dat_head[4].weight += (pEm->anim.b[1] - 60) * 8;
            }
            if (pEm->anim.b[1] >= 76) {
                pP_ptr->pSa_dat_head[3].weight += (pEm->anim.b[1] - 75) * 2;
                pP_ptr->pSa_dat_head[4].weight -= (pEm->anim.b[1] - 75) * 2;
            }
            pP_ptr->pSa_dat_head[3].weight -= ((pEm->anim.b[1] & 1) * 2 - 1) * 60;
            pP_ptr->pSa_dat_head[4].weight += ((pEm->anim.b[1] & 1) * 2 - 1) * 60;
            Sa_parts_allmv(pEm, pP_ptr);
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->anim.w = 0x14000F00;
                pEm->Routine_2 = 3;
                pEm->Timer3 = 0;
                pEm->Timer0 = 0;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 3:
            Spd_get(pEm, Kan, Seq, 0);
            if (pEm->anim.b[1] == 0) {
                pEm->anim.b[1]++;
                Spd_get(pEm, Kan, Seq, 0);
                pEm->anim.b[2] = 15;
                pEm->anim.b[1]--;
            }
            Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            pP_ptr = &pEm->pSin_parts_ptr[2];
            if (pEm->Timer0 > 30 && !(pEm->Timer3 & EM31_KEY_THERE)) {
                pP_ptr->pSa_dat_head[3].weight -= (pEm->Timer0 - 30) * 4;
                pP_ptr->pSa_dat_head[4].weight += (pEm->Timer0 - 30) * 4;
                if (pP_ptr->pSa_dat_head[4].weight > 0x1000) {
                    pP_ptr->pSa_dat_head[4].weight = 0x1000;
                    pP_ptr->pSa_dat_head[3].weight = 0;
                    pEm->Timer3 |= EM31_KEY_THERE;
                }
            }
            if ((pEm->Timer3 & EM31_KEY_THERE) && !(pEm->Timer3 & EM31_KEY_BACK)) {
                pP_ptr->pSa_dat_head[4].weight -= 0x80;
                if (pP_ptr->pSa_dat_head[4].weight < 0) {
                    pP_ptr->pSa_dat_head[4].weight = 0;
                    pEm->Timer3 |= EM31_KEY_BACK;
                }
            }
            pP_ptr->pSa_dat_head[3].weight += ((pEm->anim.b[1] & 1) * 2 - 1) * 120;
            pP_ptr->pSa_dat_head[4].weight -= ((pEm->anim.b[1] & 1) * 2 - 1) * 120;
            Sa_parts_allmv(pEm, pP_ptr);
            if (pEm->Timer0 == 41) {
                Esp_call(0x31FA0, pEm->Cdir.y, &pEm->pSin_parts_ptr[3].Workm, NULL);
            }
            if (pEm->Timer0 >= 46) {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                if (pP_ptr->Be_flg & PARTS_BE_SCALE) {
                    pP_ptr->Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
                    pP_ptr->Size.y += (pEm->Timer0 - 45) * 2;
                    if (pP_ptr->Size.y >= 0x1000) {
                        pP_ptr->Be_flg &= ~PARTS_BE_SCALE;
                        pEm->anim.w = 0x15000F00;
                        pEm->Routine_2 = 4;
                        pEm->Timer3 = 0;
                    }
                }
            }
            pEm->Timer0++;
            break;
        case 4:
            Spd_get(pEm, Kan, Seq, 0);
            if (pEm->anim.b[1] == 0) {
                pEm->anim.b[1]++;
                Spd_get(pEm, Kan, Seq, 0);
                pEm->anim.b[1]--;
            }
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->anim.w = 0x16000F00;
                pEm->Routine_2 = 5;
                pEm->Timer3 = 0;
                pEm->Timer0 = 0;
                pEm->Neck_flg &= ~NECK_AHEAD_Y;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 5:
            if (++pEm->Timer0 == 46) {
                pEm->Timer3 = 0;
                pEm->Routine_2 = 6;
                pEm->Neck_flg |= NECK_AHEAD_Y;
                Em31_me_tate_d = 0;
                Em31_me_yoko_d = 0;
            }
            if (pEm->Timer0 == 20) {
                Em31_me_tate_d = -7;
                Em31_me_yoko_d = 0;
            }
            if (pEm->Timer0 == 30) {
                Em31_me_tate_d = -7;
                Em31_me_yoko_d = 7;
            }
            pP_ptr = &pEm->pSin_parts_ptr[4];
            if (pEm->Timer0 > 0 && !(pEm->Timer3 & EM31_KEY_THERE)) {
                pP_ptr->pSa_dat_head[3].weight -= pEm->Timer0 * 16;
                if (pP_ptr->pSa_dat_head[3].weight < 0) {
                    pP_ptr->pSa_dat_head[3].weight = 0;
                    pEm->Timer3 |= EM31_KEY_THERE;
                }
            }
            Sa_parts_allmv(pEm, pP_ptr);
            break;
        case 6:
            Sv.x = -100;
            Sv.y = 100;
            Sv.z = 0;
            pP_ptr = &pEm->pSin_parts_ptr[8];
            if (pEm->anim.b[1] >= 16 && (pP_ptr->Be_flg & PARTS_BE_SCALE)) {
                pP_ptr->Size.y += (pEm->anim.b[1] - 15) << 5;
                if (pP_ptr->Size.y >= 0x1000) {
                    pP_ptr->Be_flg &= ~PARTS_BE_SCALE;
                }
                pP_ptr->Size.x += (pEm->anim.b[1] - 15) << 5;
                pP_ptr->Size.z += (pEm->anim.b[1] - 15) << 5;
                if (pP_ptr->Size.y >= 0x1000) {
                    pP_ptr->Size.x = 0x1000;
                    pP_ptr->Size.z = 0x1000;
                }
                if (pEm->anim.b[1] & 1) {
                    Esp_call((Rnd() * 8) | 0x140800, 0, &pP_ptr->Workm, &Sv);
                }
            }
            pP_ptr = &pEm->pSin_parts_ptr[6];
            if (pEm->anim.b[1] > 20 && (pP_ptr->Be_flg & PARTS_BE_SCALE)) {
                pP_ptr->Size.y += (pEm->anim.b[1] - 20) << 5;
                if (pP_ptr->Size.y >= 0x1000) {
                    pP_ptr->Be_flg &= ~PARTS_BE_SCALE;
                }
                pP_ptr->Size.x += (pEm->anim.b[1] - 20) << 5;
                pP_ptr->Size.z += (pEm->anim.b[1] - 20) << 5;
                if (pP_ptr->Size.y >= 0x1000) {
                    pP_ptr->Size.x = 0x1000;
                    pP_ptr->Size.z = 0x1000;
                }
                if (pEm->anim.b[1] & 1) {
                    Esp_call((Rnd() * 8) | 0x140800, 0, &pP_ptr->Workm, &Sv);
                }
            }
            pP_ptr = &pEm->pSin_parts_ptr[7];
            if (pEm->anim.b[1] > 40 && (pP_ptr->Be_flg & PARTS_BE_SCALE)) {
                pP_ptr->Size.y += (pEm->anim.b[1] - 40) << 5;
                if (pP_ptr->Size.y >= 0x1000) {
                    pP_ptr->Be_flg &= ~PARTS_BE_SCALE;
                }
                pP_ptr->Size.x += (pEm->anim.b[1] - 40) << 5;
                pP_ptr->Size.z += (pEm->anim.b[1] - 40) << 5;
                if (pP_ptr->Size.y >= 0x1000) {
                    pP_ptr->Size.x = 0x1000;
                    pP_ptr->Size.z = 0x1000;
                }
                if (pEm->anim.b[1] & 1) {
                    Esp_call((Rnd() * 8) | 0x140800, 0, &pP_ptr->Workm, &Sv);
                }
            }
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_2 = 7;
                pEm->Timer0 = 0;
                pEm->anim.w = 0xFF00;
                pEm->Sce_free0 |= EM31_SCE_CHANGED;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 7:
            if (pEm->Timer0 > 30) {
                Joint_move(pEm, Kan, Seq, 0x10);
            }
            pEm->Timer0++;
            if (pEm->Sce_free0 & EM31_SCE_JUMP_DOWN) {
                pEm->Routine_2 = 8;
                pEm->Spd.v.x = 200;
                pEm->Spd.v.y = 0;
                pEm->Spd.v.z = 0;
                pEm->Timer0 = 0;
                pEm->anim.w = 0xF000000;
                Joint_move(pEm, Kan, Seq, 0x100);
                pEm->pSin_parts_ptr[2].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
                pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_BE_SCALE_POS;
                pEm->pSin_parts_ptr[3].Be_flg &= ~(PARTS_BE_SCALE_POS | PARTS_BE_NO_JOINT_DRAW);
                pEm->pSin_parts_ptr[9].Be_flg &= ~PARTS_BE_SCALE_POS;
                pEm->pSin_parts_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
                pEm->pSin_parts_ptr[0].Be_flg &= ~PARTS_BE_SCALE;
                Snd_se_enem(9, pEm);
            }
            break;
        case 8:
            pEm->M.t.y += pEm->Timer0 * 30;
            pEm->Timer0++;
            if (pEm->M.t.y > -2000) {
                pEm->Routine_2 = 9;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 9:
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_2 = 10;
                pEm->Neck_flg &= ~NECK_AHEAD_Y;
            }
            pEm->M.t.y += pEm->Timer0 * 30;
            pEm->Timer0++;
            if (pEm->M.t.y > -400) {
                pEm->M.t.y = 0;
            }
            if (pEm->anim.b[1] < 12) {
                Add_speedXZ(pEm, 0);
            }
            break;
        case 10:
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em31.At_timer = 10;
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
            break;
    }
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->Size.x = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr->Size.y = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr->Size.z = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->Size.x = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr->Size.y = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr->Size.z = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Size.x = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr->Size.y = 0x1000 - Em31_iki[pEm->Timer2];
    pP_ptr->Size.z = 0x1000 - Em31_iki[pEm->Timer2];
    pEm->Timer2 = (pEm->Timer2 + 1) & 0x3F;
}

void Em31_mv0b_br(ENEMY_WORK *pEm) {

}

/* A quick swing at a player who runs close by, without the grab before it (Pl_life_down 30); claws in a wall give
   sparks (effect 1). */
void Em31_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x09010700;
        pEm->Routine_2 = 1;
        pEm->Timer3 = 0;
        Spd_get(pEm, Kan, Seq, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
        pEm->Timer2 = 0;
        pEm->Timer1 = 0;
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em31.At_timer = 0xA;
            pEm->Free.em31.Etc_flg &= ~EM31_ETC_NO_FLINCH;
        }
        Add_speedXZ(pEm, 0);
        if (pEm->Timer3 == 0) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
        }
        Em31_hand(pEm, &M);
        if (*pEm->pNow_seq & EM31_SEQ_HIT_MASK) {
            pEm->Free.em31.Etc_flg |= EM31_ETC_NO_FLINCH;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            Sv0.x = 0;
            Sv0.y = 0;
            Sv0.z = 0;
            Sv1.x = 0;
            Sv1.y = 0x1F4;
            Sv1.z = 0;
            if (L_pos_ckXZM(&M, &G.Player.M.t, 0x320U, &Sv0) != 0 ||
                L_pos_ckXZM(&M, &G.Player.M.t, 0x320U, &Sv1) != 0) {
                if (G.Player.Damage_cnt == 0) {
                    Pl_life_down(0x1E, 1);
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(s32 *)&G.Player.Routine_0 = 0x02020000;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer2 = 5;
                    pEm->Free.em31.Etc_flg &= ~EM31_ETC_DM_NOT_COUNTED;
                    Snd_se_enem(4, pEm);
                    rumble_add_motor0(8, 0);
                    rumble_add_motor1(8, 0xFA, 4);
                }
            }
            Sv0.x = 0;
            Sv0.y = 0x3E8;
            Sv0.z = 0;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            M.t.x += Sv0.x;
            M.t.y += Sv0.y;
            M.t.z += Sv0.z;
            Sca_get_ground(&M.t, 0x258, SCA_ID_STOPS_PLAYER, 1);
            if (Ground_in_flg != 0) {
                pP_ptr = &pEm->pSin_parts_ptr[6];
                Sv0.x = 0;
                Sv0.y = 0x3E8;
                Sv0.z = 0;
                pP_ptr->Workm = M;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.x -= (Rnd() & 0x7F) - 0x40;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.y -= Rnd() - 0x80;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.z -= (Rnd() & 0x7F) - 0x40;
                Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                if (pEm->Timer1 == 0) {
                    Snd_se_enem(7, pEm);
                    pEm->Timer1 = 7;
                }
            }
        }
        G.Status_flg &= ~STATUS_QUAKE_SMALL;
        if (pEm->Timer1 != 0) {
            pEm->Timer1--;
            G.Status_flg |= STATUS_QUAKE_SMALL;
        }
        if (pEm->Timer2 != 0) {
            pEm->Timer2--;
            Em31_hand(pEm, &M);
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0x4E8 - Rnd() * 2;
            Sv0.z = 0x100 - Rnd() * 2;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Workm = M;
            Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.x = 0x100 - Rnd() * 2;
            Sv0.y = 0;
            Sv0.z = 0x100 - Rnd() * 2;
            Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
        }
        if (pEm->anim.b[1] == 0xA && pEm->Timer3 == 0) {
            pEm->anim.w = 0x0B000700;
            pEm->Timer3 = 1;
        }
        break;
    }
}

void Em31_mv0c_br(ENEMY_WORK *pEm) {

}

/* On EM31_SCE_START in Sce_free0 only the arm (parts 4 to 8) comes out by the room's animations, shakes, and goes
   back in; then it waits for the bit again. */
void Em31_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0; // never used
    SVECTOR Sv1;
    MATRIX M;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x700;
        pEm->pSin_parts_ptr[4].Poly_rgb.w = 0x404040;
        pEm->pSin_parts_ptr[5].Poly_rgb.w = 0x606060;
        pEm->Spd.v.x = 0;
        pEm->Spd.v.z = 0;
        pEm->Timer1 = 5;
        if (pEm->Sce_free0 & EM31_SCE_START) {
            pEm->Routine_2 = 1;
        }
        break;
    case 1:
        if (pEm->anim.b[1] == 0x11) {
            pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        }
        if (pEm->anim.b[1] == 0xE) {
            pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        }
        if (pEm->anim.b[1] == 0xB) {
            pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        }
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200) != 0) {
            pEm->Routine_2 = 2;
            pEm->Timer0 = 0xA;
            pEm->anim.w = 0x01000700;
            pEm->Timer1 = 5;
        }
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] > 10) {
            pEm->Spd.v.x += 0x46;
        }
        break;
    case 2:
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 3;
            pEm->Spd.v.x = 0;
        }
        pEm->M.t.x += 0x10 - (Rnd() & 0x1F);
        pEm->M.t.z += 0x10 - (Rnd() & 0x1F);
        break;
    case 3:
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200) != 0) {
            pEm->Routine_2 = 4;
            pEm->anim.w = 0x01000700;
        }
        Add_speedXZ(pEm, 0);
        pEm->Spd.v.x -= 4;
        if (pEm->anim.b[1] == 0x19) {
            pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        }
        if (pEm->anim.b[1] == 0x1E) {
            pEm->pSin_parts_ptr[5].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        }
        break;
    case 4:
        pEm->Routine_2 = 0;
        pEm->pSin_parts_ptr[6].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[7].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        break;
    }
}

/* The first time the claws (parts 6 to 8) draw blood they are coloured by it; EM31_ETC_CLAWS_COLORED keeps it to
   once. */
s32 Em31_Tume_color(ENEMY_WORK *pEm) {
    PARTS_W *parts;
    PARTS_W *pP_ptr;

    if (pEm->Free.em31.Etc_flg & EM31_ETC_CLAWS_COLORED) {
        return 0;
    }
    parts = pEm->pSin_parts_ptr;
    pP_ptr = &parts[6];
    pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
    pP_ptr->Free.color.Color1 = 0x40;
    pP_ptr->Free.color.Color2 = 0x30;
    pP_ptr = &parts[7];
    pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
    pP_ptr->Free.color.Color1 = 0x40;
    pP_ptr->Free.color.Color2 = 0x30;
    pP_ptr = &parts[8];
    pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
    pP_ptr->Free.color.Color1 = 0x40;
    pP_ptr->Free.color.Color2 = 0x30;
    pEm->Free.em31.Etc_flg |= EM31_ETC_CLAWS_COLORED;
}

void Em31_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    SVECTOR Sv0;
    MATRIX M;
    s16 Ck;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Ck = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        if (pEm->Type != EM31_TYPE_ARM_FROM_ABOVE) {
            Sv.x = 0;
            Sv.y = Ck;
            Sv.z = 0;
            RotMatrix((SVECTOR *)&Sv, &M);
            Sv.x = 200;
            Sv.y = -200;
            Sv0.x = (pEm->Spd.v.x << 2) + 300;
            Sv0.y = 0;
            Sv0.z = 0;
            if ((pEm->Damage_no % 3) == 0) {
                Sv.x = 150;
                Sv.y = 700;
                Sv0.x = (pEm->Spd.v.x << 1) + 150;
                Sv0.y = 700;
            }
            ApplyMatrixSV(&M, &Sv, &Sv);
            Sv.x += pP_ptr->Workm.t.x;
            Sv.y += pP_ptr->Workm.t.y;
            Sv.z += pP_ptr->Workm.t.z;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            Sv0.x += pP_ptr->Workm.t.x;
            Sv0.y += pP_ptr->Workm.t.y;
            Sv0.z += pP_ptr->Workm.t.z;
            if (pEm->Routine_1 != 0x10 && pEm->Routine_1 != 0xC) {
                Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Ck, &gIdentityMatrix, &Sv);
                Sv.y -= (Rnd() & 0x3F) - 0x40;
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv);
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
                Sv.y -= (Rnd() & 0x3F) - 0x40;
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
                if (pEm->Routine_1 != 1) {
                    Snd_se_enem(2, pEm);
                }
            }
        } else {
            pP_ptr = &pEm->pSin_parts_ptr[5];
            Sv.x = 0x40 - (Rnd() >> 1);
            Sv.y = 0;
            Sv.z = 0x40 - (Rnd() >> 1);
            Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Ck, &pP_ptr->Workm, &Sv);
            Sv.y -= (Rnd() & 0x3F) - 0x40;
            Esp_call(Rnd() * 8 + 0x17D0, Ck, &pP_ptr->Workm, &Sv);
            pP_ptr = &pEm->pSin_parts_ptr[6];
            Esp_call(Rnd() * 8 + 0x17D0, Ck, &pP_ptr->Workm, &Sv);
            Snd_se_enem(4, pEm);
        }
        pEm->Free.em31.Me_r_0 = 1;
        pEm->Free.em31.Me_r_1 = 0;
        if (pEm->Routine_1 >= 5 && pEm->Routine_1 <= 6) {
            pEm->Free.em31.Mg_rout0 = 1;
        }
        if (pEm->Damage_no < 3) {
            if (pEm->Routine_1 == 9) {
                Em31_bomdm(pEm);
            }
            if (pEm->Routine_1 == 0x11) {
                em31_spawn_rocket_hit(pEm);
            }
            if (pEm->Routine_1 == 0xA) {
                Em31_firedm(pEm);
            }
            if (pEm->Routine_1 == 0xB) {
                Em31_ryudm(pEm);
            }
        }
        if (pEm->Routine_1 == 0xE) {
            Em31_spdm(pEm);
        }
        if (pEm->Routine_1 == 0x10 && pEm->Free.em31.Fire_c == 0) {
            Em31_firedm(pEm);
            pEm->Free.em31.Fire_c = 0x2D;
        }
        if (!(pEm->Free.em31.Etc_flg & EM31_ETC_LOW_LIFE) && pEm->Life < 200) {
            pEm->Free.em31.Dm_cnt = 0x32;
            pEm->Free.em31.Etc_flg |= EM31_ETC_LOW_LIFE;
        }
        if (pEm->Free.em31.Etc_flg & EM31_ETC_FLINCHING) {
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            Em31_dm00(pEm, Kan, Seq);
            return;
        } else {
            if (!(pEm->Free.em31.Etc_flg & EM31_ETC_DM_NOT_COUNTED)) {
                pEm->Free.em31.Dm_cnt += Em31_Dm_cnt[pEm->Routine_1 - 1];
                if (!(pEm->Free.em31.Etc_flg & EM31_ETC_DM_DECAY)) {
                    pEm->Free.em31.Etc_flg |= EM31_ETC_DM_DECAY;
                    pEm->Free.em31.Dm_timer0 = 0xF;
                }
            }
            if ((pEm->Free.em31.Etc_flg & EM31_ETC_NO_FLINCH) || pEm->Free.em31.Dm_cnt < 12) {
                *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
                Em31_Move(pEm, Kan, Seq);
                return;
            }
            pEm->Free.em31.Dm_cnt = 0;
            pEm->Free.em31.Dm_timer0 = 0;
            pEm->Free.em31.Etc_flg &= ~EM31_ETC_DM_DECAY;
        }
    }
    Em31_dm00(pEm, Kan, Seq);
}

/* Fire damage: effect 5 on parts 2, 0, 5, 15, 13 and 10, effect 4 on part 3. */
void Em31_firedm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x3AF8) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x2770) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

/* Acid damage: effect 4 on parts 2, 0, 5, 15, 4 and 10. */
void Em31_ryudm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

/* Blast damage: effect 5, then effect 4, on parts 2, 0, 15 and 4. */
void Em31_bomdm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1BB8) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x830) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x448) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x448) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

void em31_spawn_rocket_hit(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x3AF8) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x2770) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

/* The Spark Shot's damage: effect 6 scattered around parts 0, 1, 2 (twice), 4, 10, 12, 13 and 16, and effect 4 on
   parts 1, 4 and 12. */
void Em31_spdm(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0xFE28 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Eight effects along a line from the object: state 1 takes the direction to the player, then each frame of state 2
   steps Mg_timer0 and places the points Sv1, Sv1 + Sv2, ... Sv1 + 7 * Sv2, every other one with random jitter. */
void Em31_mgdm(ENEMY_WORK *pEm) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    SVECTOR Sv2;
    MATRIX M;
    s16 Dir;
    PARTS_W *pP_ptr;

    switch (pEm->Free.em31.Mg_rout0) {
    case 0:
        break;
    case 1:
        pEm->Free.em31.Mg_rout0 = 2;
        pEm->Free.em31.Mg_timer0 = 0;
        pEm->Free.em31.Mg_dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        /* fallthrough */
    case 2:
        Sv0.x = 0;
        Dir = pEm->Free.em31.Mg_dir;
        Sv0.z = 0;
        Sv0.y = Dir;
        RotMatrix(&Sv0, &M);
        Sv0.x = -(pEm->Free.em31.Mg_timer0 * 100);
        Sv0.y = 200;
        ApplyMatrixSV(&M, &Sv0, &Sv1);
        Sv0.x = -100;
        Sv0.y = -500;
        Sv0.z = 0;
        if ((pEm->Damage_no % 3) == 0) {
            Sv0.y = 500;
        }
        ApplyMatrixSV(&M, &Sv0, &Sv2);
        pP_ptr = &pEm->pSin_parts_ptr[2];
        Sv0.x = pEm->M.t.x + Sv1.x;
        Sv0.y = pP_ptr->Workm.t.y + Sv1.y;
        Sv0.z = pEm->M.t.z + Sv1.z;
        Esp_call((0x65C - pEm->Free.em31.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
        pEm->Free.em31.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em31.Mg_timer0 * 0x24 - Rnd()), Dir, &gIdentityMatrix,
                 &Sv0);
        if (pEm->Free.em31.Mg_timer0 == 1) {
            Esp_call(0x217D0, Dir + 0x800, &gIdentityMatrix, &Sv0);
            Esp_call(0x20C18, Dir + 0x800, &gIdentityMatrix, &Sv0);
        }
        pEm->Free.em31.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 1);
        Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 1);
        Esp_call((0x65C - pEm->Free.em31.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
        pEm->Free.em31.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 3 - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 3 - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em31.Mg_timer0 * 0x24 - Rnd()), Dir, &gIdentityMatrix,
                 &Sv0);
        pEm->Free.em31.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 2);
        Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 2);
        Esp_call((0x65C - pEm->Free.em31.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
        pEm->Free.em31.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 5 - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 5 - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em31.Mg_timer0 * 0x24 - Rnd()), Dir, &gIdentityMatrix,
                 &Sv0);
        pEm->Free.em31.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 6;
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 6;
        Esp_call((0x65C - pEm->Free.em31.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
        pEm->Free.em31.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 7 - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 7 - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em31.Mg_timer0 * 0x1E - Rnd()), Dir, &gIdentityMatrix,
                 &Sv0);
        if (pEm->Free.em31.Mg_timer0++ > 0x10) {
            pEm->Free.em31.Mg_rout0 = 0;
        }
        break;
    }
}

/* Staggers back in one of two animations, by whether it faces the same way as the player; at frame 0xF (after more
   sparks when the Spark Shot hit) goes to move 1. */
void Em31_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = ((4 - Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) << 0x18) + 0x300;
        pEm->Routine_2 = 1;
        Snd_se_enem(9, pEm);
        pEm->Free.em31.ikaku_num++;
        pEm->Free.em31.Etc_flg |= EM31_ETC_FLINCHING;
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        }
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] == 0xF) {
            if (pEm->Routine_1 == 0xE) {
                Em31_spdm(pEm);
            }
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Free.em31.Etc_flg &= ~EM31_ETC_FLINCHING;
        }
        break;
    }
}

void Em31_dm01(void) {

}

void Em31_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    MATRIX M;
    Em31_die00(pEm, Kan, Seq);
}

/* Dies: falls, bleeds, and its shadow grows into a pool of blood. Before it has mutated (EM31_ETC_SHAPE_CHANGED) it
   gets 10 health back instead and goes on. */
void Em31_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0; // never used
    SVECTOR Sv1;
    MATRIX M;
    SVECTOR Sv;
    KAGE_WORK *pKage = (KAGE_WORK *)pEm->pKage_work;
    PARTS_W *pP_ptr;
    u8 Ck;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Ck = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        Sv.x = 0;
        Sv.y = Ck;
        Sv.z = 0;
        RotMatrix((SVECTOR *)&Sv, &M);
        Sv.x = 100;
        Sv.y = 0;
        if ((pEm->Damage_no % 3) == 0) {
            Sv.x = 100;
            Sv.y = 700;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.x += pP_ptr->Workm.t.x;
        Sv.y += pP_ptr->Workm.t.y;
        Sv.z += pP_ptr->Workm.t.z;
        if (pEm->Routine_1 != 0x10) {
            Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Ck, &gIdentityMatrix, &Sv);
            Sv.y -= (Rnd() & 0x3F) - 0x40;
            Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv);
        }
        if (pEm->Routine_1 == 5 || pEm->Routine_1 == 6) {
            pEm->Free.em31.Mg_rout0 = 1;
        }
        if (pEm->Damage_no < 3) {
            if (pEm->Routine_1 == 9) {
                Em31_bomdm(pEm);
            }
            if (pEm->Routine_1 == 0x11) {
                em31_spawn_rocket_hit(pEm);
            }
            if (pEm->Routine_1 == 0xA) {
                Em31_firedm(pEm);
            }
            if (pEm->Routine_1 == 0xB) {
                Em31_ryudm(pEm);
            }
        }
        if (pEm->Routine_1 == 0xE) {
            Em31_spdm(pEm);
        }
        if (pEm->Routine_1 == 0x10) {
            Em31_firedm(pEm);
        }
        if (!(pEm->Free.em31.Etc_flg & EM31_ETC_SHAPE_CHANGED)) {
            pEm->Life = 10;
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            break;
        }
        pEm->anim.w = 0x0A000300;
        pEm->Routine_2 = 1;
        pEm->Free.em31.Me_r_0 = 2;
        pEm->Free.em31.Me_r_1 = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Free.em31.Etc_flg |= EM31_ETC_DM_NOT_COUNTED | EM31_ETC_LIFE_OUT;
        Em_dead_flg_on(pEm);
        pEm->Neck_flg |= NECK_AHEAD_Y;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] < 15) {
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.x = 0x40 - (Rnd() >> 1);
            Sv.y = 0;
            Sv.z = 0x40 - (Rnd() >> 1);
            Esp_call(((Rnd() & 1) << 16) | 0xC00, Rnd() * 16, &pP_ptr->Workm, &Sv);
        }
        if (pEm->anim.b[1] >= 0x51 && pEm->anim.b[1] < 0x6D) {
            if (pEm->anim.b[1] == 0x51) {
                Snd_se_enem(9, pEm);
            }
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.x = 0x40 - (Rnd() >> 1);
            Sv.y = -200;
            Sv.z = 0x40 - (Rnd() >> 1);
            Esp_call(((Rnd() & 1) << 16) | 0xC00, Rnd() * 16, &pP_ptr->Workm, &Sv);
            pP_ptr = &pEm->pSin_parts_ptr[2];
            Sv.x = 0x100 - Rnd() * 2;
            Sv.y = 0xD4 - Rnd() * 4;
            Sv.z = 0x100 - Rnd() * 2;
            Esp_call(((Rnd() & 1) << 16) | 0x17B8, Rnd() * 16, &pP_ptr->Workm, &Sv);
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            pEm->Routine_2 = 2;
            pEm->Timer0 = 210;
            pEm->Free.em31.Me_r_0 = 0;
            pEm->Free.em31.Me_r_1 = 0;
            pEm->Free.em31.Etc_flg &= ~EM31_ETC_BREATHING;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 2:
        if (pKage->Prim[0].col.c.r != 0x10) {
            pKage->Prim[0].col.c.r--;
            pKage->Prim[1].col.c.r--;
        }
        if (pKage->Prim[1].col.w & 1) {
            pKage->Prim[0].col.w += 0x10100;
            pKage->Prim[1].col.w += 0x10100;
            pKage->Prim[0].col.c.code = 1;
        }
        if (pEm->Timer0 != 0) {
            pKage->Half_x += 5;
            pKage->Half_z += 5;
            pEm->Timer0--;
        }
        break;
    }
}

/* Routine_0 4: runs Pldamage_Em31_tbl, the table of a player it holds, by its own Routine_1. */
void Em31_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em31_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em31_sce00(void) {

}

void Em31_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Routine_0 5 of a player this enemy holds: runs Pldamage_Em31_tbl by Routine_1. */
void Pldamege_Em231(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em31_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player held in its left hand: stays on the first frame of animation 0 and turns to G.pEnemy[2] until
   Em31_mv04 lets go. */
void Em31_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x300;
        pEm->Routine_2 = 1;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Neck_flg = NECK_OFF;
        Snd_se_stad(0x04000001, &pEm->M.t);
        /* fallthrough */
    case 1:
        pEm->anim.b[1] = 0;
        Joint_move(pEm, Kan, Seq, 0x400);
        Goto00(pEm, G.pEnemy[2]->M.t.x, G.pEnemy[2]->M.t.z, 0x100);
        break;
    }
}

/* The player's death by it: the one routine of Pldie_Em31_tbl. */
void Pldie_Em131(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em31_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player's death by it: animation 0 with its rumble and blood from part 0, a drop to the floor at frames 0x59
   and 0x62, then 30 frames of rest. */
void Em31_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x700;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Neck_flg = NECK_OFF;
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        rumble_add_motor0(0x1E, 0);
        rumble_add_motor1(0xF, 0x78, 0xF);
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] == 0xA) {
            Snd_se_stad(0x04030001, &pEm->M.t);
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            pP_ptr->Free.color.Color1 = 0x30;
            pP_ptr->Free.color.Color2 = 0x101030;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Free.color.Color1 = 0x60;
            pP_ptr->Free.color.Color2 = 0x101030;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            rumble_add_motor1(0xA, 0xFA, 0);
            rumble_add_motor1_ramp(0x1E, 0xFA, 0x6E, 0xA);
            rumble_add_motor1(0x28, 0x6E, 0x28);
            rumble_add_motor0(8, 0xA);
            rumble_add_motor0(3, 0x14);
            rumble_add_motor0(2, 0x19);
            rumble_add_motor0(3, 0x1E);
            rumble_add_motor0(3, 0x23);
            rumble_add_motor0(5, 0x28);
            rumble_add_motor0(3, 0x37);
            rumble_add_motor0(3, 0x46);
        }
        G.Player.Cdir.y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        G.Player.Cdir.y -= 0x800;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->anim.b[1] >= 7 && !(pEm->anim.b[1] & 3)) {
            pP_ptr = &pEm->pSin_parts_ptr[0];
            Sv0.x = 0xC8;
            Sv0.y = 0x148 - Rnd();
            Sv0.z = 0x100 - Rnd() * 2;
            Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        }
        if (pEm->anim.b[1] == 0x59 || pEm->anim.b[1] == 0x62) {
            Snd_se_walk(2, 0, pEm);
            pP_ptr = &pEm->pSin_parts_ptr[0];
            Sv0.x = 0x80 - Rnd();
            Sv0.y = 0x148 - Rnd();
            Sv0.z = 0x80 - Rnd();
            Esp_call(Rnd() * 4 + 0x1000, Rnd() * 0x10, &pP_ptr->Workm, &Sv0);
            Sv0.x = 0x80 - Rnd();
            Sv0.y = 0x148 - Rnd();
            Sv0.z = 0x80 - Rnd();
            Esp_call((Rnd() * 4) | 0x11000, Rnd() * 0x10, &pP_ptr->Workm, &Sv0);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(6, 0xFA, 0);
            if (pEm->anim.b[1] == 0x62) {
                rumble_add_motor1_ramp(0x3C, 0xFA, 0, 6);
            }
        }
        break;
    case 2:
        pEm->Timer0 = 0x1E;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 4;
        }
        break;
    case 4:
        break;
    }
}

/* Moves the eye (Em31_me_tate, Em31_me_yoko) towards Em31_me_tate_d and Em31_me_yoko_d, slowing when the
   direction turns, and hands the change to part_scroll_texcoords. The two tables are never read.
   (Em33_core_me_mv is its twin.) */
void Em31_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    s16 Tmp_t = Em31_me_tate_a;
    s16 Tmp_y = Em31_me_yoko_a;
    u8 Me3[] = { 2, 0x2E, 0x36 };
    u8 Me4[] = { 0xE, 0x17, 0x1A, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x30 };

    if (Em31_me_tate > Em31_me_tate_d) {
        Em31_me_tate_a = -1;
    }
    if (Em31_me_tate < Em31_me_tate_d) {
        Em31_me_tate_a = 1;
    }
    if (Em31_me_yoko > Em31_me_yoko_d) {
        Em31_me_yoko_a = -1;
    }
    if (Em31_me_yoko < Em31_me_yoko_d) {
        Em31_me_yoko_a = 1;
    }
    if (-Em31_me_tate_a == Tmp_t) {
        Em31_me_tate_mv = Em31_me_tate_mv * 2 / 3;
    }
    if (-Em31_me_yoko_a == Tmp_y) {
        Em31_me_yoko_mv = Em31_me_yoko_mv * 2 / 3;
    }
    if (Em31_me_tate == Em31_me_tate_d && abs_s32(Em31_me_tate_mv) < 3) {
        Em31_me_tate = Em31_me_tate_d;
        Em31_me_tate_a = 0;
        Em31_me_tate_mv = 0;
    }
    if (Em31_me_yoko == Em31_me_yoko_d && abs_s32(Em31_me_yoko_mv) < 3) {
        Em31_me_yoko = Em31_me_yoko_d;
        Em31_me_yoko_a = 0;
        Em31_me_yoko_mv = 0;
    }
    Em31_me_tate_mv += Em31_me_tate_a;
    Em31_me_yoko_mv += Em31_me_yoko_a;
    Tmp_t = Em31_me_tate;
    Tmp_y = Em31_me_yoko;
    Em31_me_tate += Em31_me_tate_mv;
    Em31_me_yoko += Em31_me_yoko_mv;
    if (Em31_me_tate > 8) {
        Em31_me_tate = 8;
    }
    if (Em31_me_tate < -8) {
        Em31_me_tate = -8;
    }
    if (Em31_me_yoko > 8) {
        Em31_me_yoko = 8;
    }
    if (Em31_me_yoko < -8) {
        Em31_me_yoko = -8;
    }
    Tmp_t = Em31_me_tate - Tmp_t;
    Tmp_y = Em31_me_yoko - Tmp_y;
    part_scroll_texcoords(pP_ptr, Tmp_y, Tmp_t, gEyeTexColumn);
}

/* Runs the eye part's pose routine, Me_r_0 in Em31_core_me_sa_tbl. */
void Em31_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    Em31_core_me_sa_tbl[pEm->Free.em31.Me_r_0](pEm, pP_ptr);
}

/* Entry 0 of Em31_core_me_sa_tbl: the eye is left as it is. */
void Em31_core_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {

}

/* Entry 1 of Em31_core_me_sa_tbl: the eye flinches once: its key goes up to full and back ever faster, the eye
   looks aside meanwhile, then entry 0. */
void Em31_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Free.em31.Me_r_1) {
    case 0:
        pP_ptr->pSa_dat_head[3].weight += 0x400;
        if (pP_ptr->pSa_dat_head[3].weight > 0x1000) {
            pP_ptr->pSa_dat_head[3].weight = 0x1000;
            pEm->Free.em31.Me_r_1 = 1;
            pEm->Free.em31.Me_timer0 = 0;
            Em31_me_yoko_d = 7 - Rnd() % 14;
            Em31_me_tate_d = 7 - Rnd() % 14;
        }
        break;
    case 1:
        pP_ptr->pSa_dat_head[3].weight -= pEm->Free.em31.Me_timer0;
        pEm->Free.em31.Me_timer0 += 100;
        if (pP_ptr->pSa_dat_head[3].weight < 0) {
            pP_ptr->pSa_dat_head[3].weight = 0;
            pEm->Free.em31.Me_r_0 = 0;
            pEm->Free.em31.Me_r_1 = 0;
            Em31_me_yoko_d = 0;
            Em31_me_tate_d = 0;
        }
        break;
    }
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Entry 2 of Em31_core_me_sa_tbl: the eye's key goes up, then down and up without end, and the eye looks a random
   way every frame. */
void Em31_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Free.em31.Me_r_1) {
    case 0:
        pP_ptr->pSa_dat_head[3].weight += 0x400;
        if (pP_ptr->pSa_dat_head[3].weight > 0xC00) {
            pP_ptr->pSa_dat_head[3].weight = 0xC00;
            pEm->Free.em31.Me_r_1 = 1;
            pEm->Free.em31.Me_timer0 = 0;
            pEm->Free.em31.Me_timer1 = 3;
        }
        break;
    case 1:
        pP_ptr->pSa_dat_head[3].weight -= 500;
        pEm->Free.em31.Me_timer0 += 100;
        if (--pEm->Free.em31.Me_timer1 == -1) {
            pEm->Free.em31.Me_timer1 = 3;
            pEm->Free.em31.Me_r_1 = 2;
        }
        break;
    case 2:
        pP_ptr->pSa_dat_head[3].weight += 500;
        pEm->Free.em31.Me_timer0 -= 100;
        if (--pEm->Free.em31.Me_timer1 == -1) {
            pEm->Free.em31.Me_timer1 = 3;
            pEm->Free.em31.Me_r_1 = 1;
        }
        break;
    }
    Em31_me_yoko_d = 7 - Rnd() % 15;
    Em31_me_tate_d = 7 - Rnd() % 15;
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Works out part 6's matrix in the world into pM, through parts 0, 1, 2, 4 and 5. */
void Em31_hand(ENEMY_WORK *pEm, MATRIX *pM) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, pM);
    CompM(pM, &pP_ptr[1].M, pM);
    CompM(pM, &pP_ptr[2].M, pM);
    CompM(pM, &pP_ptr[4].M, pM);
    CompM(pM, &pP_ptr[5].M, pM);
    CompM(pM, &pP_ptr[6].M, pM);
}

/* Works out part 11's matrix in the world into pM, through parts 0, 1, 2, 9 and 10. */
void Em31_hand_left(ENEMY_WORK *pEm, MATRIX *pM) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, pM);
    CompM(pM, &pP_ptr[1].M, pM);
    CompM(pM, &pP_ptr[2].M, pM);
    CompM(pM, &pP_ptr[9].M, pM);
    CompM(pM, &pP_ptr[10].M, pM);
    CompM(pM, &pP_ptr[11].M, pM);
}
