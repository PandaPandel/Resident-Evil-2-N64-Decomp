#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "effect.h"
#include "enemy.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "monitor.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "diedemo.h"
#include "subpl_tbl.h" /* used by nothing here */

void Die_move_fade_out(void);
void Die_move_wait(void);
void death_state_flash(void);
void Die_move_main(void);
void Die_move_out(void);

u16 gDeathWaitFrames[] = {
    0xB4, 0x5F, 0xA, 0x5A, 0x91, 0x91, 0, 0x54, 0x51, 0, 0, 0x5A,
    0x5F, 0x64, 0xA, 0,
};

CUTINFO Cutinfo[] = {
    { 3000, 8, 0xFFFB, 2, 0x258, 2, 0x5DC, -1000, 0x5B, 0, 0, 0 },
    { 3000, 8, 0xFFFB, 2, 0x258, 2, 0x5DC, -1000, 0x5B, 0, 0, 35 },
    { 3500, 8, 0xFFFC, 7, 0, 0xFFF9, 0x800, -1000, 0x60, 0, 0, 35 },
    { 3500, 10, 0x14, 4, 0x258, 0xFFFC, 0x5DC, -600, 0x56, 0, 2, 35 },
    { 3000, 8, 2, 4, 0x258, 0xFFFC, 0x5DC, -600, 0x96, 0, 1, 35 },
    { 3000, 8, 2, 4, 0x258, 0xFFFC, 0x5DC, -600, 0x78, 0, 8, 35 },
    { 3000, 8, 2, 4, 0x258, 0xFFFC, 0x5DC, -600, 0x78, 0, 8, 25 },
    { 3600, 8, 2, 4, 0x258, 0xFFFC, 0x5DC, -600, 0x56, 0, 0, 0 },
    { 3000, -6, 8, 8, 0x258, 0xFFF8, 0x5DC, -600, 0x52, 0, 0, 0 },
    { 4000, 8, 0xFFF6, 0xC, 0x258, 0xC, 0x5DC, -2000, 0x4B, 0, 0, 0 },
    { 3000, 8, 0xFFF6, 2, 0x258, 2, 0x5DC, -600, 0x53, 0, 0, 35 },
    { 3000, 8, 0xFFF6, 2, 0x258, 2, 0x5DC, -600, 0x51, 0, 0, 35 },
    { 3500, 8, 0xFFF6, 2, 0x258, 2, 0x5DC, -600, 0x51, 0, 0, 0 },
    { 8600, 4, 0xFFF6, 2, 0x864, 0xFFFE, 0x79C, 1800, 0x55, 1, 0, 0 },
    { 3500, 8, 0xFFFC, 7, 0, 0xFFF9, 0x800, -1000, 0x60, 0, 0, 35 },
};

u8 Critical_id[] = {
    0, 0x10, 0x22, 0x20, 0x30, 0x27, 0x2E, 0x33, 0x31, 0x23, 0x2A, 0x2B, 0x34, 0x36, 0x24, 0xFF,
};

DIEDEMO Diedemo;
VCUT Dievcut;
Gfx *gDeathGdl;
u8 gDeathCharId;

/* The overlay's main: picks the kind it shows (the player's target's; under STATUS_PARTNER the
   second object's, 0xE or 0xF by its bit 2, when it is in routine 3; else the player's kind),
   clears SYS_CRITICAL_DEATH unless OPTION_VIOLENCE_HIGH is set and the kind is not 0xF, then runs its
   state routine every frame. */
void Die_demo(void) {
    Diedemo.Rno = 0;
    Diedemo.Ctr = 0;
    gDeathCharId = G.Player.pEnemy_ptr->Id;
    if (G.Status_flg & STATUS_PARTNER) {
        if (G.pEnemy[1]->Routine_0 == 3) {
            if (!(G.pEnemy[1]->Id & 4)) {
                gDeathCharId = 0xE;
            } else {
                gDeathCharId = 0xF;
            }
        }
    } else {
        gDeathCharId = G.Player.Id;
    }
    if (!((G.options & OPTION_VIOLENCE_MASK) >> 3) || gDeathCharId == 0xF) {
        G.System_flg &= ~SYS_CRITICAL_DEATH;
    }
    while (TRUE) {
        Die_demo_move();
        Task_sleep(1);
    }
}

