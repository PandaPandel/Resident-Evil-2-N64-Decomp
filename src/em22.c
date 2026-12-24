#include "common.h"
#include "game.h"
#include "collision.h"
#include "dm_esp.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "em22.h"
#define EM_LIFE_TYPE 0x22
#include "em_life.h"

static SVECTOR Add_dir_em22;
static u32 Tongue_flg;

extern ObjMoveFunc Em22_routine_0[];

void Em22_mv02_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv03_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv04_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv06_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv08_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv09_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv0e_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv13_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv14_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em22_drop_to_floor_on_cue_em22(ENEMY_WORK *obj, u32 Kan, u32 Seq);
void Em22_Init_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_Move_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv0a_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv0b_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv0f_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv11(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv12(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv15(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv16(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_Damage_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_dm_no_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_dm_lf_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_Die_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_die_f_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_die_b_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_die_wall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_die_climb(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_die_wall_v_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em22_die_mid_leap(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

s16 Axis_add_tbl[][4][3] = {
    { { 0, 0, -1024 }, { -1024, 0, 0 }, { 0, 0, 1024 }, { 1024, 0, 0 } },
    { { 0, 0, 1024 }, { 1024, 0, 0 }, { 0, 0, -1024 }, { -1024, 0, 0 } },
    { { 0, -1024, 0 }, { 0, 0, -1024 }, { 0, 1024, 0 }, { 0, 0, 1024 } },
    { { 0, 1024, 0 }, { 0, 0, 1024 }, { 0, -1024, 0 }, { 0, 0, -1024 } },
    { { -1024, 0, 0 }, { 0, -1024, 0 }, { 1024, 0, 0 }, { 0, 1024, 0 } },
    { { 1024, 0, 0 }, { 0, 1024, 0 }, { -1024, 0, 0 }, { 0, -1024, 0 } },
};

BLOOD_DATA Blood_point_tbl[] = {
    { { -300, 0, 0 }, 7 },
    { { 0, -200, 0 }, 4 },
    { { 0, 200, 200 }, 6 },
    { { 0, -300, 0 }, 8 },
    { { -300, 0, 0 }, 10 },
    { { 300, 100, 0 }, 11 },
    { { 0, 200, 200 }, 6 },
    { { 0, -300, 0 }, 13 },
    { { 300, -100, 0 }, 5 },
    { { -200, -600, 0 }, 6 },
    { { 300, 400, 0 }, 12 },
    { { 0, 0, -100 }, 13 },
    { { 0, 0, -400 }, 0 },
    { { -400, 0, -300 }, 0 },
    { { -300, 0, 200 }, 2 },
    { { -300, 0, -200 }, 2 },
    { { -500, -300, 200 }, 2 },
    { { -200, -600, -400 }, 2 },
    { { -200, 600, -200 }, 14 },
    { { 0, 600, 200 }, 18 },
    { { 0, 0, 0 }, 16 },
    { { 0, 0, 0 }, 20 },
    { { -400, 200, 0 }, 18 },
    { { -100, 400, -200 }, 18 },
};

DM_ESP2 Spark_tbl[] = {
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 100, 100 }, 0, 6, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -100, 0, -100 }, 0, 0xF, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -200, 0, 200 }, 0, 1, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -300, -600, -200 }, 0, 2, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0x14, 0 },
};

u16 Tongue_hit_l[] = {
    0x9C4, 0xDAC, 0x11F8, 0x1194, 0x1068, 0xDAC, 0xBB8, 0x9C4, 0x7D0, 0,
};

u8 Normal_type_set[] = {
    0, 7, 0xB, 0x17,
};

u8 Scenario_type_set[] = {
    0x10, 0x11, 0x12, 0x16,
};

/* The absolute value, an inline: a plain ?: in a test compiles to the compiler's own abs, which these do not have. */
s32 Wall_turn_ck_em22(ENEMY_WORK *pEm, SVECTOR *pSv) {
    Vec3i Vec;
    SVECTOR Svec;
    s16 Gnd;

    Rot_vector_super(pEm->Cdir.y, pEm->pSuper, pSv, &Svec);
    Vec.x = pEm->M.t.x + Svec.x;
    Vec.y = pEm->M.t.y + Svec.y;
    Vec.z = pEm->M.t.z + Svec.z;
    if (Get_axis(pEm->pSuper) == 0) {
        Sca_ck_hit(&Vec, 10, 1 << pEm->nFloor, SCA_ID_CRAWLABLE);
        return G.pSca_hit_data[0] != 0;
    }
    G.pSca_hit_data[0] = 0;
    Gnd = Sca_get_ground(&Vec, 0, SCA_ID_CRAWLABLE | SCA_ID_STOPS_ENEMIES, 0);
    if (Ground_in_flg != 0) {
        Gnd = Ground_in_pos;
    }
    if (Gnd < Vec.y) {
        pEm->Free.em22.Dest_y = Gnd;
        return 1;
    }
    if (Ceiling_in_pos > Ceiling) {
        Ceiling = Ceiling_in_pos;
    }
    if (Vec.y < Ceiling) {
        pEm->Free.em22.Dest_y = Ceiling;
        return 1;
    }
    return 0;
}

void Wall_turn_init_em22(ENEMY_WORK *pEm) {
    SVECTOR Add_vec = { 2210, 0, 0 }; /* how far off the wall it turns */
    Vec3i Vec;
    s16 Dir;

    if (G.pSca_hit_data[0] != 0) {
        pEm->Free.em22.pSca_dat = G.pSca_hit_data[0];
        Vec.x = pEm->M.t.x;
        Vec.y = pEm->M.t.y;
        Vec.z = pEm->M.t.z;
        Sca_get_pos_super(&pEm->M.t, pEm->Free.em22.pSca_dat, pEm->pSuper, &Vec);
        Dir = Sca_get_dir_super(&pEm->M.t, pEm->Free.em22.pSca_dat, pEm->pSuper, 0);
        Rot_vector(Dir << 10, &Add_vec, &Add_vec);
        pEm->Free.em22.Dest_x = Vec.x + Add_vec.x;
        pEm->Free.em22.Dest_z = Vec.z + Add_vec.z;
        pEm->Free.em22.Attribute = (pEm->Free.em22.Attribute & ~EM22_ATTR_TURN_NO_XZ) | EM22_ATTR_TURN_NO_Y;
    } else {
        pEm->Free.em22.Dest_x = pEm->M.t.x;
        pEm->Free.em22.Dest_z = pEm->M.t.z;
        switch (Get_axis(pEm->pSuper)) {
        case 1:
            if (pEm->M.t.y < pEm->Free.em22.Dest_y) {
                Dir = 1;
                pEm->Free.em22.Dest_y -= 0x898;
            } else {
                Dir = 3;
                pEm->Free.em22.Dest_y += 0x898;
            }
            break;
        case 2:
            if (pEm->M.t.y < pEm->Free.em22.Dest_y) {
                Dir = 2;
                pEm->Free.em22.Dest_y -= 0x898;
            } else {
                Dir = 0;
                pEm->Free.em22.Dest_y += 0x898;
            }
            break;
        }
        pEm->Free.em22.Attribute = (pEm->Free.em22.Attribute & ~EM22_ATTR_TURN_NO_Y) | EM22_ATTR_TURN_NO_XZ;
    }
    pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    pEm->Free.em22.Wall_dir_new = Dir ^ 2;
}

void Wall_turning_em22(ENEMY_WORK *pEm) {
    Vec3i Vec;

    Vec.x = pEm->Free.em22.Dest_x;
    Vec.z = pEm->Free.em22.Dest_z;
    if (!(pEm->Free.em22.Attribute & EM22_ATTR_TURN_NO_XZ) && Approach(&pEm->M.t, &Vec, 0x30)) {
        pEm->Free.em22.Attribute |= EM22_ATTR_TURN_NO_XZ;
    }
    if (!(pEm->Free.em22.Attribute & EM22_ATTR_TURN_NO_Y) && Approach_one(&pEm->M.t.y, pEm->Free.em22.Dest_y, 0x30)) {
        pEm->Free.em22.Attribute |= EM22_ATTR_TURN_NO_XZ;
    }
    Goto01_super(pEm, pEm->Free.em22.Wall_dir_new << 10, 0x20);
}

void Wall_turn_end_em22(ENEMY_WORK *pEm) {
    SVECTOR Svec = { 0x0898, -0x69D, 0 };
    s32 r;

    Rot_vector_super(pEm->Cdir.y, pEm->pSuper, &Svec, &Svec);
    pEm->M.t.x = pEm->Free.em22.Dest_x + Svec.x;
    pEm->M.t.y += Svec.y;
    pEm->M.t.z = pEm->Free.em22.Dest_z + Svec.z;
    r = Get_axis2(pEm->pSuper);
    Add_dir_em22.x = Axis_add_tbl[r][pEm->Free.em22.Wall_dir_new][0];
    Add_dir_em22.y = Axis_add_tbl[r][pEm->Free.em22.Wall_dir_new][1];
    Add_dir_em22.z = Axis_add_tbl[r][pEm->Free.em22.Wall_dir_new][2];
    pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
}

s32 Em22_wall_hosei_em22(ENEMY_WORK *pEm, SVECTOR *pFront_pos) {
    SVECTOR Ck_pos;
    Vec3i Ck_posV;
    u32 Floor;
    u32 Hit_flg = EM22_WALL_GOES_ON;
    SCA_DATA **ppSca_data;
    u8 Wall_dir;

    Rot_vector_super(pEm->Cdir.y, pEm->pSuper, pFront_pos, &Ck_pos);
    pEm->Timer2 = ((Direction_ck(0, 0, Ck_pos.x, Ck_pos.z) + 0x100) & 0xC00) >> 10;
    Ck_posV.x = Ck_pos.x + pEm->M.t.x;
    Ck_posV.y = Ck_pos.y;
    Ck_posV.z = Ck_pos.z + pEm->M.t.z;
    Floor = 1 << (pEm->M.t.y / -1800);
    Sca_ck_hit(&Ck_posV, 10, Floor, SCA_ID_CRAWLABLE);
    ppSca_data = G.pSca_hit_data;
    if (*ppSca_data == NULL) {
        return EM22_WALL_ENDS;
    }
    Sca_ck_hit(&Ck_posV, 10, Floor, SCA_ID_CRAWLABLE | SCA_ID_STOPS_ENEMIES);
    do {
        if ((*ppSca_data)->Id & SCA_ID_CRAWLABLE) {
            Wall_dir = Sca_get_dir(&Ck_posV, *ppSca_data);
            if (*ppSca_data != pEm->Free.em22.pSca_dat) {
                pEm->Free.em22.pSca_dat = *ppSca_data;
                if ((Wall_dir ^ (u8)pEm->Timer3) & 1) {
                    pEm->Free.em22.pSca_dat = *ppSca_data;
                    return Wall_dir;
                }
            } else if (pEm->Timer3 & 1) {
                pEm->M.t.z = Sca_get_pos((u8)pEm->Timer3, *ppSca_data);
            } else {
                pEm->M.t.x = Sca_get_pos((u8)pEm->Timer3, *ppSca_data);
            }
        } else {
            Hit_flg |= EM22_WALL_BLOCKED;
        }
        ppSca_data++;
    } while (*ppSca_data != NULL);
    return Hit_flg;
}

s32 Em22_tongue_move_em22(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[22];

    switch (pEm->Free.em22.Tongue_Rno) {
    case 0:
        break;
    case 1:
        pEm->Free.em22.tongue_cnt = 0;
        pEm->Free.em22.Tongue_Rno++;
        /* fallthrough */
    case 2:
        if (++pEm->Free.em22.tongue_cnt == 17) {
            pEm->Free.em22.Tongue_Rno++;
        }
        break;
    case 3:
        pP_ptr->Be_flg = PARTS_BE_ACTIVE;
        pP_ptr->pSa_dat_head[3].weight += 0x800;
        Sa_parts_allmv(pEm, pP_ptr);
        if (pP_ptr->pSa_dat_head[3].weight >= 0x1000) {
            pEm->Free.em22.Tongue_Rno++;
        }
        break;
    case 4:
        pP_ptr->pSa_dat_head[4].weight += 0x400;
        Sa_parts_allmv(pEm, pP_ptr);
        if (pP_ptr->pSa_dat_head[4].weight >= 0x1000) {
            pEm->Free.em22.tongue_cnt = 4;
            pEm->Free.em22.Tongue_Rno++;
        }
        break;
    case 5:
        (pP_ptr->pSa_dat_head + 1 + pEm->Free.em22.tongue_cnt)->weight += 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        if ((pP_ptr->pSa_dat_head + 1 + pEm->Free.em22.tongue_cnt)->weight >= 0x1000) {
            if (++pEm->Free.em22.tongue_cnt == 11) {
                pEm->Free.em22.Tongue_Rno++;
                pP_ptr->pSa_dat_head[3].weight = 0;
                pP_ptr->pSa_dat_head[4].weight = 0;
                pP_ptr->pSa_dat_head[5].weight = 0;
                pP_ptr->pSa_dat_head[6].weight = 0;
                pP_ptr->pSa_dat_head[7].weight = 0;
                pP_ptr->pSa_dat_head[8].weight = 0;
                pP_ptr->pSa_dat_head[9].weight = 0;
                pP_ptr->pSa_dat_head[10].weight = 0;
            }
        }
        break;
    case 6:
        pP_ptr->pSa_dat_head[11].weight -= 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        if (pP_ptr->pSa_dat_head[11].weight <= 0) {
            pEm->Free.em22.Tongue_Rno = 0;
            Tongue_flg = 0;
            pP_ptr->Be_flg = 0;
        }
        break;
    }
    return 0;
}

void Shadow_move_em22(ENEMY_WORK *pEm) {
    KAGE_WORK *pKage = pEm->pKage_work;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec = { 0 };
    s32 Kage_mag;

    switch (pEm->Free.em22.Kage_Rno) {
    case 0:
        Kage_mag = 9000 - (pEm->Ground - pParts->Workm.t.y);
        if (Kage_mag < 0) {
            Kage_mag = 0;
        }
        pKage->Half_x = pEm->Free.em22.Kage_x * Kage_mag / 9000;
        pKage->Half_z = pEm->Free.em22.Kage_z * Kage_mag / 9000;
        break;
    case 1:
        pKage->pPos = &pParts[2].Workm.t;
        pEm->Timer1 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->Free.em22.Kage_Rno++;
        /* fallthrough */
    case 2:
        if (pEm->Timer1 < 0x70) {
            if (++pEm->Timer1 < 16) {
                pKage->Prim[0].col.c.r = (G.blood_color >> 24) * (pEm->Timer1 + 1) >> 4;
                pKage->Prim[0].col.c.g = ((G.blood_color >> 16) & 0xFF) * (pEm->Timer1 + 1) >> 4;
                pKage->Prim[0].col.c.b =((G.blood_color >> 8) & 0xFF) * (pEm->Timer1 + 1) >> 4;
            }
            pKage->Half_x += 4;
            pKage->Half_z += 4;
        }
        break;
    }
    if (pEm->Life > 0 && !(Rnd() & 0x1F)) {
        Esp_call(0x150800, 0, &pParts[9].Workm, &Svec);
    }
}

ENEMY_WORK *Em22_search_lv0_em22(ENEMY_WORK *pEm) {
    if (G.Player.Life >= 0) {
        if (pEm->Routine_0 == 7) {
            pEm->Free.em22.Sence_lv = 0;
        } else if (pEm->Free.em22.Attribute & EM22_ATTR_JUST_HIT) {
            return (ENEMY_WORK *)&G.Player;
        } else if (pEm->At_em_no < 2) {
            pEm->Free.em22.Sence_lv = 1;
            return G.pEnemy[pEm->At_em_no];
        } else {
            switch ((u32)Branch(pEm->L_pl, 3000, 9000, 9100)) {
            case 0:
                if (!(G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_LOUD_STEP)) &&
                    !(G.Room_player_flg & (ROOM_PL_QUIET_STEP | ROOM_PL_AIM_GUN))) {
                    return NULL;
                }
                pEm->Free.em22.Sence_lv = 1;
                return (ENEMY_WORK *)&G.Player;
            case 1:
                if (!(G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_LOUD_STEP))) {
                    return NULL;
                }
                pEm->Free.em22.Sence_lv = 1;
                return (ENEMY_WORK *)&G.Player;
            case 2:
            case 3:
                if (G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_LOUD_STEP)) {
                    pEm->Free.em22.Sence_lv = 1;
                    return (ENEMY_WORK *)&G.Player;
                }
                break;
            }
        }
    }
    return NULL;
}

