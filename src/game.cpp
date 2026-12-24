#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "mojidisp.h"
#include "monitor.h"
#include "pad.h"
#include "player.h"
#include "room.h"
#include "sce.h"
#include "snd.h"
#include "title.h"
#include "status.h"
#include "devmenu.h"

s32 gGameUnused[2] = { 0 };

s32 gHiddenObjWorkNo = 255;

s8 gTimerHundredthsDigits[] = {
    0, 3, 6, 1, 4, 7, 2, 5, 9,
};

s8 gSavedItemRandomSeed = -1;

s32 gDoorSceneEnabled = 1;

s32 gMoviesEnabled = 1;

Vtx gUnusedColorBoxVtx[8] = {
    { { { -549, 0, -297 }, 0, { 0, 0 }, { 0xFF, 0, 0, 0 } } },
    { { { 549, 0, -297 }, 0, { 0, 0 }, { 0, 0, 0xFF, 0 } } },
    { { { 549, -3024, -297 }, 0, { 0, 0 }, { 0xFF, 0, 0, 0 } } },
    { { { -549, -3024, -297 }, 0, { 0, 0 }, { 0, 0xFF, 0, 0 } } },
    { { { -549, 0, 297 }, 0, { 0, 0 }, { 0, 0, 0xFF, 0 } } },
    { { { 549, 0, 297 }, 0, { 0, 0 }, { 0xFF, 0, 0, 0 } } },
    { { { 549, -3024, 297 }, 0, { 0, 0 }, { 0, 0, 0xFF, 0 } } },
    { { { -549, -3024, 297 }, 0, { 0, 0 }, { 0xFF, 0, 0, 0 } } },
};

Camera gCamera;
GameLoopState gGameLoop;
s32 gControllerPakEnabled[4];

void game_loop_start_hook(void) {
    game_loop_start_nop();
}

extern char *gBuildStamp;

/* The game's main loop, one turn a frame. It is entered in the middle, at case 3 of gGameLoop.state, and left when
   SYS_IN_GAME is cleared. */
