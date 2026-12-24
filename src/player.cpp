#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "collision.h"
#include "draw.h"
#include "effect.h"
#include "enemy.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "pad.h"
#include "player.h"
#include "room.h"
#include "snd.h"
#include "spl.h"
#include "status.h"
#include "tm_rt.h"

/* Which way each kind of weapon flash points, in the part's own axes. */
typedef struct WeaponFlashDir {
    /* 0x0 */ u16 pad0;
    /* 0x2 */ u16 face_x;
    /* 0x4 */ u16 face_y;
    /* 0x6 */ u16 pad6;
} WeaponFlashDir;

void Pl_init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pl_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv00_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv01_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv02_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv03_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv04_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv06_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv07_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv08_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv09_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv0a_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_mv0b_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pl_damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_dm03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pl_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void pl_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pl_Em_damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pl_Em_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pl_dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#include "subpl_tbl.h"

u16 gPlSeqFiles[] = {
    0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691, 0x168E, 0x1691,
    0x168E, 0x168E, 0x166C, 0x1678,
};

u16 gPlKanFiles[] = {
    0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692, 0x168F, 0x1692,
    0x168F, 0x168F, 0x166D, 0x1679,
};

u16 gPlModelFiles[] = {
    0x1690, 0x1695, 0x16C8, 0x16C9, 0x1696, 0x1697, 0x16CA, 0x16CB, 0x1698, 0x1699, 0x169A, 0x1690,
    0x16CC, 0x16CD, 0x16CE, 0x16CF,
};

u16 gPlTexGrids[] = {
    0, 0x18, 0x26, 0x40, 0x4E, 0x66, 0x75, 0x8F, 0x9E, 0xAB, 0xB9, 0,
    0xD7, 0x448, 0xC7, 0xE5,
};

u8 Pl_neck_timer = 0x2D;

u8 gPlayerPoisonTint = 0;

s8 gStickTurnDivisor = 12;

s8 gStickFullRightThreshold = 64;

s8 gStickFullLeftThreshold = -64;

s8 gStickRightThreshold = 25;

s8 gStickLeftThreshold = -25;

s8 gStickUpThreshold = 25;

s8 gStickDownThreshold = -25;

s8 gStickRunThreshold = 64;

s8 gStickFullDownThreshold = -64;

f32 gPlayerStickAngle = 4.0f;

ObjMoveFunc Pl_routine_0[] = {
    Pl_init,
    Pl_move,
    Pl_damage,
    Pl_die,
    Spl_Scenario,
    Pl_Em_damage,
    Pl_Em_die,
    Pl_dead,
    Pl_move,
};

s32 No_death = 0;

ObjMoveFunc Pl_mv_pad[] = {
    pl_mv00_pad,
    pl_mv01_pad,
    pl_mv02_pad,
    pl_mv03_pad,
    pl_mv04_pad,
    pl_mv05_pad,
    pl_mv06_pad,
    pl_mv07_pad,
    pl_mv08_pad,
    pl_mv09_pad,
    pl_mv0a_pad,
    pl_mv0b_pad,
};

ObjMoveFunc Pl_mv[] = {
    pl_mv00,
    pl_mv01,
    pl_mv02,
    pl_mv03,
    pl_mv04,
    pl_mv05,
    pl_mv06,
    pl_mv07,
    pl_mv08,
    pl_mv09,
    pl_mv0a,
    pl_mv0b,
};

u16 gPlayerStandAnims[] = {
    2, 5, 8, 0,
};

s16 gPlayerWalkAnims[] = {
    0, 3, 6, 0,
};

u8 gPlayerRunAnims[] = {
    1, 4, 7, 0,
};

u8 gPlayerBackstepAnims[] = {
    0, 9, 9, 0,
};

s16 gPlayerTurnAnims[] = {
    0, 3, 6, 0,
};

VECTOR Pl_kage_pos = { 0 };

/* these two are read by nothing */
VECTOR pl_water = { 0 };

VECTOR Wat_vec00 = { 0 };

ObjMoveFunc Pl_dm[] = {
    pl_dm00,
    pl_dm00,
    pl_dm01,
    pl_dm01,
    pl_dm02,
    pl_dm03,
};

ObjMoveFunc Pl_die_t[] = {
    pl_die00,
};

u8 gWeaponFlashDirIds[] = {
    0, 0, 1, 1, 1, 1, 1, 2, 3, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0,
};