ENEMY_WORK *Em22_search_lv1_em22(ENEMY_WORK *pEm) {
    if (G.Player.Life >= 0) {
        if (pEm->Routine_0 == 7) {
            pEm->Free.em22.Sence_lv = 0;
        } else if (pEm->Free.em22.Attribute & EM22_ATTR_JUST_HIT) {
            pEm->Free.em22.Sence_lv = 1;
            return (ENEMY_WORK *)&G.Player;
        } else if (pEm->At_em_no < 2) {
            pEm->Free.em22.Sence_lv = 2;
            return G.pEnemy[pEm->At_em_no];
        } else {
            switch ((u32)Branch(pEm->L_pl, 3000, 5000, 7000)) {
            case 0:
                if (!G.Player.Routine_1) {
                    return NULL;
                }
                pEm->Free.em22.Sence_lv = 2;
                return (ENEMY_WORK *)&G.Player;
            case 1:
                if (!(G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_LOUD_STEP)) &&
                    !(G.Room_player_flg & (ROOM_PL_QUIET_STEP | ROOM_PL_AIM_GUN))) {
                    return NULL;
                }
                pEm->Free.em22.Sence_lv = 2;
                return (ENEMY_WORK *)&G.Player;
            case 2:
            case 3:
                if (G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_LOUD_STEP)) {
                    pEm->Free.em22.Sence_lv = 2;
                    return (ENEMY_WORK *)&G.Player;
                }
                break;
            }
        }
    }
    return NULL;
}

/* The two hit boxes for the floor and the ceiling. */
void Em22_Atd_set_1_em22(ENEMY_WORK *pEm) {
    pEm->nOba = 2;
    pEm->Atd[0].Ofs_x = 0x2A0;
    pEm->Eff_at_r = 0x2BC;
    pEm->Atd[0].Ofs_z = pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].At_w = 0x250;
    pEm->Atd[0].At_h = 0x258;
    pEm->Atd[0].W = pEm->Atd[0].D = 0x3E8;
    pEm->Atd[1].Ofs_x = -0x60;
    pEm->Atd[1].Ofs_y = -0x180;
    pEm->Atd[0].At_d = 0x250;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_d = pEm->Atd[1].D = pEm->Atd[1].At_h = pEm->Atd[1].At_w = pEm->Atd[1].W = 0x180;
}

/* The three hit boxes for a wall. */
void Em22_Atd_set_2_em22(ENEMY_WORK *pEm) {
    pEm->nOba = 3;
    pEm->Atd[0].Ofs_x = 0x2A0;
    pEm->Atd[0].Ofs_y = -0xC8;
    pEm->Eff_at_r = 0x1E4;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].W = 0x180;
    pEm->Atd[0].At_w = 0x180;
    pEm->Atd[0].D = 0x180;
    pEm->Atd[0].At_d = 0x180;
    pEm->Atd[0].At_h = 0x258;
    pEm->Atd[1].Ofs_x = -0x60;
    pEm->Atd[1].Ofs_y = -0x180;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].W = 0x180;
    pEm->Atd[1].At_w = 0x180;
    pEm->Atd[1].At_h = 0x180;
    pEm->Atd[1].D = 0x180;
    pEm->Atd[1].At_d = 0x180;
    pEm->Atd[2].Ofs_x = 0x400;
    pEm->Atd[2].Ofs_y = 0x70;
    pEm->Atd[2].Ofs_z = 0;
    pEm->Atd[2].W = 0x380;
    pEm->Atd[2].At_w = 0x380;
    pEm->Atd[2].At_h = 0x180;
    pEm->Atd[2].D = 0x380;
    pEm->Atd[2].At_d = 0x380;
}

void Em22_Foot_set_em22(ENEMY_WORK *pEm, u32 Foot_no) {
    MATRIX M;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr->M, &M);
    pP_ptr = &pP_ptr[Foot_no * 4 + 16];
    CompM(&M, &pP_ptr[-2].M, &M);
    CompM(&M, &pP_ptr[-1].M, &M);
    CompM(&M, &pP_ptr->M, &M);
    pEm->M.t.x -= M.t.x - pP_ptr->Workm.t.x;
    pEm->M.t.z -= M.t.z - pP_ptr->Workm.t.z;
}

/* Spawns pWb->Num effects from Blood_point_tbl, then sparks and tints by the weapon (Wep_no).
   Declared s32 though it returns nothing (void: 4 instructions differ). */
s32 Blood_move_em22(ENEMY_WORK *pEm, WEP_BLOOD *pWb, u32 Front_flg) {
    u32 No = pWb->Num;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    u32 Range = pWb->Range;
    u32 Ofs;
    BLOOD_DATA *pBd;
    u8 Bp_no;

    if (Front_flg != 0) {
        Ofs = pWb->Ofs_b;
    } else {
        Ofs = pWb->Ofs_f;
    }
    while (No != 0) {
        No--;
        Bp_no = Rnd() & (Range - 1);
        pBd = &Blood_point_tbl[Ofs + Bp_no];
        Esp_call((pWb->Id << 24) | (pWb->Type << 16) | pWb->Zoom, 0, &pParts[pBd->Parts_no].Workm, pBd);
    }
    pEm->Free.em22.Dm_eff_rtn = 0;
    switch (pEm->Free.em22.Wep_no) {
    case ITEM_KNIFE:
        break;
    case ITEM_G_LAUNCHER_ACID:
        if (pParts->Poly_rgb.b[3] != 0x48) {
            Color_chg_em22(pEm, 22, 0x58, 0x58, 0x58);
        }
        break;
    case ITEM_SPARK_SHOT:
        Dm_eff_spark_em22(pEm);
        Color_chg_em22(pEm, 22, 0x48, 0x48, 0x48);
        break;
    case ITEM_G_LAUNCHER_FLAME:
    case ITEM_FLAMETHROWER:
    case ITEM_R_LAUNCHER:
    case ITEM_MACHINE_GUN:
        Color_chg_em22(pEm, 22, 0x48, 0x48, 0x48);
        break;
    }
}

void Dm_eff_spark_em22(ENEMY_WORK *pEm) {
    static DM_ESP2 *pEsp2;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    MATRIX *pMat;

    if (pEm->Free.em22.Dm_eff_rtn == 0) {
        pEsp2 = Spark_tbl;
        pEm->Free.em22.Dm_eff_func = Dm_eff_spark_em22;
        pEm->Free.em22.Dm_eff_rtn++;
        return;
    }
    do {
        if (!(pEsp2->Next_flg & SPARK_NONE)) {
            pMat = &pParts[pEsp2->Parts].Workm;
            Esp_call((Rnd() * 2 + 0x1000) | 0x06000000, 0, pMat, &pEsp2->pos);
        }
    } while (pEsp2++->Next_flg & SPARK_MORE);
    if (pEm->Free.em22.Dm_eff_rtn == 16) {
        pEm->Free.em22.Dm_eff_func = NULL;
    }
    pEm->Free.em22.Dm_eff_rtn++;
}

void Gunarea_chg_em22(ENEMY_WORK *pEm, u32 Id) {
    switch (Id) {
    case 0:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | EM_BE_HITTABLE_HIGH;
        break;
    case 1:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | (EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH);
        break;
    case 2:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | EM_BE_HITTABLE_MIDDLE;
        break;
    case 3:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | (EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE);
        break;
    case 4:
        if (G.Player.Type == ITEM_SHOTGUN || G.Player.Type == ITEM_C_SHOTGUN) {
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | (EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE);
        } else {
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | EM_BE_HITTABLE_LOW;
        }
        break;
    case 5:
        pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
        break;
    }
}

void Color_chg_em22(ENEMY_WORK *pEm, u32 Num, s32 r, s32 g, s32 b) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    u32 i;

    for (i = 0; i < Num; i++) {
        pParts[i].Poly_rgb.w = (pParts[i].Poly_rgb.w & 0xFF000000) | ((b << 16) | (g << 8) | r);
    }
}

/* Turns away from the wall ahead: Wall_at keeps the turn (step, its sign flipped by Flg) while a wall
   stays in front. 0 when there is none. */
s32 Em22_Wall_escape_em22(ENEMY_WORK *pEm, s16 Spd, u32 Flg) {
    SVECTOR Ck_pos = { 1800, 0, 0 };
    Vec3i Vec;
    s32 Dir;
    s32 Cdir;

    Rot_vector_super(pEm->Cdir.y, pEm->pSuper, &Ck_pos, &Ck_pos);
    Vec.x = pEm->M.t.x + Ck_pos.x;
    Vec.z = pEm->M.t.z + Ck_pos.z;
    Sca_ck_hit(&Vec, 400, 1 << pEm->nFloor, SCA_ID_STOPS_ENEMIES);
    if (G.pSca_hit_data[0] != NULL) {
        if (pEm->Free.em22.Wall_at == 0) {
            Dir = ((Sca_get_dir(&pEm->M.t, G.pSca_hit_data[0]) << 10) + 0x800) & 0xFFF;
            Cdir = (pEm->Cdir.y & 0xFFF) - Dir;
            if (abs_s32(Cdir) > 0x800) {
                Cdir -= 0x1000;
            }
            if (Cdir != 0) {
                pEm->Free.em22.Wall_at = Spd;
            } else {
                pEm->Free.em22.Wall_at = -Spd;
            }
            if (Flg != 0) {
                pEm->Free.em22.Wall_at = -pEm->Free.em22.Wall_at;
            }
        }
        pEm->Cdir.y += (s8)pEm->Free.em22.Wall_at;
        return 1;
    }
    pEm->Free.em22.Wall_at = 0;
    return 0;
}

void em22_set_parts_flag_on_death_em22(ENEMY_WORK *pEm) {
    u32 i;
    PARTS_W *pP_ptr;

    for (i = 0, pP_ptr = pEm->pSin_parts_ptr; i < 22; i++) {
        pP_ptr->Be_flg |= PARTS_BE_OWN_VIEW;
        pP_ptr++;
    }
}

void Em22_no_br_em22(void) {

}

/* Routine 0: crawls about (animation 3, then 1), turning from walls, until it notices the player
   (Em22_search_lv0_em22): then it listens (routine 0x0E), or decides (0x0F) if it knew of it already (Sence_lv 2). */