void Die_demo_move(void) {
    static void (*pDie_move_tbl[])(void) = {
        Die_move_fade_out,
        Die_move_wait,
        death_state_flash,
        Die_move_pause,
        Die_move_main,
        Die_move_out,
        Die_move_end,
    };

    pDie_move_tbl[Diedemo.Rno]();
}

/* The overlay's start: its state cleared; under SYS_CRITICAL_DEATH the wait is chosen from the target's kind (entry
   0xF for kind 0x34 without EM34_TYPE_SHAPE_2, 1 below 0x20, else the last Critical_id entry for it, 0x39 read as
   0x2E); flags set, and under SYS_TIME_UP its voice and rumble start. */
void Die_move_fade_out(void) {
    s8 Id_ctr = 0xE;
    u8 Enem_id;

    Diedemo.Free = 0x400;
    Diedemo.Addpos = 0;
    Diedemo.Ctr = 0;
    Diedemo.Free2 = 0;
    Diedemo.Daddpos = 0;
    Diedemo.S_trans_flg = 0;
    if (G.System_flg & SYS_CRITICAL_DEATH) {
        Enem_id = G.Player.pEnemy_ptr->Id;
        if (Enem_id == 0x34 && !(G.Player.pEnemy_ptr->Type & EM34_TYPE_SHAPE_2)) {
            Id_ctr = 0xF;
        } else if (Enem_id < 0x20) {
            Id_ctr = 1;
        } else {
            if (Enem_id == 0x39) {
                Enem_id = 0x2E;
            }
            while (Critical_id[Id_ctr] != Enem_id && Id_ctr > 0) {
                Id_ctr--;
            }
        }
        Diedemo.wait_timer = gDeathWaitFrames[Id_ctr];
    }
    G.Stop_flg |= STOP_SCRIPTS;
    G.Status_flg |= STATUS_NO_MENU | STATUS_CUT_LOCKED;
    if (G.System_flg & SYS_TIME_UP) {
        gCurrentVoiceTable = gRoomVoiceTables_LeonStage0;
        Xa_play(1, 0);
        G.Status_flg |= STATUS_VOICE;
        rumble_add_motor0(5, 5);
        rumble_add_motor0(5, 0xF);
        rumble_add_motor0(0xA, 0x19);
        rumble_add_motor1_ramp(0x28, 0xC8, 0xFA, 5);
    } else {
        G.Status_flg &= ~STATUS_COUNTDOWN;
    }
    Diedemo.Rno += 2;
}

/* Entry 1 of pDie_move_tbl: counts wait_timer down. Never reached: Die_move_fade_out steps from 0 to 2. */
void Die_move_wait(void) {
    if (--Diedemo.wait_timer < 0) {
        Diedemo.Rno++;
    }
}