WeaponFlashDir gWeaponFlashDirs[] = {
    { 0x64, 0, 0x1000, 0x78 },
    { 0x190, 0, 0x1000, 0x96 },
    { 0x190, 0xC30, 0x14C8, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};

TMD_MEM *gpPl_tmd_ptr;
TMD_MEM *gpPl_tmd2_ptr;
u32 *gpPl_pac_ptr;
u32 *gpPl_pac2_ptr;
s32 gPlayerStickTurn;
f32 gPlayerCamYaw;
s32 gPlayerStickMagnitude;

void player_update_cam_yaw(void) {
    s32 dz = gCamera.at[2] - gCamera.eye[2];
    s32 dx = gCamera.at[0] - gCamera.eye[0];

    gPlayerCamYaw = math_atan2_asin_table(dx, dz);
}

/* Turns the player by the stick: under two key set-ups like a tank, at most lvl a frame, else at once to where the
   stick points as the camera sees it. */
void player_turn_by_stick(ENEMY_WORK *pEm, u8 lvl) {
    s32 x;
    s32 y;
    f32 ang;
    f32 mag;
    f32 turn;

    if (G.Key_idx < 2) {
        s32 sy = (s8)G.pad1_stick_y;
        s32 sx = (s8)G.pad1_stick_x;

        if ((sy > gStickRunThreshold || sy < gStickDownThreshold) &&
            (sx > gStickUpThreshold || sx < gStickDownThreshold)) {
            sx *= 3;
        }
        if (sx > gStickFullRightThreshold) {
            gPlayerStickTurn += (lvl >> 3) ? lvl >> 3 : 1;
            if (gPlayerStickTurn > lvl) {
                gPlayerStickTurn = lvl;
            }
        } else if (sx < gStickFullLeftThreshold) {
            gPlayerStickTurn -= (lvl >> 3) ? lvl >> 3 : 1;
            if (-gPlayerStickTurn > lvl) {
                gPlayerStickTurn = -lvl;
            }
        } else if (sx > gStickRightThreshold || sx < gStickLeftThreshold) {
            if (sx < gStickLeftThreshold) {
                sx -= gStickLeftThreshold;
                sx <<= 8;
                sx /= (gStickLeftThreshold + 0x80) / 16;
            } else {
                sx -= gStickRightThreshold;
                sx <<= 8;
                sx /= (0x80 - gStickRightThreshold) / 16;
            }
            sx *= lvl;
            sx /= gStickTurnDivisor;
            sx >>= 8;
            gPlayerStickTurn = sx;
        } else {
            gPlayerStickTurn = 0;
        }
        pEm->Cdir.y += gPlayerStickTurn;
        return;
    }
    x = (s8)G.pad1_stick_x;
    y = -(s8)G.pad1_stick_y;
    ang = math_atan2_asin_table(y, x) - 1.5708f;
    mag = x * x + y * y;
    mag *= math_inv_sqrtf(mag);
    gPlayerStickAngle = ang;
    gPlayerStickMagnitude = mag;
    turn = gPlayerCamYaw + ang + 1.57081;
    pEm->Cdir.y = turn * 4096.0f / 6.2831f;
}

void Pl_before(ENEMY_WORK *pEm);
void Pl_after(ENEMY_WORK *pEm);

/* Loads the player: its files one after the other from gWorkHeap's block by kind (Id),
   then the parts, the health and the object's routines. */
void Player_set(ENEMY_WORK *pEm) {
    u32 Mem;
    s32 grid;
    u32 Aida;
    PARTS_W *part;

    Mem = (s32)(gWorkHeap + 0x17800);
    tex_entries_free_range((u8 *)Mem, gWorkHeap + 0x3B800, "PL");
    Mem = (Mem + 7) & ~7;
    topmem_set_align_mode(2);
    pEm->pSeq_t_ptr = Mem;
    Mem = (asset_load_bitpacked(gPlSeqFiles[pEm->Id], Mem) + 7) & ~7;
    pEm->pKan_t_ptr = Mem;
    Mem = (asset_load_composite(gPlKanFiles[pEm->Id], Mem) + 7) & ~7;
    pEm->pSub0_seq_t_ptr = 0;
    pEm->pSub0_kan_t_ptr = 0;
    pEm->block.model = NULL;
    pEm->block.vtx_buf = 0;
    pEm->block.model = (ModelHeader *)Mem;
    Mem += Cd_read(gPlModelFiles[pEm->Id], (void *)Mem, 1, "TM3");
    Mem = (Mem + 7) & ~7;
    Mapping_tmd(pEm->block.model);
    grid = gPlTexGrids[pEm->Id];
    model_drop_tex_refs_past_grid(&pEm->block, grid);
    Mem = load_texture_grid(Mem, &pEm->block.tex_files, &pEm->block.tex_handles, grid, &pEm->block);
    pEm->block.prim_color = -1;
    if (pEm->Id == 0xE) {
        Aida = Mem;
        Mem += 0x2800;
    }
    Mem = (s32)PartsWork_set(pEm, (PARTS_W *)Mem);
    G.pPl_emd_top = Mem;
    Mem = PartsWork_link(pEm, (PARTS_W *)Mem, pEm->pKan_t_ptr, 1);
    if (pEm->Id == 0xE) {
        Aida_Jh_init(pEm, Aida);
    }
    G.pPl_pac_top = Mem;
    G.Random.w = 0xD2706CA4;
    part = &pEm->pSin_parts_ptr[11];
    gpPl_tmd_ptr = (TMD_MEM *)part->block.model;
    gpPl_tmd2_ptr = part->block.pTmd2;
    gpPl_pac_ptr = part->block.pPacket;
    gpPl_pac2_ptr = part->block.pPacket2;
    pEm->Max_life = 200;
    if (pEm->Id == 0xD) {
        pEm->Max_life = 400;
    }
    pEm->Parts0_pos_y = 0x1000;
    pEm->Status_flg = 0;
    if (St.Equip_item_no != 0x80) {
        pEm->Type = St.Equip_item_id;
    } else {
        pEm->Type = 0;
    }
    Pl_weapon_ch(pEm);
    pEm->Sc_id = SCA_ID_STOPS_PLAYER >> 8;
    G.Change_player = pEm->Id;
    G.Player.Water = 0;
    Snd_sys_arms_set(pEm->Type);
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -0x5FA;
    pEm->Atd[0].At_w = 0x1C2;
    pEm->Atd[0].At_h = 0x5FA;
    pEm->Atd[0].At_d = 0x1C2;
    pEm->Atd[0].W = 0x1C2;
    pEm->Atd[0].D = 0x1C2;
    pEm->pTbefore_func = Pl_before;
    pEm->pTafter_func = Pl_after;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    if (pEm->Id == 0xE) {
        pEm->pSin_parts_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    }
    gPlayerPoisonTint = 0;
    if ((pEm->Id == 0 || pEm->Id == 2) && Flg_ck(G.Common_flg, COMMON_FLG_LEON_SHOT)) {
        part_select_tex_row(pEm, pEm->pSin_parts_ptr, 1);
    }
    if (Tama_ck_i(pEm->Type & EM_TYPE_NUMBER_MASK)) {
        pEm->Status_flg |= EM_ST_MAG_IN;
    }
}

/* Run before the parts are drawn (pTbefore_func): the hair of the odd Ids below 0xA, the skin of Id 0xE, and the
   pendant of Id 0xF, Sherry, while COMMON_FLG_SHERRY_WEARS_PENDANT is on. */
void Pl_before(ENEMY_WORK *pEm) {
    if (!(G.Stop_flg & STOP_PLAYER) && pEm->Id < 10 && (pEm->Id & PL_ID_CLAIRE)) {
        Op_PartsSort05(pEm);
        return;
    }
    if (pEm->Id == 0xE) {
        Aida_Jh_move(pEm);
    }
    if (pEm->Id == 0xF && Flg_ck(G.Common_flg, COMMON_FLG_SHERRY_WEARS_PENDANT)) {
        Op_PartsSort06(pEm);
    }
}

/* Run after the parts are drawn (pTafter_func); empty. */
void Pl_after(ENEMY_WORK *pEm) {
}

void Pl_neck(ENEMY_WORK *pEm, u32 Lim, s16 Dir);

/* The player's frame: kind 0xD's colour by its Life, redder while poisoned (gPlayerPoisonTint); poison
   takes 1 of Life each time Poison_down wraps, down to 1; then the routine by Routine_0, the
   neck, the bow and the turns. */
void Player_move(ENEMY_WORK *pEm) {
    PARTS_W *part;
    u32 shade;
    s32 color;
    SVECTOR Sv; // never used

    if (No_death != 0) {
        Pl_life_up(1000);
    }
    if (!(G.Stop_flg & STOP_PLAYER)) {
        G.Status_flg &= ~STATUS_PL_BUSY;
        G.Room_player_flg &= ~ROOM_PL_ALL;
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Id == 0xD) {
            shade = (u32)((pEm->Life << 15) / pEm->Max_life) >> 8;
            part = pEm->pSin_parts_ptr;
            color = (shade << 16) | (shade << 8);
            part->Poly_rgb.w = color + 0x80;
            part->block.prim_color = color | 0x800000FF;
            if (pEm->Life < 0) {
                part->Poly_rgb.w = 0x80;
                part->block.prim_color = 0x800000FF;
            }
            if (G.Player.Poison_timer != 0) {
                if (!(pEm->anim.b[1] & 1)) {
                    gPlayerPoisonTint++;
                }
                if (gPlayerPoisonTint > 0x40) {
                    gPlayerPoisonTint = 0x40;
                }
            } else if (gPlayerPoisonTint != 0 && !(pEm->anim.b[1] & 1)) {
                gPlayerPoisonTint--;
            }
            part->Poly_rgb.w += gPlayerPoisonTint << 16;
        }
        if (G.Player.Poison_timer != 0) {
            if (--G.Player.Poison_down == 0xFF) {
                G.Player.Poison_down = 0x1E;
                if (pEm->Life >= 2) {
                    pEm->Life--;
                }
            }
        }
        Pl_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Pl_neck(pEm, 7000, 1500);
        Rot_neck(pEm, pEm->Cdir.y);
        if ((pEm->Type & EM_TYPE_NUMBER_MASK) == ITEM_BOW_GUN) {
            pl_bow(pEm);
        }
        G_rot(pEm);
        Gat_rot(pEm);
        Mag_down(pEm);
    }
}

/* Sets up the player: its hit box, its hair and the size of its shadow by kind, and its first routine. */
void Pl_init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 Kage_x;
    s32 Kage_z;
    PARTS_W *p;
    PARTS_W *base;

    pEm->Routine_0 = 1;
    pEm->Down_cnt = pEm->Sce_flg = pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->pEnemy_ptr = pEm;
    pEm->pEnemy_neck = pEm;
    pEm->anim.w = 0x02000000;
    Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x100);
    Kage_x = 0x1F4;
    Kage_z = 0x258;
    pEm->Neck_no = 8;
    pEm->Neck_flg = 0;
    p = &pEm->pSin_parts_ptr[8];
    p->Free.neck.Add_dir_y = 0x60;
    p->Free.neck.Add_dir_z = 0x60;
    p->Free.neck.L_rot_y = 0x200;
    p->Free.hair.rot_z = 0;
    p->Free.hair.rot_x = 0;
    p->Free.neck.L_rot_z = 0x138;
    if (pEm->Id == 1 || pEm->Id == 3 || pEm->Id == 5 || pEm->Id == 7 || pEm->Id == 9) {
        Kage_x = 0x1A4;
        Kage_z = 0x208;
        pEm->Atd[0].Ofs_y = -0x546;
        pEm->Atd[0].At_w = 0x15E;
        pEm->Atd[0].At_h = 0x546;
        pEm->Atd[0].At_d = 0x15E;
        pEm->Atd[0].W = 0x15E;
        pEm->Atd[0].D = 0x15E;
    }
    if (pEm->Id == 0xE) {
        pEm->Atd[0].Ofs_y = -0x546;
        pEm->Atd[0].At_w = 0x15E;
        pEm->Atd[0].At_h = 0x546;
        pEm->Atd[0].At_d = 0x15E;
        pEm->Atd[0].W = 0x15E;
        pEm->Atd[0].D = 0x15E;
        p = &pEm->pSin_parts_ptr[15];
        base = pEm->pSin_parts_ptr;
        p->Be_flg = 0;
        if (Flg_ck(G.Scenario_flg, SCENARIO_FLG_ADA_HAS_LOCKET)) {
            p->Be_flg = PARTS_BE_ACTIVE;
        }
        Kage_x = 0x1A4;
        Kage_z = 0x208;
        p->pSuper = &base->Workm;
        p->M.t.x = 0x42;
        p->pOya_parts = base;
        p->M.t.y = -0x28E;
        p->M.t.z = 0;
        p->Cdir.x = 0;
        p->Cdir.y = 0;
        p->Cdir.z = 0;
        p->Free.hair.rot_z = 0;
        p->Free.hair.rot_x = 0;
    }
    if (pEm->Id == 0xF) {
        pEm->Atd[0].Ofs_y = -0x32A;
        pEm->Atd[0].At_w = 0xFA;
        pEm->Atd[0].At_h = 0x32A;
        pEm->Atd[0].At_d = 0xFA;
        pEm->Atd[0].W = 0xFA;
        pEm->Atd[0].D = 0xFA;
        p = &pEm->pSin_parts_ptr[15];
        base = pEm->pSin_parts_ptr;
        p->Be_flg = 0;
        p->pSuper = &base->Workm;
        p->M.t.x = 8;
        p->pOya_parts = base;
        p->M.t.y = -0x1AD;
        p->M.t.z = 0;
        p->Cdir.x = 0;
        p->Cdir.y = 0;
        p->Cdir.z = 0;
        p->Free.hair.rot_z = 0;
        p->Free.hair.rot_x = 0;
        p->Be_flg |= PARTS_BE_OWN_WORKM;
        if (Flg_ck(G.Common_flg, COMMON_FLG_SHERRY_WEARS_PENDANT)) {
            p->Be_flg |= PARTS_BE_ACTIVE;
        }
        Kage_x = 0x172;
        Kage_z = 0x1CC;
    }
    if (pEm->Id == 1 || pEm->Id == 3 || pEm->Id == 5 || pEm->Id == 7 || pEm->Id == 9) {
        p = &pEm->pSin_parts_ptr[15];
        p->M.t.x = -0x28;
        p->M.t.y = -0x170;
        p->M.t.z = 0;
        p->Free.hair.rot_z = 0;
        p->Free.hair.rot_x = 0;
        p->Cdir.y = 0;
        p->Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
        p[1].M.t.x = -0x30;
        p[1].M.t.y = -0x20;
        p[2].M.t.x = -0x5B;
        p[2].M.t.y = 0x61;
        p[3].M.t.x = -1;
        p[3].M.t.y = 0x7F;
        p[1].M.t.z = 0;
        p[1].Free.hair.rot_z = 0;
        p[1].Free.hair.rot_x = 0;
        p[1].Cdir.y = 0;
        p[2].M.t.z = 0;
        p[2].Free.hair.rot_z = 0;
        p[2].Free.hair.rot_x = 0;
        p[2].Cdir.y = 0;
        p[3].M.t.z = 0;
        p[3].Free.hair.rot_z = 0;
        p[3].Free.hair.rot_x = 0;
        p[3].Cdir.y = 0;
        p[1].Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
        p[2].Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
        p[3].Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
    }
    if (!(G.Kage[0].Be_flg & KAGE_BE_USED)) {
        Kage_work_set(&pEm->pKage_work, 0, Kage_x | (Kage_z << 16), 0, &pEm->pSin_parts_ptr->Workm.t);
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == ITEM_BOW_GUN) {
        pl_bow_clr(pEm);
    }
}

