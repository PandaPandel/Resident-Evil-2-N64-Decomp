#include "common.h"
#include "game.h"
#include "gmath.h"
#include "main.h"
#include "collision.h"
#include "player.h"
#include "subpl_tbl.h"

/* Moves o and its box by v. */
#define obj_move_x(o, v)          \
    {                             \
        Bak = (v);                \
        (o)->Atd[0].X += Bak;     \
        (o)->M.t.x += Bak;        \
    }
#define obj_move_z(o, v)          \
    {                             \
        Bak = (v);                \
        (o)->Atd[0].Z += Bak;     \
        (o)->M.t.z += Bak;        \
    }

u16 Up_add_tbl[] = {
    884, 1251, 581, 971, 800, 800, 800, 800, 800, 800, 800, 800,
    800, 800, 800, 800, 800, 800, 800, 600,
};

u16 Down_add_tbl[] = {
    884, 653, 854, 581, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 600,
};

/* never read */
s16 Box_sub_tbl[] = {
    -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128, -128,
    -128, -128, -128, -128, -128, -128, -128, -180,
};

u16 Up_add_Spl_tbl[] = {
    0x320, 0x320, 0x320, 0x320, 0x320, 0x258, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320,
    0x320, 0x320, 0x320, 0x258, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320,
    0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x320, 0x258,
};

u16 Down_add_Spl_tbl[] = {
    0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x258, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8,
    0x3E8, 0, 0, 0x258, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8,
    0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x3E8, 0x258, 0, 0, 0, 0,
};

/* 1 when pEm's and pOm's boxes touch; Flg 2 only asks. Else pEm records pOm's slot, pOm pEm's Work_no, and the
   one that moves (pOm when Flg is set, else pEm) is put back outside the other: vertically if they were clear of
   each other that way last frame, else along an axis they were clear on, else along the shallower axis. */
s32 Oma_ck_oba(ENEMY_WORK *pEm, ENEMY_WORK *pOm, u32 Flg) {
    static u32 Y_flg_old; /* last frame's vertical overlap */
    s32 Wx;
    s32 Wz;
    s32 Dx;
    s32 Dz;
    s32 Dy;
    s32 Wy;
    s32 Dy2;
    s32 Y_flg;
    s32 Bak;
    s32 Dold;

    if (pEm->Be_flg & EM_BE_THROUGH_OBJECTS) {
        return 0;
    }
    if (pOm->Be_flg & EM_BE_THROUGH_CHARACTERS) {
        return 0;
    }
    Wz = pEm->Atd[0].At_w;
    Wx = Wz + pOm->Atd[0].W;
    Wz += pOm->Atd[0].D;
    Dx = pOm->Atd[0].X - pEm->Atd[0].X;
    Dz = pOm->Atd[0].Z - pEm->Atd[0].Z;
    if ((u32)(Dx + Wx) > (Wx << 1)) {
        return 0;
    }
    if ((u32)(Dz + Wz) > (Wz << 1)) {
        return 0;
    }
    Dy = pOm->Atd[0].Y - pEm->Atd[0].Y;
    Wy = pEm->Atd[0].At_h + pOm->Atd[0].At_h;
    Y_flg = (u32)(Dy + Wy) < (Wy << 1);
    if (!Y_flg) {
        return 0;
    }
    if (Flg == 2) {
        return 1;
    }
    pEm->At_obj_no = pOm - G.Ob_model;
    pOm->At_em_no = pEm->Work_no;
    Dy2 = pOm->Old_y2 - pEm->Old_y2;
    Y_flg_old = (u32)(Dy2 + Wy) < (Wy << 1);
    if ((Y_flg_old ^ Y_flg) & Y_flg) {
        if (Flg != 0) {
            pOm->M.t.y = pEm->Atd[0].Y - pOm->Atd[0].Ofs_y + (Dy < 0 ? -Wy : Wy);
            pOm->Atd[0].Y = pOm->M.t.y + pOm->Atd[0].Ofs_y;
        } else {
            pEm->M.t.y = pOm->Atd[0].Y - pEm->Atd[0].Ofs_y + (Dy < 0 ? Wy + 1 : -Wy);
            pEm->Atd[0].Y = pEm->M.t.y + pEm->Atd[0].Ofs_y;
        }
    } else {
        if ((u32)(pOm->Atd[0].X - pEm->Old_x2 + Wx) > (Wx << 1)) {
            Wx++;
            Dold = pEm->Atd[0].X - pEm->Old_x2;
            if (Flg != 0) {
                obj_move_x(pOm, pEm->Atd[0].X + (Dold < 0 ? -Wx : Wx) - pOm->Atd[0].X);
            } else {
                obj_move_x(pEm, pOm->Atd[0].X + (Dold >= 0 ? -Wx : Wx) - pEm->Atd[0].X);
            }
            return 1;
        }
        if ((u32)(pOm->Atd[0].Z - pEm->Old_z2 + Wz) > (Wz << 1)) {
            Wz++;
            Dold = pEm->Atd[0].Z - pEm->Old_z2;
            if (Flg != 0) {
                obj_move_z(pOm, pEm->Atd[0].Z + (Dold < 0 ? -Wz : Wz) - pOm->Atd[0].Z);
            } else {
                obj_move_z(pEm, pOm->Atd[0].Z + (Dold >= 0 ? -Wz : Wz) - pEm->Atd[0].Z);
            }
            return 1;
        }
        if (abs_s32(Dx * Wz) > abs_s32(Dz * Wx)) {
            Wx++;
            if (Flg != 0) {
                obj_move_x(pOm, pEm->Atd[0].X + (Dx < 0 ? -Wx : Wx) - pOm->Atd[0].X);
            } else {
                obj_move_x(pEm, pOm->Atd[0].X + (Dx >= 0 ? -Wx : Wx) - pEm->Atd[0].X);
            }
        } else {
            Wz++;
            if (Flg != 0) {
                obj_move_z(pOm, pEm->Atd[0].Z + (Dz < 0 ? -Wz : Wz) - pOm->Atd[0].Z);
            } else {
                obj_move_z(pEm, pOm->Atd[0].Z + (Dz >= 0 ? -Wz : Wz) - pEm->Atd[0].Z);
            }
        }
    }
    return 1;
}