void death_state_flash(void) {
    u32 i;
    u8 n;

    if ((u16) Diedemo.Free < 0x7FFF) {
        Diedemo.Ctr += Diedemo.Addpos;
        if (G.System_flg & SYS_CRITICAL_DEATH) {
            Diedemo.Addpos += 24;
        } else {
            Diedemo.Addpos += 2;
        }
        if (++Diedemo.Free2 < 3) {
            G.Stop_flg |= STOP_ALL;
        } else {
            Diedemo.Free2 = 0;
            G.Stop_flg ^= STOP_WORLD;
            Snd_bgm_ctr(0x02000000);
            Snd_bgm_ctr(0x12000000);
            Snd_bgm_ctr(0x22000000);
        }
        Diedemo.Free += Diedemo.Ctr;
        if ((u16) Diedemo.Free >= 0x7FFF) {
            Diedemo.Free = 0x7FFF;
            if (G.System_flg & SYS_TIME_UP) {
                if (G.Status_flg & STATUS_VOICE) {
                    rumble_add_motor1(1, 250, 0);
                    Diedemo.Ctr = 1;
                    Diedemo.Addpos = 0;
                    Diedemo.Free = 0x7FFE;
                } else {
                    rumble_add_motor1_ramp(60, 250, 120, 0);
                }
            }
        }
        Fade_set(FADE_COLOR, 0, FADE_ALL, 3);
        Fade_adjust(0, Diedemo.Free, 0xFFFF, NULL);
    } else {
        Diedemo.Free2 = 0;
        Die_spr_load();
        G.System_flg |= SYS_HIDE_PR2;
        Bg_set_mode(4, 0);
        request_bg_buffer_recompute();
        Task_sleep(1);
        if ((G.System_flg & SYS_TIME_UP) || !((G.options & OPTION_VIOLENCE_MASK) >> 3)) {
            effect_kill_all();
        } else {
            Esp_die();
        }
        G.Player.Be_flg |= EM_BE_THROUGH_WALLS;
        n = G.pRoom->nOmodel;
        for (i = 0; i < n; i++) {
            G.Ob_model[i].Be_flg |= EM_BE_HIDDEN;
        }
        if (G.Player.pEnemy_ptr->Id == 0x23 && G.Ob_model[1].pSuper != &gIdentityMatrix) {
            G.Ob_model[1].Be_flg &= ~EM_BE_HIDDEN;
        }
        if (G.System_flg & SYS_CRITICAL_DEATH) {
            Die_move_set_cut();
        } else {
            Die_move_set_cut_usual();
        }
        Task_sleep(1);
        Diedemo.Ctr = 0;
        Diedemo.Rno += (G.System_flg & SYS_CRITICAL_DEATH) ? 1 : 2;
        G.Stop_flg &= ~STOP_WORLD;
        if (!(Diedemo.Free2 & DIEDEMO_PARTNER_DIED)) {
            G.Stop_flg |= STOP_PARTNER;
        } else {
            G.Stop_flg |= STOP_PLAYER;
        }
        Fade_set(FADE_COLOR, -3004, FADE_ALL, 3);
    }
}

/* Aims the camera for the close scene: the Cutinfo entry of the enemy that killed the player (found by kind in
   Critical_id) gives its distance, its angles (one set when both face the same way) and the part it looks at. */
void Die_move_set_cut(void) {
    s8 Id_ctr = 0xE;
    u8 Enem_id;
    CUTINFO *pCutinfo;
    RCUT *pRcut;
    MATRIX *pMx;

    Diedemo.Ctr = 0;
    Diedemo.Prad = 0;
    Enem_id = G.Player.pEnemy_ptr->Id;
    if (Enem_id == 0x34 && !(G.Player.pEnemy_ptr->Type & EM34_TYPE_SHAPE_2)) {
        Enem_id = 0x33;
    }
    if (Enem_id == 0x39) {
        Enem_id = 0x2E;
    }
    while (Critical_id[Id_ctr] != Enem_id && Id_ctr > 0) {
        Id_ctr--;
    }
    pCutinfo = &Cutinfo[Id_ctr];
    Diedemo.pCutinfo = pCutinfo;
    Diedemo.Radius = pCutinfo->Radius;
    Diedemo.P_radius = pCutinfo->P_radius;
    Diedemo.Theta = G.Player.Cdir.y & 0xFFF;
    if (Cdir_ck((ENEMY_WORK *)&G.Player, G.Player.pEnemy_ptr)) {
        Diedemo.Theta += pCutinfo->P_theta;
        Diedemo.Prad = pCutinfo->Prad;
    } else {
        Diedemo.Theta += pCutinfo->M_theta;
        Diedemo.Prad = pCutinfo->Mrad;
    }
    switch (pCutinfo->R_obj) {
        case 0:
            if (!(Diedemo.Free2 & DIEDEMO_PARTNER_DIED)) {
                pMx = &G.Player.pSin_parts_ptr[pCutinfo->R_ptr].Workm;
            } else {
                pMx = &G.pEnemy[1]->pSin_parts_ptr[pCutinfo->R_ptr].Workm;
            }
            break;
        case 1:
            pMx = &G.Player.pEnemy_ptr->pSin_parts_ptr[pCutinfo->R_ptr].Workm;
            break;
    }
    pRcut = &Diedemo.Rcut;
    pRcut->View_p[1] = pMx->t.y + pCutinfo->P_viewp;
    Diedemo.Addpos = pCutinfo->Addpos;
    Diedemo.Daddpos = 0;
    pRcut->View_r[0] = pMx->t.x;
    pRcut->View_r[2] = pMx->t.z;
    pRcut->View_r[1] = pMx->t.y - 300;
    Die_vcut_set();
    Die_enemy_set();
    Die_light_set();
    Spiral_move();
}

