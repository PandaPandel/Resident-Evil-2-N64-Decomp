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
#include "em23.h"
#include "em_life.h"

void Em23_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_ent_br(ENEMY_WORK *pEm);
void Em23_ent(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_walk_br(ENEMY_WORK *pEm);
void Em23_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_run(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_turn_br(ENEMY_WORK *pEm);
void Em23_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_Chit_br(ENEMY_WORK *pEm);
void Em23_Chit(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_haziki_br(ENEMY_WORK *pEm);
void Em23_haziki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_taiki_br(ENEMY_WORK *pEm);
void Em23_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_last_br(ENEMY_WORK *pEm);
void Em23_last(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_dm_no(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_explosion(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_dm_escape(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_died(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_dm(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_Pl_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em23_Pl_stumble(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_pl_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_pl_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em23_routine_0[] = {
    Em23_Init,
    Em23_Move,
    Em23_Damage,
    Em23_Die,
    NULL,
    NULL,
    NULL,
    Em23_Dead,
};

ObjFunc Em23_mv_br[] = {
    Em23_ent_br,
    Em23_walk_br,
    Em23_walk_br,
    Em23_turn_br,
    Em23_Chit_br,
    Em23_haziki_br,
    Em23_taiki_br,
    Em23_last_br,
};

ObjMoveFunc Em23_mv[] = {
    Em23_ent,
    Em23_walk,
    Em23_run,
    Em23_turn,
    Em23_Chit,
    Em23_haziki,
    Em23_taiki,
    Em23_last,
};

ObjMoveFunc Em23_damage[] = {
    Em23_dm_no,
    Em23_explosion,
    Em23_dm_escape,
    Em23_died,
    Em23_dm,
};

ObjMoveFunc Em23_pldm_tbl[] = {
    Em23_Pl_die,
    Em23_Pl_stumble,
    Em2a_pl_dm_f,
    Em2a_pl_dm_b,
};

DM_ESP Blood_tbl[] = {
    { { 2300, -300, 400 }, -2500, 7 },
    { { 1900, -500, 400 }, -2500, 7 },
    { { 1200, -600, 800 }, -2500, 7 },
    { { 500, -200, 1200 }, -2500, 7 },
    { { 1600, -600, 100 }, -2500, 7 },
    { { 1800, -400, -300 }, -2500, 7 },
    { { 2600, 0, -300 }, -2500, 7 },
    { { 800, -400, -900 }, -2500, 7 },
    { { 1700, 500, -900 }, -2500, 6 },
    { { 200, 100, 500 }, -2500, 4 },
    { { 600, 300, 0 }, -2500, 10 },
    { { 700, 0, 1300 }, -2500, 6 },
    { { 1000, 700, 800 }, -2500, 6 },
    { { 2000, 900, -100 }, -2500, 6 },
    { { 2000, 200, 0 }, -2500, 6 },
    { { 3800, 500, 0 }, -2500, 6 },
    { { 3200, 300, 500 }, -2500, 6 },
    { { 3300, 300, 200 }, -2500, 6 },
    { { 3100, 300, -300 }, -2500, 6 },
    { { 900, 500, -1000 }, -2500, 5 },
    { { 600, 1200, 800 }, -2500, 3 },
    { { -400, 800, 200 }, -2500, 8 },
    { { 700, -400, 1200 }, -2500, 5 },
    { { 1300, 0, 1300 }, -2500, 6 },
};

DM_ESP2 Spark_tbl_em23[] = {
    { { 3100, -800, 0 }, 0, 0, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 2500, -100, -200 }, 0, 7, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 2000, -100, -1400 }, 0, 0, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 900, 600, 800 }, 0, 5, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -300, 600, 200 }, 0, 8, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 400, 0, 0 }, 0, 3, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 1000, -1000, 1000 }, 0, 0, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 1700, -900, 600 }, 0, 0, 0 },
};

/* The object's frame: its routine, the hit box on its head against the other objects, the gas cylinder,
   the jaw and neck, and its timers. */
void Em123(ENEMY_WORK *pEm) {
    Vec3i Vec;
    SVECTOR Dir_bak;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    ENEMY_WORK **ppEm;

    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    pEm->Neck_no = 5;
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    }
    Em23_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Mot_play_init(pEm, pEm->Free.em23.Rno_bak);
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    pEm->Free.em23.Rno_bak = *(s32 *)&pEm->Routine_0;
    Vec.x = pParts[7].Workm.t.x;
    Vec.y = pParts[7].Workm.t.y;
    Vec.z = pParts[7].Workm.t.z;
    pEm->pSuper = &pParts[7].Workm;
    pEm->Be_flg |= EM_BE_TURN_BY_SUPER;
    Dir_bak.x = pEm->Cdir.x;
    Dir_bak.y = pEm->Cdir.y;
    Dir_bak.z = pEm->Cdir.z;
    pEm->Cdir.x = 0;
    pEm->Cdir.y = 0;
    pEm->Cdir.z = 0;
    Oba_set_ofs(pEm, &Vec);
    pEm->Cdir.x = Dir_bak.x;
    pEm->Cdir.y = Dir_bak.y;
    pEm->Cdir.z = Dir_bak.z;
    pEm->Be_flg &= ~EM_BE_TURN_BY_SUPER;
    pEm->pSuper = &gIdentityMatrix;
    pEm->At_em_no = 0xFF;
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
        if (pEm != *ppEm && ((*ppEm)->Be_flg & EM_BE_ACTIVE)) {
            Oba_ck_hit(*ppEm, pEm);
        }
    }
    Gas_get(pEm);
    Em23_mouse_move(pEm);
    if (pEm->Free.em23.Attribute & EM23_ATTR_HEAD_TURNS) {
        if (pEm->Neck_flg & NECK_TO_POINT) {
            Rot_neck(pEm, pEm->Cdir.y);
        } else {
            Rot_neck_em(pEm, pEm->Cdir.y);
        }
    }
    pParts[6].Cdir.z += pEm->Free.em23.Neck_ctr;
    RotMatrix(&pParts[6].Cdir, &pParts[6].M);
    pParts[6].Cdir.z -= pEm->Free.em23.Neck_ctr;
    pParts[7].Cdir.z += pEm->Free.em23.Mouse_ctr;
    RotMatrix(&pParts[7].Cdir, &pParts[7].M);
    pParts[7].Cdir.z -= pEm->Free.em23.Mouse_ctr;
    if (!(pEm->Free.em23.Attribute & EM23_ATTR_NO_STUMBLE)) {
        Player_stumble_ck(pEm);
    }
    if ((*pEm->pNow_seq & (SEQ_SE | SEQ_SE_NO_MASK)) == (SEQ_SE | SEQ_SE_NO(2))) {
        pEm->Free.em23.Earthquake_ctr = 1;
    }
    Earthquake_move(pEm);
    if ((*pEm->pNow_seq & (SEQ_SE | SEQ_SE_NO_MASK)) == (SEQ_SE | SEQ_SE_NO(4))) {
        pEm->Free.em23.timers.b[0] = 55;
    }
    Em_seq_sound(pEm);
    if (pEm->Free.em23.timers.b[0] != 0) {
        pEm->Free.em23.timers.b[0]--;
    }
    if (pEm->Free.em23.Stumble_cnt != 0) {
        pEm->Free.em23.Stumble_cnt--;
    }
    if (pEm->Free.em23.Dm_eff_func != NULL) {
        pEm->Free.em23.Dm_eff_func(pEm);
    }
    if (pEm->Free.em23.timers.b[1] != 0) {
        pEm->Free.em23.timers.b[1]--;
    }
    if (pEm->Free.em23.Dm_timer != 0) {
        pEm->Free.em23.Dm_timer--;
    }
    if (pEm->Free.em23.walk_timer != 0) {
        pEm->Free.em23.walk_timer--;
    }
    pEm->Neck_no = 6;
}

void Em23_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    PARTS_W *part5;

    G.pPldamage_Em[19] = Em223_Pldm;
    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Down_cnt = pEm->Sce_flg = pEm->Damage_flg = 0;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = Em23_life + 25000;
    } else {
        pEm->Life = Em23_life_easy + 25000;
    }
    pEm->Neck_no = 5;
    pEm->pEnemy_neck = (ENEMY_WORK *)&G.Player;
    pEm->Neck_flg = 0;
    part5 = &pEm->pSin_parts_ptr[5];
    part5->Free.neck.Add_dir_y = 20;
    part5->Free.neck.Add_dir_z = 20;
    part5->Free.neck.L_rot_y = 0x230;
    part5->Free.neck.N_rot_y = 0;
    part5->Free.neck.N_rot_z = 0;
    part5->Free.neck.L_rot_z = 0x138;
    for (i = 0; i < 22; i++) {
        pParts[i].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
    }
    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pEm->anim.w = 0x01000000;
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->nOba = 3;
    pEm->Atd[1].Ofs_x = 0x1C2;
    pEm->Atd[1].At_d = pEm->Atd[1].D = pEm->Atd[1].At_w = pEm->Atd[1].W = 0x5AA;
    pEm->Free.em23.Attribute = 0;
    pEm->Free.em23.Turn_cnt = 0;
    pEm->Free.em23.Def_z = 0;
    pEm->Free.em23.Def_x = 0;
    pEm->Free.em23.Rno_bak = 0;
    pEm->Free.em23.Mouse_rtn = 0;
    pEm->Free.em23.Turn_flg = 0;
    pEm->Free.em23.Gget_rtn = 0;
    pEm->Free.em23.Earthquake_ctr = 0;
    pEm->Free.em23.Mouse_ctr = 0;
    pEm->Free.em23.Neck_ctr = 0;
    pEm->Free.em23.Stumble_cnt = 0;
    pEm->Free.em23.Head_rtn = 0;
    pEm->Free.em23.Dm_timer = 0;
    pEm->Free.em23.Dm_flg = 0;
    pEm->Free.em23.Dm_rtn_type = 0;
    pEm->Free.em23.Dm_eff_rtn = 0;
    pEm->Free.em23.Dm_eff_func = NULL;
    pEm->Free.em23.timers.b[1] = 0;
    pEm->Free.em23.walk_timer = 0;
    pEm->Sce_free0 = 0;
    pEm->Atd[1].Ofs_z = pEm->Atd[1].Ofs_y = 0;
    pEm->Atd[1].At_h = 2000;
    pEm->Atd[3].Ofs_x = -0x898;
    pEm->Be_flg |= EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS | EM_BE_THROUGH_OBJECTS;
    pEm->Atd[3].Ofs_z = pEm->Atd[3].Ofs_y = 0;
    pEm->Atd[3].At_d = pEm->Atd[3].D = pEm->Atd[3].At_w = pEm->Atd[3].W = 0xAF0;
    pEm->Atd[3].At_h = 2000;
    pEm->Atd[2].Ofs_x = 0x76C;
    pEm->Atd[2].At_d = pEm->Atd[2].D = pEm->Atd[2].At_w = pEm->Atd[2].W = 0x3B6;
    pEm->Atd[2].Ofs_z = pEm->Atd[2].Ofs_y = 0;
    pEm->Atd[2].At_h = 2000;
    pEm->Atd[0].Ofs_x = 0xBB8;
    pEm->Atd[0].At_d = pEm->Atd[0].D = pEm->Atd[0].At_w = pEm->Atd[0].W = 0x258;
    pEm->Atd[0].Ofs_z = pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].At_h = 2000;
    pEm->Eff_at_r = 0x44C;
    pEm->Be_flg |= EM_BE_HITTABLE_ALL;
    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->M.t);
}