/* 1 after pushing pOm2 out of pOm's box (onto its top or bottom if pOm2 was clear of it vertically last
   frame, else sideways along the shallower axis); 0 when they do not touch. */
s32 Oma_ck_om(ENEMY_WORK *pOm, ENEMY_WORK *pOm2) {
    u8 unused[8]; /* never used: it holds the stack frame */
    s32 ah;
    s32 dx;
    s32 dz;
    s32 wx;
    s32 wz;
    s32 dy;
    s32 h;
    s32 Flg;
    s32 Flg_old;
    s32 v;
    s32 Bak;
    s32 nv;

    if ((pOm->Be_flg | pOm2->Be_flg) & EM_BE_THROUGH_OBJECTS) {
        return 0;
    }
    if (pOm->Be_flg & pOm2->Be_flg & EM_BE_OM_PASS_EACH_OTHER) {
        return 0;
    }
    dx = pOm2->Atd[0].X - pOm->Atd[0].X;
    dz = pOm2->Atd[0].Z - pOm->Atd[0].Z;
    wx = pOm->Atd[0].W + pOm2->Atd[0].W;
    wz = pOm->Atd[0].D + pOm2->Atd[0].D;
    if ((u32)(dx + wx) > (wx << 1)) {
        return 0;
    }
    if ((u32)(dz + wz) > (wz << 1)) {
        return 0;
    }
    dy = pOm2->Atd[0].Y - pOm->Atd[0].Y;
    h = pOm->Atd[0].At_h + pOm2->Atd[0].At_h;
    Flg = (u32)(dy + h) <= (h << 1);
    if (!Flg) {
        return 0;
    }
    v = (pOm2->Old_y + pOm2->Atd[0].Ofs_y) - (pOm->Old_y + (ah = pOm->Atd[0].Ofs_y));
    Flg_old = (u32)(v + h) <= (h << 1);
    if ((Flg_old ^ Flg) & Flg) {
        pOm2->M.t.y = pOm->M.t.y + ah - pOm2->Atd[0].Ofs_y + (dy < 0 ? -1 - h : 1 + h);
    } else {
        if (abs_s32(dx * wz) > abs_s32(dz * wx)) {
            Bak = pOm2->M.t.x;
            pOm2->M.t.x = pOm->M.t.x + (dx < 0 ? -1 - wx : 1 + wx);
            pOm2->Atd[0].X += pOm2->M.t.x - Bak;
        } else { // (the same sum as for x: 6 instructions differ)
            Bak = pOm2->M.t.z;
            nv = pOm->M.t.z;
            if (dz < 0) {
                nv--;
                v = nv - wz;
            } else {
                nv++;
                v = nv + wz;
            }
            pOm2->M.t.z = v;
            pOm2->Atd[0].Z += v - Bak;
        }
    }
    return 1;
}

/* Is pOm right ahead of pEm? Oma_front_ck with a nearer point (Atd[0].At_w * 1.2 + 0x80 ahead), and with pEm's own
   half-width added to pOm's on the other axis. */