void Game_loop(void) {
    static s32 Stop_bak;
    static s32 gPrevStatusFlags;
    static Vec3i V;
    static Vec3i Kpos;
    static SVECTOR Kofs;
    s16 Time_cnt;
    s16 tick;
    u32 Col;
    Global *pG = &G;

    Title_game_init();
    gBgBuffer1PictureFile = gBgBuffer0PictureFile = -1;
    game_loop_start_hook();
    if (pG->System_flg & SYS_DEMO) {
        gRumbleStopRequested = 1;
    }
    Task_sleep(1);
    Time_cnt = 0;
    tick = 8;
    pG->Stop_flg = 0;
    Stop_bak = 0;
    gStickAsDpadStack *= 2;
    goto state3;

    while (G.System_flg & SYS_IN_GAME) {
        char buf[24];

        if (gPlEmdAreaOverflow != 0) {
            Print8(10, 50, 0, 0, "PL EMD AREA overflow by %d bytes", gPlEmdAreaOverflow);
        }
        // never true: the game has the string and no code for it, so the test's own form is a guess
        if ((u32)gRoomHeapLeftMin < 0) {
            Print8(10, 60, 0, 0, "ROOM AREA overflow by %d bytes", -gRoomHeapLeftMin);
        }
        if (gIsFrameTimeShown != 0) {
            switch (gFrameVblanks) {
            case 0:
            case 1:
            case 2:
                sprintf(buf, "%2d:     ", gScreenMode);
                break;
            case 3:
                sprintf(buf, "%2d:  XXX", gScreenMode);
                break;
            case 4:
                sprintf(buf, "%2d: XXXX", gScreenMode);
                break;
            default:
                sprintf(buf, "%2d:XXXXX", gScreenMode);
                break;
            }
            Print8(200, 20, 0, 0, "%s", buf);
        }
        if (gIsDebugInfoShown != 0) {
            sprintf(buf, "%1x%02x%1x", G.Stage_no + 1, G.Room_no,
                    G.Cut_no);
            Print8(190, 35, 0, 0, buf);
            sprintf(buf, "%s", gBuildStamp);
            Print8(190, 50, 0, 0, buf);
            sprintf(buf, "0x%08x", topmem_get_free_size());
            Print8(190, 65, 0, 0, buf);
            sprintf(buf, "0x%08x", gRoomHeapLeftMin);
            Print8(190, 80, 0, 0, buf);
            sprintf(buf, "0x%08x", gRoomHeapLeftMin);
            Print8(190, 80, 0, 0, buf);
            sprintf(buf, "%04x %04x", gTask1DlPeak, gTask2DlPeak);
            Print8(190, 95, 0, 0, buf);
            sprintf(buf, "%04x", gOt2DlPeak);
            Print8(190, 110, 0, 0, buf);
        }
        gGameLoop.objs_updated = 0;
        if (Main.Padoff_stop_flg != 0) {
            goto next;
        }
        if (G.System_flg & SYS_TIME_UP) {
            if (++Time_cnt == 16) {
                Task_lexecute(1, 3);
                Moji.Mess_flg = 0;
                Time_cnt = -30000;
            }
            goto next;
        }
        if ((G.System_flg & SYS_DEMO) && gGameLoop.state == 0) {
            if (pG->Pdemo_cnt > gGameLoop.demo_frames) {
                pG->Key_idx = gGameLoop.saved_key_idx;
                G.Stop_flg |= STOP_ALL;
                if (Main.demo_skipped != 0) {
                    Fade_set(FADE_BLACK, 0x800, FADE_ALL, 1);
                } else {
                    Fade_set(FADE_BLACK, 0x200, FADE_ALL, 1);
                }
                gGameLoop.state = 2;
            }
        }
        switch (gGameLoop.state) {
        case 1:
            if (Moji.Mess_flg & MESS_ACTIVE) {
                break;
            }
            if (!Fade_status(0)) {
                break;
            }
            G.Stop_flg |= STOP_ALL;
            if (!(G.Status_flg & STATUS_MENU_OPEN) && !(G.System_flg & SYS_SAVE_SCREEN)) {
                G.System_flg |= SYS_DOOR_FADE;
                Bg_set_mode(1, 0);
                pG->Stop_flg = 0;
                Stop_bak = 0;
                G.System_flg |= SYS_HIDE_LETTERBOX;
                Set_door();
                goto resume;
            }
            Fade_set(FADE_BLACK, 0x1800, FADE_ALL, 1);
            gGameLoop.state = 2;
            /* fallthrough */
        case 2:
            if (!Fade_status(0)) {
                break;
            }
            Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
            Fade_adjust(0, 0x7FFF, 0xFFFF, NULL);
            Task_sleep(2);
            if ((G.System_flg & SYS_DEMO) && pG->Pdemo_cnt > gGameLoop.demo_frames) {
                snd_reset_unpinned_voices();
                goto end;
            }
            pG->Stop_flg = 0;
            Stop_bak = 0;
            G.System_flg |= SYS_HIDE_LETTERBOX;
            if (G.Status_flg & STATUS_MENU_OPEN) {
                if (G.System_flg & SYS_OPTIONS) {
                    G.System_flg &= ~SYS_OPTIONS;
                    rumble_clear_all();
                    gRumbleStopRequested = 1;
                    Task_lexecute(1, 4);
                } else {
                    rumble_clear_all();
                    gRumbleStopRequested = 1;
                    Task_lexecute(1, 8);
                    Task_sleep(1);
                }
                Stop_bak = gGameLoop.saved_stop_flg;
                gGameLoop.saved_stop_flg = 0;
                G.Status_flg &= ~STATUS_NO_MENU;
                G.Status_flg &= ~STATUS_MENU_OPEN;
            } else if (G.System_flg & SYS_SAVE_SCREEN) {
                G.System_flg &= ~SYS_SAVE_SCREEN;
                Task_lexecute(1, 2);
                Stop_bak = gGameLoop.saved_stop_flg;
                gGameLoop.saved_stop_flg = 0;
                Task_sleep(1);
                gGameLoop.state = 3;
                G.System_flg &= ~SYS_LOAD_SCREEN;
                goto state3;
            }
            Task_sleep(1);
            gGameLoop.state = 3;
            /* fallthrough */
        case 3:
        state3:
            pG->pEm = (ENEMY_WORK *)&pG->Player;
            *(s32 *)&pG->Player.Routine_0 = 0;
            Player_move((ENEMY_WORK *)&pG->Player);
        resume:
            Stop_bak |= pG->Stop_flg;
            G.System_flg &= ~SYS_HIDE_LETTERBOX;
            G.Stop_flg |= STOP_CONTROLS | STOP_SCRIPTS | STOP_OBJECTS | STOP_ENEMIES | STOP_PARTNER | STOP_PLAYER |
                0x4000000;
            if (!is_fade_in_deferred()) {
                Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
            }
            if (G.System_flg & SYS_4TH_SURVIVOR) {
                if (pG->Stage_no == 0 && pG->Room_no == 0x1C) {
                    if (Time_cnt == 0) {
                        Time_cnt = 29;
                        pG->Count_down_timer--;
                    } else {
                        Time_cnt--;
                    }
                    tick = Time_cnt;
                }
            }
            gGameLoop.state = 5;
            break;
        case 4:
            gGameLoop.state = 5;
            G.Stop_flg |= STOP_ALL;
            break;
        case 5:
            if (Fade_status(0)) {
                break;
            }
            pG->Stop_flg = Stop_bak;
            gGameLoop.state = 0;
            break;
        case 6:
            while (gGameLoop.state == 6) {
                Task_sleep(1);
            }
            break;
        case 7:
            Task_execute(1, Windows);
            gGameLoop.state = 0;
            goto frame_end;
        }
        if (!(G.Status_flg & STATUS_FREEZE)) {
            ENEMY_WORK *pEm;
            ENEMY_WORK **ppEm;
            s32 x;
            s32 z;
            ENEMY_WORK *pPl;

            if (G.Status_flg & STATUS_COUNTDOWN) {
                Col = 1;
                if (G.System_flg & SYS_4TH_SURVIVOR) {
                    if (Time_cnt >= 30 || !(gPrevStatusFlags & STATUS_COUNTDOWN)) {
                        Time_cnt = 0;
                        tick = 0;
                        pG->Count_down_timer++;
                    }
                    Print14(0x68, 0x20, 0, 2, "%2d^%d%d=%d%d", (s16)pG->Count_down_timer / 60,
                                         (s16)pG->Count_down_timer % 60 / 10,
                                         (s16)pG->Count_down_timer % 60 % 10, Time_cnt / 3,
                                         gTimerHundredthsDigits[(tick % 9)]);
                    if ((s16)pG->Count_down_timer == 0x176F && Time_cnt == 0x1B) {
                        tick = 8;
                    } else if (gGameLoop.state == 0 && Fade_status(0)) {
                        if (pG->Stage_no != 0 || pG->Room_no != 0x1C) {
                            tick = ++Time_cnt;
                        }
                    }
                } else {
                    if (Time_cnt >= 30 || !(gPrevStatusFlags & STATUS_COUNTDOWN)) {
                        Time_cnt = 0;
                        tick = 8;
                        pG->Count_down_timer--;
                    }
                    if ((s16)pG->Count_down_timer < 60) {
                        Col = 2;
                    }
                    if ((s16)pG->Count_down_timer >= 0) {
                        Print14(0x68, 0x20, Col, 2, "%2d^%d%d=%d%d",
                                             (s16)pG->Count_down_timer / 60,
                                             (s16)pG->Count_down_timer % 60 / 10,
                                             (s16)pG->Count_down_timer % 60 % 10, 9 - (Time_cnt / 3),
                                             tick);
                    } else {
                        Print14(0x68, 0x20, 2, 0, " 0^00=00");
                    }
                    if ((s16)pG->Count_down_timer < 0) {
                        if (gGameLoop.state == 0 && Fade_status(0) && !Task_status(1)) {
                            tick = 0;
                            G.Status_flg &= ~STATUS_COUNTDOWN;
                            G.System_flg |= SYS_TIME_UP;
                            Time_cnt = 0;
                        }
                        goto next;
                    }
                    if (gGameLoop.state == 0 && Fade_status(0)) {
                        tick -= 3;
                        Time_cnt++;
                        if (tick <= 0) {
                            tick = 8;
                        }
                    }
                }
            }
            gPrevStatusFlags = pG->Status_flg;
            if (pG->Front_func != NULL) {
                pG->Front_func();
            }
            if (!(G.Status_flg & STATUS_CUT_LOCKED)) {
                Cut_check(0);
            }
            Sce_scheduler();
            if (!Task_status(1) && !Main.bg_changed && !gGameLoop.state &&
                !(G.Status_flg & STATUS_NO_MENU) && !(G.Stop_flg & STOP_CONTROLS) &&
                !pG->Player.Damage_cnt && !(G.System_flg & (SYS_MOVIE | SYS_PL_DEAD))) {
                if ((G.Padd1_trg & PADD_C_UP) && !(G.Status_flg & STATUS_MENU_OPEN)) {
                    G.System_flg |= SYS_OPTIONS;
                    G.Status_flg |= STATUS_MENU_OPEN;
                }
                if ((G.Key_trg & KEY_STATUS) && !(G.Status_flg & STATUS_SCENE)) {
                    G.Status_flg |= STATUS_MENU_OPEN;
                }
                if ((G.Padd1_trg & PADD_C_LEFT) && !(G.Status_flg & STATUS_SCENE)) {
                    G.Status_flg |= STATUS_MENU_OPEN;
                    St.St_type = 3;
                }
                if (G.Status_flg & STATUS_MENU_OPEN) {
                    G.Status_flg |= STATUS_NO_MENU;
                    gGameLoop.saved_stop_flg = pG->Stop_flg;
                    gGameLoop.state = 1;
                    G.Stop_flg |= STOP_ALL;
                    if (St.St_type != 2) {
                        Snd_se_stad(0x04060000, NULL);
                    }
                    goto next;
                }
            }
            game_main_loop_stub();
            pPl = (ENEMY_WORK *)&pG->Player;
            gGameLoop.objs_updated |= 1;
            pG->Room_enemy_flg = (u8)pG->Room_enemy_flg;
            for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++) {
                pEm = *ppEm;
                pG->pEm = pEm;
                if ((pEm->Be_flg & EM_BE_ACTIVE) && !(pEm->Type & EM_TYPE_STOPPED)) {
                    x = pEm->M.t.x - pPl->M.t.x;
                    z = pEm->M.t.z - pPl->M.t.z;
                    pEm->L_pl = SquareRoot0(x * x + z * z);
                    pG->Em_move_tbl[pEm->Id - 0x10](pEm);
                }
            }
            pG->pEm = pEm = (ENEMY_WORK *)&pG->Player;
            if (!(pEm->Type & EM_TYPE_STOPPED)) {
                Player_move(pEm);
                Oba_ck_em2(pEm);
                Sca_ck_em(pEm, SCA_ID_STOPS_PLAYER);
                Set_front_pos(pEm);
                V.x = pEm->Fpos_x;
                V.z = pEm->Fpos_z;
                pEm->Sca_info.w |= Sca_ck_hit(&V, 0x1C2, 1 << pEm->nFloor, SCA_ID_STOPS_PLAYER) << 16;
            }
            Om_move();
            Sce_at();
            if (pG->Back_func != NULL) {
                pG->Back_func();
            }
        }
        if ((G.System_flg & SYS_PL_DEAD) && !Task_status(1) && !Main.bg_changed) {
            Task_lexecute(1, 3);
            G.System_flg &= ~SYS_PL_DEAD;
        }
    next:
        if (G.Status_flg & STATUS_MIRROR) {
            Mirror_matrix_set();
        }
        if (!(G.System_flg & SYS_HIDE_PR2)) {
            room_draw_pr2_images();
        }
        if (gGameLoop.flash_flags & FLASH_ON) {
            Gun_light_set();
        }
        cam_write_view_dl(NULL);
        {
            ENEMY_WORK *pEm;
            ENEMY_WORK **ppEm;

            for (ppEm = pG->pEnemy; ppEm != pG->ppEnemy_end; ppEm++) {
                KAGE_WORK *pKage;

                pEm = *ppEm;
                pG->pEm = pEm;
                if (pEm->Work_no == gHiddenObjWorkNo || !(pEm->Be_flg & EM_BE_ACTIVE)) {
                    continue;
                }
                pKage = pEm->pKage_work;
                if (pEm == (ENEMY_WORK *)&pG->Player) {
                    Kofs.x = pEm->Kage_ofs;
                    Kofs.z = 0;
                    Rot_vector(pEm->Cdir.y, &Kofs, &Kofs);
                    Kpos.x = pKage->pPos->x + Kofs.x;
                    Kpos.y = pKage->pPos->y;
                    Kpos.z = pKage->pPos->z + Kofs.z;
                    pEm->Ground = Sca_get_ground(&Kpos, 0, pEm->Sc_id << 8, 0);
                } else {
                    pEm->Ground = Sca_get_ground(pKage->pPos, 0, pEm->Sc_id << 8, 0);
                }
                if (pEm->pTbefore_func != NULL) {
                    pEm->pTbefore_func(pEm);
                }
                Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, &pEm->M.t);
                if (G.Status_flg & STATUS_MIRROR) {
                    Mirror_trans(pEm);
                }
                // both arms the same in the game: the second test shows only in its registers (one call: 135 differ)
                if (pEm == (ENEMY_WORK *)&pG->Player) {
                    MulKage(pKage, pEm->Ground + 2, pEm->Cdir.y, (pEm->Be_flg & EM_BE_NO_SHADOW) >> 9);
                } else {
                    MulKage(pKage, pEm->Ground + 2, pEm->Cdir.y, (pEm->Be_flg & EM_BE_NO_SHADOW) >> 9);
                }
                if (pEm->pTafter_func != NULL) {
                    pEm->pTafter_func(pEm);
                }
                pEm->Old_x = pEm->M.t.x;
                pEm->Old_y = pEm->M.t.y;
                pEm->Old_z = pEm->M.t.z;
                pEm->Old_x2 = pEm->Atd[0].X;
                pEm->Old_y2 = pEm->Atd[0].Y;
                pEm->Old_z2 = pEm->Atd[0].Z;
            }
        }
        Om_trans();
        cam_draw_render_queue();
        if (gGameLoop.flash_flags != 0) {
            Gun_light_reset();
        }
        frame_build_display_list();
        if (gGameLoop.objs_updated != 0) {
            Esp_move();
        }
        Prim_trans();
        Kage_work_sort();
        Scr_effect();
    frame_end:
        if (G.System_flg & SYS_ENDING) {
            Bg_set_mode(2, 1);
        }
        Task_sleep(1);
        if (G.System_flg & SYS_ENDING) {
            Task_lchain(6);
        }
    }
    if (!(G.System_flg & SYS_4TH_SURVIVOR) && !(G.Status_flg & STATUS_SCENARIO_B) &&
        (G.System_flg & (SYS_NEW_GAME | 0x80)) == SYS_NEW_GAME && !Flg_ck(pG->Common_flg, COMMON_FLG_HALL_ENTERED) &&
        pG->Save_cnt == 0) {
        G.System_flg |= 0x80;
    }