void Em22_mv00_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em22.Gun_area = 4;
    if ((pEm->Free.em22.pTarget = Em22_search_lv0_em22(pEm)) != NULL) {
        switch (pEm->Free.em22.Sence_lv) {
        case 1:
            *(s32 *)&pEm->Routine_0 = 0x010E0000;
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
            break;
        }
        return;
    }
    switch (pEm->Routine_2) {
    case 0:
    case 3:
        pEm->anim.w = 0x03002F00;
        pEm->Free.em22.Wall_at = 0;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        if (++pEm->Routine_3 >= 2) {
            *(s16 *)&pEm->Routine_2 = 0x400;
            goto attack;
        }
        pEm->Routine_2 = 1;
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move2(pEm, Kan, Seq, 0x55)) {
            pEm->Routine_2 = 3;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 2:
        pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, 0x400 | LATE_BACKWARD);
        break;
    attack:
        pEm->anim.w = 0x01001F00;
        /* fallthrough */
    case 4:
        Em22_Wall_escape_em22(pEm, 12, 0);
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move2(pEm, Kan, Seq, 0x80)) {
            if (!(Rnd() & 3)) {
                *(s16 *)&pEm->Routine_2 = 0;
            }
        }
        Add_speedXYZsuper(pEm, 0, 0);
        break;
    }
}

/* Turns to the target at a quarter of the animation's speed, stands for 5 frames, then decides (routine 0x0F). */
void Em22_mv02_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02000F00;
        pEm->Free.em22.Gun_area = 3;
        pEm->Routine_2 = 1;
        pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
    case 1:
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x60);
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Spd.v.x /= 4;
        pEm->Spd.v.z /= 4;
        pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, 0x100);
        Add_speedXYZsuper(pEm, 0, 0);
        break;
    case 2:
        pEm->anim.w = 0x04000F00;
        *(s16 *)&pEm->Routine_2 = 0x300;
    case 3:
        pEm->Routine_3++;
        Joint_move2(pEm, Kan, Seq, 0x100);
        if (pEm->Routine_3 >= 5) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        break;
    }
}

/* Rises (animation 6 in reverse) turning to the target, then looks for it (routine 5). */
void Em22_mv03_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x06000F00;
        pEm->Free.em22.Gun_area = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Routine_2++;
    case 1:
        if (pEm->Free.em22.pTarget != NULL) {
            Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x20);
        }
        if (Joint_move2(pEm, Kan, Seq, 0x100 | LATE_BACKWARD)) {
            pEm->Free.em22.Gun_area = 3;
            *(s32 *)&pEm->Routine_0 = 0x01050000;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
        }
        break;
    }
}

void Em22_mv04_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05000F00;
        pEm->Free.em22.Gun_area = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Routine_2++;
    case 1:
        if (Joint_move2(pEm, Kan, Seq, 0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

/* Looks for the player for 120 frames, then goes down again (routine 4). A target ahead: backs off from it at 40 a
   frame until it is in line, then routine 2; one off to the side: walks to it (0x13). */
void Em22_mv05_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Add_dir_y;

    switch (pEm->Routine_2) {
    case 0:
        if (pEm->Free.em22.pTarget != NULL) {
            pEm->anim.w = 0x02000F00;
            pEm->Free.em22.Gun_area = 3;
            pEm->Routine_2 = 2;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
            goto chase;
        }
        pEm->anim.w = 0x04000F00;
        pEm->Free.em22.Gun_area = 3;
        pEm->Routine_2 = 1;
        pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
        /* fallthrough */
    case 1:
        pEm->Free.em22.pTarget = Em22_search_lv0_em22(pEm);
        pEm->Routine_3++;
        Joint_move2(pEm, Kan, Seq, 0x100);
        if (pEm->Free.em22.pTarget == NULL) {
            if (pEm->Routine_3 > 120) {
                *(s32 *)&pEm->Routine_0 = 0x01040000;
                pEm->anim.w = 0x02000F00;
            }
            break;
        }
        pEm->anim.w = 0x02000F00;
        pEm->Routine_2 = 2;
        /* fallthrough */
    case 2:
    chase:
        if (!Goto00_ck(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x200)) {
            if (SquareRoot0((pEm->Free.em22.pTarget->M.t.x - pEm->M.t.x) *
                                (pEm->Free.em22.pTarget->M.t.x - pEm->M.t.x) +
                            (pEm->Free.em22.pTarget->M.t.z - pEm->M.t.z) *
                                (pEm->Free.em22.pTarget->M.t.z - pEm->M.t.z)) < 4000) {
                Add_dir_y = Goto00_ck(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x40);
            } else {
                Add_dir_y = Goto00_ck(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x10);
                pEm->Routine_3++;
            }
            pEm->Spd.v.x = -40;
            pEm->Spd.v.z = 0;
            pEm->Cdir.y += Add_dir_y;
            Add_speedXZ(pEm, 0);
        } else {
            *(s32 *)&pEm->Routine_0 = 0x01130000;
        }
        Joint_move2(pEm, Kan, Seq, 0x100);
        if (Add_dir_y == 0) {
            *(s32 *)&pEm->Routine_0 = 0x01020000;
        }
        if (pEm->Routine_3 > 32) {
            *(s32 *)&pEm->Routine_0 = 0x01050000;
        }
        break;
    }
}

/* Backs away, low on the floor: at frame 46 of the animation it decides (routine 0x0F). Within 2000 of the target
   and free to attack (At_cnt 0) it strikes (9) or first turns (2); over 4000 off it leaps (0x0A), runs (0x14) or
   uses the tongue (8). */
void Em22_mv06_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01000F00;
        pEm->Free.em22.Gun_area = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Routine_2++;
    case 1:
        if (pEm->Free.em22.At_cnt == 0 && pEm->L_pl < 2000) {
            if (Goto00_ck(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x300)) {
                *(s32 *)&pEm->Routine_0 = 0x01020000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01090000;
            }
            break;
        }
        if (pEm->L_pl > 4000) {
            if (pEm->Free.em22.pTarget->Life >= 100) {
                if ((Rnd() & 7) < 3) {
                    *(s32 *)&pEm->Routine_0 = 0x010A0000;
                } else if (Rnd() & 2) {
                    *(s32 *)&pEm->Routine_0 = 0x01140000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01080000;
                }
            }
            if (pEm->Free.em22.pTarget->Life < 100) {
                if ((Rnd() & 7) < 2) {
                    *(s32 *)&pEm->Routine_0 = 0x010A0000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01140000;
                }
            }
        }
        Spd_get(pEm, Kan, Seq, 1);
        Add_speedXZ(pEm, 0);
        Joint_move2(pEm, Kan, Seq, 0x100 | LATE_BACKWARD);
        if (pEm->anim.b[1] == 46) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        break;
    }
}

/* The tongue, one of them at a time (Tongue_flg): from frame 18 to 25 it hits a target ahead within Tongue_hit_l's
   reach, once, damage 25. No attack for 40 frames then. Done, it decides (routine 0x0F). */
void Em22_mv08_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Tmp_Svec = { 200, 0, 0 };
    PARTS_W *pParts = &pEm->pSin_parts_ptr[9];

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_3 = 0;
        if (pEm->Free.em22.Attribute & EM22_ATTR_LOW) {
            Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x10);
            pEm->Routine_2 += Mot_play2(pEm, 6, 15, 1);
            break;
        }
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (Tongue_flg != 0) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
            break;
        }
        pEm->Timer0 = 0;
        Tongue_flg = pEm->Work_no;
        pEm->Free.em22.Tongue_Rno = 1;
        pEm->Free.em22.Gun_area = 3;
        *(s32 *)&pEm->anim.b[0] = 0x07000300;
        pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
        *(s16 *)&pEm->Routine_2 = 0x200;
        /* fallthrough */
    case 2:
        Spd_get(pEm, Kan, Seq, 0);
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 8);
        if (Joint_move2(pEm, Kan, Seq, 0x400)) {
            pEm->Routine_2++;
        }
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] == 17) {
            Esp_call(0x141800, 0, &pParts->Workm, &Tmp_Svec);
            Snd_se_enem(5, pEm);
        }
        break;
    case 3:
        if (pEm->Free.em22.Tongue_Rno == 0) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        break;
    }
    pEm->Routine_3++;
    if (pEm->Routine_3 > 17 && pEm->Routine_3 < 26 && pEm->Timer0 == 0 && pEm->Free.em22.pTarget->Damage_cnt == 0
        && (s16)Goto00_ck(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x100) == 0
        && pEm->L_pl < Tongue_hit_l[pEm->Routine_3 - 17]) {
        pEm->Free.em22.pTarget->pEnemy_ptr = pEm;
        *(s32 *)&pEm->Free.em22.pTarget->Routine_0 = 0x02000000;
        pEm->Free.em22.pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
        rumble_add_motor0(3, 0);
        rumble_add_motor1_ramp(4, 0xFF, 0x32, 2);
        rumble_add_motor1_ramp(10, 0x8C, 0x32, 2);
        if (Pl_life_down(0x19, 0) & PL_LIFE_DEAD) {
            *(s32 *)&G.Player.Routine_0 = 0x03000000;
        }
        pEm->Free.em22.At_cnt = 40;
        pEm->Timer0 = 1;
    }
}

/* The strike: in frames 2 to 6 it hits a target ahead within 2800, once, damage 15, with no attack for 40 frames
   then. At the animation's end it decides (routine 0x0F). */
void Em22_mv09_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Bpos;
    PARTS_W *pParts = &pEm->pSin_parts_ptr[13];

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_3 = 0;
        if (!(pEm->Free.em22.Attribute & EM22_ATTR_LOW)) {
            pEm->Routine_2 += Mot_play2(pEm, 6, 15, 0);
            break;
        }
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        pEm->anim.w = 0x15000300;
        pEm->Free.em22.Gun_area = 4;
        pEm->Timer0 = 0;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Routine_2++;
        /* fallthrough */
    case 2:
        Spd_get(pEm, Kan, Seq, 0);
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 8);
        if (Joint_move2(pEm, Kan, Seq, 0x400)) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        Add_speedXZ(pEm, 0);
        pEm->Routine_3++;
        if (pEm->Free.em22.pTarget->Damage_cnt == 0 && pEm->Timer0 == 0 && (pEm->Routine_3 > 1 && pEm->Routine_3 < 7)
            && (s16)Goto00_ck(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x154) == 0
            && pEm->L_pl < 2800 && pEm->Free.em22.pTarget->Life >= 0) {
            pEm->Free.em22.pTarget->pEnemy_ptr = pEm;
            *(s32 *)&pEm->Free.em22.pTarget->Routine_0 = 0x02000000;
            pEm->Free.em22.pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
            Bpos.x = pParts->Workm.t.x;
            Bpos.y = pParts->Workm.t.y + 200;
            Bpos.z = pParts->Workm.t.z;
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            rumble_add_motor0(5, 0);
            rumble_add_motor1_ramp(11, 200, 40, 3);
            if (Pl_life_down(15, 0) & PL_LIFE_DEAD) {
                *(s32 *)&G.Player.Routine_0 = 0x03000000;
            }
            pEm->Free.em22.At_cnt = 40;
            pEm->Timer0 = 1;
        }
        break;
    }
}

/* Goes down and makes for the target (animation 0), turning to it: decides (routine 0x0F) within 2500. At the end
   of the animation, over 8000 off, it loses it and idles (0). */
void Em22_mv0c_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x06050300;
        pEm->Free.em22.Gun_area = 4;
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        /* fallthrough */
    case 1:
        if (Joint_move2(pEm, Kan, Seq, 0x400)) {
            pEm->anim.w = 0;
            *(s16 *)&pEm->Routine_2 = 0x200;
        }
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x40);
        break;
    case 2:
        if (pEm->L_pl < 2500) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x40);
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move2(pEm, Kan, Seq, 0x1000)) {
            if (pEm->L_pl > 8000) {
                pEm->Free.em22.Sence_lv = 1;
                *(s32 *)&pEm->Routine_0 = 0x01000000;
                break;
            }
            if (pEm->L_pl < 2000) {
                *(s32 *)&pEm->Routine_0 = 0x010F0000;
            } else if (!(Rnd() & 3)) {
                pEm->anim.w = 0;
                *(s16 *)&pEm->Routine_2 = 0x200;
            } else {
                *(s16 *)&pEm->Routine_2 = 0x200;
            }
        }
        Add_speedXYZsuper(pEm, 0, 0);
        break;
    case 3:
        if (++pEm->Routine_3 >= 6) {
            pEm->anim.w = 0;
            *(s16 *)&pEm->Routine_2 = 0x200;
        }
        break;
    }
}

void Em22_mv0e_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04000F00;
        pEm->Free.em22.Gun_area = 3;
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Timer0 = 0;
        pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
    case 1:
        if (Joint_move2(pEm, Kan, Seq, 0x100)) {
            pEm->anim.w = 0x04000300;
            pEm->Routine_2++;
        }
        break;
    case 2:
        if (Joint_move2(pEm, Kan, Seq, 0x400)) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
        }
        break;
    }
    if (++pEm->Routine_3 > 10) {
        if ((pEm->Free.em22.pTarget = Em22_search_lv1_em22(pEm)) != NULL) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
    }
}

/* Walks to the target for one animation, then decides (routine 0x0F). Over 4000 off it runs instead (0x14); within
   2000 and free to attack (At_cnt 0) it strikes (9). */