/* Routine_0 1 and 8, the player under control: the buttons first, then the routine, both by Routine_1. */
void Pl_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pl_mv_pad[pEm->Routine_1](pEm, G.Key, G.Key_trg);
    Pl_mv[pEm->Routine_1](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
}

/* The standing routine's choice of the next from the stick and the buttons. mag holds the stick's y
   and then its length (the y in a local of its own: 4 instructions differ). */
void pl_mv00_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
    s32 Ck;
    s32 Tmp;
    s32 x;
    s32 mag;

    if (pEm->Routine_2 == 0 || pEm->anim.b[1] == 0) {
        Ck = pEm->Life;
        Tmp = pEm->D_life_u;
        pEm->D_life_u = 0;
        if (Ck < 101) {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0) {
            pEm->D_life_u = 1;
        }
        if (Ck < 21) {
            pEm->D_life_u = 2;
        }
        if (Tmp != pEm->D_life_u) {
            pEm->Routine_2 = 0;
        }
    }
    x = (s8)G.pad1_stick_x;
    if ((Key & (KEY_RIGHT | KEY_LEFT)) || x < gStickLeftThreshold || x > gStickRightThreshold) {
        *(s32 *)&pEm->Routine_0 = 0x01040000;
    }
    if (G.Key_idx < 2) {
        mag = (s8)G.pad1_stick_y;
    } else {
        f32 f;

        mag = (s8)G.pad1_stick_y;
        f = (s8)G.pad1_stick_x * (s8)G.pad1_stick_x + mag * mag;
        mag = gPlayerStickMagnitude = f * math_inv_sqrtf(f);
    }
    if ((Key & KEY_BACK) || mag < gStickDownThreshold) {
        *(s32 *)&pEm->Routine_0 = 0x01030000;
    }
    if ((Key & KEY_FORWARD) || mag > gStickUpThreshold) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        if (((Key & KEY_RUN) || mag > gStickRunThreshold) && !(G.Status_flg & STATUS_PL_PUSHING)) {
            *(s32 *)&pEm->Routine_0 = 0x01020000;
        }
    }
    if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
        if (pEm->Sca_info.uh[0] & SCA_HIT_STAIRS) {
            Sca_hit_stairs(pEm, 0x1C2, pStairs);
            return;
        }
        if (Oma_pl_updown_ck(pEm->Id + 4)) {
            return;
        }
        if (Key_trg & KEY_ACTION) {
            G.Status_flg |= STATUS_ACTION;
        }
    }
    if ((Key & KEY_AIM) && (pEm->Type & EM_TYPE_NUMBER_MASK)) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
    }
}

/* Entry 0 of Pl_mv, standing: the animation for how hurt it is (D_life_u), over and over. */
void pl_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (gPlayerStandAnims[pEm->D_life_u] << 24) + 0x700;
            pEm->Routine_2 = 1;
            pEm->anim.b[2] = 7;
            G.Status_flg &= ~STATUS_PL_BUSY;
            G.Status_flg &= ~STATUS_NO_MENU;
        case 1:
            Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
            break;
    }
}

/* The walk's step choice (pEm, Key, Key_trg): pl_mv00_pad's, stopping when the stick is let go
   and turning by the stance's rate (or player_turn_by_stick) while it is held. */
void pl_mv01_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
    u8 Pl_walk_spd[3] = { 0x28, 0x20, 0x10 }; /* the turn speed by stance */
    s32 Ck;
    s32 Tmp;
    s32 mag;

    if (pEm->Routine_2 == 0 || pEm->anim.b[1] == 0) {
        Ck = pEm->Life;
        Tmp = pEm->D_life_u;
        pEm->D_life_u = 0;
        if (Ck < 101) {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0) {
            pEm->D_life_u = 1;
        }
        if (Ck < 21) {
            pEm->D_life_u = 2;
        }
        if (Tmp != pEm->D_life_u) {
            pEm->Routine_2 = 0;
        }
    }
    if (G.Key_idx < 2) {
        mag = (s8)G.pad1_stick_y;
    } else {
        f32 f;

        mag = (s8)G.pad1_stick_y;
        f = (s8)G.pad1_stick_x * (s8)G.pad1_stick_x + mag * mag;
        mag = gPlayerStickMagnitude = f * math_inv_sqrtf(f);
    }
    if (!(Key & KEY_FORWARD) && !(mag > gStickUpThreshold)) {
        s32 x;

        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        x = (s8)G.pad1_stick_x;
        if ((Key & (KEY_RIGHT | KEY_LEFT)) || x < gStickLeftThreshold || x > gStickRightThreshold) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
        }
        if ((Key & KEY_BACK) || mag < gStickDownThreshold) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
        }
        return;
    }
    if (Key & KEY_RIGHT) {
        pEm->Cdir.y += Pl_walk_spd[pEm->D_life_u];
    } else if (Key & KEY_LEFT) {
        pEm->Cdir.y -= Pl_walk_spd[pEm->D_life_u];
    } else {
        player_turn_by_stick(pEm, Pl_walk_spd[pEm->D_life_u]);
    }
    if (((Key & KEY_RUN) || mag > gStickRunThreshold) && !(G.Status_flg & STATUS_PL_PUSHING)) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
    }
    if (G.Status_flg & STATUS_PL_PUSHING) {
        *(s32 *)&pEm->Routine_0 = 0x010A0000;
    }
    if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
        if (pEm->Sca_info.uh[0] & SCA_HIT_STAIRS) {
            Sca_hit_stairs(pEm, 0x1C2, pStairs);
            return;
        }
        if (Oma_pl_updown_ck(pEm->Id + 4)) {
            return;
        }
        if (Key_trg & KEY_ACTION) {
            G.Status_flg |= STATUS_ACTION;
        }
    }
    if ((Key & KEY_AIM) && (pEm->Type & EM_TYPE_NUMBER_MASK)) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
    }
}

/* The walk: speed from the animation, a footstep on frames with SEQ_STEP, splashes at parts 11 and 14 in water; with
   Water more than 500 above Ground, Spd.v.x loses a third. */
void pl_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (gPlayerWalkAnims[pEm->D_life_u] << 24) + 0x700;
        pEm->Routine_2 = 1;
        pEm->anim.b[2] = 7;
        G.Status_flg &= ~STATUS_PL_BUSY;
        G.Status_flg &= ~STATUS_NO_MENU;
        G.Room_player_flg |= ROOM_PL_QUIET_STEP;
        /* fallthrough */
    case 1:
        Spd_get(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        if (*pEm->pNow_seq & SEQ_STEP) {
            Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= ROOM_PL_QUIET_STEP;
        }
        if ((s16)pEm->Water != 0 && (pEm->anim.b[1] & 1)) {
            pP_ptr = &pEm->pSin_parts_ptr[11];
            Sv.x = 0;
            Sv.y = 300;
            Sv.z = 0;
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            pP_ptr = &pEm->pSin_parts_ptr[14];
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
        }
        break;
    }
    if ((s16)pEm->Water < pEm->Ground - 500) {
        pEm->Spd.v.x -= pEm->Spd.v.x / 3;
    }
    Add_speedXZ(pEm, 0);
}

/* The run's choice of what comes next, by the pad: it goes on while both the run and the forward inputs hold; else back
   to standing, the turn, the step back or the walk. An object being pushed (STATUS_PL_PUSHING) stops it. It turns only
   at a speed over 50. */