void Em23_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em23_mv_br[pEm->Routine_1](pEm);
    Mot_play_init(pEm, pEm->Free.em23.Rno_bak);
    pEm->Free.em23.Rno_bak = *(s32 *)&pEm->Routine_0;
    Em23_mv[pEm->Routine_1](pEm, Kan, Seq);
}

/* No checks: Em23_ent ends the routine itself. */
void Em23_ent_br(ENEMY_WORK *pEm) {

}

/* Routine 0: waits for Sce_free0, then comes in as a scene (animations 6 and 3, cuts 0 and 1), turns a quarter
   round and walks (routine 1), for 110 frames at least. */
void Em23_ent(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        if (pEm->Sce_free0 != 0) {
            pEm->Routine_2 = 1;
        }
        break;
    case 1:
        G.Status_flg |= STATUS_SCENE | STATUS_CUT_LOCKED;
        pEm->Free.em23.Attribute |= EM23_ATTR_NO_STUMBLE;
        if (pEm->anim.b[1] == 70) {
            Cut_change(0);
        }
        if (Mot_play_sp(pEm, 6, 0, 0)) {
            Cut_change(1);
            pEm->M.t.z = -21212;
            pEm->Routine_2++;
        }
        break;
    case 2:
        if (Mot_play_sp(pEm, 3, 0, 0)) {
            G.Status_flg &= ~STATUS_SCENE;
            G.Status_flg &= ~STATUS_CUT_LOCKED;
            pEm->Free.em23.walk_timer = 110;
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em23.Attribute &= ~EM23_ATTR_NO_STUMBLE;
            pEm->Cdir.y += 0x400;
            pEm->Free.em23.Attribute |= EM23_ATTR_HEAD_TURNS;
        }
        break;
    }
}

/* Walking or running: bites (Em23_Bite), and turns (routine 3) at the passage's two corners, counted by Turn_cnt.
   After the first it looks at the gas cylinder and takes it when near (Gget_rtn). Otherwise it runs (2) over 100
   from the player, walks (1) under 90 or while walk_timer lasts. */
void Em23_walk_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pOm = &G.Ob_model[1];

    Em23_Bite(pEm);
    if (pEm->Free.em23.Turn_cnt == 0 && pEm->M.t.x < -0x45D5) {
        pEm->Free.em23.Turn_cnt = 1;
        *(s32 *)&pEm->Routine_0 = 0x01030000;
        pEm->Free.em23.Def_z = 0;
        pEm->Free.em23.Def_x = -0x45D5 - pEm->M.t.x;
        return;
    }
    if (pEm->Free.em23.Turn_cnt == 1) {
        if (pEm->M.t.z >= -0x1C9A) {
            pEm->Free.em23.Turn_cnt = 2;
            pEm->Free.em23.Def_x = 0;
            *(s32 *)&pEm->Routine_0 = 0x01030000;
            pEm->Free.em23.Def_z = pEm->M.t.z + 0x1C9B;
            return;
        }
        if (pEm->Free.em23.Stumble_cnt != 0) {
            return;
        }
        if (Flg_ck(G.Room_flg, EM23_ROOM_FLG_CYLINDER_RELEASED) && pEm->Free.em23.Gget_rtn < 2) {
            pEm->Neck_flg |= NECK_TO_POINT;
            pEm->Neck_point_x = pEm->M.t.x;
            pEm->Neck_point_y = pEm->M.t.y - 800;
            pEm->Neck_point_z = pOm->M.t.z;
        }
        if (G.Ob_model[1].M.t.z - pEm->M.t.z - 9000 < -120 && pEm->Free.em23.Gget_rtn == 0) {
            pEm->Neck_flg &= ~NECK_TO_POINT;
        }
        if (Flg_ck(G.Room_flg, EM23_ROOM_FLG_CYLINDER_DOWN)) {
            if (G.Ob_model[1].M.t.z - pEm->M.t.z > 8600 && G.Ob_model[1].M.t.z - pEm->M.t.z < 9000
                && pEm->Free.em23.Gget_rtn == 0) {
                pEm->Free.em23.Gget_rtn = 1;
                if (pEm->Routine_1 == 2) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                }
            }
            return;
        }
    }
    if (pEm->Free.em23.Gget_rtn == 0 || pEm->Free.em23.Gget_rtn == 7) {
        if (pEm->Routine_1 == 1) {
            if (pEm->Free.em23.Stumble_cnt != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01020000;
            }
            if (pEm->Free.em23.walk_timer == 0) {
                if (pEm->Free.em23.Attribute & EM23_ATTR_WEAK) {
                    if (pEm->L_pl > 100) {
                        *(s32 *)&pEm->Routine_0 = 0x01020000;
                    }
                } else if (pEm->L_pl > 100) {
                    *(s32 *)&pEm->Routine_0 = 0x01020000;
                }
            }
        } else if (pEm->Free.em23.Stumble_cnt == 0) {
            if (pEm->Free.em23.Gget_rtn != 0 && pEm->Free.em23.Gget_rtn != 7) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
            }
            if (pEm->L_pl < 90) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
            }
            if (pEm->Free.em23.walk_timer != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
            }
        }
    }
}

void Em23_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Mot_play_sp(pEm, 0, 32, 0);
    }
}

/* Bites, and walks (routine 1) near the gas cylinder, within 90 of the player or while walk_timer lasts. Nothing
   calls it: Em23_mv_br has Em23_walk_br in its place. */
void Em23_run_br(ENEMY_WORK *pEm) {
    Em23_Bite(pEm);
    if (pEm->Free.em23.Turn_cnt == 1 && G.Ob_model[1].M.t.z - pEm->M.t.z < 9500) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
    if (pEm->L_pl < 90) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
    if (pEm->Free.em23.walk_timer != 0) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
}

void Em23_run(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0 && Mot_play_sp(pEm, 1, 4, 0)) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
    }
}

/* No checks: Em23_turn ends the routine itself. */
void Em23_turn_br(ENEMY_WORK *pEm) {

}