void Em22_mv13_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Free.em22.Gun_area = 4;
        pEm->anim.w = 0x01000F00;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Routine_2++;
    case 1:
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x10);
        Spd_get(pEm, Kan, Seq, 0);
        Add_speedXZ(pEm, 0);
        if (Joint_move2(pEm, Kan, Seq, 0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        if (pEm->L_pl > 4000) {
            *(s32 *)&pEm->Routine_0 = 0x01140000;
        } else if (pEm->Free.em22.At_cnt == 0 && pEm->L_pl < 2000) {
            *(s32 *)&pEm->Routine_0 = 0x01090000;
        }
        break;
    }
}

/* Runs to the target, or by the way found to it (Dest_x, Dest_z), at random. Stuck at a wall for 6 frames it keeps
   to the way, for 21 it turns along the wall. Decides (routine 0x0F) within 2200, idles after 180 frames. */
void Em22_mv14_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Free.em22.Gun_area = 4;
        pEm->anim.w = 0x1E000F00;
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Free.em22.Wall_at = 0;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Routine_2++;
    case 1:
        if (pEm->Sca_info.w & SCA_HIT_WALL) {
            pEm->Timer1++;
        } else {
            pEm->Timer1 = 0;
        }
        if (pEm->Timer1 >= 6) {
            pEm->Timer0++;
            if (pEm->Timer1 > 20) {
                if (pEm->Timer1 == 21) {
                    pEm->Free.em22.Wall_at = 0;
                }
                Em22_Wall_escape_em22(pEm, 50, 0);
            } else {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 50);
            }
        } else if (Rnd() & 2) {
            Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 50);
        } else {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 50);
        }
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move2(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        if (++pEm->Timer0 >= 180) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        } else if (pEm->L_pl < 2200) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        break;
    }
}

/* Waits for Sce_free0, then falls as Em22_mv0b_em22 does. */
void em22_drop_to_floor_on_cue_em22(ENEMY_WORK *obj, u32 Kan, u32 Seq) {

    switch (obj->Routine_2) {
    case 0:
        obj->Free.em22.pSca_dat = NULL;
        obj->Sce_free0 = 0;
        obj->anim.w = 0x03000000;
        Joint_move2(obj, Kan, Seq, 0x1000);
        obj->Free.em22.Gun_area = 0;
        obj->Spd.v.y = 0;
        obj->Free.em22.Attribute |= EM22_ATTR_LOW;
        obj->Type |= EM_TYPE_NO_TARGET;
        obj->Routine_2++;
        /* fallthrough */
    case 1:
        if (obj->Sce_free0 != 0) {
            obj->Free.em22.Gun_area = 5;
            obj->anim.w = 0x12000000;
            obj->Timer0 = -1;
            obj->Type &= ~EM_TYPE_NO_TARGET;
            obj->Routine_2++;
        }
        break;
    case 2:
        obj->Spd.v.y += 72;
        obj->M.t.y += obj->Spd.v.y;
        if (Joint_move2(obj, Kan, Seq, 0x1000)) {
            obj->anim.w = 0x13000000;
            obj->Routine_2++;
        }
        break;
    case 3: {
        SVECTOR dir = { 2200, 0, 0 };

        obj->M.t.y += 2700;
        Rot_vector_super(obj->Cdir.y, obj->pSuper, &dir, &dir);
        G.pEm->Cdir.y = (Direction_ck(0, 0, dir.x, dir.z) + 0x100) & 0xC00;
        Em_init_super(obj);
        obj->Routine_2++;
    }
        /* fallthrough */
    case 4:
        obj->anim.w = 0x13000000;
        obj->Spd.v.y += 72;
        obj->M.t.y += obj->Spd.v.y;
        Joint_move2(obj, Kan, Seq, 0x1000);
        if (obj->M.t.y + obj->Spd.v.y + 72 >= 0) {
            obj->anim.w = 0x13000000;
            obj->Routine_2++;
        }
        break;
    case 5:
        obj->Free.em22.Gun_area = 4;
        obj->M.t.y = 0;
        if (Joint_move2(obj, Kan, Seq, 0x1000)) {
            *(s32 *)&obj->Routine_0 = 0x01000000;
        }
        break;
    }
    obj->Timer0++;
}

/* The object's frame: its step through Em22_routine_0, its turn by Add_dir_em22, then its
   collision against the other objects and the room. */
void Em122(ENEMY_WORK *pEm) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    Vec3i Vec;
    Vec3i Pos;
    SVECTOR Svec;
    ENEMY_WORK **ppEm;

    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        *(s32 *)&Add_dir_em22 = 0; // x and y as one word
        Add_dir_em22.z = 0;
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Free.em22.At_cnt != 0) {
            pEm->Free.em22.At_cnt--;
        }
        Em22_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Gunarea_chg_em22(pEm, pEm->Free.em22.Gun_area);
        if (Add_dir_em22.x != 0 || Add_dir_em22.y != 0 || Add_dir_em22.z != 0) {
            Rot_add_matrix(&pEm->M.t, &pEm->Super_vector, &pEm->Super_matrix, &Add_dir_em22);
            pEm->Super_vector.x = (pEm->Super_vector.x + 0x40) & ~0x7F;
            pEm->Super_vector.y = (pEm->Super_vector.y + 0x40) & ~0x7F;
            pEm->Super_vector.z = (pEm->Super_vector.z + 0x40) & ~0x7F;
            RotMatrix(&pEm->Super_vector, pEm->pSuper);
        }
        Em22_tongue_move_em22(pEm);
        if (!(pEm->Free.em22.Attribute & EM22_ATTR_NO_SEQ_SOUND)) {
            Em_seq_sound(pEm);
        }
        if (pEm->Free.em22.Dm_eff_func != NULL) {
            pEm->Free.em22.Dm_eff_func(pEm);
        }
        Vec.x = pParts->Workm.t.x;
        Vec.y = pParts->Workm.t.y;
        Vec.z = pParts->Workm.t.z;
        Oba_set_ofs(pEm, &Vec);
        pEm->At_em_no = 0xFF;
        for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
            if (pEm != *ppEm && ((*ppEm)->Be_flg & EM_BE_ACTIVE)) {
                Oba_ck_hit(*ppEm, pEm);
            }
        }
        Svec = (SVECTOR){ pEm->Free.em22.Sca_ofs, 0, 0 };
        Rot_vector(pEm->Cdir.y, &Svec, &Svec);
        Pos.x = pParts[1].Workm.t.x + Svec.x;
        Pos.y = pParts[1].Workm.t.y + Svec.y;
        Pos.z = pParts[1].Workm.t.z + Svec.z;
        Oba_set_ofs(pEm, &Pos);
        if (pEm->Free.em22.Attribute & EM22_ATTR_NO_WALL_CK) {
            pEm->Free.em22.Attribute &= ~EM22_ATTR_NO_WALL_CK;
            pEm->Sca_old_x = pEm->Atd[0].X;
            pEm->Sca_old_z = pEm->Atd[0].Z;
        } else {
            Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
        }
        Oba_set_ofs(pEm, &Vec);
    }
}
void Em122_Pldm_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* The object's setup: its parts, health, first routine, and the side it starts on (the floor, a wall or
   the ceiling) by EM22_TYPE_SURFACE_MASK of Type. */
void Em22_Init_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *part;

    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    G.pPldamage_Em[0x12] = Em122_Pldm_em22;
    pEm->anim.w = 0x01000000;
    Joint_move2(pEm, Kan, Seq, 0x100);
    pEm->Neck_no = 8;
    pEm->Neck_flg = 0;
    pEm->Be_flg |= EM_BE_TURN_BY_SUPER;
    part = &pEm->pSin_parts_ptr[8];
    part->Free.neck.Add_dir_z = part->Free.neck.Add_dir_y = 0x60;
    part->Free.neck.L_rot_y = 0x200;
    part->Free.neck.N_rot_y = 0;
    part->Free.neck.N_rot_z = 0;
    part->Free.neck.L_rot_z = 0x138;
    part = &pEm->pSin_parts_ptr[22];
    part->Be_flg = 0;
    part->pSuper = &pEm->pSin_parts_ptr[8].Workm;
    part->pOya_parts = &pEm->pSin_parts_ptr[8];
    part->M.t.x = 0;
    part->M.t.y = 0;
    part->M.t.z = 0;
    part->Cdir.x = 0x400;
    part->Cdir.y = 0;
    part->Cdir.z = 0x400;
    RotMatrix(&part->Cdir, &part->M);
    Tongue_flg = 0;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = Em22_life_easy[Rnd() & 0xF];
        if (Flg_ck(G.Common_flg, COMMON_FLG_ANTI_BOW_GAS) != 0) {
            pEm->Life -= 0x14;
        }
    } else {
        pEm->Life = Em22_life[Rnd() & 0xF];
        if (Flg_ck(G.Common_flg, COMMON_FLG_ANTI_BOW_GAS) != 0) {
            pEm->Life -= 0xA;
        }
    }
    pEm->Super_vector.x = pEm->Super_vector.y = pEm->Super_vector.z = 0;
    pEm->Super_matrix = gIdentityMatrix;
    pEm->Free.em22.pTarget = (ENEMY_WORK *)&G.Player;
    pEm->Free.em22.Kage_x = 0x44C;
    pEm->Free.em22.Kage_z = 0x352;
    pEm->Free.em22.Sca_ofs = -0x1F4;
    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Timer0 = pEm->Timer1 = 0;
    pEm->Free.em22.pSca_dat = NULL;
    pEm->Free.em22.Sence_lv = 0;
    pEm->Free.em22.Attribute = 0;
    pEm->Free.em22.At_cnt = 0;
    pEm->Free.em22.Tongue_Rno = 0;
    pEm->Free.em22.Kage_Rno = 0;
    pEm->Free.em22.Dm_eff_rtn = 0;
    pEm->Free.em22.Dm_eff_func = NULL;
    pEm->Be_flg &= ~(EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS);
    if (pEm->Type & EM_TYPE_NO_TARGET) {
        pEm->Routine_1 = Scenario_type_set[pEm->Type & EM22_TYPE_KIND_MASK];
    } else {
        pEm->Routine_1 = Normal_type_set[pEm->Type & EM22_TYPE_KIND_MASK];
    }
    Add_dir_em22.x = Add_dir_em22.y = Add_dir_em22.z = 0;
    switch ((pEm->Type >> 8) & 0xF) {
    case 0:
        Em22_Atd_set_1_em22(pEm);
        break;
    case 1:
        Add_dir_em22.z = 0x400;
        pEm->Timer3 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        Em22_Atd_set_2_em22(pEm);
        break;
    case 2:
        Add_dir_em22.z = -0x400;
        pEm->Timer3 = 2;
        Em22_Atd_set_2_em22(pEm);
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        break;
    case 3:
        Add_dir_em22.x = -0x400;
        pEm->Timer3 = 3;
        Em22_Atd_set_2_em22(pEm);
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        break;
    case 4:
        Add_dir_em22.x = 0x400;
        pEm->Timer3 = 1;
        Em22_Atd_set_2_em22(pEm);
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        break;
    case 5:
        Add_dir_em22.x = 0x800;
        Add_dir_em22.y = 0x800;
        Em22_Atd_set_1_em22(pEm);
        break;
    }
    pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | (EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE);
    Kage_work_set(&pEm->pKage_work, 0, pEm->Free.em22.Kage_x | (pEm->Free.em22.Kage_z << 16), 0,
                         &pEm->pSin_parts_ptr[2].Workm.t);
    pEm->pKage_work->Off_x = 0xFA;
    part = pEm->pSin_parts_ptr;
    part->Workm.t.x = pEm->M.t.x;
    part->Workm.t.y = pEm->M.t.y;
    part->Workm.t.z = pEm->M.t.z;
    part = &pEm->pSin_parts_ptr[1];
    part->Workm.t.x = pEm->M.t.x;
    part->Workm.t.y = pEm->M.t.y;
    part->Workm.t.z = pEm->M.t.z;
    pEm->pTbefore_func = Shadow_move_em22;
}

void Em22_Move_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
}