void pl_mv02_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
    u8 Pl_run_spd[3] = { 0x38, 0x30, 0x18 }; /* the run's turn speed by stance */
    s32 Ck;
    s32 Tmp;
    s32 mag;

    if (pEm->Routine_2 == 0 || pEm->anim.b[1] == 0) {
        Ck = pEm->Life;
        Tmp = pEm->D_life_u;
        pEm->D_life_u = 0;
        if (Ck < 101) {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0) {
            pEm->D_life_u = 1;
        }
        if (Ck < 21) {
            pEm->D_life_u = 2;
        }
        if (Tmp != pEm->D_life_u) {
            pEm->Routine_2 = 0;
        }
    }
    if (G.Key_idx < 2) {
        mag = (s8)G.pad1_stick_y;
    } else {
        f32 f;

        mag = (s8)G.pad1_stick_y;
        f = (s8)G.pad1_stick_x * (s8)G.pad1_stick_x + mag * mag;
        mag = gPlayerStickMagnitude = f * math_inv_sqrtf(f);
    }
    if (!((Key & KEY_RUN) || mag > gStickRunThreshold) || !((Key & KEY_FORWARD) || mag > gStickUpThreshold)) {
        s32 x;

        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        x = (s8)G.pad1_stick_x;
        if ((Key & (KEY_RIGHT | KEY_LEFT)) || x < gStickLeftThreshold || x > gStickRightThreshold) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
        }
        if ((Key & KEY_BACK) || mag < gStickDownThreshold) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
        }
        if ((Key & KEY_FORWARD) || mag > gStickUpThreshold) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        return;
    }
    if (G.Status_flg & STATUS_PL_PUSHING) {
        *(s32 *)&pEm->Routine_0 = 0x010A0000;
        return;
    }
    if (pEm->Spd.v.x >= 51) {
        if (Key & KEY_RIGHT) {
            pEm->Cdir.y += Pl_run_spd[pEm->D_life_u];
        } else if (Key & KEY_LEFT) {
            pEm->Cdir.y -= Pl_run_spd[pEm->D_life_u];
        } else {
            player_turn_by_stick(pEm, Pl_run_spd[pEm->D_life_u]);
        }
    }
    if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
        if (pEm->Sca_info.uh[0] & SCA_HIT_STAIRS) {
            Sca_hit_stairs(pEm, 0x1C2, pStairs);
            return;
        }
        if (Oma_pl_updown_ck(pEm->Id + 4)) {
            return;
        }
        if (Key_trg & KEY_ACTION) {
            G.Status_flg |= STATUS_ACTION;
        }
    }
    if ((Key & KEY_AIM) && (pEm->Type & EM_TYPE_NUMBER_MASK)) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
    }
}

/* pl_mv01 at a run: kind 0xD also calls an effect on every eighth frame at the root part; a
   stance under 2 slows Spd.v.x by 0x11. */
void pl_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (gPlayerRunAnims[pEm->D_life_u] << 24) + 0x700;
        pEm->Routine_2 = 1;
        pEm->anim.b[2] = 7;
        G.Status_flg &= ~STATUS_PL_BUSY;
        G.Status_flg &= ~STATUS_NO_MENU;
        G.Room_player_flg |= ROOM_PL_LOUD_STEP;
        /* fallthrough */
    case 1:
        Spd_get(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        if (*pEm->pNow_seq & SEQ_STEP) {
            Snd_se_walk(1, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= ROOM_PL_LOUD_STEP;
        }
        if ((s16)pEm->Water != 0 && (pEm->anim.b[1] & 1)) {
            pP_ptr = &pEm->pSin_parts_ptr[11];
            Sv.x = 0;
            Sv.y = 300;
            Sv.z = 0;
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            pP_ptr = &pEm->pSin_parts_ptr[14];
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
        }
        if (pEm->Id == 0xD && (pEm->anim.b[1] & 7) == 7) {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.x = 0x100 - Rnd() * 2;
            Sv.y = -0x2E8 - Rnd() * 2;
            Sv.z = 0x100 - Rnd() * 2;
            Esp_call(0x01262000, pEm->Cdir.y + 0x900 - Rnd() * 2, &pP_ptr->Workm, &Sv);
        }
        break;
    }
    if (pEm->D_life_u < 2) {
        pEm->Spd.v.x -= 0x11;
    }
    if ((s16)pEm->Water < pEm->Ground - 500) {
        pEm->Spd.v.x -= pEm->Spd.v.x / 3;
    }
    Add_speedXZ(pEm, 0);
}

/* The back-step's step choice (pEm, Key, Key_trg): pl_mv01_pad with the stick pulled back. */
void pl_mv03_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
    u8 Pl_backwalk_spd[3] = { 0x28, 0x10, 0x10 }; /* the back-step turn speed by stance */
    s32 Ck;
    s32 Tmp;
    s32 mag;

    if (pEm->Routine_2 == 0 || pEm->anim.b[1] == 0) {
        Ck = pEm->Life;
        Tmp = pEm->D_life_u;
        pEm->D_life_u = 0;
        if (Ck < 101) {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0) {
            pEm->D_life_u = 1;
        }
        if (Ck < 21) {
            pEm->D_life_u = 2;
        }
        if (Tmp != pEm->D_life_u) {
            pEm->Routine_2 = 0;
        }
    }
    if (G.Key_idx < 2) {
        mag = (s8)G.pad1_stick_y;
    } else {
        f32 f;

        mag = (s8)G.pad1_stick_y;
        f = (s8)G.pad1_stick_x * (s8)G.pad1_stick_x + mag * mag;
        mag = gPlayerStickMagnitude = f * math_inv_sqrtf(f);
    }
    if (!(Key & KEY_BACK) && !(mag < gStickDownThreshold)) {
        s32 x;

        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        x = (s8)G.pad1_stick_x;
        if ((Key & (KEY_RIGHT | KEY_LEFT)) || x < gStickLeftThreshold || x > gStickRightThreshold) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
        }
        if ((Key & KEY_FORWARD) || mag > gStickUpThreshold) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        return;
    }
    if (Key & KEY_RIGHT) {
        pEm->Cdir.y += Pl_backwalk_spd[pEm->D_life_u];
    } else if (Key & KEY_LEFT) {
        pEm->Cdir.y -= Pl_backwalk_spd[pEm->D_life_u];
    } else {
        player_turn_by_stick(pEm, Pl_backwalk_spd[pEm->D_life_u]);
    }
    if (Key_trg & KEY_ACTION) {
        G.Status_flg |= STATUS_ACTION;
    }
    if ((Key & KEY_AIM) && (pEm->Type & EM_TYPE_NUMBER_MASK)) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
    }
}

s32 Lim_dir_ck(ENEMY_WORK *pEm, u32 Lim, s16 Dir);

/* The back-step: every 15 frames in full health it looks for a target (Lim_dir_ck in 5000, 800) and
   changes between two animations, the frame scaled by 7 between them, taking the speed at frame 0
   and at the new frame. Otherwise as pl_mv01. */
void pl_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (gPlayerBackstepAnims[pEm->D_life_u] << 24) + 0x700;
        pEm->Routine_2 = 1;
        G.Status_flg &= ~STATUS_PL_BUSY;
        G.Status_flg &= ~STATUS_NO_MENU;
        pEm->Timer2 = 0;
        pEm->Timer3 = 0;
        G.Room_player_flg |= ROOM_PL_QUIET_STEP;
        /* fallthrough */
    case 1:
        if (pEm->Timer3 == 0 && pEm->D_life_u == 0) {
            if (Lim_dir_ck(pEm, 5000, 800)) {
                if (pEm->Timer2 == 0) {
                    u32 step = pEm->anim.b[1];

                    pEm->anim.b[0] = 1;
                    pEm->Timer2 = 1;
                    pEm->anim.b[2] = 7;
                    pEm->anim.b[1] = 0;
                    Spd_get(pEm, Kan, Seq, 0);
                    pEm->anim.b[1] = step;
                    Spd_get(pEm, Kan, Seq, 0);
                }
            } else if (pEm->Timer2 != 0) {
                u32 step;

                pEm->anim.b[0] = 0;
                pEm->Timer2 = 0;
                pEm->anim.b[1] = pEm->anim.b[1] / 7;
                step = pEm->anim.b[1] * 7;
                pEm->anim.b[2] = 7;
                pEm->anim.b[1] = 0;
                Spd_get(pEm, Kan, Seq, 0);
                pEm->anim.b[1] = step;
                Spd_get(pEm, Kan, Seq, 0);
            }
            pEm->Timer3 = 15;
        }
        pEm->Timer3--;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x200);
        if (*pEm->pNow_seq & SEQ_STEP) {
            Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= ROOM_PL_QUIET_STEP;
        }
        if ((s16)pEm->Water != 0 && (pEm->anim.b[1] & 1)) {
            pP_ptr = &pEm->pSin_parts_ptr[11];
            Sv.x = 0;
            Sv.y = 300;
            Sv.z = 0;
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            pP_ptr = &pEm->pSin_parts_ptr[14];
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
        }
        break;
    }
    if ((s16)pEm->Water < pEm->Ground - 500) {
        pEm->Spd.v.x -= pEm->Spd.v.x / 3;
    }
    Add_speedXZ(pEm, 0);
}

/* Finds the nearest live enemy within Lim that has a clear line and is within Dir of the
   heading: pEnemy_ptr is that enemy, or pEm itself when there is none (returns 0). */
s32 Lim_dir_ck(ENEMY_WORK *pEm, u32 Lim, s16 Dir) {
    ENEMY_WORK *pLm = NULL;
    ENEMY_WORK **ppEm;
    u32 L_max;

    if (G.Enemy_num == 0) {
        pEm->pEnemy_ptr = pEm;
        return 0;
    }
    L_max = Lim;
    ppEm = &G.pEnemy[2];
    do {
        ENEMY_WORK *pAem = *ppEm;
        s32 x;
        s32 z;
        u32 L;

        if (!(pAem->Be_flg & EM_BE_ACTIVE) || (pAem->Type & (EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET | EM_TYPE_STOPPED))) {
            ppEm++;
            continue;
        }
        x = pEm->M.t.x - pAem->M.t.x;
        z = pEm->M.t.z - pAem->M.t.z;
        L = SquareRoot0(x * x + z * z);
        if (pAem->Life >= 0 &&
            !Sca_ck_line(&pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                         &pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t, SCA_ID_STOPS_SHOTS | SCA_ID_STOPS_EFFECTS, 1) &&
            !Goto00_ck(pEm, pAem->M.t.x, pAem->M.t.z, Dir) && !Cdir_ck(pEm, pAem) && L < L_max) {
            L_max = L;
            pLm = pAem;
        }
        ppEm++;
    } while (ppEm != G.ppEnemy_end);
    if (pLm != NULL) {
        pEm->pEnemy_ptr = pLm;
        return 1;
    }
    pEm->pEnemy_ptr = pEm;
    return 0;
}