void Em23_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 Tmp;

    Em23_Bite(pEm);
    switch (pEm->Routine_2) {
    case 0:
        Snd_se_enem(4, pEm);
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (pEm->Free.em23.Stumble_cnt != 0) {
            Tmp = Mot_play_sp(pEm, 2, 16, 0) + Mot_play_sp(pEm, 2, 16, 0);
        } else {
            Tmp = Mot_play_sp(pEm, 2, 16, 0);
        }
        pEm->Free.em23.Turn_flg = 1;
        pEm->Routine_2 += (Tmp != 0);
        break;
    case 2:
        if (pEm->Free.em23.Stumble_cnt != 0) {
            Tmp = Mot_play_sp(pEm, 3, 0, 0) + Mot_play_sp(pEm, 3, 0, 0);
        } else {
            Tmp = Mot_play_sp(pEm, 3, 0, 0);
        }
        if (pEm->Free.em23.Turn_cnt == 2 && pEm->anim.b[0] == 3 && pEm->anim.b[1] >= 0x72) {
            pEm->Free.em23.Attribute |= EM23_ATTR_LAST_CHARGE;
        }
        if (Tmp != 0) {
            pEm->Free.em23.Turn_flg = 0;
            pEm->Cdir.y += 0x400;
            if (pEm->Free.em23.Turn_cnt == 2) {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
                pEm->Free.em23.Dm_timer = 0xFF;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
            }
        }
        break;
    }
    if (pEm->Free.em23.Def_x > 0) {
        pEm->M.t.x += 6;
        pEm->Free.em23.Def_x -= 6;
    }
    if (pEm->Free.em23.Def_z > 0) {
        pEm->M.t.z -= 6;
        pEm->Free.em23.Def_z -= 6;
    }
}

/* No checks: Em23_Chit does not end. */
void Em23_Chit_br(ENEMY_WORK *pEm) {

}

/* Routine 4: eats the player, as a scene under cut 7 (14 in the second scenario with ZAPPING_FLG_40A_COLLAPSED): puts
   both in place, starts the player's Em23_Pl_die and plays animations 4, 5 and 11, the player moved with it. */
void Em23_Chit(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        G.Status_flg |= STATUS_CUT_LOCKED;
        if ((G.Status_flg & STATUS_SCENARIO_B) && Flg_ck(G.Zapping_flg, ZAPPING_FLG_40A_COLLAPSED)) {
            Cut_change(14);
        } else {
            Cut_change(7);
        }
        Main.bg_changed = 1;
        G.Ob_model[1].Be_flg = 0;
        pEm->Free.em23.Attribute |= EM23_ATTR_NO_STUMBLE;
        *(s16 *)&G.Player.Routine_2 = 0;
        G.Player.Routine_0 = 5;
        G.Player.Routine_1 = 0;
        G.Player.Life = -1;
        pEm->M.t.x = -0x5A26;
        pEm->Free.em23.Neck_ctr = 0;
        pEm->Free.em23.Mouse_ctr = 0;
        pEm->Free.em23.Mouse_rtn = 0;
        pEm->Free.em23.Attribute &= ~EM23_ATTR_HEAD_TURNS;
        G.Player.pEnemy_ptr = pEm;
        G.Player.M.t.x = pEm->M.t.x + 0x2993;
        G.Player.M.t.z = -0x393;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_PASS_EACH_OTHER;
        G.Player.Be_flg |= EM_BE_THROUGH_WALLS | EM_BE_PASS_EACH_OTHER;
        G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        Mot_play_sp(pEm, 4, 0, 0);
        if (pEm->anim.b[1] == 13) {
            G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
            Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
            pEm->Routine_2++;
            G.Player.Timer0 = 1;
            G.Player.Cdir.y = pEm->Cdir.y;
        }
        break;
    case 2:
        Null_pos_set(pEm, Kan, Seq, 0);
        if (Mot_play_sp(pEm, 5, 0, 0)) {
            G.Player.Be_flg |= EM_BE_HIDDEN;
            pEm->Routine_2++;
        }
        break;
    case 3:
        Null_pos_set(pEm, Kan, Seq, 0);
        Mot_play(pEm, 11, 0, 0);
        break;
    }
}

/* Empty; nothing starts routine 5. */
void Em23_haziki_br(ENEMY_WORK *pEm) {

}

/* Empty; nothing starts routine 5. */
void Em23_haziki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Empty: in routine 6 it stays as it is. */
void Em23_taiki_br(ENEMY_WORK *pEm) {

}

/* Empty: in routine 6 it stays as it is. */
void Em23_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* No checks: Em23_last ends the routine itself. */
void Em23_last_br(ENEMY_WORK *pEm) {

}

/* Routine 7, after the second corner: comes at the player, biting, and can be brought down by a hit
   (EM23_ATTR_LAST_CHARGE, Em23_damage_ck). At frame 0x43 it eats the player (routine 4), or stays (6) if that is
   dead. */
void Em23_last(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        Em23_Bite(pEm);
        pEm->Free.em23.Dm_timer = 0xFF;
        Mot_play_sp(pEm, 0, 32, 0);
        pEm->Free.em23.Attribute |= EM23_ATTR_LAST_CHARGE;
        if (pEm->anim.b[1] >= 0x43) {
            pEm->Routine_2++;
        }
        break;
    case 1:
        pEm->Free.em23.Attribute = (pEm->Free.em23.Attribute | EM23_ATTR_NO_STUMBLE) & ~EM23_ATTR_LAST_CHARGE;
        if (G.Player.Life < 0) {
            *(s32 *)&pEm->Routine_0 = 0x01060000;
        } else {
            pEm->Free.em23.Attribute |= EM23_ATTR_HEAD_TURNS;
            *(s32 *)&pEm->Routine_0 = 0x01040000;
        }
        break;
    }
}

/* Starts a bite (Mouse_rtn 1) when the player touches an object and can be hurt, if the jaws are free: no bite
   under way and the gas cylinder not being taken. */
void Em23_Bite(ENEMY_WORK *pEm) {
    if (G.Player.At_em_flg != 0 && !(G.Status_flg & STATUS_SCENE)
        && G.Player.Damage_cnt == 0 && pEm->Free.em23.Mouse_rtn == 0 && !(pEm->Neck_flg & NECK_TO_POINT)
        && (pEm->Free.em23.Gget_rtn == 0 || pEm->Free.em23.Gget_rtn == 7)) {
        pEm->Free.em23.Mouse_rtn = 1;
    }
}

/* The bite, by Mouse_rtn: the jaws (parts 6 and 7) open in eight frames and close in six, hurting a player who
   touches them (Pl_bite_dm) as they close. */
void Em23_mouse_move(ENEMY_WORK *pEm) {
    SVECTOR Svec; // never used

    switch (pEm->Free.em23.Mouse_rtn) {
    case 0:
        break;
    case 1:
        pEm->Timer0 = 0;
        pEm->Free.em23.Mouse_rtn++;
        /* fallthrough */
    case 2:
        pEm->Free.em23.Neck_ctr += Em23_get_spd(4, ++pEm->Timer0, 20);
        pEm->Free.em23.Mouse_ctr += Em23_get_spd(4, pEm->Timer0, -100);
        if (pEm->Timer0 == 4) {
            pEm->Timer0 = 0;
            pEm->Free.em23.Mouse_rtn++;
        }
        break;
    case 3:
        pEm->Free.em23.Neck_ctr += Em23_get_spd_r(4, ++pEm->Timer0, 20);
        pEm->Free.em23.Mouse_ctr += Em23_get_spd_r(4, pEm->Timer0, -100);
        if (pEm->Timer0 == 4) {
            pEm->Timer0 = 0;
            pEm->Free.em23.Mouse_rtn++;
        }
        break;
    case 4:
        pEm->Free.em23.Neck_ctr += Em23_get_spd(3, ++pEm->Timer0, -20);
        pEm->Free.em23.Mouse_ctr += Em23_get_spd(3, pEm->Timer0, 100);
        if (pEm->Timer0 == 3) {
            pEm->Timer0 = 0;
            pEm->Free.em23.Mouse_rtn++;
        }
        Pl_bite_dm(pEm);
        break;
    case 5:
        pEm->Free.em23.Neck_ctr += Em23_get_spd_r(3, ++pEm->Timer0, -20);
        pEm->Free.em23.Mouse_ctr += Em23_get_spd_r(3, pEm->Timer0, 100);
        if (pEm->Timer0 == 3) {
            pEm->Timer0 = 0;
            pEm->Free.em23.Mouse_rtn = 0;
        }
        Pl_bite_dm(pEm);
        break;
    }
}

/* Bites the player: starts its hold routine by the side bitten, turns it to fit the passage and takes its
   health. Declared s32 though it returns nothing (void: 2 instructions differ). */