/* Move: to the nearest wall, up it and onto the ceiling. */
void Em22_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Ck_pos = { 2200, 0, 0 };
    Vec3i Vec;
    Global *pG = &G;
    SCA_DATA **ppSca_data;
    s32 Dis;
    s32 Best_dis = 0x7FFFFFFF;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.b[0] = 1;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (!(pEm->Free.em22.Attribute & EM22_ATTR_LOW)) {
            pEm->Routine_2 += Mot_play2(pEm, 6, 15, 0);
            break;
        }
        pEm->Routine_2++;
        /* fallthrough */
    case 2:
        pEm->Free.em22.Gun_area = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        Sca_search(15, SCA_ID_CRAWLABLE, -1);
        ppSca_data = pG->pSca_hit_data;
        do {
            switch (Sca_get_dir(&pEm->M.t, *ppSca_data)) {
            case 0:
                Dis = abs_s32(pEm->M.t.x - ((*ppSca_data)->X + (*ppSca_data)->W));
                break;
            case 1:
                Dis = abs_s32((*ppSca_data)->Z - pEm->M.t.z);
                break;
            case 2:
                Dis = abs_s32((*ppSca_data)->X - pEm->M.t.x);
                break;
            case 3:
                Dis = abs_s32(pEm->M.t.z - ((*ppSca_data)->Z + (*ppSca_data)->D));
                break;
            }
            if (Dis < Best_dis) {
                Best_dis = Dis;
                pEm->Free.em22.pDest_wall = *ppSca_data;
            }
            ppSca_data++;
        } while (*ppSca_data != NULL);
        pEm->Free.em22.Dest_x = pEm->Free.em22.pDest_wall->X + (pEm->Free.em22.pDest_wall->W >> 1);
        pEm->Free.em22.Dest_z = pEm->Free.em22.pDest_wall->Z + (pEm->Free.em22.pDest_wall->D >> 1);
        pEm->anim.b[1] = 1;
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 3:
        Vec.x = pEm->Free.em22.Dest_x;
        Vec.y = pEm->M.t.y;
        Vec.z = pEm->Free.em22.Dest_z;
        Goto00_super(pEm, &Vec, 0x40);
        if (pEm->Sca_info.w & SCA_HIT_WALL) {
            pEm->Timer1++;
        }
        if (pEm->Timer0 >= 180) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        if (Wall_turn_ck_em22(pEm, &Ck_pos)) {
            Wall_turn_init_em22(pEm);
            pEm->Free.em22.Attribute |= EM22_ATTR_CLIMBING | EM22_ATTR_GOING_UP;
            pEm->Be_flg |= EM_BE_NOT_PUSHED;
            pEm->Routine_2++;
        }
        Mot_play2_sp(pEm, 0, 15, 0);
        break;
    case 4:
        if (Mot_play2(pEm, 0x11, 15, 0)) {
            Wall_turn_end_em22(pEm);
            pEm->Free.em22.Attribute &= ~EM22_ATTR_CLIMBING;
            pEm->Routine_2++;
        } else {
            Wall_turning_em22(pEm);
        }
        break;
    case 5:
        if (Wall_turn_ck_em22(pEm, &Ck_pos)) {
            pEm->Free.em22.Gun_area = 1;
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
            Wall_turn_init_em22(pEm);
            pEm->Routine_2++;
        }
        Mot_play2_sp(pEm, 0, 15, 0);
        break;
    case 6:
        if (Mot_play2(pEm, 0x11, 15, 0)) {
            Wall_turn_end_em22(pEm);
            *(s32 *)&pEm->Routine_0 = 0x01150000;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_GOING_UP;
        } else {
            Wall_turning_em22(pEm);
        }
        break;
    }
}

/* Walks along the wall: tests ahead with Em22_wall_hosei_em22, then turns an inner or outer corner. */
void Em22_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    static SVECTOR Ck_pos = { 2200, 0, 0, 0 };
    SVECTOR Svec;
    s32 Wall_dir;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01000F00;
        pEm->Free.em22.Gun_area = 4;
        pEm->Routine_2 = 1;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        /* fallthrough */
    case 1:
        Wall_dir = Em22_wall_hosei_em22(pEm, &Ck_pos);
        if (Em22_search_lv0_em22(pEm) != NULL || (Wall_dir & EM22_WALL_BLOCKED)) {
            *(s32 *)&pEm->Routine_0 = 0x010D0000;
            break;
        }
        if (Wall_dir >= 0) {
            pEm->Be_flg |= EM_BE_NOT_PUSHED;
            if (Wall_dir & EM22_WALL_ENDS) {
                pEm->Routine_2 = 5;
                goto outer;
            }
            pEm->Routine_2 = 3;
            pEm->Free.em22.Wall_dir_new = Wall_dir;
            goto inner;
        }
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move2(pEm, Kan, Seq, 0x100);
        Add_speedXYZsuper(pEm, 0, 0);
        break;
    case 3:
    inner:
        pEm->anim.w = 0x11000F00;
        pEm->Routine_2 = 4;
        /* fallthrough */
    case 4:
        if (Joint_move2(pEm, Kan, Seq, 0x100)) {
            Add_dir_em22.y = ((u8)pEm->Timer2 - (u8)pEm->Timer3) << 10;
            Add_dir_em22.y += ((u8)pEm->Timer2 - pEm->Free.em22.Wall_dir_new) << 10;
            Svec.x = 0x69D;
            Svec.z = 0;
            Rot_vector(Add_dir_em22.y + ((u8)pEm->Timer2 << 10), &Svec, &Svec);
            if (pEm->Free.em22.Wall_dir_new & 1) {
                pEm->M.t.x += Svec.x;
                pEm->M.t.z = Sca_get_pos(pEm->Free.em22.Wall_dir_new, pEm->Free.em22.pSca_dat);
            } else {
                pEm->M.t.z += Svec.z;
                pEm->M.t.x = Sca_get_pos(pEm->Free.em22.Wall_dir_new, pEm->Free.em22.pSca_dat);
            }
            pEm->Free.em22.Attribute |= EM22_ATTR_NO_WALL_CK;
            pEm->Routine_2 = 0;
            pEm->Timer3 = pEm->Free.em22.Wall_dir_new;
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        }
        break;
    case 5:
    outer:
        pEm->anim.w = 0x10000F00;
        pEm->Routine_2 = 6;
        /* fallthrough */
    case 6:
        if (Joint_move2(pEm, Kan, Seq, 0x100)) {
            Add_dir_em22.y = ((u8)pEm->Timer2 - (u8)pEm->Timer3) << 10;
            Svec.x = 0x670;
            Svec.z = 0;
            Rot_vector(Add_dir_em22.y + ((u8)pEm->Timer2 << 10), &Svec, &Svec);
            pEm->Timer3 = (pEm->Timer3 + (Add_dir_em22.y >> 10)) & 3;
            if (pEm->Timer3 & 1) {
                pEm->M.t.x += Svec.x;
                pEm->M.t.z = Sca_get_pos((u8)pEm->Timer3, pEm->Free.em22.pSca_dat);
            } else {
                pEm->M.t.z += Svec.z;
                pEm->M.t.x = Sca_get_pos((u8)pEm->Timer3, pEm->Free.em22.pSca_dat);
            }
            pEm->Routine_2 = 0;
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        }
        break;
    }
}

void em22_leap_hit_effects_em22(ENEMY_WORK *pEm);

/* Leap attack: jumps at the target and hits it once on the way. */
void Em22_mv0a_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR v = { 0, 400, 0 }; /* set and never read */

    switch (pEm->Routine_2) {
    case 0:
        pEm->Spd.v.x = 0;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        pEm->Free.em22.accel_x = 0;
        pEm->Free.em22.accel_y = 0;
        pEm->Timer0 = 0;
        pEm->Free.em22.start_y = pEm->M.t.y;
        if (!(pEm->Free.em22.Attribute & EM22_ATTR_LOW)) {
            pEm->Routine_2 = 2;
            goto case2;
        }
        pEm->anim.w = 0x06000300;
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, 0x400 | LATE_BACKWARD);
        break;
    case 2:
    case2:
        pEm->Free.em22.Gun_area = 3;
        pEm->Free.em22.accel_x = -10;
        pEm->Free.em22.accel_y = 0;
        pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
    case 3:
        pEm->Routine_2 += Mot_play2(pEm, 0x1F, 0, 0);
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 6);
        break;
    case 4:
        pEm->Spd.v.x = 0x226;
        pEm->Spd.v.y = -0xF5;
        pEm->Free.em22.accel_x = -8;
        pEm->M.t.y -= 0x72F;
        pEm->Free.em22.accel_y = 0x23;
        pEm->Free.em22.Attribute |= EM22_ATTR_LEAPING;
        pEm->Routine_2++;
    case 5:
        pEm->Routine_2 += Mot_play2(pEm, 0x20, 0, 0);
        Goto00(pEm, pEm->Free.em22.pTarget->M.t.x, pEm->Free.em22.pTarget->M.t.z, 0x20);
        if (pEm->Free.em22.pTarget->Damage_cnt == 0 && (pEm->anim.b[1] > 10 && pEm->anim.b[1] < 15)) {
            if ((u32) (Get_dir_pl_em22(pEm) + 0xC7) < 0x38F && pEm->L_pl < 0x898 && pEm->Timer0 == 0) {
                pEm->Free.em22.Dm_eff_func = em22_leap_hit_effects_em22;
                pEm->Free.em22.Dm_eff_rtn = 0;
                pEm->Timer0 = 1;
                pEm->Free.em22.pTarget->pEnemy_ptr = pEm;
                rumble_add_motor0(10, 0);
                rumble_add_motor1_ramp(0x16, 0xFF, 0x32, 3);
                rumble_add_motor1_ramp(0xC, 0x37, 0x28, 0x16);
                Pl_life_down(pEm->Free.em22.pTarget->Life > 110 ? 100 : 80, 0);
                Snd_se_enem(10, pEm);
                if (pEm->Free.em22.pTarget->Life < 0) {
                    *(s32 *)&G.Player.Routine_0 = 0x03000000;
                    pEm->Free.em22.pTarget->Life = -1;
                    G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
                    G.Player.Timer0 = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
                } else {
                    if (pEm->Free.em22.pTarget->Life < 0x28) {
                        pEm->Free.em22.pTarget->Life = 0x28;
                    }
                    *(s32 *)&pEm->Free.em22.pTarget->Routine_0 = 0x02020000;
                    pEm->Free.em22.pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
                }
            }
        }
        break;
    case 6:
        pEm->anim.w = 0x201C0000;
        if (pEm->Free.em22.start_y - 0x60F >= pEm->M.t.y) {
            break;
        }
        pEm->Free.em22.accel_x = -0x3C;
        pEm->Spd.v.y = 0;
        pEm->Free.em22.accel_y = 0;
        pEm->M.t.y = pEm->Free.em22.start_y;
        pEm->Free.em22.Attribute &= ~EM22_ATTR_LEAPING;
        pEm->Routine_2++;
    case 7:
        if (Mot_play2(pEm, 0x21, 0, 0) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
        break;
    }
    pEm->M.t.y += pEm->Spd.v.y;
    Add_speedXZ(pEm, 0);
    pEm->Spd.v.x += pEm->Free.em22.accel_x;
    pEm->Spd.v.y += pEm->Free.em22.accel_y;
    if (pEm->Spd.v.x < 0) {
        pEm->Free.em22.accel_x = 0;
        pEm->Spd.v.x = 0;
    }
}

/* Every second frame a spark at the next offset, turned by the player's Timer0 (eighths of a circle); done at 7. */
void em22_leap_hit_effects_em22(ENEMY_WORK *pEm) {
    SVECTOR ofs[4] = { { 350, -400, 400 }, { 350, -300, 250 }, { 350, -200, 100 }, { 350, -100, -50 } };
    s32 turn;

    if (!(pEm->Free.em22.Dm_eff_rtn & 1)) {
        turn = G.Player.Timer0 << 11;
        Rot_vector(turn, &ofs[pEm->Free.em22.Dm_eff_rtn / 2], &ofs[pEm->Free.em22.Dm_eff_rtn / 2]);
        Set_esp_s_em22((ENEMY_WORK *)&G.Player, 0, 2, 0x2400, 0, 0, &ofs[pEm->Free.em22.Dm_eff_rtn / 2]);
    }
    if (++pEm->Free.em22.Dm_eff_rtn == 7) {
        pEm->Free.em22.Dm_eff_func = NULL;
    }
}

/* Hangs from the ceiling until it notices the player or knows of it (Sence_lv 2); then falls, turning over on the
   way, lands on the floor and idles (routine 0). */
void Em22_mv0b_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x03000000;
        pEm->Free.em22.pSca_dat = NULL;
        pEm->Free.em22.Gun_area = 0;
        pEm->Spd.v.y = 0;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        Joint_move2(pEm, Kan, Seq, 0x1000);
        if (pEm->Free.em22.Sence_lv == 2 || (pEm->Free.em22.pTarget = Em22_search_lv0_em22(pEm)) != NULL) {
            pEm->Free.em22.Gun_area = 5;
            pEm->anim.w = 0x12000000;
            pEm->Timer0 = -1;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->Spd.v.y += 72;
        pEm->M.t.y += pEm->Spd.v.y;
        if (Joint_move2(pEm, Kan, Seq, 0x1000)) {
            pEm->anim.w = 0x13000000;
            pEm->Routine_2++;
        }
        break;
    case 3: {
        SVECTOR dir = { 2200, 0, 0 };

        pEm->M.t.y += 2700;
        Rot_vector_super(pEm->Cdir.y, pEm->pSuper, &dir, &dir);
        G.pEm->Cdir.y = (Direction_ck(0, 0, dir.x, dir.z) + 0x100) & 0xC00;
        Em_init_super(pEm);
        pEm->Routine_2++;
    }
        /* fallthrough */
    case 4:
        pEm->anim.w = 0x13000000;
        pEm->Spd.v.y += 72;
        pEm->M.t.y += pEm->Spd.v.y;
        Joint_move2(pEm, Kan, Seq, 0x1000);
        if (pEm->M.t.y + pEm->Spd.v.y + 72 >= 0) {
            pEm->anim.w = 0x13000000;
            pEm->Routine_2++;
        }
        break;
    case 5:
        pEm->Free.em22.Gun_area = 4;
        pEm->M.t.y = 0;
        if (Joint_move2(pEm, Kan, Seq, 0x1000)) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
    pEm->Timer0++;
}