/* Every 0x2E frames picks what the head turns to: pEnemy_neck is the nearest enemy with a clear line, first one
   without EM_TYPE_AIM_LAST (within Lim), else one with it, else pEm itself. */
void Pl_neck(ENEMY_WORK *pEm, u32 Lim, s16 Dir) {
    ENEMY_WORK *pLm = NULL;
    u32 DL_max = 0x7FFFFFFF;
    ENEMY_WORK *pDLm = NULL;
    Global *g = &G;

    if (!(pEm->Neck_flg & NECK_OFF) && --Pl_neck_timer == 0xFF) {
        ENEMY_WORK **ppEm;
        u32 L_max;

        Pl_neck_timer = 0x2D;
        if (g->Enemy_num == 0 && !(g->Status_flg & STATUS_PARTNER)) {
            pEm->pEnemy_neck = pEm;
            return;
        }
        L_max = Lim;
        ppEm = &G.pEnemy[1];
        do {
            ENEMY_WORK *pAem = *ppEm;
            u32 L;

            if (!(pAem->Be_flg & EM_BE_ACTIVE) || (pAem->Type & (EM_TYPE_NO_TARGET | EM_TYPE_STOPPED))) {
                ppEm++;
                continue;
            }
            L = pAem->L_pl;
            if (!Sca_ck_line(&pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                             &pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t,
                             SCA_ID_STOPS_SHOTS | SCA_ID_STOPS_EFFECTS, 1) &&
                !Goto00_ck(pEm, pAem->M.t.x, pAem->M.t.z, Dir)) {
                if (!(pAem->Type & EM_TYPE_AIM_LAST)) {
                    if (L < L_max) {
                        L_max = L;
                        pLm = pAem;
                    }
                } else if (L < DL_max) {
                    DL_max = L;
                    pDLm = pAem;
                }
            }
            ppEm++;
        } while (ppEm != g->ppEnemy_end);
        if (pLm != NULL) {
            pEm->pEnemy_neck = pLm;
        } else if (pDLm != NULL) {
            pEm->pEnemy_neck = pDLm;
        } else {
            pEm->pEnemy_neck = pEm;
        }
    }
}

/* The turn on the spot's choice (pEm, Key, Key_trg): back to standing with the stick at rest, the turn by
   the stance's rate, the walk, run and back-step when pushed. */
void pl_mv04_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
    u8 Pl_rot_spd[3] = { 0x50, 0x30, 0x20 };
    s32 Ck;
    s32 Tmp;
    s32 x;
    s32 mag;

    if (pEm->Routine_2 == 0 || pEm->anim.b[1] == 0) {
        Ck = pEm->Life;
        Tmp = pEm->D_life_u;
        pEm->D_life_u = 0;
        if (Ck < 101) {
            pEm->D_life_u = 1;
        }
        if (G.Player.Poison_timer != 0) {
            pEm->D_life_u = 1;
        }
        if (Ck < 21) {
            pEm->D_life_u = 2;
        }
        if (Tmp != pEm->D_life_u) {
            pEm->Routine_2 = 0;
        }
    }
    x = (s8)G.pad1_stick_x;
    if (!(Key & (KEY_RIGHT | KEY_LEFT)) && !(x < gStickLeftThreshold) && !(x > gStickRightThreshold)) {
        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
    }
    if (G.Key_idx < 2) {
        mag = (s8)G.pad1_stick_y;
    } else {
        f32 f;

        mag = (s8)G.pad1_stick_y;
        f = (s8)G.pad1_stick_x * (s8)G.pad1_stick_x + mag * mag;
        mag = gPlayerStickMagnitude = f * math_inv_sqrtf(f);
    }
    if ((Key & KEY_BACK) && mag < gStickDownThreshold) {
        *(s32 *)&pEm->Routine_0 = 0x01030000;
    }
    if ((Key & KEY_FORWARD) || mag > gStickUpThreshold) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        if (((Key & KEY_RUN) || mag > gStickRunThreshold) && !(G.Status_flg & STATUS_PL_PUSHING)) {
            *(s32 *)&pEm->Routine_0 = 0x01020000;
        }
    }
    if (Key & KEY_RIGHT) {
        pEm->Cdir.y += Pl_rot_spd[pEm->D_life_u];
    } else if (Key & KEY_LEFT) {
        pEm->Cdir.y -= Pl_rot_spd[pEm->D_life_u];
    } else {
        player_turn_by_stick(pEm, Pl_rot_spd[pEm->D_life_u]);
    }
    if ((Key & KEY_ACTION) || (Key_trg & KEY_ACTION)) {
        if (pEm->Sca_info.uh[0] & SCA_HIT_STAIRS) {
            Sca_hit_stairs(pEm, 0x1C2, pStairs);
            return;
        }
        if (Oma_pl_updown_ck(pEm->Id + 4)) {
            return;
        }
        if (Key_trg & KEY_ACTION) {
            G.Status_flg |= STATUS_ACTION;
        }
    }
    if ((Key & KEY_AIM) && (pEm->Type & EM_TYPE_NUMBER_MASK)) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
    }
}

/* The turn on the spot: a loop of animation by the stance (gPlayerTurnAnims by D_life_u); on a frame with SEQ_STEP,
   the sound of the foot SEQ_STEP_FOOT_1 tells. In water, odd frames splash at parts 11 and 14. */
void pl_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (gPlayerTurnAnims[pEm->D_life_u] << 24) + 0x700;
        pEm->Routine_2 = 1;
        pEm->Spd.w = 0;
        pEm->Spd.v.z = 0;
        G.Status_flg &= ~STATUS_PL_BUSY;
        G.Status_flg &= ~STATUS_NO_MENU;
        /* fallthrough */
    case 1:
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        if (*pEm->pNow_seq & SEQ_STEP) {
            Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= ROOM_PL_QUIET_STEP;
        }
        if ((s16)pEm->Water != 0 && (pEm->anim.b[1] & 1)) {
            pP_ptr = &pEm->pSin_parts_ptr[11];
            Sv.x = 0;
            Sv.y = 300;
            Sv.z = 0;
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            pP_ptr = &pEm->pSin_parts_ptr[14];
            if ((s16)pEm->Water < pP_ptr->Workm.t.y + 300) {
                Esp_call(((Rnd() << 2) + 0x60C) | 0x1A000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
        }
        break;
    }
}

/* Entry 6 of Pl_mv_pad, empty: the player has no control during pl_mv06. */
void pl_mv06_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
}

/* Opens the status screen for an item (St_type 2): plays animation 6 forward, hands over to state 1 of
   the game loop, then plays it back (LATE_BACKWARD runs Joint_move in reverse) and returns to standing. */
void pl_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x06000700;
        pEm->Routine_2 = 1;
        pEm->Spd.w = 0;
        G.Status_flg |= STATUS_NO_MENU | STATUS_PL_BUSY;
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 2:
        St.St_type = 2;
        G.Status_flg |= STATUS_MENU_OPEN;
        gGameLoop.state = 1;
        gGameLoop.saved_stop_flg = G.Stop_flg;
        pEm->Routine_2 = 3;
        break;
    case 3:
        break;
    case 4:
        pEm->anim.w = 0x06000700;
        pEm->Routine_2 = 5;
        /* fallthrough */
    case 5:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200 | LATE_BACKWARD);
        break;
    case 6:
        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        G.Status_flg &= ~STATUS_PL_BUSY;
        G.Status_flg &= ~STATUS_NO_MENU;
        break;
    }
}

/* Entry 7 of Pl_mv_pad, empty: the player has no control on the stairs. */
void pl_mv07_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
}

/* The stairs: squares up to Timer0 (0-1), goes up (Timer2 0) or down, Timer1 counting the pieces of
   the climb (2-5), then a pace on the level (6-7). The shadow hangs on Pl_kage_pos, a little way
   along the heading from the root part. Step 3 jumps into step 5's end (that end written twice: 8
   instructions differ). */