/* Aims the camera when there is no close scene: 3000 from the player, circling and rising ever faster. */
void Die_move_set_cut_usual(void) {
    RCUT *pRcut;
    MATRIX *pMx;

    Diedemo.Radius = 3000;
    Diedemo.Ctr = 0;
    Diedemo.P_radius = 0;
    Diedemo.Addpos = 8;
    Diedemo.Daddpos = 1;
    Diedemo.Prad = 16;
    Diedemo.Theta = G.Player.Cdir.y;
    Diedemo.pCutinfo = Cutinfo;
    pMx = &G.Player.pSin_parts_ptr->Workm;
    pRcut = &Diedemo.Rcut;
    pRcut->View_p[1] = pMx->t.y - 1000;
    pRcut->View_r[0] = pMx->t.x;
    pRcut->View_r[2] = pMx->t.z;
    pRcut->View_r[1] = pMx->t.y - 300;
    Die_vcut_set();
    Die_enemy_set();
    Die_light_set();
    Spiral_move();
}

/* Hides (EM_BE_HIDDEN) every object more than 0x1C20 from the one that died, but kind 0x29,
   and shows the killer; without the close scene all are hidden, the player too. */
void Die_enemy_set(void) {
    Vec3i *pos;
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pEm;

    if ((G.System_flg & SYS_TIME_UP) || !((G.options & OPTION_VIOLENCE_MASK) >> 3)
        || gDeathCharId == 15) {
        for (ppEm = &G.pEnemy[1]; ppEm != G.ppEnemy_end; ppEm++) {
            pEm = *ppEm;
            if (pEm->Be_flg & EM_BE_ACTIVE) {
                pEm->Be_flg |= EM_BE_HIDDEN;
            }
        }
        G.Player.Be_flg |= EM_BE_HIDDEN;
    } else {
        for (ppEm = &G.pEnemy[1]; ppEm != G.ppEnemy_end; ppEm++) {
            pEm = *ppEm;
            if (pEm->Be_flg & EM_BE_ACTIVE) {
                if (pEm->Type & (EM_TYPE_DIE_HIDDEN | EM_TYPE_NO_TARGET | EM_TYPE_STOPPED)) {
                    pEm->Be_flg |= EM_BE_HIDDEN;
                } else if (!(Diedemo.Free2 & DIEDEMO_PARTNER_DIED)) {
                    pos = &G.Player.M.t;

                    if (SquareRoot0((pos->x - pEm->M.t.x) * (pos->x - pEm->M.t.x)
                                    + (pos->z - pEm->M.t.z) * (pos->z - pEm->M.t.z)) > 0x1C20) {
                        if (pEm->Id != 0x29) {
                            pEm->Be_flg |= EM_BE_HIDDEN;
                        }
                    } else {
                        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
                    }
                } else {
                    if (SquareRoot0((G.pEnemy[1]->M.t.x - pEm->M.t.x) * (G.pEnemy[1]->M.t.x - pEm->M.t.x)
                                    + (G.pEnemy[1]->M.t.z - pEm->M.t.z) * (G.pEnemy[1]->M.t.z - pEm->M.t.z)) > 0x1C20) {
                        if (pEm->Id != 0x29) {
                            pEm->Be_flg |= EM_BE_HIDDEN;
                        }
                    } else {
                        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
                    }
                }
            }
        }
        if (!(Diedemo.Free2 & DIEDEMO_PARTNER_DIED)) {
            G.Player.pEnemy_ptr->Be_flg &= ~EM_BE_HIDDEN;
            G.Player.pEnemy_ptr->Be_flg |= EM_BE_THROUGH_WALLS;
        } else {
            G.pEnemy[1]->pEnemy_ptr->Be_flg &= ~EM_BE_HIDDEN;
            G.pEnemy[1]->pEnemy_ptr->Be_flg |= EM_BE_THROUGH_WALLS;
            G.Player.Be_flg |= EM_BE_HIDDEN;
            G.pEnemy[1]->Be_flg &= ~EM_BE_HIDDEN;
        }
    }
}