/* Comes down off a wall: crawls until it is near the floor, then steps off onto it. */
void Em22_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 Tmp;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        Tmp = (u8)pEm->Timer3 - (u8)pEm->Timer2;
        pEm->Be_flg |= EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        if (abs_s32(Tmp) >= 2) {
            Tmp /= -3;
        }
        if (pEm->M.t.y >= pEm->Ground - 0x903) {
            if (pEm->M.t.y > pEm->Ground - 0x631 || pEm->M.t.y < pEm->Ground - 0x66D) {
                pEm->Timer1 = pEm->Ground - 0x64F - pEm->M.t.y;
                pEm->Spd.v.y = pEm->Timer1 / 22;
            } else {
                pEm->Spd.v.y = 0;
                pEm->M.t.y = pEm->Ground - 0x64F;
            }
            if (Tmp < 0) {
                pEm->anim.w = 0x1A000F00;
            } else {
                pEm->anim.w = 0x0C000F00;
            }
            pEm->Routine_2++;
        } else {
            pEm->anim.w = 0x1B000F00;
            if (Tmp < 0) {
                pEm->Timer1 = 1;
            }
            pEm->Routine_2 = 3;
            Em22_Atd_set_1_em22(pEm);
            goto climb;
        }
        /* fallthrough */
    case 1:
        if (pEm->Timer1 > 20 || pEm->Timer1 < -20) {
            pEm->Timer1 -= pEm->Spd.v.y;
            pEm->M.t.y += pEm->Spd.v.y;
        }
        if (Joint_move2(pEm, Kan, Seq, 0x100)) {
            SVECTOR Vec = { 1615, 0, 0 }; /* the step off the wall onto the floor */

            Rot_vector(pEm->Timer3 << 10, &Vec, &Vec);
            pEm->M.t.x += Vec.x;
            pEm->M.t.z += Vec.z;
            pEm->M.t.y = 0;
            Em_init_super(pEm);
            pEm->Free.em22.pSca_dat = NULL;
            pEm->Cdir.y = pEm->Timer2 << 10;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->anim.b[1] = 0;
        Mot_play2_spxz(pEm, 3, 3, 0);
        pEm->Free.em22.Gun_area = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->Timer0++;
        pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        if (pEm->Timer0 >= 4) {
            *(s32 *)&pEm->Routine_0 = 0x010E0000;
        }
        break;
    case 3:
    climb:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move2(pEm, Kan, Seq, (pEm->Timer1 << 16) | 0x100)) {
            pEm->Routine_2 = 0;
        }
        if (pEm->Timer1 != 0) {
            Add_speedXYZsuper(pEm, 0x800, 0);
        } else {
            Add_speedXYZsuper(pEm, 0, 0);
        }
        break;
    }
}

/* Picks the next routine from how far it must turn and how far away the player is, then runs it. */
void Em22_mv0f_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Dir;
    s32 turn;

    if (pEm->Free.em22.pTarget->Life < 0 || pEm->Routine_0 == 7) {
        *(s32 *)&pEm->Routine_0 = 0x010E0000;
    } else if ((pEm->Type & EM22_TYPE_CLIMBS_WHEN_WEAK) && pEm->Life < 0x32 && !(Rnd() & 3)) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    } else {
        Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pEm->Free.em22.pTarget->M.t.x,
                           pEm->Free.em22.pTarget->M.t.z);
        Dir = (Dir - pEm->Cdir.y) & 0xFFF;
        if (Dir > 0x800) {
            Dir = 0x1000 - Dir;
        }
        turn = Branch(Dir, 0x100, 0x200, 0x600);
        switch ((u32) Branch(pEm->L_pl, 0x9C4, 0x1194, 0x1964)) {
        case 0:
            switch ((s16) turn) {
            case 0:
                if (pEm->Free.em22.At_cnt != 0 || (Rnd() & 3)) {
                    *(s32 *)&pEm->Routine_0 = 0x01060000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01090000;
                }
                break;
            case 1:
                if (pEm->Free.em22.At_cnt != 0 || (Rnd() & 3)) {
                    *(s32 *)&pEm->Routine_0 = 0x01060000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01090000;
                }
                break;
            case 2:
            case 3:
                if (pEm->Free.em22.At_cnt != 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01060000;
                } else if (Rnd() & 3) {
                    *(s32 *)&pEm->Routine_0 = 0x01020000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01090000;
                }
                break;
            }
            break;
        case 1:
            switch ((s16) turn) {
            case 0:
                if (pEm->Free.em22.At_cnt != 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01130000;
                    break;
                }
                if (pEm->Free.em22.pTarget->Life >= 0x64) {
                    if ((Rnd() & 7) < 3) {
                        *(s32 *)&pEm->Routine_0 = 0x010A0000;
                    } else if (Rnd() & 2) {
                        *(s32 *)&pEm->Routine_0 = 0x01130000;
                    } else {
                        *(s32 *)&pEm->Routine_0 = 0x01080000;
                    }
                }
                if (pEm->Free.em22.pTarget->Life < 0x64) {
                    if ((Rnd() & 7) < 2) {
                        *(s32 *)&pEm->Routine_0 = 0x010A0000;
                    } else {
                        *(s32 *)&pEm->Routine_0 = 0x01080000;
                    }
                }
                break;
            case 1:
                if (pEm->Free.em22.At_cnt == 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01080000;
                } else if (Rnd() & 1) {
                    *(s32 *)&pEm->Routine_0 = 0x01060000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01130000;
                }
                break;
            case 2:
            case 3:
                *(s32 *)&pEm->Routine_0 = 0x01020000;
                break;
            }
            break;
        case 2:
            switch ((s16) turn) {
            case 0:
                if (pEm->Free.em22.Attribute & EM22_ATTR_JUST_HIT) {
                    *(s32 *)&pEm->Routine_0 = 0x01130000;
                    break;
                }
                if (pEm->Free.em22.pTarget->Life >= 0x64) {
                    if ((Rnd() & 7) < 5) {
                        *(s32 *)&pEm->Routine_0 = 0x010A0000;
                    } else {
                        *(s32 *)&pEm->Routine_0 = 0x01130000;
                    }
                }
                if (pEm->Free.em22.pTarget->Life < 0x64) {
                    if ((Rnd() & 7) < 2) {
                        *(s32 *)&pEm->Routine_0 = 0x010A0000;
                    } else {
                        *(s32 *)&pEm->Routine_0 = 0x01130000;
                    }
                }
                break;
            case 1:
                if (Rnd() & 3) {
                    *(s32 *)&pEm->Routine_0 = 0x01130000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x01020000;
                }
                break;
            case 2:
            case 3:
                *(s32 *)&pEm->Routine_0 = 0x01140000;
                break;
            }
            break;
        case 3:
            if (pEm->L_pl < 0x2710 || pEm->Free.em22.Sence_lv != 2) {
                pEm->Free.em22.Sence_lv = 2;
                switch ((s16) turn) {
                case 0:
                case 1:
                case 2:
                    if (pEm->Free.em22.pTarget->Life >= 0x64) {
                        if ((Rnd() & 7) < 5) {
                            *(s32 *)&pEm->Routine_0 = 0x010A0000;
                        } else {
                            *(s32 *)&pEm->Routine_0 = 0x01140000;
                        }
                    }
                    if (pEm->Free.em22.pTarget->Life < 0x64) {
                        if ((Rnd() & 7) < 2) {
                            *(s32 *)&pEm->Routine_0 = 0x010A0000;
                        } else {
                            *(s32 *)&pEm->Routine_0 = 0x01140000;
                        }
                    }
                    break;
                case 3:
                    *(s32 *)&pEm->Routine_0 = 0x010C0000;
                    break;
                }
            } else {
                *(s32 *)&pEm->Routine_0 = 0x010C0000;
            }
            break;
        }
    }
    if (pEm->Routine_1 != 0xF) {
        Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
    pEm->Free.em22.Attribute &= ~EM22_ATTR_JUST_HIT;
}

/* Falls and turns to face away (case 2 as in Em22_mv0b_em22), lands on y 0 and stands up. */
void Em22_mv10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.b[1] = 0;
        Mot_play2_spxz(pEm, 3, 0, 0);
        if (pEm->Sce_free0 != 0) {
            pEm->Sce_free0 = 0;
            pEm->Spd.v.y = 0;
            pEm->Type &= ~EM_TYPE_NO_TARGET;
            pEm->Routine_2++;
        }
        break;
    case 1:
        pEm->Spd.v.y += 72;
        pEm->M.t.y += pEm->Spd.v.y;
        pEm->Routine_2 += Mot_play2(pEm, 18, 0, 0);
        break;
    case 2: {
        SVECTOR dir = { 2200, 0, 0 };

        pEm->M.t.y += 2700;
        Rot_vector_super(pEm->Cdir.y, pEm->pSuper, &dir, &dir);
        G.pEm->Cdir.y = (Direction_ck(0, 0, dir.x, dir.z) + 0x100) & 0xC00;
        Em_init_super(pEm);
        pEm->anim.w = 0x13000000;
        pEm->Routine_2++;
    }
        /* fallthrough */
    case 3:
        pEm->anim.b[1] = 0;
        pEm->Spd.v.y += 72;
        pEm->M.t.y += pEm->Spd.v.y;
        Joint_move2(pEm, Kan, Seq, 0x100);
        if (pEm->M.t.y + pEm->Spd.v.y + 72 >= 0) {
            pEm->Free.em22.Gun_area = 3;
            Em22_Atd_set_1_em22(pEm);
            pEm->anim.b[0] = 0;
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            pEm->Routine_2++;
        }
        break;
    case 4:
        pEm->M.t.y = 0;
        pEm->Routine_2 += Mot_play2(pEm, 19, 0, 0);
        break;
    case 5:
        Mot_play2_spxz(pEm, 3, 3, 0);
        pEm->Free.em22.Gun_area = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        if (pEm->Sce_free0 != 0) {
            *(s32 *)&pEm->Routine_0 = 0x010E0000;
        }
        break;
    }
}

/* For the script: hangs still until Sce_free0 is set, falls and lands. Set again, it starts to listen (routine
   0x0E). */
void Em22_mv11(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.b[1] = 0;
        Mot_play2_spxz(pEm, 3, 0, 0);
        if (pEm->Sce_free0 != 0) {
            pEm->anim.w = 0x13000F00;
            pEm->Sce_free0 = 0;
            pEm->Spd.v.y = 0;
            pEm->Type &= ~EM_TYPE_NO_TARGET;
            pEm->Routine_2++;
        }
        break;
    case 1:
        pEm->anim.b[1] = 0;
        pEm->Spd.v.y += 72;
        pEm->M.t.y += pEm->Spd.v.y;
        Joint_move2(pEm, Kan, Seq, 0x100);
        if (pEm->M.t.y + pEm->Spd.v.y + 72 >= 0) {
            pEm->Free.em22.Gun_area = 3;
            Snd_se_enem(2, pEm);
            Em22_Atd_set_1_em22(pEm);
            pEm->anim.b[0] = 0;
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->M.t.y = 0;
        pEm->Routine_2 += Mot_play2(pEm, 0x13, 0, 0);
        break;
    case 3:
        Mot_play2_spxz(pEm, 3, 3, 0);
        pEm->Free.em22.Gun_area = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        if (pEm->Sce_free0 != 0) {
            *(s32 *)&pEm->Routine_0 = 0x010E0000;
        }
        break;
    }
}

/* For the script: holds animation 0's first frame until Sce_free0 is set, then plays it, moving, until it is set
   again. */
void Em22_mv12(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.b[1] = 0;
        pEm->Free.em22.Attribute |= EM22_ATTR_NO_SEQ_SOUND;
        Mot_play2(pEm, 0, 0, 0);
        if (pEm->Sce_free0 != 0) {
            pEm->Sce_free0 = 0;
            pEm->anim.b[0] = 0xFF;
            pEm->Routine_2++;
        }
        break;
    case 1:
        Mot_play2_sp(pEm, 0, 0, 0);
        if (pEm->Sce_free0 != 0) {
            pEm->Routine_2++;
        }
        break;
    case 2:
        break;
    }
}

/* On a wall or the ceiling: goes toward the target along it (animation 0). Within 2500, or after 256 frames, it
   drops (routine 0x0B). */
void Em22_mv15(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.b[0] = 1;
        pEm->Timer0 = 0;
        pEm->Free.em22.Wall_at = 0;
        pEm->Routine_2++;
    case 1:
        pEm->Timer0++;
        Goto00_super(pEm, &pEm->Free.em22.pTarget->M.t, 0x40);
        Mot_play2_sp(pEm, 0, 15, 0);
        if (pEm->L_pl < 2500 || pEm->Timer0 >= 256) {
            pEm->Free.em22.Sence_lv = 2;
            *(s32 *)&pEm->Routine_0 = 0x010B0000;
        }
        break;
    }
}

void Em22_mv16(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        Mot_play2(pEm, 14, 0, 0);
        pEm->anim.b[0] = 0;
        pEm->anim.b[1] = 0;
        if (pEm->Sce_free0 != 0) {
            pEm->Routine_2++;
        }
        break;
    case 1:
        if (pEm->anim.b[1] >= 5) {
            Approach_one(&pEm->M.t.y, 0, 100);
        }
        if (Mot_play2_sp(pEm, 14, 0, 0)) {
            *(s32 *)&pEm->Routine_0 = 0x01050000;
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            pEm->Type &= EM_TYPE_NUMBER_MASK;
        }
        break;
    case 2:
        break;
    }
}

void Em22_Damage_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        pEm->Free.em22.pTarget = (ENEMY_WORK *)&G.Player;
        pEm->Free.em22.Wep_no = pEm->Routine_1;
        if (Tongue_flg == pEm->Work_no) {
            Tongue_flg = 0;
        }
        pEm->Free.em22.Sence_lv = 2;
        pEm->Routine_1 = 0xFF;
        Em22_damage_ck_em22(pEm);
        if (pEm->Damage_no != 0) {
            pEm->Be_flg &= ~(EM_BE_THROUGH_CHARACTERS | EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
            pEm->Free.em22.Attribute &= ~(EM22_ATTR_TURN_NO_XZ | EM22_ATTR_TURN_NO_Y | EM22_ATTR_CLIMBING |
                EM22_ATTR_GOING_UP | EM22_ATTR_LEAPING);
        }
    }
    Em22_dm[pEm->Damage_no](pEm, Kan, Seq);
}