void pl_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 pl_mv07_mot[2] = { 0, 3 }; /* the first of the three animations, up and down */
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    Sv.x = Sv.y = Sv.z = Sv.pad = 0;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x700;
        pEm->Routine_2 = 1;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        Goto01(pEm, pEm->Timer0, 0x50);
        if (Goto01_ck(pEm, pEm->Timer0, 0x28) == 0) {
            pEm->Routine_2 = 2;
            Goto01(pEm, pEm->Timer0, 0x50);
        }
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        break;
    case 2:
        pEm->anim.w = (pl_mv07_mot[pEm->Timer2] << 24) + 0x300;
        pEm->Routine_2 = 3;
        pEm->nFloor += pEm->Timer1;
        if (pEm->Timer2 != 0) {
            pEm->nFloor -= pEm->Timer1 << 1;
        }
        pEm->pKage_work->pPos = &Pl_kage_pos.v;
        pEm->Timer0 = 0;
        /* fallthrough */
    case 3:
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400) != 0) {
            pEm->Routine_2 = 4;
            pEm->anim.w = (pl_mv07_mot[pEm->Timer2] + 1) << 24;
            pEm->Timer1--;
            if (pEm->Timer1 == 0) {
                pEm->Routine_2 = 5;
                pEm->anim.w = (pl_mv07_mot[pEm->Timer2] + 2) << 24;
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Timer2 == 0) {
            pEm->Timer0 -= 0x14;
            pEm->Kage_ofs += 0x14;
            if (pEm->Timer0 < -0xC8) {
                pEm->Timer0 = -0xC8;
                pEm->Kage_ofs = 0xC8;
            }
        } else {
            pEm->Timer0 += 0x14;
            pEm->Kage_ofs += 0x14;
            if (pEm->Timer0 > 0xC8) {
                pEm->Timer0 = 0xC8;
                pEm->Kage_ofs = 0xC8;
            }
        }
        Sv.x = pEm->Timer0;
        goto kage;
    case 4:
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200) != 0) {
            pEm->Timer1--;
            if (pEm->Timer1 == 0) {
                pEm->Routine_2 = 5;
                pEm->anim.w = (pl_mv07_mot[pEm->Timer2] + 2) << 24;
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        Sv.x = 0xC8;
        if (pEm->Timer2 == 0) {
            Sv.x = -0xC8;
        }
        ApplyMatrixSV(&pEm->M, &Sv, &Sv);
        pP_ptr = pEm->pSin_parts_ptr;
        Pl_kage_pos.v.x = Sv.x + pP_ptr->Workm.t.x;
        Pl_kage_pos.v.y = Sv.y + pP_ptr->Workm.t.y;
        Pl_kage_pos.v.z = Sv.z + pP_ptr->Workm.t.z;
        break;
    case 5:
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200) != 0) {
            pEm->Routine_2 = 6;
        }
        Add_speedXYZ(pEm, 0, 0);
        Sv.x = 0xC8;
        if (pEm->Timer2 == 0) {
            Sv.x = -0xC8;
        }
    kage:
        ApplyMatrixSV(&pEm->M, &Sv, &Sv);
        pP_ptr = pEm->pSin_parts_ptr;
        Pl_kage_pos.v.x = Sv.x + pP_ptr->Workm.t.x;
        Pl_kage_pos.v.y = Sv.y + pP_ptr->Workm.t.y;
        Pl_kage_pos.v.z = Sv.z + pP_ptr->Workm.t.z;
        break;
    case 6:
        pEm->anim.w = 0x700;
        pEm->Routine_2 = 7;
        pEm->Timer0 = 0xC8;
        if (pEm->Timer2 == 0) {
            pEm->Timer0 = -0xC8;
        }
        /* fallthrough */
    case 7:
        if (pEm->Timer2 != 0) {
            pEm->Timer0 -= 0x32;
            pEm->Kage_ofs -= 0x32;
            if (pEm->Timer0 < 0) {
                pEm->Timer0 = 0;
                pEm->Kage_ofs = 0;
            }
        } else {
            pEm->Timer0 += 0x32;
            pEm->Kage_ofs -= 0x32;
            if (pEm->Timer0 > 0) {
                pEm->Timer0 = 0;
                pEm->Kage_ofs = 0;
            }
        }
        Sv.x = pEm->Timer0;
        ApplyMatrixSV(&pEm->M, &Sv, &Sv);
        pP_ptr = pEm->pSin_parts_ptr;
        Pl_kage_pos.v.x = Sv.x + pP_ptr->Workm.t.x;
        Pl_kage_pos.v.y = Sv.y + pP_ptr->Workm.t.y;
        Pl_kage_pos.v.z = Sv.z + pP_ptr->Workm.t.z;
        Spd_get(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] >= 0xA) {
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            player_update_cam_yaw();
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            G.Status_flg &= ~STATUS_NO_MENU;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
            pEm->pKage_work->pPos = &pEm->pSin_parts_ptr->Workm.t;
        }
        break;
    }
    if (*pEm->pNow_seq & SEQ_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_LOUD_STEP;
    }
}

/* Entry 8 of Pl_mv_pad, empty: the player has no control during a climb. */
void pl_mv08_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
}

/* Climbs onto what is a floor (0x708) up, by Routine_3: 0 and 1 square up to the quarter turn (with
   CLIMB_DOWN, for the jump down of pl_mv09), 2 and 3 run the climb, 4 returns to
   standing. */
void pl_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.b[0] = 6;
        if (pEm->Routine_2 & CLIMB_DOWN) {
            pEm->anim.b[0] = 7;
        }
        pEm->anim.b[2] = 7;
        pEm->anim.b[1] = 0;
        pEm->anim.w = 0x700;
        pEm->Spd.v.x = 0x32;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        if (pEm->Cdir.y & 0x200) {
            pEm->Cdir.y += (u8)(pEm->Cdir.y >> 2);
        } else {
            pEm->Cdir.y -= (u8)(pEm->Cdir.y >> 2);
        }
        if (!(pEm->Cdir.y & 0x3E0)) {
            pEm->Cdir.y &= 0xFF00;
            pEm->Routine_3 = 2;
            if (pEm->Routine_2 & CLIMB_DOWN) {
                pEm->Routine_1 = 9;
                pEm->Routine_3 = 0;
            }
        }
        return;
    case 2:
        pEm->Routine_3 = 3;
        pEm->anim.b[0] = 6;
        pEm->anim.b[2] = 3;
        /* fallthrough */
    case 3:
        if (pEm->pOn_om != NULL) {
            Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 4);
        }
        if (pEm->anim.b[1] == 0x11) {
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->nFloor++;
            pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        }
        if (pEm->Id != 0xF) {
            if (pEm->anim.b[1] == 0x1D) {
                pEm->Spd.v.x = 0x3E8;
                Add_speedXZ(pEm, 0);
                pEm->M.t.y -= 0x708;
                pEm->Ground -= 0x708;
            }
            if (pEm->anim.b[1] == 0x31) {
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
                pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            }
        } else {
            if (pEm->anim.b[1] == 0x39) {
                if (Rnd() & 3) {
                    pEm->anim.w = 0x06560500;
                }
            }
            if (pEm->anim.b[1] == 0x63) {
                pEm->Spd.v.x = 0x224;
                Add_speedXZ(pEm, 0);
                pEm->M.t.y -= 0x708;
                pEm->Ground -= 0x708;
            }
            if (pEm->anim.b[1] == 0x77) {
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
                pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            }
        }
        pEm->Routine_3 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        if ((s16)pEm->Water < pEm->Ground) {
            if (pEm->anim.b[1] < 0xF && (pEm->anim.b[1] & 1)) {
                Pl_water(pEm);
            }
        }
        break;
    case 4:
        if (pEm->pOn_om != NULL) {
            Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 0x3E8);
        }
        pEm->Routine_1 = 0;
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
        G.Status_flg &= ~STATUS_NO_MENU;
        return;
    }
    if (*pEm->pNow_seq & SEQ_STEP) {
        Snd_se_walk(1, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_LOUD_STEP;
    }
}

/* Entry 9 of Pl_mv_pad, empty: the player has no control during a jump down. */
void pl_mv09_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
}

/* The player jumping down until it lands on the ground or the object under it (Routine_3 runs 0-6). */
void pl_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pOm;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x07000700;
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        pEm->Routine_3 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200);
        if (pEm->Id != 0xF) {
            if (pEm->anim.b[1] == 0xE) {
                pEm->Routine_3 = 2;
            }
        } else if (pEm->anim.b[1] == 0x1A) {
            pEm->Routine_3 = 2;
        }
        break;
    case 2:
        pEm->Routine_3 = 3;
        pEm->anim.w = 0x08000000;
        pEm->Spd.v.x = 0x3E8;
        pEm->Timer0 = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Timer0 = 5;
        pEm->M.t.y += 0x226;
        if (pEm->Id == 0xF) {
            pEm->Spd.v.x = 0x258;
            pEm->Timer0 = 3;
            pEm->M.t.y -= 0x190;
        }
        pEm->Spd.v.z = 0;
        Add_speedXZ(pEm, 0);
        pEm->Timer3 = 0;
        pEm->nFloor--;
        pEm->Sca_old_x = pEm->M.t.x;
        pEm->Sca_old_z = pEm->M.t.z;
        /* fallthrough */
    case 3:
        pEm->M.t.y += pEm->Timer0++ * 0x1E;
        pEm->Ground = Sca_get_ground(&pEm->M.t, pEm->Atd[0].At_w, SCA_ID_STOPS_PLAYER, 0);
        pEm->nFloor = pEm->M.t.y / -1800;
        for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++) {
            if (pOm->Be_flg & EM_BE_ACTIVE) {
                if (!(pOm->Be_flg & EM_BE_THROUGH_CHARACTERS)) {
                    Oma_set_ofs(pOm);
                    if (Omd_in_check(&pEm->M.t, pOm, pEm->Atd[0].At_w, 0) != 0 &&
                        pEm->Ground == pOm->Atd[0].Y - pOm->Atd[0].At_h) {
                        pEm->pOn_om = pOm;
                        break;
                    }
                }
            }
        }
        if (pEm->pOn_om != NULL) {
            Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 0x30);
        }
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200);
        if ((s16) pEm->Water < pEm->Ground && pEm->Timer3 == 0) {
            pEm->Timer3 = -0x7B;
        }
        if (pEm->Timer3 & 0x7F) {
            pEm->Timer3--;
            Pl_water(pEm);
        }
        if (pEm->Ground - 0x12C < pEm->M.t.y) {
            pEm->Routine_3 = 4;
            rumble_add_motor0(1, 0);
            rumble_add_motor1(6, 0x96, 0);
        }
        break;
    case 4:
        pEm->Routine_3 = 5;
        pEm->anim.b[0] = 9;
        if ((pEm->Routine_2 & 0xC) >= 5) {
            pEm->anim.b[0] = 7;
        }
        pEm->anim.b[1] = 4;
        pEm->anim.b[2] = 7;
        pEm->M.t.y = pEm->Ground;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        Snd_se_walk(1, 4, pEm);
        G.Room_player_flg |= ROOM_PL_LOUD_STEP;
        /* fallthrough */
    case 5:
        if (pEm->anim.b[1] == 6) {
            Snd_se_walk(1, 7, pEm);
        }
        pEm->nFloor = pEm->M.t.y / -1800;
        if (pEm->pOn_om != NULL) {
            Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 0x30);
        }
        pEm->Routine_3 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200);
        break;
    case 6:
        G.Status_flg &= ~STATUS_NO_MENU;
        if (pEm->pOn_om != NULL) {
            Oma_ob_pull2((ENEMY_WORK *)&G.Player, pEm->pOn_om, pEm->Sc_id << 8, 0x3E8);
        }
        pEm->Routine_1 = 0;
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
        break;
    }
}