/* Sets the cut's lights for the scene: light 0 above the player's first part, light 1 black, light 2 beside the
   camera's target. */
void Die_light_set(void) {
    RCUT *pRcut = &Diedemo.Rcut;
    LIGHT_CUT_DATA *pLc = &G.pRoom->pLight[G.Cut_no];
    MATRIX *pMx = &G.Player.pSin_parts_ptr->Workm;

    pLc->Pos[2][0] = pRcut->View_r[0] + 500;
    pLc->Pos[2][1] = pRcut->View_r[1] + 3000;
    pLc->Pos[2][2] = pRcut->View_r[2] + 500;
    pLc->Col[2][2] = pLc->Col[2][1] = pLc->Col[2][0] = 0x84;
    pLc->L[2] = 8000;
    pLc->Pos[0][0] = pMx->t.x;
    pLc->Pos[0][1] = pMx->t.y - 300;
    pLc->Pos[0][2] = pMx->t.z;
    pLc->Col[0][2] = pLc->Col[0][1] = pLc->Col[0][0] = 0x78;
    pLc->L[0] = 4000;
    pLc->Mode[0] = 0;
    pLc->Col[1][2] = pLc->Col[1][1] = pLc->Col[1][0] = 0;
}

/* Points G.Cccut at a zone with every corner zero: every point counts as inside it (Hit_ck_point4), so no part is
   left undrawn for being out of the cut. */
void Die_vcut_set(void) {
    VCUT *pVcut = &Dievcut;
    s16 Ctr1;

    for (Ctr1 = 0; Ctr1 < 4; Ctr1++) {
        pVcut->Xz[Ctr1][0] = 0;
        pVcut->Xz[Ctr1][1] = 0;
    }
    G.Cccut = pVcut;
}

/* Entry 3 of pDie_move_tbl: loads the death sound on its first frame, then circles the camera for the Cutinfo
   entry's Wait_ctr frames. */
void Die_move_pause(void) {
    if (!Diedemo.S_trans_flg) {
        Die_snd_trans(0xC68);
        Diedemo.S_trans_flg = 1;
    }
    Spiral_move();
    if (++Diedemo.Ctr > Diedemo.pCutinfo->Wait_ctr) {
        Diedemo.P_radius = 0;
        Diedemo.Prad = 0;
        Diedemo.Addpos = 0;
        Diedemo.Ctr = 0;
        Diedemo.Rno++;
    }
}

/* A state routine: under SYS_CRITICAL_DEATH the room's third light flashes (frames 6-9 red, 10-20 fade back);
   on its first frame the death sound is loaded if it is not yet (S_trans_flg) and Die_spr_init runs;
   each frame draws, and at frame 0xAA the next state starts (Addpos 10, Daddpos 2, Prad 0x10). */
void Die_move_main(void) {
    LIGHT_CUT_DATA *pLc = &G.pRoom->pLight[G.Cut_no];

    if (G.System_flg & SYS_CRITICAL_DEATH) {
        u16 frame = Diedemo.Ctr;

        if (frame >= 6 && frame < 10) {
            pLc->Col[2][0] = 0xFF;
            pLc->Col[2][1] = 0;
            pLc->Col[2][2] = 0;
            pLc->L[2] = 20000;
        } else if (frame >= 10 && frame <= 20) {
            pLc->Col[2][0] -= 12;
            pLc->Col[2][1] += 13;
            pLc->Col[2][2] += 13;
            pLc->L[2] -= 1200;
        }
    }
    if (Diedemo.Ctr == 0) {
        if ((G.System_flg & SYS_CRITICAL_DEATH) && Diedemo.S_trans_flg == 0) {
            Die_snd_trans(0xC68);
            Diedemo.S_trans_flg = 1;
        }
        Die_spr_init();
    }
    gDeathSavedScreenMode = screen_get_mode();
    select_video_mode(0);
    Die_spr_move();
    Spiral_move();
    if (++Diedemo.Ctr == 0xAA) {
        Diedemo.Addpos = 10;
        Diedemo.Daddpos = 2;
        Diedemo.Prad = 0x10;
        Diedemo.Ctr = 0;
        Diedemo.Rno++;
    }
    pDiespr->Free = 1;
    pLc->Col[0][0] = 0x3C;
    pLc->Col[0][1] = 0x3C;
    pLc->Col[0][2] = 0x3C;
}