s32 Pl_bite_dm(ENEMY_WORK *pEm) {
    if (G.Player.At_em_flg != 0 && G.Player.Damage_cnt == 0) {
        G.Player.pEnemy_ptr = pEm;
        *(s32 *)&G.Player.Routine_0 = 0x05020000;
        if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
            G.Player.Routine_1++;
        }
        if (pEm->M.t.z > -9000) {
            if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
                Goto01((ENEMY_WORK *)&G.Player, 0, 0x600);
            } else {
                Goto01((ENEMY_WORK *)&G.Player, 0x800, 0x600);
            }
        } else if (pEm->M.t.x > -15600) {
            if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
                Goto01((ENEMY_WORK *)&G.Player, 0x800, 0x600);
            } else {
                Goto01((ENEMY_WORK *)&G.Player, 0, 0x600);
            }
        } else if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
            Goto01((ENEMY_WORK *)&G.Player, 0xC00, 0x600);
        } else {
            Goto01((ENEMY_WORK *)&G.Player, 0x400, 0x600);
        }
        Em23_add_dm((pEm->Free.em23.Attribute & EM23_ATTR_WEAK) ? 30 : 60);
        pEm->Free.em23.walk_timer = 70;
        pEm->Free.em23.Dm_eff_rtn = 0;
        Bite_blood(pEm);
    }
}

/* Kills the player within 5200 of part 0, if it can be hurt: it is knocked down in Em23_Pl_stumble. */
void Player_stumble_ck(ENEMY_WORK *pEm) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    s32 x;
    s32 z;

    if (G.Player.Damage_cnt == 0) {
        x = G.Player.M.t.x - pParts->Workm.t.x;
        z = G.Player.M.t.z - pParts->Workm.t.z;
        if (SquareRoot0(x * x + z * z) < 5200) {
            pEm->Free.em23.Stumble_cnt = 8;
            pEm->Free.em23.Attribute |= EM23_ATTR_NO_STUMBLE;
            G.Player.pEnemy_ptr = pEm;
            *(s32 *)&G.Player.Routine_0 = 0x05010000;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_PASS_EACH_OTHER;
            G.Player.Life = -1;
            G.Player.Be_flg |= EM_BE_THROUGH_WALLS | EM_BE_PASS_EACH_OTHER;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        }
    }
}

/* Takes the gas cylinder (Ob_model[1]) into its jaws, by Gget_rtn.
   Declared s32 though it returns nothing (void: 2 instructions differ). */
s32 Gas_get(ENEMY_WORK *pEm) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    ENEMY_WORK *pOm = &G.Ob_model[1];
    MATRIX Loc_m;
    VECTOR Vec; // never used
    SVECTOR Svec1 = { 0 };
    SVECTOR Svec2; // never used

    switch (pEm->Free.em23.Gget_rtn) {
        case 0:
            break;
        case 1:
            pEm->Timer1 = 0;
            Flg_on(G.Room_flg, EM23_ROOM_FLG_CYLINDER_TAKEN);
            pEm->Free.em23.Gget_rtn++;
        case 2:
            pEm->Free.em23.Neck_ctr += Em23_get_spd(13, pEm->Timer1, 240);
            pEm->Free.em23.Mouse_ctr += Em23_get_spd(13, pEm->Timer1, -320);
            pEm->Timer1++;
            if (pOm->M.t.z - pEm->M.t.z < 8100) {
                pOm->M.t.z = pEm->M.t.z + 8100;
            }
            if (pEm->Timer1 == 13) {
                pEm->Timer1 = 0;
                pOm->pSuper = &pParts[6].Workm;
                pEm->Neck_flg &= ~NECK_TO_POINT;
                MulLMatrix(&pParts[6].Workm, &pOm->Workm, &Loc_m);
                pOm->M.t.x = Loc_m.t.x;
                pOm->M.t.y = Loc_m.t.y;
                pOm->M.t.z = Loc_m.t.z;
                pOm->Workm = Loc_m;
                Rot_add_matrix(&pOm->M.t, &pOm->Cdir, &pOm->Workm, (SVECTOR *)&Svec1);
                pEm->Free.em23.Gget_rtn++;
            }
            break;
        case 3:
            pEm->Free.em23.Neck_ctr += Em23_get_spd(6, pEm->Timer1, -140);
            pEm->Free.em23.Mouse_ctr += Em23_get_spd(6, pEm->Timer1, -60);
            pEm->Timer1++;
            if (pOm->M.t.x != 0x6D6) {
                Approach_one(&pOm->M.t.x, 0x6D6, 70);
            }
            if (pEm->Timer1 == 6) {
                pEm->Timer1 = 0;
                pEm->Free.em23.Gget_rtn++;
            }
            break;
        case 4:
            pEm->Free.em23.Neck_ctr += Em23_get_spd_r(6, pEm->Timer1, -140);
            pEm->Free.em23.Mouse_ctr += Em23_get_spd_r(6, pEm->Timer1, -60);
            pEm->Timer1++;
            if (pOm->M.t.x != 0x6D6) {
                Approach_one(&pOm->M.t.x, 0x6D6, 145);
            }
            if (pOm->M.t.y != -210) {
                Approach_one(&pOm->M.t.y, -210, 25);
            }
            if (pEm->Timer1 == 6) {
                pEm->Timer1 = 0;
                pEm->Free.em23.Gget_rtn++;
            }
            break;
        case 5:
            pEm->Free.em23.Neck_ctr += Em23_get_spd(7, pEm->Timer1, 75);
            pEm->Free.em23.Mouse_ctr += Em23_get_spd(7, pEm->Timer1, 100);
            pEm->Timer1++;
            if (pOm->M.t.x != 0x6D6) {
                Approach_one(&pOm->M.t.x, 0x6D6, 100);
            }
            if (pOm->M.t.y != -210) {
                Approach_one(&pOm->M.t.y, -210, 55);
            }
            if (pEm->Timer1 == 7) {
                pEm->Timer1 = 0;
                pEm->Free.em23.Gget_rtn++;
            }
            break;
        case 6:
            pEm->Free.em23.Neck_ctr += Em23_get_spd_r(7, pEm->Timer1, 75);
            pEm->Free.em23.Mouse_ctr += Em23_get_spd_r(7, pEm->Timer1, 100);
            pEm->Timer1++;
            if (pEm->Timer1 == 7) {
                pEm->Timer1 = 0;
                pEm->Free.em23.Gget_rtn++;
            }
            break;
        case 7:
            if (pOm->M.t.x != 0x6D6) {
                Approach_one(&pOm->M.t.x, 0x6D6, 100);
            }
            if (pOm->M.t.y != -210) {
                Approach_one(&pOm->M.t.y, -210, 30);
            }
            break;
    }
}

/* The step of frame Ntime in a move by Dir over Rtime frames that starts slowly and ends fast. */
s32 Em23_get_spd(s32 Rtime, s32 Ntime, s32 Dir) {
    if (Ntime == 0) {
        return 0;
    }
    return Dir * Ntime * Ntime / (Rtime * Rtime) - Dir * (Ntime - 1) * (Ntime - 1) / (Rtime * Rtime);
}

/* The step of frame Ntime in a move by Dir over Rtime frames that starts fast and ends slowly. */
s32 Em23_get_spd_r(s32 Rtime, s32 Ntime, s32 Dir) {
    if (Ntime == 0) {
        return Dir;
    }
    Ntime = Rtime - Ntime + 1;
    return Dir * Ntime * Ntime / (Rtime * Rtime)
         - Dir * (Ntime - 1) * (Ntime - 1) / (Rtime * Rtime);
}

/* The shock of its step, by Earthquake_ctr: a rumble, STATUS_QUAKE_BIG for five frames, a second rumble and
   STATUS_QUAKE_SMALL for ten frames. */
void Earthquake_move(ENEMY_WORK *pEm) {
    switch (pEm->Free.em23.Earthquake_ctr) {
    case 0:
        break;
    case 1:
        rumble_add_motor1_ramp(10, 120, 50, 0);
        pEm->Timer2 = 2;
        pEm->Free.em23.Earthquake_ctr++;
        /* fallthrough */
    case 2:
        if (--pEm->Timer2 == 0) {
            pEm->Free.em23.Earthquake_ctr++;
        }
        break;
    case 3:
        pEm->Timer2 = 5;
        G.Status_flg |= STATUS_QUAKE_BIG;
        pEm->Free.em23.Earthquake_ctr++;
        /* fallthrough */
    case 4:
        if (--pEm->Timer2 == 0) {
            pEm->Timer2 = 10;
            rumble_add_motor1_ramp(8, 85, 40, 0);
            G.Status_flg = (G.Status_flg & ~STATUS_QUAKE_BIG) | STATUS_QUAKE_SMALL;
            pEm->Free.em23.Earthquake_ctr++;
        }
        break;
    case 5:
        if (--pEm->Timer2 == 0) {
            G.Status_flg &= ~STATUS_QUAKE_SMALL;
            pEm->Free.em23.Earthquake_ctr = 0;
        }
        break;
    }
}