/* While an object is pushed: holding the stick up while it moves (STATUS_PL_PUSHING) goes on; else step 5 goes on to
   step 6, letting go, with its sound. */
void pl_mv0a_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
    s32 mag;

    if (G.Key_idx < 2) {
        mag = (s8)G.pad1_stick_y;
    } else {
        f32 f;

        mag = (s8)G.pad1_stick_y;
        f = (s8)G.pad1_stick_x * (s8)G.pad1_stick_x + mag * mag;
        mag = gPlayerStickMagnitude = f * math_inv_sqrtf(f);
    }
    if (((Key & KEY_AIM_UP) || mag > gStickUpThreshold) && (G.Status_flg & STATUS_PL_PUSHING)) {
        return;
    }
    if (pEm->Routine_2 == 5) {
        pEm->Routine_2 = 6;
        pEm->anim.b[0] = 7;
        pEm->anim.b[1] = 0;
        pEm->anim.b[2] = 7;
        Snd_se_stad(0x02000001, &pEm->M.t);
        rumble_clear_all();
    }
}

/* Pushes an object: squares up (0-1), plays animation 7 (2-3), then pushes with a sound and rumble on frame 1,
   moving as far as the foot does on frames with SEQ_STEP_FOOT_1 (4-5), plays animation 7 back (6) and returns to
   standing (7). */
void pl_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = (gPlayerWalkAnims[pEm->D_life_u] << 24) + 0x700;
        /* fallthrough */
    case 1:
        if (*pEm->pNow_seq & SEQ_STEP) {
            Snd_se_walk(1, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= ROOM_PL_LOUD_STEP;
        }
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        if (pEm->Cdir.y & 0x200) {
            pEm->Cdir.y += (u8)(pEm->Cdir.y >> 2);
        } else {
            pEm->Cdir.y -= (u8)(pEm->Cdir.y >> 2);
        }
        if (!(pEm->Cdir.y & 0x3E0)) {
            pEm->Cdir.y &= 0xFF00;
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        pEm->Routine_2 = 3;
        pEm->anim.w = 0x07000700;
        /* fallthrough */
    case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 4:
        pEm->Routine_2 = 5;
        pEm->anim.w = 0x08000700;
        /* fallthrough */
    case 5:
        if (pEm->anim.b[1] == 1) {
            Snd_se_stad(0x02040001, &pEm->M.t);
            rumble_add_motor0(2, 0);
            rumble_add_motor1(3, 0x96, 0);
            rumble_add_motor1_ramp(0x14, 0x96, 0, 3);
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->Id == 0xF) {
            pEm->Spd.v.x = 5;
        }
        if (*pEm->pNow_seq & SEQ_STEP_FOOT_1) {
            if (pEm->Id != 0xF) {
                Foot_set_pl(pEm, 1, 0);
            } else {
                Foot_set_pl(pEm, 1, 1);
            }
        }
        pEm->Spd.v.z = 0;
        Add_speedXZ(pEm, 0);
        break;
    case 6:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200 | LATE_BACKWARD);
        break;
    case 7:
        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        break;
    }
}

/* Entry 0xB of Pl_mv_pad, empty: the player has no control during pl_mv0b. */
void pl_mv0b_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg) {
}

/* Squares up, then walks: step 0 starts animation 0; step 1 turns by a quarter of the angle each
   frame until bits 0x3E0 clear; step 2 walks on for 45 frames and returns to standing. Step sounds as
   in pl_mv04. */
void pl_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 pl_mv07_mot[2] = { 0, 3 };
    SVECTOR Sv = { 0, 0, 0 }; // never used

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x700;
        pEm->Routine_2 = 1;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        /* fallthrough */
    case 1:
        if (pEm->Cdir.y & 0x200) {
            pEm->Cdir.y += (u8)(pEm->Cdir.y >> 2);
        } else {
            pEm->Cdir.y -= (u8)(pEm->Cdir.y >> 2);
        }
        if (!(pEm->Cdir.y & 0x3E0)) {
            pEm->Cdir.y &= 0xFF00;
            pEm->Routine_2 = 2;
            pEm->Timer0 = 0x2D;
        }
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        break;
    case 2:
        Spd_get(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        if (--pEm->Timer0 == -1) {
            player_update_cam_yaw();
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
    if (*pEm->pNow_seq & SEQ_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_QUIET_STEP;
    }
}

/* Routine_0 2, the player hurt: runs Routine_1's entry of Pl_dm. */
void Pl_damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    G.Status_flg |= STATUS_NO_MENU;
    Pl_dm[pEm->Routine_1](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
}

/* The flinch of damage 0 and 1: one animation, its sound by Routine_1. */
void pl_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05000300;
        pEm->Routine_2 = 1;
        pEm->Spd.w = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        if (!pEm->Routine_1) {
            Snd_se_stad(0x04000001, &pEm->M.t);
        } else {
            Snd_se_stad(0x04010001, &pEm->M.t);
        }
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        pEm->Status_flg |= EM_ST_SKIP_DAMAGE;
        break;
    }
}

/* The flinch of damage 2 and 3: animation and sound by Routine_1's low bit. */
void pl_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Spd.v.z = 0;
        pEm->anim.w = (((pEm->Routine_1 & 1) + 3) << 24) + 0x300;
        pEm->Spd.w = (pEm->Routine_1 & 1) * 400 - 200;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_stad((((pEm->Routine_1 & 1) + 1) << 16) | 0x04000001, &pEm->M.t);
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[2] != 0) {
            Add_speedXZ(pEm, 0);
        }
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        pEm->Status_flg |= EM_ST_SKIP_DAMAGE;
        break;
    }
}

/* Thrown back: slides (0-1) and on a hit against a wall (SCA_HIT_WALL) goes to the crash (5-6: its
   sounds, shake), else stops on its feet (2-4). After the crash it lies for a time by its health
   (7-8), gets up (9-11) and ends as step 4. */
void pl_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = -800;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        Snd_se_stad(0x04010001, &pEm->M.t);
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[2] == 0) {
            pEm->Routine_2 = 2;
        }
        Add_speedXZ(pEm, 0);
        Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Spd.v.x += 150;
        if (pEm->Sca_info.w & SCA_HIT_WALL) {
            pEm->Routine_2 = 5;
        }
        break;
    case 2:
        pEm->anim.w = 0x03000300;
        pEm->Routine_2 = 3;
        Snd_se_stad(0x022A0001, &pEm->M.t);
        /* fallthrough */
    case 3:
        Add_speedXZ(pEm, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Spd.v.x += 15;
        if (pEm->Spd.v.x > 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 4:
        player_update_cam_yaw();
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        break;
    case 5:
        pEm->anim.w = 0x300;
        pEm->Routine_2 = 6;
        Snd_se_stad(0x02290001, &pEm->M.t);
        Snd_se_stad(0x04020001, &pEm->M.t);
        rumble_add_motor0(1, 0);
        rumble_add_motor1(5, 0xFA, 0);
        /* fallthrough */
    case 6:
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        break;
    case 7:
        pEm->anim.w = 0x04000300;
        pEm->Routine_2 = 8;
        pEm->Timer0 = 30;
        if (pEm->Life < 150) {
            pEm->Timer0 = 60;
        }
        if (pEm->Life < 70) {
            pEm->Timer0 += 50;
        }
        if (pEm->Life < 30) {
            pEm->Timer0 += 50;
        }
        if (pEm->Life == 0) {
            pEm->Timer0 += 100;
        }
        /* fallthrough */
    case 8:
        Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400 | LATE_BACKWARD);
        pEm->Timer0 = pEm->Timer0 - 1 - Gacha_ch() * 5;
        if (pEm->Timer0 < 0) {
            pEm->Routine_2 = 9;
        }
        break;
    case 9:
        pEm->anim.w = 0x01000300;
        pEm->Routine_2 = 10;
        pEm->Damage_cnt = 0;
        /* fallthrough */
    case 10:
        if (Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400) != 0) {
            pEm->Routine_2 = 11;
            pEm->anim.w = 0x06000300;
        }
        break;
    case 11:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD) != 0) {
            pEm->Routine_2 = 4;
        }
        break;
    }
}