s32 Oma_ck_front(ENEMY_WORK *pEm, ENEMY_WORK *pOm) {
    SVECTOR Svec;
    s32 X;
    s32 Z;
    s32 W;
    s32 D;

    Svec.x = pEm->Atd[0].At_w * 120 / 100 + 0x80;
    Svec.z = 0;
    Rot_vector(pEm->Cdir.y, &Svec, &Svec);
    Svec.x += pEm->M.t.x;
    Svec.z += pEm->M.t.z;
    W = pOm->Atd[0].W - 0x80;
    D = pOm->Atd[0].D - 0x80;
    X = pOm->M.t.x - pEm->M.t.x;
    Z = pOm->M.t.z - pEm->M.t.z;
    if ((u32)(X + W) > (W << 1) && (u32)(Z + D) > (D << 1)) {
        return 0;
    }
    if (abs(X) > abs(Z)) {
        X = Svec.x - pOm->Atd[0].X;
        Z = pEm->M.t.z - pOm->Atd[0].Z;
        D += pEm->Atd[0].W;
    } else {
        X = pEm->M.t.x - pOm->Atd[0].X;
        Z = Svec.z - pOm->Atd[0].Z;
        W += pEm->Atd[0].W;
    }
    if ((u32)(X + W) > (W << 1)) {
        return 0;
    }
    return (u32)(Z + D) <= (D << 1);
}

ENEMY_WORK *Oma_on_check(ENEMY_WORK *pEm);
s32 Oma_obj_ck_all(void *pPos, ENEMY_WORK *pEm);

/* Can the player climb up or down here? Tests two points ahead, along the heading rounded to a quarter turn:
   Up_add_tbl[Id] ahead and 0x708 (a floor) up, then Down_add_tbl[Id] ahead at the floor found
   there. The first that passes starts routine 8, with Routine_2 0 to go up or 2 to go down, and returns 1. */
s32 Oma_pl_updown_ck(u32 Id) {
    s16 y;
    SVECTOR Sv;
    Vec3i Add_pos;
    ENEMY_WORK *pEm = (ENEMY_WORK *)&G.Player;
    s16 Cdir_y = (pEm->Cdir.y + 0x200) & ~0x3FF;
    ENEMY_WORK *pOn_om;
    ENEMY_WORK *pOm;
    s32 hit;
    s32 wall;

    if (pEm->nFloor < 0x1F) {
        Sv.x = Up_add_tbl[Id];
        Sv.z = 0;
        Rot_vector(Cdir_y, &Sv, &Sv);
        Add_pos.x = Sv.x + pEm->M.t.x;
        Add_pos.y = pEm->M.t.y - 0x708;
        Add_pos.z = Sv.z + pEm->M.t.z;
        hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_ID_STOPS_PLAYER);
        pOn_om = Oma_on_check(pEm);
        if ((hit & SCA_HIT_CLIMB_UP) || pOn_om != NULL) {
            if (Add_pos.y >= (s16)Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, SCA_ID_STOPS_PLAYER, 0)) {
                if (!(Ground_in_flg & GROUND_IN_SOLID) && Oma_obj_ck_all(&Add_pos, pEm) == 0) {
                    if (pOn_om) {
                        pEm->pOn_om = pOn_om;
                    } else {
                        pEm->pOn_om = NULL;
                    }
                    pEm->Routine_1 = 8;
                    pEm->Routine_2 = pEm->Routine_3 = 0;
                    return 1;
                }
            }
        }
    }
    Sv.x = Down_add_tbl[Id];
    Sv.z = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.x = Sv.x + pEm->M.t.x;
    Add_pos.z = Sv.z + pEm->M.t.z;
    Add_pos.y = pEm->M.t.y;
    Add_pos.y = Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, pEm->Sc_id << 8, 0);
    if (Ground_in_pos < Add_pos.y) {
        Add_pos.y = Ground_in_pos;
    }
    wall = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, pEm->Sc_id << 8) & SCA_HIT_CLIMB_DOWN;
    if (Add_pos.y > pEm->M.t.y && (wall != 0 || pEm->pOn_om != NULL)) {
        for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
            if (pOm->Be_flg & EM_BE_ACTIVE) {
                if (!(pOm->Be_flg & EM_BE_THROUGH_CHARACTERS) && pOm != pEm->pOn_om) {
                    if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0) {
                        return 0;
                    }
                    y = Add_pos.y;
                    Add_pos.y = pEm->M.t.y;
                    if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0) {
                        return 0;
                    }
                    Add_pos.y = y;
                }
            }
        }
        if (Oma_obj_ck_all(&Add_pos, pEm) == 0) {
            if (pEm->pOn_om != NULL) {
                pEm->pOn_om = NULL;
            }
            pEm->Routine_1 = 8;
            pEm->Routine_2 = 2;
            pEm->Routine_3 = 0;
            return 1;
        }
    }
    return 0;
}