/* Picks the reaction (Damage_no). The gas cylinder in its jaws explodes (1), but for damage 1. In the last charge
   with Life under 25000 it dies (3) or, in the second scenario (STATUS_SCENARIO_B), flees (2). Else one hit in
   four makes it flinch (4), the others nothing (0). */
void Em23_damage_ck(ENEMY_WORK *pEm) {
    if (pEm->Life < 25000) {
        pEm->Free.em23.Attribute |= EM23_ATTR_WEAK;
    }
    if (G.Player.Life < 0) {
        pEm->Damage_no = 0;
    } else if (pEm->Free.em23.Gget_rtn == 7) {
        if (pEm->Free.em23.Dm_rtn_type == 1) {
            pEm->Damage_no = 0;
        } else {
            pEm->Damage_no = 1;
        }
    } else if ((pEm->Free.em23.Attribute & EM23_ATTR_LAST_CHARGE) && G.Cut_no == 8 && pEm->Life < 25000) {
        if (G.Status_flg & STATUS_SCENARIO_B) {
            pEm->Free.em23.Mouse_ctr = 0;
            pEm->Free.em23.Neck_ctr = 0;
            pEm->Free.em23.Mouse_rtn = 0;
            pEm->Damage_no = 3;
        } else {
            pEm->Free.em23.Mouse_rtn = 0;
            pEm->Damage_no = 2;
        }
    } else if (pEm->Free.em23.Turn_flg == 0 && pEm->Free.em23.Dm_timer == 0 && !(Rnd() & 3)) {
        pEm->Damage_no = 4;
        pEm->Free.em23.Dm_timer = (Rnd() & 0x3F) + 120;
    } else {
        pEm->Damage_no = 0;
    }
}

void Em23_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        pEm->Free.em23.Dm_rtn_type = pEm->Routine_1;
        pEm->Routine_1 = 0xFF;
        Em23_damage_ck(pEm);
        if (pEm->anim.b[1] >= 2) {
            pEm->anim.b[1] -= 2;
        }
    }
    Em23_damage[pEm->Damage_no](pEm, Kan, Seq);
}

/* A hit that does not stop it: blood, sound 5, and the routine it was in (Tmp_routine) goes on in the same frame. */
void Em23_dm_no(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em23.timers.h == 0) {
        Snd_se_enem(5, pEm);
    }
    Dm_eff_em23(pEm);
    *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
    if (pEm->Routine_0 == 1) {
        Em23_mv_br[pEm->Routine_1](pEm);
        Em23_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Damage: the gas cylinder explodes in its mouth and the head flies off */
void Em23_explosion(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    static s32 Dir;
    static s16 Spd_add;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    ENEMY_WORK *pOm = &G.Ob_model[1];
    SVECTOR Svec = { 0 };

    switch (pEm->Routine_2) {
        case 0:
            Snd_se_enem(4, pEm);
            Em_dead_flg_on(pEm);
            G.Status_flg |= STATUS_CUT_LOCKED;
            if ((G.Cut_no == 6 || G.Cut_no == 13) &&
                pEm->M.t.z < -0x33F4) {
                pEm->Free.em23.Attribute |= EM23_ATTR_CUT_BACK;
                G.Player.Be_flg |= EM_BE_NO_SHADOW | EM_BE_HIDDEN;
                Cut_change(5);
                Main.bg_changed = 1;
            } else {
                pEm->Free.em23.Attribute &= ~EM23_ATTR_CUT_BACK;
            }
            G.Status_flg |= STATUS_QUAKE_BIG;
            pEm->Free.em23.Gget_rtn = 13;
            pEm->Free.em23.Attribute |= EM23_ATTR_NO_STUMBLE;
            pEm->Free.em23.Earthquake_ctr = 1;
            pEm->Free.em23.Neck_ctr = 0;
            pEm->Free.em23.Mouse_ctr = 0;
            pEm->Free.em23.Mouse_rtn = 0;
            pEm->Size = 0xE5E;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_SCALED;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pOm->pSuper = &gIdentityMatrix;
            pOm->M.t.x = pOm->Workm.t.x;
            pOm->M.t.y = pOm->Workm.t.y;
            pOm->M.t.z = pOm->Workm.t.z;
            Rot_add_matrix(&pOm->M.t, &pOm->Cdir, &pOm->Workm, (SVECTOR *)&Svec);
            rumble_add_motor0(8, 3);
            rumble_add_motor1_ramp(50, 255, 0, 0);
            Om_explosion_set(pOm);
            Em_explosion_set_em23(pEm, &pParts[7]);
            Main.vsync_wait = 4;
            Explosion_blood(pEm);
            Gas_explosion(pEm, 0);
            Snd_se_stad(0x020F0001, &pEm->M.t);
            pEm->Timer3 = 9;
            pEm->Free.em23.Head_rtn = 1;
            Dir = pEm->Cdir.y + 160;
            if (pEm->Cdir.y == 0xC00) {
                if (pEm->M.t.z > -3000) {
                    pEm->M.t.z = -3000;
                }
                if (pEm->anim.b[0] == 2) {
                    pEm->Cdir.y += (pEm->anim.b[1] << 9) / 150;
                }
                if (pEm->anim.b[0] == 3) {
                    pEm->Cdir.y += (pEm->anim.b[1] << 9) / 150 + 0x200;
                }
            }
            if (pEm->M.t.x >= -0x5AFE) {
                pEm->M.t.z -= 1000;
            }
            pEm->Spd.v.x = -500;
            pEm->Routine_2++;
            Spd_add = 40;
        case 1:
            if (Mot_play_sp(pEm, 9, 0, 0)) {
                if (pEm->Free.em23.Attribute & EM23_ATTR_CUT_BACK) {
                    pEm->Free.em23.Attribute &= ~EM23_ATTR_CUT_BACK;
                    if ((G.Status_flg & STATUS_SCENARIO_B) && Flg_ck(G.Zapping_flg, ZAPPING_FLG_40A_COLLAPSED)) {
                        Cut_change(13);
                    } else {
                        Cut_change(6);
                    }
                    Main.bg_changed = 1;
                    G.Player.Be_flg &= ~(EM_BE_NO_SHADOW | EM_BE_HIDDEN);
                }
                pEm->Routine_2++;
            }
            if (pEm->anim.b[1] == 31) {
                G.Status_flg |= STATUS_QUAKE_BIG;
                pEm->Free.em23.Earthquake_ctr = 1;
            }
            if (pEm->Timer3 > 0) {
                pEm->Timer3--;
            } else {
                pOm->Be_flg = 0;
            }
            pEm->Spd.v.x += Spd_add;
            if (Spd_add != 0) {
                Spd_add -= 2;
            }
            Add_speedXZ(pEm, 0x800);
            if (Dir == 0xCA0) {
                if (pEm->M.t.x != -0x64C8) {
                    Approach_one(&pEm->M.t.x, -0x64C8, 200);
                }
            } else if (pEm->M.t.z != 600) {
                Approach_one(&pEm->M.t.z, 600, 200);
            }
            Goto01(pEm, Dir, 75);
            if (pEm->Size > 0xD96) {
                pEm->Size -= 20;
            } else {
                pEm->Size = 0xD96;
            }
            break;
        case 2:
            pEm->Free.em23.Attribute &= ~EM23_ATTR_HEAD_TURNS;
            pEm->Routine_2++;
            break;
        case 3:
            pEm->Type |= EM_TYPE_NO_TARGET;
            Flg_on(&G.Room_flg[0], EM23_ROOM_FLG_CYLINDER_EXPLODED);
            pEm->Free.em23.Neck_ctr = 0;
            pEm->Free.em23.Mouse_ctr = 0;
            pEm->Free.em23.Mouse_rtn = 0;
            Main.vsync_wait = 2;
            G.Status_flg &= ~STATUS_CUT_LOCKED;
            break;
    }
}

/* Flees, as a scene: animation 7 under cut 9, then animation 1 five times; cut 8 ends the scene and
   EM_TYPE_NO_TARGET is set. */
void Em23_dm_escape(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            G.Status_flg |= STATUS_SCENE;
            G.Stop_flg |= STOP_CONTROLS;
            G.Status_flg |= STATUS_CUT_LOCKED;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Free.em23.Attribute |= EM23_ATTR_NO_STUMBLE;
            pEm->Routine_2++;
            break;
        case 1:
            if (G.Status_flg & STATUS_PL_BUSY) {
                break;
            }
            G.Player.Be_flg |= EM_BE_NO_SHADOW | EM_BE_HIDDEN;
            Cut_change(9);
            Main.bg_changed = 1;
            if (pEm->Free.em23.Turn_flg != 0) {
                pEm->M.t.x = -0x4E9D;
                pEm->M.t.z = -0x388;
                pEm->Cdir.y = 0xC00;
            } else {
                pEm->Cdir.y -= 0x400;
            }
            pEm->Routine_2++;
        case 2:
            if (Mot_play_sp(pEm, 7, 0, 0) != 0) {
                pEm->Timer3 = 0;
                pEm->Routine_2++;
                Snd_se_stad(0x020E0001, &pEm->M.t);
            }
            break;
        case 3:
            pEm->Timer3 += Mot_play_sp(pEm, 1, 7, 0);
            if (pEm->Timer3 == 4) {
                pEm->Free.em23.Attribute |= 8;
            }
            if (pEm->Timer3 == 5) {
                pEm->Routine_2++;
                Cut_change(8);
                Main.bg_changed = 1;
                G.Status_flg &= ~STATUS_CUT_LOCKED;
                G.Status_flg &= ~STATUS_SCENE;
                G.Stop_flg &= ~STOP_CONTROLS;
                pEm->Type |= EM_TYPE_NO_TARGET;
                G.Player.Be_flg &= ~(EM_BE_NO_SHADOW | EM_BE_HIDDEN);
                Mot_play_sp(pEm, 8, 0, 0);
            }
            break;
        case 4:
            break;
    }
}