/* Picks the damage reaction (Damage_no) from the flags in Attribute, the wall or height, and the
   weapon in Wep_no. */
void Em22_damage_ck_em22(ENEMY_WORK *pEm) {
    u32 Dir;

    if (pEm->Free.em22.Attribute & EM22_ATTR_CLIMBING) {
        pEm->Damage_no = 0;
        return;
    }
    if (pEm->Free.em22.Attribute & EM22_ATTR_LEAPING) {
        pEm->Damage_no = 7;
        return;
    }
    if (pEm->Free.em22.pSca_dat != NULL || pEm->M.t.y < pEm->Ground) {
        if (pEm->Free.em22.Attribute & EM22_ATTR_GOING_UP) {
            pEm->Damage_no = 5;
        } else {
            pEm->Damage_no = 2;
        }
        return;
    }
    Dir = Cdir_ck(pEm, pEm->Free.em22.pTarget);
    switch (pEm->Free.em22.Wep_no) {
    case ITEM_MAGNUM:
    case ITEM_C_MAGNUM:
    case ITEM_SHOTGUN:
    case ITEM_C_SHOTGUN:
    case ITEM_G_LAUNCHER_GRENADE:
        if ((Rnd() & 0xF) < 5) {
            pEm->Damage_no = 1;
        } else if (Dir != 0) {
            pEm->Damage_no = 4;
        } else {
            pEm->Damage_no = 3;
        }
        break;
    case ITEM_G_LAUNCHER_FLAME:
        if (Dir != 0) {
            pEm->Damage_flg |= DAMAGE_FLG_BEHIND;
        } else {
            pEm->Damage_flg &= ~DAMAGE_FLG_BEHIND;
        }
        pEm->Damage_no = 6;
        break;
    case ITEM_G_LAUNCHER_ACID:
        if ((Rnd() & 0xF) < 5) {
            pEm->Damage_no = 1;
        } else if (Dir != 0) {
            pEm->Damage_no = 4;
        } else {
            pEm->Damage_no = 3;
        }
        break;
    case ITEM_C_HAND_GUN:
    case ITEM_BOW_GUN:
    case ITEM_SPARK_SHOT:
    case ITEM_S_MACHINE_GUN:
        pEm->Damage_no = 1;
        break;
    case ITEM_R_LAUNCHER:
        if (Dir != 0) {
            pEm->Damage_flg |= DAMAGE_FLG_BEHIND;
        } else {
            pEm->Damage_flg &= ~DAMAGE_FLG_BEHIND;
        }
        pEm->Damage_no = 6;
        break;
    case ITEM_KNIFE:
    case ITEM_HAND_GUN_VP70:
    case ITEM_HAND_GUN_BROWNING:
    case ITEM_COLT_SAA:
    case ITEM_FLAMETHROWER:
    case ITEM_GATLING_GUN:
    case ITEM_MACHINE_GUN:
        pEm->Damage_no = 0;
        break;
    }
}

/* What follows a hit. Within 2500 of the player: walks at a target that faces it (routine 0x13), else makes for it
   (0x0C) or decides (0x0F). Farther off: runs to one that faces it (0x14), else 0x0C. */
void Em22_damage_after_ck_em22(ENEMY_WORK *pEm) {
    if (pEm->L_pl < 2500) {
        if (!Goto00_ck(pEm->Free.em22.pTarget, pEm->M.t.x, pEm->M.t.z, 0x140)) {
            *(s32 *)&pEm->Routine_0 = 0x01130000;
            pEm->Free.em22.Attribute |= EM22_ATTR_JUST_HIT;
        } else if (Rnd() & 1) {
            *(s32 *)&pEm->Routine_0 = 0x010C0000;
        } else {
            *(s32 *)&pEm->Routine_0 = 0x010F0000;
        }
    } else if (Goto00_ck(pEm->Free.em22.pTarget, pEm->M.t.x, pEm->M.t.z, 0x1E0)) {
        *(s32 *)&pEm->Routine_0 = 0x010C0000;
    } else {
        *(s32 *)&pEm->Routine_0 = 0x01140000;
    }
}

WEP_BLOOD Wep_blood_tbl[] = {
    { 0, 0, 0, 0, 0, 6, 0x2000 },
    { 0, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 1, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 1, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 1, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 1, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 1, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 5, 0, 0, 0x18, 0, 6, 0x2000 },
    { 8, 0, 0, 0x18, 0, 6, 0x2000 },
    { 4, 0, 0xC, 0xC, 5, 4, 0x1400 },
    { 6, 0, 0, 0x18, 5, 4, 0x1800 },
    { 4, 0, 0, 0x18, 4, 9, 0x2800 },
    { 0, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 1, 0, 0xC, 0xC, 0, 6, 0x2000 },
    { 0, 0, 0xC, 0xC, 6, 0, 0x1000 },
    { 1, 0, 0, 0x18, 0, 6, 0x2000 },
    { 6, 0, 0, 0x18, 5, 4, 0x1800 },
    { 1, 0, 8, 0xC, 5, 6, 0x2000 },
    { 1, 0, 8, 0xC, 0, 6, 0x2000 },
    { 1, 0, 8, 0xC, 0, 6, 0x2000 },
};

ObjMoveFunc Em22_routine_0[] = {
    Em22_Init_em22,
    Em22_Move_em22,
    Em22_Damage_em22,
    Em22_Die_em22,
    Em22_Move_em22,
    NULL,
    NULL,
    Em22_Dead,
};

ObjMoveFunc Em22_mv[] = {
    Em22_mv00_em22,
    Em22_mv01,
    Em22_mv02_em22,
    Em22_mv03_em22,
    Em22_mv04_em22,
    Em22_mv05_em22,
    Em22_mv06_em22,
    Em22_mv07,
    Em22_mv08_em22,
    Em22_mv09_em22,
    Em22_mv0a_em22,
    Em22_mv0b_em22,
    Em22_mv0c_em22,
    Em22_mv0d,
    Em22_mv0e_em22,
    Em22_mv0f_em22,
    Em22_mv10,
    Em22_mv11,
    Em22_mv12,
    Em22_mv13_em22,
    Em22_mv14_em22,
    Em22_mv15,
    Em22_mv16,
    em22_drop_to_floor_on_cue_em22,
};

ObjMoveFunc Em22_dm[] = {
    Em22_dm_no_em22,
    Em22_dm_s_em22,
    Em22_dm_fall_em22,
    Em22_dm_lf_em22,
    Em22_dm_lb_em22,
    Em22_dm_fall_v,
    Em22_dm_flame_em22,
    em22_damage_fall_mid_leap_em22,
};

/* A hit that does not stop it: blood, sound 7, and the routine it was in (Tmp_routine) goes on in the same frame.
   With no life left it dies. */
void Em22_dm_no_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Life >= 0) {
        *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
        Snd_se_enem(7, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
        if (pEm->Routine_1 != 0xFF) {
            pEm->Free.em22.Attribute |= EM22_ATTR_JUST_HIT;
            Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
            pEm->Free.em22.Attribute &= ~EM22_ATTR_JUST_HIT;
        }
    } else {
        *(s32 *)&pEm->Routine_0 = 0x03000000;
    }
}

/* Pushed back by the hit, 100 a frame and slowing, turned to the shot or, hit from behind (DAMAGE_FLG_BEHIND), away
   from it. Then Em22_damage_after_ck_em22, or death. */
void Em22_dm_s_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR L_spd;

    if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
        switch (pEm->Routine_3) {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 1);
            pEm->Spd.v.x = 100;
            pEm->Spd.v.z = 0;
            pEm->Spd.v.y = 0;
            Goto01(pEm, pEm->Free.em22.pTarget->Cdir.y, 0x80);
            pEm->anim.w = 0x08000300;
            pEm->Routine_3 = 1;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
            /* fallthrough */
        case 1:
            if (pEm->Spd.v.x > 0) {
                pEm->Spd.v.x -= 6;
            }
            Rot_vector(pEm->Free.em22.pTarget->Cdir.y, &pEm->Spd, &L_spd);
            pEm->M.t.x += L_spd.x;
            pEm->M.t.z += L_spd.z;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x400);
            break;
        case 2:
            if (pEm->Life >= 0) {
                Em22_damage_after_ck_em22(pEm);
            } else {
                *(s32 *)&pEm->Routine_0 = 0x03000000;
            }
            break;
        }
    } else {
        switch (pEm->Routine_3) {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
            pEm->Spd.v.x = 100;
            pEm->Spd.v.z = 0;
            pEm->Spd.v.y = 0;
            Goto01(pEm, pEm->Free.em22.pTarget->Cdir.y + 0x800, 0x80);
            pEm->anim.w = 0x08000300;
            pEm->Routine_3 = 1;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
            /* fallthrough */
        case 1:
            if (pEm->Spd.v.x > 0) {
                pEm->Spd.v.x -= 6;
            }
            Rot_vector(pEm->Free.em22.pTarget->Cdir.y, &pEm->Spd, &L_spd);
            pEm->M.t.x += L_spd.x;
            pEm->M.t.z += L_spd.z;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x400);
            break;
        case 2:
            if (pEm->Life >= 0) {
                Em22_damage_after_ck_em22(pEm);
            } else {
                *(s32 *)&pEm->Routine_0 = 0x03000000;
            }
            break;
        }
    }
}

/* Hit on a wall or in the air: falls, pushed 150 a frame to side Timer3, turns over, lands and gets up, safe from
   more hits until then. With no life left it stays down and Routine_2 goes on (Em22_die_wall). */
void Em22_dm_fall_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR L_spd; // never used
    s32 Up_dir;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_enem(7, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
        pEm->Spd.v.z = 0;
        pEm->Spd.v.x = 0;
        pEm->Spd.v.y = 0;
        switch ((u8)pEm->Timer3) {
        case 0:
            pEm->Spd.v.x = 150;
            break;
        case 1:
            pEm->Spd.v.z = -150;
            break;
        case 2:
            pEm->Spd.v.x = -150;
            break;
        case 3:
            pEm->Spd.v.z = 150;
            break;
        }
        Up_dir = (u8)pEm->Timer2 != 0 ? (u8)pEm->Timer2 : 4;
        if ((u8)pEm->Timer3 - Up_dir >= 0) {
            pEm->anim.w = 0x18000000;
        } else {
            pEm->anim.w = 0x17000000;
        }
        pEm->Routine_3 = 1;
        pEm->Timer0 = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        /* fallthrough */
    case 1:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x1000);
        break;
    case 2:
        pEm->M.t.y += 0x4F5;
        pEm->Cdir.y = ((u8)pEm->Timer2 << 10) - 0x800;
        Em_init_super(pEm);
        pEm->Routine_3++;
        /* fallthrough */
    case 3:
        pEm->anim.w = 0x19000000;
        Joint_move2(pEm, Kan, Seq, 0x400);
        if (pEm->M.t.y < 0) {
            break;
        }
        pEm->Free.em22.pSca_dat = NULL;
        Em22_Atd_set_1_em22(pEm);
        pEm->anim.w = 0x19000000;
        pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        pEm->Routine_3++;
        /* fallthrough */
    case 4:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x1000);
        break;
    case 5:
        if (pEm->Life < 0) {
            pEm->Free.em22.Gun_area = 3;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
            pEm->Routine_2++;
            break;
        }
        pEm->anim.w = 0x16000000;
        pEm->Routine_3++;
        /* fallthrough */
    case 6:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x1000);
        break;
    case 7:
        pEm->Free.em22.Gun_area = 3;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
        Em22_damage_after_ck_em22(pEm);
        break;
    }
    if (pEm->M.t.y + pEm->Spd.v.y + 72 < 0) {
        pEm->Spd.v.y += 48;
        pEm->M.t.y += pEm->Spd.v.y;
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
    } else {
        pEm->M.t.y = 0;
    }
}

/* Hit from the front: thrown back at 50 a frame, turned to the shot, lies up to 17 frames and gets up, safe from
   more hits until then. */