/* Oma_pl_updown_ck for another character, its distances by kind: 1 with the climbing routine and climb_dir set
   when it can go up or down ahead, else 0. */
s32 Oma_Spl_updown_ck(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    Vec3i Add_pos;
    s16 Cdir_y;
    s16 y;
    s32 hit;
    ENEMY_WORK *pOm;

    Cdir_y = (pEm->Cdir.y + 0x200) & 0xFC00;
    if (pEm->Id < 0x10) {
        Sv.x = Up_add_Spl_tbl[pEm->Id + 0x10];
    } else {
        Sv.x = Up_add_Spl_tbl[pEm->Id - 0x40];
    }
    Sv.z = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.x = Sv.x + pEm->M.t.x;
    Add_pos.y = pEm->M.t.y - 0x708;
    Add_pos.z = Sv.z + pEm->M.t.z;
    if (pEm->Id == 0xF || pEm->Id == 0x45 || pEm->Id == 0x4F) {
        hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_ID_STOPS_SHERRY);
    } else {
        hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_ID_STOPS_PARTNER);
    }
    if ((hit & SCA_HIT_CLIMB_UP) && pEm->nFloor < 0x1F) {
        if (Add_pos.y >= (s16)Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, pEm->Sc_id << 8, 0)
            && !(Ground_in_flg & GROUND_IN_SOLID)) {
            if (Oma_obj_ck_all(&Add_pos, pEm) == 0) {
                if ((G.Status_flg & STATUS_PARTNER) && pEm == G.pEnemy[1]) {
                    pEm->Routine_1 = 8;
                } else if (pEm->Routine_1 == 4) {
                    pEm->Routine_1 = 0x16;
                } else {
                    pEm->Routine_1 = 0x18;
                }
                pEm->Routine_2 = 0;
                pEm->Routine_3 = 0;
                goto end;
            }
        }
    }
    if (pEm->Id < 0x10) {
        Sv.x = Down_add_Spl_tbl[pEm->Id + 0x10];
    } else {
        Sv.x = Down_add_Spl_tbl[pEm->Id - 0x40];
    }
    Sv.z = 0;
    Rot_vector(Cdir_y, &Sv, &Sv);
    Add_pos.x = Sv.x + pEm->M.t.x;
    Add_pos.z = Sv.z + pEm->M.t.z;
    Add_pos.y = pEm->M.t.y;
    Add_pos.y = Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, pEm->Sc_id << 8, 0);
    if (pEm->Id == 0xF || pEm->Id == 0x45 || pEm->Id == 0x4F) {
        hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_ID_STOPS_SHERRY);
    } else {
        hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, SCA_ID_STOPS_PARTNER);
    }
    if (Add_pos.y <= pEm->M.t.y || !(hit & SCA_HIT_CLIMB_DOWN)) {
        goto no;
    }
    for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
        if (pOm->Be_flg & EM_BE_ACTIVE) {
            if (!(pOm->Be_flg & EM_BE_THROUGH_CHARACTERS) && pOm != pEm->pOn_om) {
                if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0) {
                    goto no;
                }
                y = Add_pos.y;
                Add_pos.y = pEm->M.t.y;
                if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0) {
                    goto no;
                }
                Add_pos.y = y;
            }
        }
    }
    if (Oma_obj_ck_all(&Add_pos, pEm) != 0) {
        goto no;
    }
    if ((G.Status_flg & STATUS_PARTNER) && pEm == G.pEnemy[1]) {
        pEm->Routine_1 = 8;
    } else if (pEm->Routine_1 == 4) {
        pEm->Routine_1 = 0x17;
    } else {
        pEm->Routine_1 = 0x19;
    }
    pEm->Routine_2 = CLIMB_DOWN;
    pEm->Routine_3 = 0;
end:
    pEm->climb_dir = pEm->Cdir.y;
    return 1;
no:
    return 0;
}

/* 1 when a point ahead of pEm (Atd[0].At_w * 1.35 + 0x80 along its yaw), taken on the axis pOm is
   farther along, is inside pOm's x/z box. */