end:
    rumble_clear_all();
    Bg_set_mode(2, 1);
    gStickAsDpadStack >>= 1;
    if ((G.System_flg & SYS_DEMO) && Main.demo_skipped == 0) {
        Init_global();
        Main.Pollhost_flg = 0;
        G.System_flg |= SYS_OPENING_MOVIE;
        Task_execute(1, game_loop_exit_wait_task);
        Task_chain(gGameBssEnd);
    } else {
        Main.demo_skipped = 1;
        Init_global();
        Task_chain(gGameBssEnd);
    }
}

void game_loop_exit_wait_task(void) {
    while (Main.Pollhost_flg == 0) {
        Task_sleep(1);
    }
    Main.Pollhost_flg = 0;
    Task_exit();
}

/* Takes the player through a door: the door scene on task 1 (when it is on), the player's place, floor and cut from
   pSce_aot_on, a new stage's files if the stage changes, the room, then waits for the scene to end. */
void Set_door(void) {

    rumble_clear_all();
    while (G.System_flg & SYS_DOOR_FADE) {
        Task_sleep(1);
    }
    if (gDoorSceneEnabled != 0) {
        gDoorSoundsLoaded = 0;
        Task_execute(1, Door_main);
    }
    Task_sleep(1);
    G.Player.M.t.x = G.Player.Sca_old_x = G.Player.Old_x = G.pSce_aot_on->Next_pos_x;
    G.Player.M.t.y = G.Player.Old_y = G.pSce_aot_on->Next_pos_y;
    G.Player.M.t.z = G.Player.Sca_old_z = G.Player.Old_z = G.pSce_aot_on->Next_pos_z;
    G.Player.Cdir.y = G.pSce_aot_on->Next_cdir_y;
    G.Player.nFloor = G.pSce_aot_on->Next_nfloor;
    G.Player.Ground = -(G.Player.nFloor * 0x708);
    set_camera_cut(G.pSce_aot_on->Next_cut);
    G.Room_no_old = G.Room_no + (G.Stage_no + 1) * 0x100;
    G.Room_no = G.pSce_aot_on->Next_room;
    if (G.Stage_no != G.pSce_aot_on->Next_stage) {
        G.Stage_no = G.pSce_aot_on->Next_stage;
        Set_stage();
    }
    Snd_bgm_ck();
    Kage_work_init();
    Set_room();
    while (G.System_flg & SYS_DOOR_SCENE) {
        Task_sleep(1);
    }
    Cut_change(G.Cut_no);
    player_update_cam_yaw();
    Bg_set_mode(0, 0);
    Cut_check(1);
    Main.bg_changed = 1;
    Task_sleep(1);
    if (G.Status_flg & 0x400000) {
        G.Status_flg &= ~0x400000;
    }
}