/* Dies, as a scene: counts it among the killed, animation 8 under cut 7 (14 in the second scenario with
   ZAPPING_FLG_40A_COLLAPSED), then cut 8, the hit boxes of the body lying there, and routine 6. */
void Em23_died(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        Em_dead_flg_on(pEm);
        G.Status_flg |= STATUS_SCENE;
        G.Stop_flg |= STOP_CONTROLS;
        G.Status_flg |= STATUS_CUT_LOCKED;
        pEm->Neck_point_x = -0x2420;
        pEm->Neck_point_y = -0x708;
        pEm->Neck_point_z = 0x3CA;
        pEm->Routine_3 = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Free.em23.Attribute |= EM23_ATTR_NO_STUMBLE;
        pEm->Neck_flg |= NECK_TO_POINT;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (G.Status_flg & STATUS_PL_BUSY) {
            break;
        }
        if (pEm->Free.em23.Turn_flg != 0) {
            pEm->M.t.x = -0x4E9D;
            pEm->M.t.z = -0x388;
            pEm->Cdir.y = 0x1000;
        }
        G.Player.Be_flg |= EM_BE_NO_SHADOW | EM_BE_HIDDEN;
        if ((G.Status_flg & STATUS_SCENARIO_B) && Flg_ck(G.Zapping_flg, ZAPPING_FLG_40A_COLLAPSED)) {
            Cut_change(14);
        } else {
            Cut_change(7);
        }
        Main.bg_changed = 1;
        pEm->Routine_2++;
        /* fallthrough */
    case 2:
        if (pEm->Routine_3 == 0) {
            pEm->Routine_3 = Approach_one(&pEm->M.t.z, 0, 20);
        }
        if (Mot_play_sp(pEm, 8, 0, 0)) {
            pEm->Type |= EM_TYPE_NO_TARGET;
            Cut_change(8);
            Main.bg_changed = 1;
            G.Status_flg &= ~STATUS_CUT_LOCKED;
            G.Status_flg &= ~STATUS_SCENE;
            G.Stop_flg &= ~STOP_CONTROLS;
            G.Player.Be_flg &= ~(EM_BE_NO_SHADOW | EM_BE_HIDDEN);
            *(s32 *)&pEm->Routine_0 = 0x01060000;
            pEm->Atd[3].Ofs_x = -0x7D0;
            pEm->Atd[3].Ofs_z = 0x1B58;
            pEm->Atd[3].W = 0x1BEE;
            pEm->Atd[3].At_w = 0x1BEE;
            pEm->Atd[3].D = 0x1BEE;
            pEm->Atd[3].At_d = 0x1BEE;
            pEm->Atd[3].Ofs_y = 0;
            pEm->Atd[3].At_h = 2000;
            pEm->Atd[1].Ofs_x = -0x96;
            pEm->Atd[1].Ofs_z = 0x12C0;
            pEm->Atd[1].Ofs_y = 0;
            pEm->Atd[1].W = 0x157C;
            pEm->Atd[1].At_w = 0x157C;
            pEm->Atd[1].At_h = 2000;
            pEm->Atd[1].D = 0x157C;
            pEm->Atd[1].At_d = 0x157C;
        }
        break;
    }
}

/* Flinches: animation 10, safe from hits, then walks (routine 1). */
void Em23_dm(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        if (pEm->Free.em23.timers.b[0] == 0) {
            Snd_se_enem(0, pEm);
        }
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Dm_eff_em23(pEm);
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (Mot_play_sp(pEm, 10, 3, 0)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        }
        break;
    }
}

void Em23_die_ck(ENEMY_WORK *pEm) {
    pEm->Damage_no = 0;
}

void Em23_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        pEm->Routine_1 = 0xFF;
        Em23_die_ck(pEm);
    }
    /* sic: the player's table, called on the enemy */
    Em23_pldm_tbl[pEm->Damage_no](pEm, Kan, Seq);
}

void Em23_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. */
void Em223_Pldm(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em23_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player eaten (Em23_Chit): the scene's rumble, a held pose until Timer0 is set, then animation 1, moved with
   it. */
void Em23_Pl_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        rumble_add_motor1_ramp(10, 40, 150, 11);
        rumble_add_motor0(3, 22);
        rumble_add_motor0(3, 26);
        rumble_add_motor1_ramp(65, 240, 120, 21);
        rumble_add_motor1_ramp(10, 245, 70, 86);
        rumble_add_motor1_ramp(5, 70, 140, 106);
        rumble_add_motor0(3, 110);
        rumble_add_motor1_ramp(20, 255, 120, 108);
        rumble_add_motor1_ramp(20, 190, 100, 128);
        rumble_add_motor1_ramp(145, 160, 30, 148);
        pEm->Timer0 = 0;
        G.Stop_flg |= STOP_CONTROLS;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        pEm->anim.b[1] = 0;
        pEm->anim.w = 0x02000300;
        Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400);
        if (pEm->Timer0 != 0) {
            pEm->anim.w = 0x01000000;
            pEm->Routine_2++;
        }
        break;
    case 2:
        Null_pos_set(pEm, Kan, Seq, 0);
        if (pEm->anim.b[1] == 3) {
            Snd_se_stad(0x04020001, &pEm->M.t);
        }
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x1000);
        break;
    case 3:
        G.Player.Damage_cnt = DAMAGE_NO_HIT;
        break;
    }
}

/* The player knocked down for good (Player_stumble_ck): turned away from the enemy, animation 0, with blood in the
   first three frames. */
void Em23_Pl_stumble(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pWani = pEm->pEnemy_ptr;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_stad(0x04030001, &pEm->M.t);
        rumble_add_motor1_ramp(0x35, 0xF0, 0x28, 0);
        pEm->anim.w = 0x30000;
        G.System_flg |= SYS_PL_DEAD;
        pEm->Routine_3 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (pEm->Routine_3 < 3) {
            Pl_stumble_blood(pEm->Routine_3);
            pEm->Routine_3++;
        }
        Goto01(pEm, Direction_ck(pWani->M.t.x, pWani->M.t.z, pEm->M.t.x,
                                                       pEm->M.t.z), 0x80);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        break;
    }
}

/* The player bitten from the front: thrown back at 800 a frame, slowing, with animations 0x12 and 0x13 of the
   room's table, then normal again. */
void Em2a_pl_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 Tmp;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_stad(0x04010001, &pEm->M.t);
        pEm->anim.w = 0x12000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = -800;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[2] == 0) {
            pEm->Routine_2 = 2;
        }
        Add_speedXZ(pEm, 0);
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        pEm->Spd.v.x += 150;
        break;
    case 2:
        pEm->anim.w = 0x13000300;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        Add_speedXZ(pEm, 0);
        Tmp = Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        Tmp += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        pEm->Routine_2 += Tmp;
        if ((pEm->Spd.v.x += 15) > 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 4:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        break;
    }
}

/* Player hold knock back. Case 1 slows x by the same 120 in both arms (the line once: 11 instructions differ). */
void Em2a_pl_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 Tmp;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_stad(0x04020001, &pEm->M.t);
        pEm->anim.w = 0x14000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 800;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        /* fallthrough */
    case 1:
        Add_speedXZ(pEm, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        if (pEm->anim.b[2] != 0) {
            pEm->Spd.v.x -= 120;
        } else {
            pEm->Spd.v.x -= 120;
        }
        if (pEm->Spd.v.x < 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 2:
    case 4:
        pEm->anim.w = 0x11000300;
        pEm->Routine_2 = 5;
        pEm->Damage_cnt = 0;
        /* fallthrough */
    case 5:
        Tmp = Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        Tmp += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        if (Tmp != 0) {
            pEm->Routine_2 = 6;
            pEm->anim.w = 0x06000300;
        }
        break;
    case 6:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Damage_cnt = 0;
            pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        }
        break;
    }
}