s32 Oma_front_ck(ENEMY_WORK *pEm, ENEMY_WORK *pOm) {
    SVECTOR Svec;
    s32 Z;
    s32 W;
    s32 D;
    s32 X;

    Svec.x = pEm->Atd[0].At_w * 135 / 100 + 0x80;
    Svec.z = 0;
    Rot_vector(pEm->Cdir.y, &Svec, &Svec);
    Svec.x += pEm->M.t.x;
    Svec.z += pEm->M.t.z;
    X = pOm->M.t.x - pEm->M.t.x;
    Z = pOm->M.t.z - pEm->M.t.z;
    W = pOm->Atd[0].W - 0x80;
    D = pOm->Atd[0].D - 0x80;
    if ((u32)(X + W) > (W << 1) && (u32)(Z + D) > (D << 1)) {
        return 0;
    }
    if (abs(X) > abs(Z)) {
        X = Svec.x - pOm->Atd[0].X;
        Z = pEm->M.t.z - pOm->Atd[0].Z;
    } else {
        X = pEm->M.t.x - pOm->Atd[0].X;
        Z = Svec.z - pOm->Atd[0].Z;
    }
    if ((u32)(X + W) > (W << 1)) {
        return 0;
    }
    return (u32)(Z + D) <= (D << 1);
}

/* Returns the first object right in front of pEm that can be stood on (EM_BE_CLIMBABLE), or NULL. */
ENEMY_WORK *Oma_on_check(ENEMY_WORK *pEm) {
    ENEMY_WORK *pOm;

    for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
        if ((pOm->Be_flg & (EM_BE_ACTIVE | EM_BE_CLIMBABLE)) == (EM_BE_ACTIVE | EM_BE_CLIMBABLE) &&
            pEm->nFloor == pOm->nFloor && pEm->pOn_om != pOm) {
            if (Oma_front_ck(pEm, pOm) != 0) {
                return pOm;
            }
        }
    }
    return NULL;
}

/* The axes along which pEm is past a box's edge: Oma_pull's Now_at and Old_at (last frame), Oma_get_on_om's and
   Oma_ob_pull2's Flg. Oma_pull's own Flg is another word: a bit for each of the two boxes it compares */
#define OMA_OUT_X 1
#define OMA_OUT_Z 2

void Oma_pull_hosei_x(ENEMY_WORK *pEm, AT_DATA *pOat, s32 X2, s32 W);
void Oma_pull_hosei_z(ENEMY_WORK *pEm, AT_DATA *pOat, s32 Z2, s32 D);

/* pEm at the box pOm it stands on (nothing when Oma_get_on_om says it stands on another). For each other
   active box of pOm's height that touches it, first along z and then along x: where pEm's box would
   cross the seam, pEm is snapped to the edge of pOm or of that box. */