/* A state routine: draws a frame, starts the fade at frame 0x6E and moves to the next state from
   frame 0xA3; the room's first light fades: its colour by 1 a frame to 0, its L by 100. */
void Die_move_out(void) {
    LIGHT_CUT_DATA *pLc = &G.pRoom->pLight[G.Cut_no];

    Die_spr_move();
    Spiral_move();
    if (++Diedemo.Ctr == 0x6E) {
        Fade_set(FADE_BLACK, 0x200, FADE_ALL, 3);
    }
    if (Diedemo.Ctr >= 0xA3) {
        Diedemo.Rno++;
    }
    pLc->Col[0][0] -= (pLc->Col[0][0] != 0);
    pLc->Col[0][1] -= (pLc->Col[0][1] != 0);
    pLc->Col[0][2] -= (pLc->Col[0][2] != 0);
    pLc->L[0] = pLc->L[0] > 100 ? pLc->L[0] - 100 : pLc->L[0];
}

/* Entry 6 of pDie_move_tbl: clears the scene's flags, sets the screen mode again, stops the sound, ends the task. */
void Die_move_end(void) {
    Diedemo.Rno = 0;
    G.System_flg &= ~SYS_CRITICAL_DEATH;
    G.System_flg &= ~SYS_HIDE_PR2;
    G.System_flg &= ~SYS_IN_GAME;
    select_video_mode(gDeathSavedScreenMode);
    Snd_sys_init2();
    Task_exit();
}

/* The camera's orbit: around a model part chosen by the script (R_obj 0: the player's, or the second
   object's with DIEDEMO_PARTNER_DIED; 1: the target's), at Radius and angle Theta (both stepped), the eye's
   height stepped by Addpos; the target eased toward the part (1/30 across, 1/5 in height, 300 above).
   Then the camera is set. */
void Spiral_move(void) {
    DIEDEMO *pDiedemo = &Diedemo;
    RCUT *pRcut;
    MATRIX *pMx;

    pDiedemo->Radius -= pDiedemo->P_radius;
    pRcut = &pDiedemo->Rcut;
    switch (pDiedemo->pCutinfo->R_obj) {
        case 0:
            if (!(pDiedemo->Free2 & DIEDEMO_PARTNER_DIED)) {
                pMx = &G.Player.pSin_parts_ptr[pDiedemo->pCutinfo->R_ptr].Workm;
            } else {
                pMx = &G.pEnemy[1]->pSin_parts_ptr[pDiedemo->pCutinfo->R_ptr].Workm;
            }
            break;
        case 1:
            pMx = &G.Player.pEnemy_ptr->pSin_parts_ptr[pDiedemo->pCutinfo->R_ptr].Workm;
            break;
    }
    pRcut->View_p[1] -= pDiedemo->Addpos;
    pDiedemo->Addpos += pDiedemo->Daddpos;
    pRcut->View_p[0] = pMx->t.x + ((pDiedemo->Radius * rcos(pDiedemo->Theta)) >> 12);
    pRcut->View_p[2] = pMx->t.z - ((pDiedemo->Radius * rsin(pDiedemo->Theta)) >> 12);
    pDiedemo->Theta = (pDiedemo->Theta - pDiedemo->Prad) & 0xFFF;
    pRcut->View_r[0] += (pMx->t.x - pRcut->View_r[0]) / 30;
    pRcut->View_r[2] += (pMx->t.z - pRcut->View_r[2]) / 30;
    pRcut->View_r[1] += (pMx->t.y - 300 - pRcut->View_r[1]) / 5;
    Set_view(pRcut->View_p, pRcut->View_r);
    SetGeomScreen(0xD0);
    gte_set_rot_matrix((u16 (*)[3])GsWSMATRIX.m);
    gte_set_trans_matrix(&GsWSMATRIX);
}