void Gas_explosion(ENEMY_WORK *pEm, u32 Rtn) {
    ENEMY_WORK *pOm = &G.Ob_model[1];
    SVECTOR Ob_vec[6] = { { 0, -2800, 0 }, { 300, -2100, 0 }, { 0, -700, 0 }, { 0, 0, 300 }, { 0, -1400, -200 },
        { -500, -400, 200 } };

    Esp_call(0x030F2000, 0, &pOm->Workm, &Ob_vec[0]);
    Esp_call(0x030F3000, 0, &pOm->Workm, &Ob_vec[1]);
    Esp_call(0x030F3000, 0, &pOm->Workm, &Ob_vec[2]);
    Esp_call(0x030F2000, 0, &pOm->Workm, &Ob_vec[3]);
    Esp_call(0x030F2000, 0, &pOm->Workm, &Ob_vec[4]);
    Esp_call(0x030F3000, 0, &pOm->Workm, &Ob_vec[5]);
}

void Pl_stumble_blood(u32 Rtn) {
    DM_ESP Pos_tbl[3 * 3] = { { { 0, 0, 0 }, 2128, 4 }, { { 0, 0, 0 }, 1920, 7 }, { { 0, 200, 0 }, 1334, 9 },
        { { 0, 200, 0 }, 1334, 3 }, { { 0, 300, 0 }, 1834, 2 }, { { 0, 200, 0 }, 4034, 5 },
        { { -300, -500, 200 }, 2534, 1 }, { { 0, 0, 200 }, 3634, 9 }, { { -200, 600, 400 }, 1534, 2 }
    }; /* three places for each of the three Rtn */
    PARTS_W *pParts = &G.Player.pSin_parts_ptr[Pos_tbl[Rtn * 3].Parts];

    Esp_call(0x11800, Pos_tbl[Rtn * 3].Dir_y, &pParts[0].Workm, &Pos_tbl[Rtn * 3].pos);
    Esp_call(0x21000, Pos_tbl[Rtn * 3].Dir_y, &pParts[1].Workm, &Pos_tbl[Rtn * 3 + 1].pos);
    Esp_call(0x11800, Pos_tbl[Rtn * 3].Dir_y, &pParts[2].Workm, &Pos_tbl[Rtn * 3 + 2].pos);
    Esp_call(0x22000, Pos_tbl[Rtn * 3].Dir_y + 0x400, &pParts[0].Workm, &Pos_tbl[Rtn * 3].pos);
    Esp_call(0x1800, Pos_tbl[Rtn * 3].Dir_y + 0x400, &pParts[1].Workm, &Pos_tbl[Rtn * 3 + 1].pos);
    Esp_call(0x1000, Pos_tbl[Rtn * 3].Dir_y + 0x400, &pParts[2].Workm, &Pos_tbl[Rtn * 3 + 2].pos);
}

/* Update flying head: it flies away from the player, spinning, until it lands on the floor. */
void Em23_Head_flying(ENEMY_WORK *pEm) {
    // Sp_add_y is added to Spd_y every frame, and Csp_add_z to Cspd_z
    static s16 Spd_z;
    static s16 Spd_y;
    static s16 Sp_add_y;
    static s16 Cspd_z;
    static s16 Csp_add_z;
    SVECTOR Svec;
    s16 angle;
    PARTS_W *pParts = &pEm->pSin_parts_ptr[7];

    switch (pEm->Free.em23.Head_rtn) {
    case 0:
        break;
    case 1:
        pParts->pSuper = &gIdentityMatrix;
        pParts->M.t.x = pParts->Workm.t.x;
        pParts->M.t.y = pParts->Workm.t.y;
        pParts->M.t.z = pParts->Workm.t.z;
        Svec.z = 0;
        Svec.y = 0;
        Svec.x = 0;
        Rot_add_matrix(&pParts->M.t, &pParts->Cdir, &pParts->Workm, &Svec);
        Spd_z = -700;
        Spd_y = -500;
        Sp_add_y = 70;
        Cspd_z = -210;
        Csp_add_z = 10;
        pEm->Free.em23.Head_rtn++;
        /* fallthrough */
    case 2:
        angle = Direction_ck(pParts->M.t.x, pParts->M.t.z, G.Player.M.t.x,
                             G.Player.M.t.z);
        Svec.x = Spd_z;
        Svec.z = 0;
        Rot_vector(angle, &Svec, &Svec);
        pParts->M.t.x += Svec.x;
        pParts->M.t.z += Svec.z;
        pParts->M.t.y += Spd_y;
        pParts->Cdir.z += Cspd_z;
        Spd_y += Sp_add_y;
        if (pParts->M.t.y >= 0) {
            pParts->M.t.y = 0;
            pEm->Free.em23.Head_rtn = 0;
        }
        Cspd_z += Csp_add_z;
        if (Cspd_z >= 0) {
            Cspd_z = 0;
            Csp_add_z = 0;
        }
        break;
    }
}

/* Makes Bomb_tbl's 30 values six times larger. Nothing calls it. */
void Em23_Bomb_tbl_set(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        Bomb_tbl[0][i] *= 6;
    }
}

/* Undoes Em23_Bomb_tbl_set. Nothing calls it. */
void Em23_Bomb_tbl_reset(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        Bomb_tbl[0][i] /= 6;
    }
}

/* The bite: rumble, and the player hurt by Att. The last of the life sends the player's routine to step 4, a hit
   past that starts the death routine. */
void Em23_add_dm(u32 Att) {
    s32 Pl_life;

    rumble_add_motor0(3, 0);
    rumble_add_motor1_ramp(14, 210, 40, 2);
    Pl_life = Pl_life_down(Att, 0);
    if (Pl_life & PL_LIFE_SPARED) {
        G.Player.Routine_2 = 4;
    }
    if (Pl_life & PL_LIFE_DEAD) {
        *(s32 *)&G.Player.Routine_0 = 0x03000000;
    }
}

u32 S_rnd_em23(u8 N, u32 *pBuf, u32 *pBuf2) {
    s32 Ck;

    if (*pBuf > 32 || --*pBuf == 0) {
        *pBuf = N;
        *pBuf2 = 0x80000000 >> (Rnd() % N);
    }
    Ck = *pBuf2;
    *pBuf2 <<= 1;
    return Ck < 0;
}

void Dm_eff_em23(ENEMY_WORK *pEm) {
    pEm->Free.em23.Dm_eff_rtn = 0;
    switch (pEm->Free.em23.Dm_rtn_type) {
    case 1:
        break;
    case 2:
    case 3:
        Dm_eff_blood_em23(pEm, 1, 0, 6, 0x2800, 0);
        break;
    case 4:
        Dm_eff_3handgun(pEm);
        break;
    case 5:
    case 6:
        Dm_eff_blood_em23(pEm, 1, 0, 6, 0x2800, 0);
        break;
    case 7:
        Dm_eff_shotgun(pEm, 4);
        break;
    case 8:
        Dm_eff_shotgun(pEm, 6);
        break;
    case 11:
        Color_chg_em23(pEm, 23, 0x60, 0x60, 0x60);
        Dm_eff_Frame(pEm, 4, 9);
        break;
    case 13:
        Dm_eff_blood_em23(pEm, 1, 0, 6, 0x2800, 0);
        break;
    case 14:
        Color_chg_em23(pEm, 23, 0x60, 0x60, 0x60);
        Dm_eff_spark_em23(pEm);
        break;
    case 15:
        Dm_eff_blood_em23(pEm, 1, 0, 6, 0x2800, 0);
        break;
    case 18:
        Dm_eff_blood_em23(pEm, 4, 0, 6, 0x2800, 0);
        break;
    case 9:
    case 10:
    case 16:
    case 17:
    case 19:
        Dm_eff_Frame(pEm, 5, 4);
        Color_chg_em23(pEm, 23, 0x60, 0x60, 0x60);
        break;
    }
}

/* Spawns blood effects, No of them, from random rows of Blood_tbl: any row when Flg is set, else the first eight. */
void Dm_eff_blood_em23(ENEMY_WORK *pEm, u32 No, u32 Id, u32 Type, u32 Zoom, u32 Flg) {
    DM_ESP *pEsp;

    while (--No != -1) {
        if (Flg) {
            pEsp = &Blood_tbl[Rnd() % 24U];
        } else {
            pEsp = &Blood_tbl[Rnd() & 7];
        }
        Set_esp_w_em23(pEm, Id, Type, Zoom, pEsp->Dir_y + ((s8)Rnd() << 4), pEsp->Parts, (SVECTOR *)&pEsp->pos);
    }
}