void Oma_pull(ENEMY_WORK *pEm, ENEMY_WORK *pOm) {
    SVECTOR Sv = { 200, 0, 0 };
    VECTOR Jump_pos; // never used
    AT_DATA *pEat;
    AT_DATA *pOat;
    AT_DATA *pOat2;
    ENEMY_WORK *pOm2;
    s32 X;
    s32 Z;
    s32 W;
    s32 D;
    s32 Now_at;
    s32 Old_at;
    s32 Flg;
    s32 X2;
    s32 Z2;

    Sv.x += pEm->Atd[0].At_w;
    if ((pEm->Be_flg & EM_BE_THROUGH_OBJECTS) || (pOm->Be_flg & EM_BE_THROUGH_CHARACTERS)) {
        return;
    }
    pEat = pEm->Atd;
    if ((pEm->pOn_om = Oma_get_on_om(pEm, pEat)) != pOm) {
        return;
    }
    pOat = pOm->Atd;
    D = -(pEat->W >> 1);
    W = D + pOat->W;
    X = pOat->X - pEat->X;
    D += pOat->D;
    Now_at = (u32)(X + W) > (W << 1);
    Z = pOat->Z - pEat->Z;
    if ((u32)(Z + D) > (D << 1)) {
        Now_at |= OMA_OUT_Z;
    }
    X2 = pOat->X - (pEm->Old_x2 + pEat->Ofs_x);
    Z2 = pOat->Z - (pEm->Old_z2 + pEat->Ofs_z);
    Old_at = (u32)(X2 + W) > (W << 1);
    if ((u32)(Z2 + D) > (D << 1)) {
        Old_at |= OMA_OUT_Z;
    }
    if (Now_at & OMA_OUT_X) {
        pOm2 = G.Ob_model;
        if (pOm2 < G.pObj_work_end) {
            do {
                s32 DD1;
                s32 DD2;
                s32 WW;

                if (pOm2 == pOm || (pOm2->Be_flg & (EM_BE_ACTIVE | EM_BE_CLIMBABLE)) != (EM_BE_ACTIVE |
                    EM_BE_CLIMBABLE)) {
                    continue;
                }
                if (pOm2->Be_flg & EM_BE_THROUGH_CHARACTERS) {
                    continue;
                }
                pOat2 = pOm2->Atd;
                if (pOat->Y - pOat->At_h != pOat2->Y - pOat2->At_h) {
                    continue;
                }
                DD1 = pOat->D + pOat2->D - pEat->W;
                if ((u32)(pOat2->Z - pOat->Z + DD1) >= (DD1 << 1)) {
                    continue;
                }
                DD1 = pOat2->D;
                if ((u32)(pOat2->Z - pEat->Z + DD1) > (DD1 << 1)) {
                    continue;
                }
                Flg = (pOat->X - pOat2->X) ^ X;
                WW = pOat->W + pOat2->W + 0xC8;
                if ((u32)(pOat2->X - pOat->X + WW) > (WW << 1)) {
                    continue;
                }
                if (Flg <= 0) {
                    continue;
                }
                DD2 = -(pEat->D >> 1);
                DD1 = DD2 + pOat->D;
                DD2 += pOat2->D;
                Flg = (u32)(pOat->Z - pEat->Z + DD1) < (DD1 << 1);
                if ((u32)(pOat2->Z - pEat->Z + DD2) < (DD2 << 1)) {
                    Flg |= 2;
                }
                if (Flg == 3) {
                    Z2 = pEm->Old_z2 + pEat->Ofs_z;
                    Flg = (u32)(pOat->Z - Z2 + DD1) > (DD1 << 1);
                    if ((u32)(pOat2->Z - Z2 + DD2) > (DD2 << 1)) {
                        Flg |= 2;
                    }
                    if (Flg != 0) {
                        Oma_pull_hosei_x(pEm, pOat, X, W);
                    }
                    return;
                }
                if (Old_at == 0 && (Flg & 1)) {
                    Oma_pull_hosei_x(pEm, pOat, X, W);
                    return;
                }
                Now_at = OMA_OUT_Z;
                if (Flg == 1) {
                    pOat = pOat2;
                    Z = pOat->Z - pEat->Z;
                    Oma_pull_hosei_z(pEm, pOat, Z, D);
                    return;
                }
                Z2 = pEm->Old_z2 + pEat->Ofs_z;
                if ((u32)(pOat->Z - Z2 + DD1) < (DD1 << 1)
                    && (u32)(pOat2->Z - Z2 + DD2) < (DD2 << 1)) {
                    Oma_pull_hosei_z(pEm, pOat, Z, D);
                    return;
                }
                if ((Z ^ (pOat->Z - pOat2->Z)) < 0) {
                    Oma_pull_hosei_x(pEm, pOat, X, W);
                }
            } while (++pOm2 < G.pObj_work_end);
        }
    }
    if (Now_at & OMA_OUT_Z) {
        pOm2 = G.Ob_model;
        if (pOm2 < G.pObj_work_end) {
            do {
                s32 WW1;
                s32 WW2;
                s32 DD;

                if (pOm2 == pOm || (pOm2->Be_flg & (EM_BE_ACTIVE | EM_BE_CLIMBABLE)) != (EM_BE_ACTIVE |
                    EM_BE_CLIMBABLE)) {
                    continue;
                }
                if (pOm2->Be_flg & EM_BE_THROUGH_CHARACTERS) {
                    continue;
                }
                pOat2 = pOm2->Atd;
                if (pOat->Y - pOat->At_h != pOat2->Y - pOat2->At_h) {
                    continue;
                }
                WW1 = pOat->W + pOat2->W - pEat->W;
                if ((u32)(pOat2->X - pOat->X + WW1) >= (WW1 << 1)) {
                    continue;
                }
                WW1 = pOat2->W;
                if ((u32)(pOat2->X - pEat->X + WW1) > (WW1 << 1)) {
                    continue;
                }
                Flg = (pOat->Z - pOat2->Z) ^ Z;
                DD = pOat->D + pOat2->D + 0xC8;
                if ((u32)(pOat2->Z - pOat->Z + DD) > (DD << 1)) {
                    continue;
                }
                if (Flg <= 0) {
                    continue;
                }
                WW2 = -(pEat->W >> 1);
                WW1 = WW2 + pOat->W;
                WW2 += pOat2->W;
                Flg = (u32)(pOat->X - pEat->X + WW1) < (WW1 << 1);
                if ((u32)(pOat2->X - pEat->X + WW2) < (WW2 << 1)) {
                    Flg |= 2;
                }
                if (Flg == 3) {
                    X2 = pEm->Old_x2 + pEat->Ofs_x;
                    Flg = (u32)(pOat->X - X2 + WW1) < (WW1 << 1);
                    if ((u32)(pOat2->X - X2 + WW2) < (WW2 << 1)) {
                        Flg |= 2;
                    }
                    if (Flg != 3) {
                        Oma_pull_hosei_z(pEm, pOat, Z, D);
                    }
                    return;
                }
                if (Old_at == 0 && (Flg & 1)) {
                    Oma_pull_hosei_z(pEm, pOat, Z, D);
                    return;
                }
                Now_at = OMA_OUT_X;
                if (Flg == 1) {
                    Oma_pull_hosei_x(pEm, pOat2, pOat2->X - pEat->X, W);
                    return;
                }
                X2 = pEm->Old_x2 + pEat->Ofs_x;
                if ((u32)(pOat->X - X2 + WW1) < (WW1 << 1)
                    && (u32)(pOat2->X - X2 + WW2) < (WW2 << 1)) {
                    Oma_pull_hosei_x(pEm, pOat, X, W);
                    return;
                }
                if ((X ^ (pOat->X - pOat2->X)) < 0) {
                    Oma_pull_hosei_z(pEm, pOat, Z, D);
                }
            } while (++pOm2 < G.pObj_work_end);
        }
    }
    Now_at &= Old_at ^ Now_at;
    if (Now_at & OMA_OUT_X) {
        s32 Bak = pEm->M.t.x;

        pEm->M.t.x = pOat->X - pEat->Ofs_x + (X >= 0 ? -W : W);
        pEat->X += pEm->M.t.x - Bak;
    }
    if (Now_at & OMA_OUT_Z) {
        s32 Bak = pEm->M.t.z;

        pEm->M.t.z = pOat->Z - pEat->Ofs_z + (Z >= 0 ? -D : D);
        pEat->Z += pEm->M.t.z - Bak;
    }
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

/* Moves pEm along x to W from pOat's middle, on the side X2 gives, then works out what it stands on. */
void Oma_pull_hosei_x(ENEMY_WORK *pEm, AT_DATA *pOat, s32 X2, s32 W) {
    AT_DATA *pEat = pEm->Atd;
    s32 Bak = pEm->M.t.x;

    pEm->M.t.x = pOat->X - pEat->Ofs_x + (X2 >= 0 ? -W : W);
    pEat->X += pEm->M.t.x - Bak;
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

/* Moves pEm along z to D from pOat's middle, on the side Z2 gives, then works out what it stands on. */
void Oma_pull_hosei_z(ENEMY_WORK *pEm, AT_DATA *pOat, s32 Z2, s32 D) {
    AT_DATA *pEat = pEm->Atd;
    s32 Bak = pEm->M.t.z;

    pEm->M.t.z = pOat->Z - pEat->Ofs_z + (Z2 >= 0 ? -D : D);
    pEat->Z += pEm->M.t.z - Bak;
    pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

/* the first object with EM_BE_ACTIVE and EM_BE_CLIMBABLE set and EM_BE_THROUGH_CHARACTERS off, its top at pEm's
   height, whose x/z box holds pEat, else pEm->pOn_om */
ENEMY_WORK *Oma_get_on_om(ENEMY_WORK *pEm, AT_DATA *pEat) {
    s32 D;
    s32 W;
    s32 Flg;
    ENEMY_WORK *pOm2;

    for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++) {
        if ((pOm2->Be_flg & (EM_BE_ACTIVE | EM_BE_CLIMBABLE)) != (EM_BE_ACTIVE | EM_BE_CLIMBABLE)) {
            continue;
        }
        if (pOm2->Be_flg & EM_BE_THROUGH_CHARACTERS) {
            continue;
        }
        if (pEm->M.t.y == pOm2->Atd[0].Y - pOm2->Atd[0].At_h) {
            D = -(pEat->W >> 1);
            W = D + pOm2->Atd[0].W;
            D += pOm2->Atd[0].D;
            Flg = (u32)((pOm2->Atd[0].X - pEat->X) + W) > (W << 1);
            if ((u32)((pOm2->Atd[0].Z - pEat->Z) + D) > (D << 1)) {
                Flg |= OMA_OUT_Z;
            }
            if (Flg == 0) {
                return pOm2;
            }
        }
    }
    return pEm->pOn_om;
}

/* Pulls pEm back over pOm where it has gone past the edge of its x/z box, by at most Spd on each axis. */
void Oma_ob_pull2(ENEMY_WORK *pEm, ENEMY_WORK *pOm, u32 Id, u32 Spd) {
    s32 X;
    s32 Z;
    s32 W;
    s32 D;
    s32 Flg;
    s32 Spd_x;

    if (pEm->Be_flg & EM_BE_THROUGH_OBJECTS) {
        return;
    }
    if (pOm->Be_flg & EM_BE_THROUGH_CHARACTERS) {
        return;
    }
    X = pOm->Atd[0].X - pEm->Atd[0].X;
    Z = pOm->Atd[0].Z - pEm->Atd[0].Z;
    D = -(pEm->Atd[0].W >> 1);
    W = D + pOm->Atd[0].W;
    D += pOm->Atd[0].D;
    Flg = (u32)(X + W) > (W << 1);
    if ((u32)(Z + D) > (D << 1)) {
        Flg |= OMA_OUT_Z;
    }
    if (Flg == 0) {
        return;
    }
    Spd_x = Spd;
    if (Flg & OMA_OUT_X) {
        if (abs(X) - W < Spd) {
            Spd_x = abs_s32(X) - W;
        }
        X = (X < 0) ? Spd_x : -Spd_x;
        pEm->M.t.x -= X;
        pEm->Atd[0].X -= X;
    }
    if (Flg & OMA_OUT_Z) {
        if (abs(Z) - D < Spd) {
            Spd = abs_s32(Z) - D;
        }
        Z = (Z < 0) ? Spd : -Spd;
        pEm->M.t.z -= Z;
        pEm->Atd[0].Z -= Z;
    }
}

/* Is pVec inside pOm's box, made R wider on every side? Flg: its height counts too. */
s32 Omd_in_check(Vec3i *pVec, ENEMY_WORK *pOm, s32 R, u32 Flg) {
    s32 dx;
    s32 dz;
    s32 dy;
    s32 wx;
    s32 wz;
    s32 h;

    dx = pVec->x - pOm->Atd[0].X;
    dz = pVec->z - pOm->Atd[0].Z;
    wx = pOm->Atd[0].W + R;
    wz = pOm->Atd[0].D + R;
    if ((u32)(dx + wx) > (wx * 2)) {
        return 0;
    }
    if ((u32)(dz + wz) > (wz * 2)) {
        return 0;
    }
    if (Flg) {
        dy = pVec->y - pOm->Atd[0].Y;
        h = pOm->Atd[0].At_h - 1;
        if (h < 0) {
            return 0;
        }
        if ((u32)(dy + h) > (h * 2 + 1)) {
            return 0;
        }
    }
    return 1;
}

s32 Oma_obj_ck_all(void *pPos, ENEMY_WORK *pEm) {
    ENEMY_WORK **ppEm;

    if (pEm->Be_flg & EM_BE_THROUGH_CHARACTERS) {
        return 0;
    }
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
        if (pEm != *ppEm && ((*ppEm)->Be_flg & EM_BE_ACTIVE) && Oba_ck_only(pPos, pEm, *ppEm) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Called by nothing: returns the first object whose box, grown by pEm's own, holds pV. The height test takes the
   box's X where it wants its Y. */
ENEMY_WORK *Oma_hit_ck_all(Vec3i *pV, ENEMY_WORK *pEm) {
    s32 Y;
    s32 H;
    s32 X;
    s32 Z;
    s32 W;
    s32 D;
    AT_DATA *pEat;
    ENEMY_WORK *pOm;
    s32 R;

    if (pEm->Be_flg & EM_BE_THROUGH_OBJECTS) {
        return NULL;
    }
    pEat = pEm->Atd;
    R = pEat->W;
    for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
        if (pOm->Be_flg & EM_BE_THROUGH_CHARACTERS) {
            continue;
        }
        Y = pOm->Atd[0].X - pV->y; /* sic: X, where the height is meant */
        H = pEat->At_h + pOm->Atd[0].At_h;
        if ((u32)(Y + H) < (H << 1)) {
            X = pOm->Atd[0].X - pV->x;
            Z = pOm->Atd[0].Z - pV->z;
            W = R + pOm->Atd[0].W;
            D = R + pOm->Atd[0].D;
            if ((u32)(X + W) < (W << 1) && (u32)(Z + D) < (D << 1)) {
                return pOm;
            }
        }
    }
    return NULL;
}

/* Does nothing: only its locals are left. */
void Om_Jump_ck(ENEMY_WORK *pEm) {
    s32 pad[4]; /* unused: the game's frame holds 0x10 bytes below the copy */
    SVECTOR Sv = { 200, 0, 0 };
    VECTOR Jump_pos; // never used
}