void Em22_dm_lf_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    VECTOR TmpV1; // never used
    VECTOR TmpV2;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_enem(7, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
        pEm->Spd.v.x = 50;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        Rot_vector(pEm->Free.em22.pTarget->Cdir.y, &pEm->Spd, &pEm->Spd);
        Goto01(pEm, pEm->Free.em22.pTarget->Cdir.y + 0x800, 0x80);
        pEm->Timer0 = Rnd() & 0x11;
        pEm->Atd[2].Ofs_x = -0x2A0;
        pEm->Atd[2].Ofs_z = 0;
        pEm->anim.w = 0x09000000;
        pEm->Routine_3 = 1;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        /* fallthrough */
    case 1:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x1000);
        if (pEm->Free.em22.Sca_ofs > -800) {
            pEm->Free.em22.Sca_ofs -= 40;
        }
        pEm->Free.em22.Gun_area = 3;
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        break;
    case 2:
        if (pEm->Life < 0) {
            pEm->Routine_3 = 0;
            pEm->Routine_2++;
            break;
        }
        if (--pEm->Timer0 <= 0) {
            pEm->anim.w = 0x16000300;
            pEm->Timer0 = 0;
            pEm->Routine_3 = 3;
        }
        break;
    case 3:
        pEm->Timer0++;
        if (pEm->Free.em22.Sca_ofs < -500) {
            pEm->Free.em22.Sca_ofs += 80;
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move2(pEm, Kan, Seq, 0x400) != 0) {
            pEm->Free.em22.Sca_ofs = -500;
            pEm->Free.em22.Gun_area = 3;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            Em22_damage_after_ck_em22(pEm);
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* Hit from behind: thrown forward at 100 a frame, then 50, and gets up (animation 5 in reverse), safe from more
   hits until then. */
void Em22_dm_lb_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_enem(7, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 1);
        pEm->Spd.v.x = 100;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        Rot_vector(pEm->Free.em22.pTarget->Cdir.y, &pEm->Spd, &pEm->Spd);
        Goto01(pEm, pEm->Free.em22.pTarget->Cdir.y, 0x80);
        pEm->Timer0 = 0;
        pEm->anim.w =0x0A000300;
        pEm->Routine_3 = 1;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        /* fallthrough */
    case 1:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x400);
        if (++pEm->Timer0 == 4) {
            pEm->Spd.v.x = 50;
            pEm->Spd.v.z = 0;
            pEm->Spd.v.y = 0;
            Rot_vector(pEm->Free.em22.pTarget->Cdir.y, &pEm->Spd, &pEm->Spd);
        }
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        break;
    case 2:
        if (pEm->Life < 0) {
            pEm->Routine_3 = 0;
            pEm->Routine_2++;
            break;
        }
        pEm->anim.w =0x05000F00;
        pEm->Routine_3 = 3;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        /* fallthrough */
    case 3:
        if (Joint_move2(pEm, Kan, Seq, 0x100 | LATE_BACKWARD) != 0) {
            pEm->Free.em22.Gun_area = 3;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            Em22_damage_after_ck_em22(pEm);
        }
        break;
    }
}

/* Hit while it climbs (EM22_ATTR_GOING_UP): drops off the wall, lands 600 out from it and gets up, safe from more
   hits until then. With no life left it stays down and Routine_2 goes on (Em22_die_wall_v_em22). */
void Em22_dm_fall_v(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR L_spd; // never used
    s32 y;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_enem(7, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
        pEm->anim.w = 0x22000000;
        pEm->Routine_3 = 1;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.x = 0;
        pEm->Spd.v.y = 0;
        pEm->Timer0 = 4;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        /* fallthrough */
    case 1:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x1000);
        if (pEm->anim.b[1] < 6) {
            pEm->Spd.v.y = 0;
        }
        break;
    case 2:
        pEm->M.t.y += 0x4F5;
        switch (Get_axis2(pEm->pSuper)) {
        case 0:
        case 1:
            break;
        case 2:
            pEm->M.t.x -= 600;
            break;
        case 3:
            pEm->M.t.x += 600;
            break;
        case 4:
            pEm->M.t.z -= 600;
            break;
        case 5:
            pEm->M.t.z += 600;
            break;
        }
        Em_init_super(pEm);
        pEm->Routine_3++;
        /* fallthrough */
    case 3:
        pEm->anim.w = 0x19000000;
        Joint_move2(pEm, Kan, Seq, 0x400);
        if (pEm->M.t.y < 0) {
            break;
        }
        pEm->Free.em22.pSca_dat = 0;
        Em22_Atd_set_1_em22(pEm);
        pEm->anim.w = 0x19000000;
        pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        pEm->Routine_3++;
        goto wait;
    case 5:
        if (pEm->Life < 0) {
            pEm->Free.em22.Gun_area = 3;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
            pEm->Routine_2++;
            break;
        }
        pEm->anim.w = 0x16000000;
        pEm->Routine_3++;
        /* fallthrough */
    case 4:
    case 6:
    wait:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x1000);
        break;
    case 7:
        pEm->Free.em22.Gun_area = 3;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
        Em22_damage_after_ck_em22(pEm);
        break;
    }
    y = pEm->M.t.y + pEm->Spd.v.y;
    if (y + 0x48 < 0) {
        pEm->M.t.y = y;
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        pEm->Spd.v.y += 0x30;
    } else {
        pEm->M.t.y = pEm->Ground;
    }
}

/* Pushed back by the hit, 100 a frame and slowing, turned to the shot or, hit from behind (DAMAGE_FLG_BEHIND), away
   from it. Then Em22_damage_after_ck_em22, or death. */
void Em22_dm_flame_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR L_spd;

    if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
        switch (pEm->Routine_3) {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 1);
            pEm->Spd.v.x = 100;
            pEm->Spd.v.z = 0;
            pEm->Spd.v.y = 0;
            Goto01(pEm, pEm->Free.em22.pTarget->Cdir.y, 0x80);
            pEm->anim.w = 0x08000300;
            pEm->Routine_3 = 1;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
            /* fallthrough */
        case 1:
            if (pEm->Spd.v.x > 0) {
                pEm->Spd.v.x -= 6;
            }
            Rot_vector(pEm->Free.em22.pTarget->Cdir.y, &pEm->Spd, &L_spd);
            pEm->M.t.x += L_spd.x;
            pEm->M.t.z += L_spd.z;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x400);
            break;
        case 2:
            if (pEm->Life >= 0) {
                Em22_damage_after_ck_em22(pEm);
            } else {
                *(s32 *)&pEm->Routine_0 = 0x03000000;
            }
            break;
        }
    } else {
        switch (pEm->Routine_3) {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
            pEm->Spd.v.x = 100;
            pEm->Spd.v.z = 0;
            pEm->Spd.v.y = 0;
            Goto01(pEm, pEm->Free.em22.pTarget->Cdir.y + 0x800, 0x80);
            pEm->anim.w = 0x08000300;
            pEm->Routine_3 = 1;
            pEm->Free.em22.Attribute &= ~EM22_ATTR_LOW;
            /* fallthrough */
        case 1:
            if (pEm->Spd.v.x > 0) {
                pEm->Spd.v.x -= 6;
            }
            Rot_vector(pEm->Free.em22.pTarget->Cdir.y, &pEm->Spd, &L_spd);
            pEm->M.t.x += L_spd.x;
            pEm->M.t.z += L_spd.z;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x400);
            break;
        case 2:
            if (pEm->Life >= 0) {
                Em22_damage_after_ck_em22(pEm);
            } else {
                *(s32 *)&pEm->Routine_0 = 0x03000000;
            }
            break;
        }
    }
}

void em22_damage_fall_mid_leap_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR L_spd; // never used
    switch (pEm->Routine_3) {
    case 0:
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_enem(7, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
        pEm->Spd.v.z = 0;
        pEm->Spd.v.x = 0;
        pEm->Spd.v.y = 0;
        pEm->anim.w = 0x19000000;
        pEm->Free.em22.Attribute |= EM22_ATTR_LOW;
        pEm->M.t.y += 0x546;
        pEm->Routine_3++;
        /* fallthrough */
    case 1:
        Joint_move2(pEm, Kan, Seq, 0x1000);
        pEm->anim.b[1] = 0;
        if (pEm->M.t.y < pEm->Free.em22.start_y) {
            break;
        }
        pEm->Free.em22.pSca_dat = NULL;
        Em22_Atd_set_1_em22(pEm);
        pEm->anim.w = 0x19000000;
        pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        pEm->Routine_3++;
        /* fallthrough */
    case 2:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x400);
        break;
    case 3:
        if (pEm->Life >= 0) {
            pEm->anim.w = 0x16000000;
            pEm->Routine_3++;
        } else {
            pEm->Free.em22.Gun_area = 3;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
            pEm->Routine_2++;
            break;
        }
        /* fallthrough */
    case 4:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, 0x1000);
        break;
    case 5:
        pEm->Free.em22.Gun_area = 3;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS);
        Em22_damage_after_ck_em22(pEm);
        break;
    }
    if (pEm->M.t.y + pEm->Spd.v.y + 72 < pEm->Free.em22.start_y) {
        pEm->Spd.v.y += 48;
        pEm->M.t.y += pEm->Spd.v.y;
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
    } else {
        pEm->M.t.y = pEm->Free.em22.start_y;
    }
}

/* Picks the death (Damage_no, the entry of Em22_die): 3 with EM22_ATTR_CLIMBING, 5 with EM22_ATTR_LEAPING, 2 or 4 on
   a wall or off the ground, else 1 when the player faces the same way and 0 when not. */
void Em22_die_ck_em22(ENEMY_WORK *pEm) {
    if (pEm->Free.em22.Attribute & EM22_ATTR_CLIMBING) {
        pEm->Damage_no = 3;
    } else if (pEm->Free.em22.Attribute & EM22_ATTR_LEAPING) {
        pEm->Damage_no = 5;
    } else if (pEm->Free.em22.pSca_dat != 0 || pEm->M.t.y < pEm->Ground) {
        if (pEm->Free.em22.Attribute & EM22_ATTR_GOING_UP) {
            pEm->Damage_no = 4;
        } else {
            pEm->Damage_no = 2;
        }
    } else if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
        pEm->Damage_no = 1;
    } else {
        pEm->Damage_no = 0;
    }
}

ObjMoveFunc Em22_die[] = {
    Em22_die_f_em22,
    Em22_die_b_em22,
    Em22_die_wall,
    Em22_die_climb,
    Em22_die_wall_v_em22,
    em22_die_mid_leap,
};

void Em22_Die_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        pEm->Free.em22.Wep_no = pEm->Routine_1;
        pEm->Routine_1 = 0xFF;
        pEm->Free.em22.pTarget = (ENEMY_WORK *)&G.Player;
        Em_dead_flg_on(pEm);
        em22_set_parts_flag_on_death_em22(pEm);
        Em22_die_ck_em22(pEm);
    }
    Em22_die[pEm->Damage_no](pEm, Kan, Seq);
}

void Em22_die_f_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        Snd_se_enem(8, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x1C, 0, 0);
        if (pEm->Free.em22.Sca_ofs > -1000) {
            pEm->Free.em22.Sca_ofs -= 50;
        }
        break;
    case 2:
        pEm->Routine_2++;
    case 3:
        if (Mot_play2(pEm, 11, 15, 0)) {
            pEm->Free.em22.Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    case 4:
    case 5:
        break;
    }
}

void Em22_die_b_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        Snd_se_enem(8, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 1);
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x1D, 15, 0);
        if (pEm->Free.em22.Sca_ofs < -100) {
            pEm->Free.em22.Sca_ofs += 25;
        }
        break;
    case 2:
        pEm->Free.em22.Kage_Rno = 1;
        pEm->Routine_2++;
        break;
    }
}

void Em22_die_wall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        Em22_dm_fall_em22(pEm, Kan, Seq);
        break;
    case 1:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case 2:
        if (Mot_play2(pEm, 11, 15, 0)) {
            pEm->Free.em22.Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    }
}

void Em22_die_climb(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        Em_init_super(pEm);
        Snd_se_enem(8, pEm);
        Blood_move_em22(pEm, &Wep_blood_tbl[pEm->Free.em22.Wep_no], 0);
        pEm->anim.b[0] = 0;
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Mot_play2(pEm, 9, 0, 0);
        break;
    case 2:
        pEm->Routine_2++;
        break;
    case 3:
        if (Mot_play2(pEm, 11, 15, 0)) {
            pEm->Free.em22.Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    }
}

void Em22_die_wall_v_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        Em22_dm_fall_v(pEm, Kan, Seq);
        break;
    case 1:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case 2:
        if (Mot_play2(pEm, 11, 15, 0)) {
            pEm->Free.em22.Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    }
}

void Em22_Scenario(void) {

}

void Em22_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

ObjMoveFunc Em22_pldm_tbl[] = {
    NULL,
};

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. The table's only entry is NULL. */
void Em122_Pldm_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em22_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void em22_die_mid_leap(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        em22_damage_fall_mid_leap_em22(pEm, Kan, Seq);
        break;
    case 1:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case 2:
        if (Mot_play2(pEm, 11, 15, 0)) {
            pEm->Free.em22.Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    }
}

void Set_esp_w_em22(ENEMY_WORK *pEm, s32 Id, s32 Type, s32 Zoom, s16 Cdir_y, s32 Parts_no, SVECTOR *pSvec) {
    SVECTOR Svec;
    PARTS_W *pParts = &pEm->pSin_parts_ptr[Parts_no];

    ApplyMatrixSV(&pParts->Workm, pSvec, &Svec);
    Svec.x += pParts->Workm.t.x;
    Svec.y += pParts->Workm.t.y;
    Svec.z += pParts->Workm.t.z;
    Esp_call((Id << 24) | (Type << 16) | Zoom, Cdir_y, &gIdentityMatrix, &Svec);
}

void Set_esp_s_em22(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Zoom, u32 Cdir_y, u32 Parts_no, SVECTOR *pSvec) {
    Esp_call((Id << 24) | (Type << 16) | Zoom, Cdir_y, &pEm->pSin_parts_ptr[Parts_no].Workm, pSvec);
}

/* The angle from pEm to the player, less its own heading, as -0x800..0x7FF. */
s32 Get_dir_pl_em22(ENEMY_WORK *pEm) {
    s16 Dir;

    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, ((ENEMY_WORK *)&G.Player)->M.t.x, ((ENEMY_WORK *)&G.Player)->M.t.z);
    Dir = (Dir - pEm->Cdir.y) & 0xFFF;
    if (Dir > 0x800) {
        Dir |= 0xF000;
    }
    return Dir;
}