/* Turns light 2 of the current cut into the flash of a shot for this frame, full then half as bright, at the
   player's front unless FLASH_OWN_LIGHT is in flash_flags; the light it covers is kept in saved_light. */
void Gun_light_set(void) {
    SVECTOR v;
    LIGHT_CUT_DATA *pLight;

    pLight = &G.pRoom->pLight[G.Cut_no];
    Memcpy((u8 *)&gGameLoop.saved_light, (u8 *)pLight, sizeof(LIGHT_CUT_DATA));
    pLight->Mode[2] = 0;
    pLight->L[2] = 1;
    if (!(gGameLoop.flash_flags & FLASH_OWN_LIGHT)) {
        v.x = 0x4B0;
        v.y = 0;
        v.z = 0;
        Rot_vector(G.Player.Cdir.y, &v, &v);
        gGameLoop.flash_y = -0x960;
        gGameLoop.flash_r = 0xFF;
        gGameLoop.flash_g = 0xE6;
        gGameLoop.flash_b = 0xA0;
        gGameLoop.flash_x = G.Player.M.t.x + v.x;
        gGameLoop.flash_z = G.Player.M.t.z + v.z;
    }
    switch (gGameLoop.flash_frame) {
    case 0:
        if (pLight->Col[2][0] < gGameLoop.flash_r) {
            pLight->Col[2][0] = gGameLoop.flash_r;
        }
        if (pLight->Col[2][1] < gGameLoop.flash_g) {
            pLight->Col[2][1] = gGameLoop.flash_g;
        }
        if (pLight->Col[2][2] < gGameLoop.flash_b) {
            pLight->Col[2][2] = gGameLoop.flash_b;
        }
        gGameLoop.flash_frame++;
        break;
    case 1:
        if (pLight->Col[2][0] < (gGameLoop.flash_r >> 1)) {
            pLight->Col[2][0] = gGameLoop.flash_r >> 1;
        }
        if (pLight->Col[2][1] < (gGameLoop.flash_g >> 1)) {
            pLight->Col[2][1] = gGameLoop.flash_g >> 1;
        }
        if (pLight->Col[2][2] < (gGameLoop.flash_b >> 1)) {
            pLight->Col[2][2] = gGameLoop.flash_b >> 1;
        }
        gGameLoop.flash_frame++;
        break;
    }
    pLight->Pos[2][0] = gGameLoop.flash_x;
    pLight->Pos[2][1] = gGameLoop.flash_y;
    pLight->Pos[2][2] = gGameLoop.flash_z;
    pLight->L[2] = 0x1770;
}

/* Puts saved_light back into the room's light table for the current cut, then clears the flash's flags and frame once
   its two frames are done. */
void Gun_light_reset(void) {
    Memcpy((u8 *)&G.pRoom->pLight[G.Cut_no],
                         (u8 *)&gGameLoop.saved_light, sizeof(LIGHT_CUT_DATA));
    if (gGameLoop.flash_frame >= 2) {
        gGameLoop.flash_flags = 0;
        gGameLoop.flash_frame = 0;
    }
}

void item_random_seed_save_or_restore(void) {
    if (gSavedItemRandomSeed == -1) {
        gSavedItemRandomSeed = G.options >> 4;
    } else {
        G.options = (G.options & (OPTION_BLOOD_COLOR_MASK | OPTION_VIOLENCE_MASK)) |
            ((gSavedItemRandomSeed & 0xF) << 4);
    }
}

void game_loop_start_nop(void) {

}

s32 is_fade_in_deferred(void) {
    return Flg_ck(G.Common_flg, COMMON_FLG_FADE_IN_AFTER_MOVIE) != 0;
}