/* Knocked down: slides on (0-1), lies for a time by its health (2-3: the weaker, the longer; mashing
   Gacha_ch shortens it), gets up (4-6) and returns to step 1. */
void pl_dm03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 400;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        Snd_se_stad(0x04020001, &pEm->M.t);
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] == 5 && G.Player.anim.b[2] == 3) {
            Snd_se_stad(0x04020001, &pEm->M.t);
        }
        Add_speedXZ(pEm, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        if (pEm->anim.b[2] != 0) {
            pEm->Spd.v.x -= 20;
        } else {
            pEm->Spd.v.x -= 50;
        }
        if (pEm->Spd.v.x < 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 2:
        pEm->anim.w = 0x04000300;
        pEm->Routine_2 = 3;
        pEm->Timer0 = 30;
        if (pEm->Life < 150) {
            pEm->Timer0 = 60;
        }
        if (pEm->Life < 70) {
            pEm->Timer0 += 50;
        }
        if (pEm->Life < 30) {
            pEm->Timer0 += 50;
        }
        if (pEm->Life == 0) {
            pEm->Timer0 += 100;
        }
        /* fallthrough */
    case 3:
        Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400 | LATE_BACKWARD);
        pEm->Timer0 = pEm->Timer0 - 1 - Gacha_ch() * 3;
        if (pEm->Timer0 < 0) {
            pEm->Routine_2 = 4;
        }
        break;
    case 4:
        pEm->anim.w = 0x01000300;
        pEm->Routine_2 = 5;
        pEm->Damage_cnt = 0;
        /* fallthrough */
    case 5:
        if (Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400) != 0) {
            pEm->Routine_2 = 6;
            pEm->anim.w = 0x06000300;
        }
        break;
    case 6:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD) != 0) {
            player_update_cam_yaw();
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Damage_cnt = 0;
            pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        }
        break;
    }
}

/* Routine_0 3, the player dying: runs Routine_1's entry of Pl_die_t, which has one. */
void Pl_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    G.Status_flg |= STATUS_NO_MENU;
    Pl_die_t[pEm->Routine_1](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
}

/* The death: cries out, falls with animation 2 and the pad shaking, then Pl_dead (Routine_0 7). */
void pl_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02000700;
        pEm->Routine_2 = 1;
        pEm->Spd.w = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_stad(0x04030001, &pEm->M.t);
        pEm->Neck_flg = NECK_OFF;
        rumble_add_motor0(3, 0);
        rumble_add_motor1(8, 0xC8, 0);
        rumble_add_motor1_ramp(0x5A, 0xC8, 0, 8);
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x07000000;
        break;
    }
    if (pEm->anim.b[2] == 0) {
        Foot_set_pl(pEm, 0, 1);
    }
}

/* Routine_0 5: the player moved by the enemy that has it, pEnemy_ptr, with that enemy's pPldamage_Em function and
   its animations. */
void Pl_Em_damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    G.Status_flg |= STATUS_NO_MENU;
    pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
    G.pPldamage_Em[pEm->pEnemy_ptr->Id - 0x10](pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr);
}

/* Routine_0 6: the player killed by the enemy that has it, pEnemy_ptr, with that enemy's pPldie_Em function and its
   animations. */
void Pl_Em_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    G.Status_flg |= STATUS_NO_MENU;
    pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
    G.pPldie_Em[pEm->pEnemy_ptr->Id - 0x10](pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr);
}

/* Routine_0 7, the player lying dead: the shadow takes the blood's colour and spreads for 60 frames. */
void Pl_dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    KAGE_WORK *pKage = pEm->pKage_work;

    switch (pEm->Routine_1) {
    case 0:
        pEm->Routine_1 = 1;
        Kage_work_color_set(pKage, G.blood_color);
        pEm->Timer0 = 0x3C;
        /* fallthrough */
    case 1:
        pKage->Half_x += 8;
        pKage->Half_z += 8;
        if (--pEm->Timer0 == -1) {
            pEm->Routine_1 = 2;
        }
        return;
    }
}

/* The player's Life drops by Down_life (by half again at 40 and under). Mode 1: floored at 0 with EM_ST_SPARED_ONCE,
   returns PL_LIFE_SPARED then. Mode 0: a first hit down to -14 does the same; a deeper or second one sets the death
   flags and returns PL_LIFE_DEAD. Other modes return nothing. */
s32 Pl_life_down(s32 Down_life, u32 Mode) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    if (Down_life < 41) {
        Down_life += Down_life >> 1;
    }
    pPl->Life -= Down_life;
    if (Mode == 1) {
        if (pPl->Life < 0) {
            pPl->Life = 0;
            pPl->Status_flg |= EM_ST_SPARED_ONCE;
            return PL_LIFE_SPARED;
        }
        return 0;
    }
    if (Mode == 0) {
        if (pPl->Life < 0) {
            if (pPl->Life >= -14 && !(pPl->Status_flg & EM_ST_SPARED_ONCE)) {
                pPl->Life = 0;
                pPl->Status_flg |= EM_ST_SPARED_ONCE;
                return PL_LIFE_SPARED;
            }
            pPl->Damage_cnt |= DAMAGE_NO_HIT;
            G.System_flg |= SYS_PL_DEAD;
            return PL_LIFE_DEAD;
        }
        return 0;
    }
}

/* Gives the player life, up to Max_life, and lets one hit be survived again (EM_ST_SPARED_ONCE, see Pl_life_down). */
void Pl_life_up(s32 Up_life) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    pPl->Life += Up_life;
    pPl->Status_flg &= ~EM_ST_SPARED_ONCE;
    if (pPl->Life > pPl->Max_life) {
        pPl->Life = pPl->Max_life;
    }
}

/* A random number around 0: from -0x80 to 0x7F, and twice as wide. */
static inline s32 rnd_centered(void) {
    return Rnd() - 0x80;
}

static inline s32 rnd_centered_x2(void) {
    return Rnd() * 2 - 0x100;
}

/* Sparks just ahead of the camera when part points at it, more of them from the second kind on.
   The first spark's x, y and z take the random number in a step of its own (in one sum: 18 instructions differ). */
void weapon_flash_toward_camera(ENEMY_WORK *pEm, PARTS_W *part) {
    SVECTOR base;
    MATRIX unused; /* never used, as the other below: they hold the stack frame */
    SVECTOR at;
    Vec3i along;
    Vec3i to;
    Vec3i face;
    Vec3i unused2;
    RCUT *line;
    WeaponFlashDir *dir;
    u8 entry;
    s32 kind;
    s32 dx;
    s32 dz;
    s32 r;
    s32 x;
    s32 y;
    s32 z;

    if (G.Enemy_num < 3) {
        entry = gWeaponFlashDirIds[pEm->Type & EM_TYPE_NUMBER_MASK];
        if (entry != 0) {
            line = G.pRoom->pRcut + G.Cut_no;
            to.x = line->View_p[0] - part->Workm.t.x;
            to.y = line->View_p[1] - part->Workm.t.y;
            to.z = line->View_p[2] - part->Workm.t.z;
            kind = entry - 1;
            dir = &gWeaponFlashDirs[kind];
            VectorNormal(&to, &to);
            at.x = dir->face_x;
            at.y = dir->face_y;
            at.z = 0;
            ApplyMatrix(&part->Workm, &at, &face);
            VectorNormal(&face, &face);
            if (to.x * face.x + to.y * face.y + to.z * face.z > 0xFF069C) {
                dx = line->View_r[0] - line->View_p[0];
                dz = line->View_r[2] - line->View_p[2];
                along.x = dx;
                along.y = line->View_r[1] - line->View_p[1];
                along.z = dz;
                VectorNormal(&along, &along);
                r = rnd_centered();
                x = (u16)line->View_p[0] + (along.x >> 3);
                x -= r;
                at.x = x;
                r = rnd_centered();
                y = (u16)line->View_p[1] + (along.y >> 3);
                y -= r;
                at.y = y;
                r = rnd_centered();
                z = (u16)line->View_p[2] + (along.z >> 3);
                z -= r;
                at.z = z;
                Esp_call(0x070002C8, 0, &gIdentityMatrix, &at);
                if (kind != 0) {
                    base.x = line->View_p[0] + (along.x >> 3);
                    base.y = line->View_p[1] + (along.y >> 3);
                    base.z = line->View_p[2] + (along.z >> 3);
                    at.x = base.x - rnd_centered_x2();
                    at.y = base.y - rnd_centered_x2();
                    at.z = base.z - rnd_centered_x2();
                    Esp_call(0x070002C8, 0, &gIdentityMatrix, &at);
                    at.x = base.x - rnd_centered_x2();
                    at.y = base.y - rnd_centered_x2();
                    at.z = base.z - rnd_centered_x2();
                    Esp_call(0x070002C8, 0, &gIdentityMatrix, &at);
                    at.x = base.x - rnd_centered_x2();
                    at.y = base.y - rnd_centered_x2();
                    at.z = base.z - rnd_centered_x2();
                    Esp_call(0x070002C8, 0, &gIdentityMatrix, &at);
                    at.x = base.x - rnd_centered_x2();
                    at.y = base.y - rnd_centered_x2();
                    at.z = base.z - rnd_centered_x2();
                    Esp_call(0x070002C8, 0, &gIdentityMatrix, &at);
                    at.x = base.x - rnd_centered_x2();
                    at.y = base.y - rnd_centered_x2();
                    at.z = base.z - rnd_centered_x2();
                    Esp_call(0x070002C8, 0, &gIdentityMatrix, &at);
                }
            }
        }
    }
}