void Dm_eff_3handgun(ENEMY_WORK *pEm) {
    static u8 Cnt;
    static u32 Tbl_no;
    SVECTOR Svec;
    DM_ESP *pEsp;

    if (pEm->Free.em23.timers.b[1] == 0) {
        Tbl_no = Rnd() & 7;
    }
    pEm->Free.em23.timers.b[1] = 4;
    pEsp = &Blood_tbl[Tbl_no];
    Svec.x = pEsp->pos.x + (Rnd() * 2 - 127);
    Svec.y = pEsp->pos.y + (Rnd() * 2 - 127);
    Svec.z = pEsp->pos.z + (Rnd() * 2 - 127);
    Set_esp_w_em23(pEm, 0, 6, 0x2800, pEsp->Dir_y, pEsp->Parts, &Svec);
}

/* Blood at the player's chest height, toward this object, in each of three frames; it runs as Dm_eff_func. */
void Bite_blood(ENEMY_WORK *pEm) {
    SVECTOR Svec;
    s16 Dir;
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    switch (pEm->Free.em23.Dm_eff_rtn) {
    case 0:
        pEm->Free.em23.Dm_eff_func = Bite_blood;
        pEm->Free.em23.Dm_eff_rtn++;
        break;
    case 1:
    case 2:
    case 3:
        Dir = Direction_ck(pPl->M.t.x, pPl->M.t.z,
                                     pEm->M.t.x, pEm->M.t.z);
        Svec.x = G.Player.M.t.x + (s8)Rnd();
        Svec.y = G.Player.M.t.y + (s16)((s8)Rnd() - 800);
        Svec.z = G.Player.M.t.z + (s8)Rnd();
        Esp_call(0x12000, Dir + (s8)Rnd() * 16, &gIdentityMatrix, &Svec);
        if (pEm->Free.em23.Dm_eff_rtn == 3) {
            pEm->Free.em23.Dm_eff_func = NULL;
        }
        pEm->Free.em23.Dm_eff_rtn++;
        break;
    }
}

/* The burst of the head: four effects a frame at parts 6 and 7 for eight frames, and one more in the first. It
   stays Dm_eff_func until frame 64. */
void Explosion_blood(ENEMY_WORK *pEm) {
    SVECTOR Svec;
    PARTS_W *pParts = pEm->pSin_parts_ptr;

    switch (pEm->Free.em23.Dm_eff_rtn) {
    case 0:
        pEm->Free.em23.Dm_eff_func = Explosion_blood;
        pEm->Free.em23.Dm_eff_rtn++;
        return;
    case 1:
        Svec.x = (s8)Rnd() * 2 + 300;
        Svec.y = (s8)Rnd() * 2;
        Svec.z = (s8)Rnd() * 4 + 200;
        Esp_call(0x26032000, 0, &pParts[6].Workm, &Svec);
        /* fallthrough */
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        Svec.x = (s8)Rnd() * 4 + 300;
        Svec.y = (s8)Rnd() * 2;
        Svec.z = (s8)Rnd() * 2 + 200;
        Esp_call(0x64000, (s8)Rnd() * 16, &pParts[7].Workm, &Svec);
        Svec.x = (s8)Rnd() * 4 + 300;
        Svec.y = (s8)Rnd() * 2;
        Svec.z = (s8)Rnd() * 2 + 200;
        Esp_call(0x34000, (s8)Rnd() * 16, &pParts[7].Workm, &Svec);
        Svec.x = (s8)Rnd() * 2 + 300;
        Svec.y = (s8)Rnd() * 2;
        Svec.z = (s8)Rnd() * 4 + 200;
        Esp_call(0x8024000, (s8)Rnd() * 16, &pParts[6].Workm, &Svec);
        Esp_call(0x8024000, (s8)Rnd() * 16, &pParts[6].Workm, &Svec);
        break;
    }
    if (pEm->Free.em23.Dm_eff_rtn == 64) {
        pEm->Free.em23.Dm_eff_func = NULL;
    }
    pEm->Free.em23.Dm_eff_rtn++;
}

void Dm_eff_Frame(ENEMY_WORK *pEm, u32 Id, u32 Type) {
    PARTS_W *pParts = &pEm->pSin_parts_ptr[7];
    SVECTOR Svec;

    Svec.x = (s8)Rnd() * 2;
    Svec.y = -400;
    Svec.z = 0;
    Esp_call(Id << 24 | Type << 16 | 0x2000, (s8)Rnd() * 16, &pParts->Workm, &Svec);
    Svec.x = (s8)Rnd() * 2 + 300;
    Svec.y = -300;
    Svec.z = 900;
    Esp_call(Id << 24 | Type << 16 | 0x2000, (s8)Rnd() * 16, &pParts->Workm, &Svec);
    Svec.x = (s8)Rnd() * 2 - 600;
    Svec.y = -200;
    Svec.z = -1000;
    Esp_call(Id << 24 | Type << 16 | 0x2000, (s8)Rnd() * 16, &pParts->Workm, &Svec);
    Svec.x = (s8)Rnd() * 2 - 400;
    Svec.y = -400;
    Svec.z = 200;
    Esp_call(Id << 24 | Type << 16 | 0x2800, (s8)Rnd() * 16, &pParts->Workm, &Svec);
}

/* Two blood effects a frame for Num frames: the first call makes it Dm_eff_func, which ends itself. */
void Dm_eff_shotgun(ENEMY_WORK *pEm, u32 Num) {
    static u32 Limit;

    if (pEm->Free.em23.Dm_eff_rtn == 0) {
        pEm->Free.em23.Dm_eff_func = (ObjFunc) Dm_eff_shotgun;
        pEm->Free.em23.Dm_eff_rtn++;
        Limit = Num;
        return;
    }
    Dm_eff_blood_em23(pEm, 1, 0, 6, 0x3000, 1);
    Dm_eff_blood_em23(pEm, 1, 0, 6, 0x3000, 1);
    if (pEm->Free.em23.Dm_eff_rtn == Limit) {
        pEm->Free.em23.Dm_eff_func = NULL;
    }
    pEm->Free.em23.Dm_eff_rtn++;
}

/* Darkens part pP_ptr and, with OPTION_VIOLENCE_HIGH, throws it: Parts_bomb moves it up by 10 a frame. */
void Em_explosion_set_em23(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
    pP_ptr->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
    pP_ptr->Free.bomb.Cnt0 = 0x8000;
    pP_ptr->Free.bomb.V0_z = 0;
    pP_ptr->Free.bomb.V0_y = -10;
    pP_ptr->Free.bomb.G = 0;
    pP_ptr->Free.bomb.Gxz = 0;
    pP_ptr->Poly_rgb.w = 0x202038;
}

/* Works down Spark_tbl_em23 for 24 frames, a group of entries a frame: a spark at each entry's part, except where
   Next_flg has SPARK_NONE. */
void Dm_eff_spark_em23(ENEMY_WORK *pEm) {
    static DM_ESP2 *pEsp2;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    MATRIX *pMat;

    if (pEm->Free.em23.Dm_eff_rtn == 0) {
        pEsp2 = Spark_tbl_em23;
        pEm->Free.em23.Dm_eff_func = Dm_eff_spark_em23;
        pEm->Free.em23.Dm_eff_rtn++;
        return;
    }
    do {
        if (!(pEsp2->Next_flg & SPARK_NONE)) {
            pMat = &pParts[pEsp2->Parts].Workm;
            Esp_call((Rnd() * 2 + 0x1800) | 0x06000000, 0,
                                 pMat, &pEsp2->pos);
        }
    } while (pEsp2++->Next_flg & SPARK_MORE);
    /* sic: 24 frames, but Spark_tbl_em23 has 21 entries */
    if (pEm->Free.em23.Dm_eff_rtn == 24) {
        pEm->Free.em23.Dm_eff_func = NULL;
    }
    pEm->Free.em23.Dm_eff_rtn++;
}

/* Sets the colour of the first Num parts. */
void Color_chg_em23(ENEMY_WORK *pEm, u32 Num, u32 r, u32 g, u32 b) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    u32 i;

    for (i = 0; i < Num; i++) {
        pParts[i].Poly_rgb.w = (pParts[i].Poly_rgb.w & 0xFF000000) | (b << 16 | g << 8 | r);
    }
}

/* Starts an effect in the world at the place pSvec has in part Parts_no's frame; it does not follow the part. */
void Set_esp_w_em23(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Zoom, u32 Cdir_y, u32 Parts_no, SVECTOR *pSvec) {
    SVECTOR Svec;
    PARTS_W *pParts = &pEm->pSin_parts_ptr[Parts_no];

    ApplyMatrixSV(&pParts->Workm, pSvec, &Svec);
    Svec.x += pParts->Workm.t.x;
    Svec.y += pParts->Workm.t.y;
    Svec.z += pParts->Workm.t.z;
    Esp_call(Id << 24 | Type << 16 | Zoom, Cdir_y, &gIdentityMatrix, &Svec);
}
