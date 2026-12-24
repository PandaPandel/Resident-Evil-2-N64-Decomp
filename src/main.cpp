#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "jpeg.h"
#include "cont_thread.h"
#include "draw.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "mojidisp.h"
#include "monitor.h"
#include "movie.h"
#include "mpeg2dec.h"
#include "pad.h"
#include "pad_history.h"
#include "player.h"
#include "room.h"
#include "sched.h"
#include "snd.h"

Global G;

s32 gMainUnused[2] = { 0 };

MATRIX gIdentityMatrix = { { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } }, { 0, 0, 0 } };

s16 gIdentityRotation[3][3] = {
    { 4096, 0, 0 },
    { 0, 4096, 0 },
    { 0, 0, 4096 },
};

MATRIX LIGHTMATRIX = { 0 };

MATRIX COLORMATRIX = { 0 };

TILE Curtain[2][2] = {
    {
        { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0, 0x140, 0x18 } } },
        { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0, 0x140, 0x18 } } },
    },
    {
        { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0xD8, 0x140, 0x18 } } },
        { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0xD8, 0x140, 0x18 } } },
    },
};

s32 gMainUnusedPair[2] = {
    131071, -65536,
};

s32 gTopmemFreeSize = 0;

s32 gTask1DlPeak = -1;

s32 gTask2DlPeak = -1;

s32 gOt2DlPeak = -1;

u8 gIsDlPeakMeasured = 0;

s32 gRumbleInitRequested = 0;

s32 gRumbleStopRequested = 0;

s32 gFramesSinceRumbleInit = 0;

s32 gLastFrameVblankCount = 0;

s32 gFrameVblanks = 0;

s32 gRequestedBgPictureFile = 0;

s32 gRequestedVideoMode = -1;

s32 gRoomDepthRedrawRequested = 0;

s32 gIsBgPictureEnabled = 1;

s32 gIsRoomDepthEnabled = 1;

s32 gBgBuffer0PictureFile = -1;

s32 gBgBuffer1PictureFile = -1;

s32 gBgBuffer0VideoMode = -1;

s32 gBgBuffer1VideoMode = -1;

s32 gNextBgBuffer;
s32 gBgBufferRecomputeRequested;
MATRIX GsWSMATRIX;
MATRIX GsMWSMATRIX;
MAIN_WORK Main;
s32 gBgPictureFile;
s32 gVideoMode;
s32 gMovieLastFrameBuffer;
s32 gMainUnusedBss;

void game_restart(void) {
    G.Padd1 = 0;
    sched_wait_slot1_done(0);
    sched_wait_frames(0);
    Bg_set_mode(2, 1);
    Task_kill(0);
    Task_kill(1);
    Snd_sys_init2();
    snd_reset_state();
    Init_global();
    Main.Curtain_kido = 0;
    Moji_mode_init();
    Trans_pointer_set();
    gBootHeapStart = 0;
    Task_lexecute(0, 1);
}

/* The frame: resets the display lists' heads, runs the pause screen or the game, then
   Swap_Cbuff sends the frame. */
void game_run_frame(void) {
    MAIN_WORK *c = &Main;
    Global *g = &G;
    s32 n;

    if (gIsDlPeakMeasured != 0) {
        n = G.task1_gdl - G.task1_dl;
        if (gTask1DlPeak < n) {
            gTask1DlPeak = n;
        }
        n = G.task2_gdl - G.task2_dl;
        if (gTask2DlPeak < n) {
            gTask2DlPeak = n;
        }
        n = G.pOt2 - G.ot2_dl;
        if (gOt2DlPeak < n) {
            gOt2DlPeak = n;
        }
    }
    G.task1_gdl = G.task1_dl;
    G.task2_gdl = G.task2_dl;
    G.pOt2 = G.ot2_dl;
    if (G.System_flg & SYS_RESET) {
        game_restart();
        return;
    }
    if (G.System_flg & SYS_IN_GAME) {
        MAIN_WORK *p = &Main;

        if (p->bg_changed == 0 && gGameLoop.state == 0 && !(G.Stop_flg & STOP_CONTROLS) &&
            !(G.System_flg & (SYS_MOVIE | SYS_DEMO | SYS_ENDING | SYS_DOOR_SCENE)) && !(G.Status_flg & (STATUS_SCENE |
                STATUS_CUT_CHANGED)) &&
            p->skip_pad_set != 0) {
            if (c->Padoff_stop_flg < 2) {
                if (c->Padoff_stop_flg == 0) {
                    Print14(0x87, 0x6B, 0, MESS_ATTR_PROPORTIONAL, "Paused");
                }
                c->Padoff_stop_flg++;
                if (p->skip_pad_set != 0) {
                    snd_bgm_pause(0);
                    goto play;
                }
                goto run;
            } else {
                u16 held;
                u16 prev;

                prev = p->pause_held;
                p->pause_pressed = prev;
                held = ~((g->pad1_raw.b[2] << 8) | g->pad1_raw.b[3]);
                prev ^= held;
                p->pause_held = held;
                p->pause_pressed = held & prev;
                if (p->pause_pressed & PADD_PS_START) {
                    snd_bgm_pause(1);
                    p->skip_pad_set = 0;
                }
                gRumbleLevels[1] = 0;
                gRumbleLevels[0] = 0;
                sched_wait_frames(0);
                sched_wait_swap();
                return;
            }
        }
    }
    c->Padoff_stop_flg = 0;
    if (Main.skip_pad_set == 0) {
    run:
        Pad_set();
    }
    Main.skip_pad_set = 0;
play:
    Trans_pointer_set();
    Moji_mode_init();
    gTopmemFreeSize = topmem_get_free_size();
    Scheduler();
    if (gRumbleStopRequested != 0) {
        rumble_request_stop(0);
        gFramesSinceRumbleInit = 0;
        gRumbleInitRequested = 0;
        gRumbleStopRequested = 0;
    } else if (gRumbleInitRequested != 0) {
        if (gFramesSinceRumbleInit > 0) {
            rumble_request_init(0);
            gFramesSinceRumbleInit = 0;
        }
        gRumbleInitRequested = 0;
    }
    gFramesSinceRumbleInit++;
    g->Status_flg &= ~(STATUS_CUT_CHANGED | STATUS_ACTION);
    if (G.System_flg & SYS_DOOR_FADE) {
        if (Fade_status(0) != 0) {
            Fade_adjust(0, 0x1F, 0x08080800, NULL);
            Main.fades[0].T[0].rgba.w = 0x08080810;
            sched_set_swap_enabled(0);
        }
        prim_reset_state_cache();
        G.pOt2 = prim_draw_fill_rect(G.pOt2, c->fades[0].T);
        c->fades[0].Kido -= 2;
        if (c->fades[0].Kido < 0) {
            G.System_flg &= ~SYS_DOOR_FADE;
            sched_set_swap_enabled(1);
        }
        Swap_Cbuff();
        return;
    }
    Moji_trans_main();
    Swap_Cbuff();
    Cd_system_control();
}

void Init_system(void) {
    MAIN_WORK *pMain = &Main;
    Global *pG = &G;

    cam_reset_view();
    Init_scheduler();
    Cd_init();
    pG->System_flg |= SYS_ENGLISH;
    pG->options = 0;
    Init_global();
    pG->Cbuf_id = 0;
    Volume_Bgm = Volume_Se = 100;
    pG->Sound_mode = 0;
    pMain->Key_idx = 0;
    pMain->rect_xy = 0;
    pMain->rect_wh = 0x14000F0;
    snd_apply_master_volume(1);
    snd_clear_songs();
    Moji_init();
    Trans_work_init();
    Task_execute(0, (void *)Init_main);
}

/* Called by nothing: ends the task it runs on. */
void InitGeom_func(void) {
    Task_exit();
}

void play_intro_logos(void);

/* The first task: sound, screen and the four fades set up, then the pictures before the title on task 1. When they
   set Pollhost_flg it chains to entry 1 of Ld_task_tbl. */
void Init_main(void) {
    s32 i;
    s32 j;
    MAIN_WORK *c = &Main;

    Snd_sys_init();
    cam_reset_view();
    Vram_clr(0, 0, 0x400, 0x200);
    Bg_set_mode(2, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            c->fades[i].T[j].box.s.x = 0;
            c->fades[i].T[j].box.s.y = 0;
            c->fades[i].T[j].box.s.w = 0x140;
            c->fades[i].T[j].box.s.h = 0xF0;
            prim_set_rgb_rect(&c->fades[i].T[j], 0, 0, 0);
        }
    }
    load_cut_kind_table();
    Task_sleep(1);
    tim_load((s32)(gWorkHeap + 0xF400), &gFontTex, 0x14D3, 0);
    Main.Pollhost_flg = 0;
    Task_execute(1, (void *)play_intro_logos);
    while (Main.Pollhost_flg == 0) {
        Task_sleep(1);
    }
    G.System_flg |= SYS_OPENING_MOVIE;
    Task_lchain(1);
}

/* marks slot `id` busy with interrupts off, runs fn, then sets the slot to `state` */
void frame_stage_run(s32 id, void (*fn)(void), s32 state) {
    s32 mask;

    mask = __osDisableInt();
    gSchedBuildSlot = id;
    gSchedSlotStates[id] = 1;
    __osRestoreInt(mask);
    fn();
    mask = __osDisableInt();
    gSchedSlotStates[id] = state;
    __osRestoreInt(mask);
}

void frame_stage_set_current_10(void) {
    gSchedBuildSlot = 0xA;
}

void frame_stage_set_status(s32 stage, s32 status) {
    s32 mask = __osDisableInt();

    gSchedSlotStates[stage] = status;
    __osRestoreInt(mask);
}

void request_framebuffer_swap(void) {
    s32 framebuffer;

    if (gIsDrawingToFrameBuffer0 == 0) {
        framebuffer = gSecondFramebuffer;
    } else {
        framebuffer = gFrameBuffer0;
    }
    sched_swap_buffer(framebuffer);
}

void request_framebuffer_swap_if_slot1_done(void) {
    s32 framebuffer;

    if (gSchedFrameCount == gSchedSlot1DoneFrame) {
        if (gIsDrawingToFrameBuffer0 == 0) {
            framebuffer = gSecondFramebuffer;
        } else {
            framebuffer = gFrameBuffer0;
        }
        sched_swap_buffer(framebuffer);
    }
}

void request_background_picture(s32 file_id) {
    gRequestedBgPictureFile = file_id;
}

void set_screen_scale(s32 width, s32 height, s32 border_left, s32 border_right, s32 border_top, s32 border_bottom) {
    gScreenScaleX = (f32)((f64)(f32)((width - border_left) - border_right) / 320.0);
    gScreenScaleY = (f32)((f64)(f32)((height - border_top) - border_bottom) / 240.0);
}

void select_video_mode(s32 id) {
    u32 area = gFrameBufWidth * gFrameBufHeight;

    while (area < ((gScreenModes[id].width - gScreenModes[id].border_right - gScreenModes[id].border_left) *
                        (gScreenModes[id].height - gScreenModes[id].border_bottom - gScreenModes[id].border_top))) {
        id--;
    }
    gRequestedVideoMode = id;
    set_screen_scale(gScreenModes[id].width, gScreenModes[id].height, gScreenModes[id].border_left,
                         gScreenModes[id].border_right, gScreenModes[id].border_top, gScreenModes[id].border_bottom);
}

void request_room_depth_redraw(void) {
    gRoomDepthRedrawRequested = 1;
}

void request_bg_buffer_recompute(void) {
    gBgBufferRecomputeRequested = 1;
}

void update_background_picture(void) {
    MAIN_WORK *c = &Main;
    u8 saved[2];
    u16 room;
    s32 n;

    if (c->Bg_mode == 0 || c->Bg_mode == 3) {
        room = gRoomCutPictures[G.Stage_no][G.Room_no]
                                [G.Cut_no];
        if (room == 0x1112 || room == 0x14AA) {
            c->Bg_mode = 3;
        } else {
            c->Bg_mode = 0;
        }
        if (Main.bg_changed != 0) {
            sched_wait_slot2_done(0);
            sched_wait_slot3_done(0);
            saved[0] = gRumbleLevels[0];
            saved[1] = gRumbleLevels[1];
            gRumbleLevels[1] = 0;
            gRumbleLevels[0] = 0;
            cut_request_bg_image();
            gRumbleLevels[0] = saved[0];
            gRumbleLevels[1] = saved[1];
        }
    }
    if (gRequestedVideoMode != -1) {
        screen_select_mode(gRequestedVideoMode);
        gVideoMode = gRequestedVideoMode;
        gRequestedVideoMode = -1;
    }
    if (gRequestedBgPictureFile != 0) {
        if (gRequestedBgPictureFile == gBgBuffer0PictureFile && gVideoMode == gBgBuffer0VideoMode) {
            bg_set_frame_image(gBgImageBuffer0);
            gBgPictureFile = gRequestedBgPictureFile;
            gRequestedBgPictureFile = 0;
        }
        if (gRequestedBgPictureFile == gBgBuffer1PictureFile && gVideoMode == gBgBuffer1VideoMode) {
            bg_set_frame_image(gBgImageBuffer1);
            gBgPictureFile = gRequestedBgPictureFile;
            gRequestedBgPictureFile = 0;
        }
    }
    if ((gRequestedBgPictureFile != 0 && gIsBgPictureEnabled != 0) || gBgBufferRecomputeRequested != 0) {
        sched_wait_slot3_done(0);
        if (gBgBufferRecomputeRequested != 0) {
            s32 bytes;

            gBgBufferRecomputeRequested = 0;
            bytes = gFrameBufWidth * gFrameBufHeight * 2;
            gBgDepthImage = (s32)gBgImageBuffer0 - bytes;
            gDepthBuffer = gSecondFramebuffer + bytes;
        }
    }
    if (gRequestedBgPictureFile != 0 && gIsBgPictureEnabled != 0) {
        switch ((u32)gRequestedBgPictureFile) {
        case 0xFDB:
            jpeg_decode_to_buffer(gBgImageBuffer0, 0xFDB);
            gBgBuffer0PictureFile = gRequestedBgPictureFile;
            gBgBuffer0VideoMode = gVideoMode;
            bg_set_frame_image(gBgImageBuffer0);
            if (osMemSize <= 0x7FFFFF) {
                u64 *bar = (u64 *)((s32)gBgImageBuffer0 + gScreenWidth * (gScreenHeight - 50) * 2);
                s32 count = (gScreenWidth * 100) >> 3;
                s32 end = -1;

                count--;

                while (count != end) {
                    *bar++ = 0x10001;
                    count--;
                }
            }
            break;
        case 0x1112:
            jpeg_decode_to_buffer((void *)((s32)gBgImageBuffer0 - gScreenWidth * gScreenHeight * 2), 0x1113);
            jpeg_decode_to_buffer(gBgImageBuffer0, gRequestedBgPictureFile);
            gRoomDepthRedrawRequested = 0;
            gBgBuffer1PictureFile = -1;
            n = gFrameBufWidth * gFrameBufHeight * 2;
            gBgBuffer0PictureFile = -1;
            gBgDepthImage = (s32)gBgImageBuffer0 - n;
            gDepthBuffer = gSecondFramebuffer + n;
            bg_set_frame_image(gBgImageBuffer0);
            break;
        case 0x14AA:
            jpeg_decode_to_buffer((void *)((s32)gBgImageBuffer0 - gScreenWidth * gScreenHeight * 2), 0x14AB);
            jpeg_decode_to_buffer(gBgImageBuffer0, gRequestedBgPictureFile);
            n = gFrameBufWidth * gFrameBufHeight * 2;
            gRoomDepthRedrawRequested = 0;
            gBgDepthImage = (s32)gBgImageBuffer0 - n;
            gDepthBuffer = gSecondFramebuffer + n;
            bg_set_frame_image(gBgImageBuffer0);
            break;
        default: {
            s32 old = (s32)gBgImageBuffer0;

            gBgDepthImage = gSecondFramebuffer + gFrameBufWidth * gFrameBufHeight * 2;
            gDepthBuffer = old - gFrameBufWidth * gFrameBufHeight * 2;
            if (gNextBgBuffer == 0) {
                jpeg_decode_to_buffer(gBgImageBuffer0, gRequestedBgPictureFile);
                gBgBuffer0PictureFile = gRequestedBgPictureFile;
                gBgBuffer0VideoMode = gVideoMode;
                bg_set_frame_image(gBgImageBuffer0);
            } else {
                jpeg_decode_to_buffer(gBgImageBuffer1, gRequestedBgPictureFile);
                gBgBuffer1PictureFile = gRequestedBgPictureFile;
                gBgBuffer1VideoMode = gVideoMode;
                bg_set_frame_image(gBgImageBuffer1);
            }
            if (gBgImageBuffer1 != NULL) {
                gNextBgBuffer ^= 1;
            }
            break;
        }
        }
        gBgRedrawRequested = 1;
        gBgPictureFile = gRequestedBgPictureFile;
        gRequestedBgPictureFile = 0;
    }
    if (gRoomDepthRedrawRequested != 0 && gIsRoomDepthEnabled != 0) {
        sched_wait_slot2_done(0);
        {
            u64 *w = (u64 *)gBgDepthImage;
            s32 count = (gFrameBufWidth * gFrameBufHeight * 2) >> 3;

            count--;
            while (count != -1) {
                *w++ = 0xFFFDFFFDFFFDFFFDLL;
                count--;
            }
        }
        room_draw_pr2_depth(1);
        gRoomDepthRedrawRequested = 0;
    }
}

void frame_build_display_list(void) {
    s32 mask;

    update_background_picture();
    gfx_build_task1_dl();
    mask = __osDisableInt();
    gSchedSlotStates[0] = 4;
    sched_perf_timer(0, 0, 2);
    gSchedBuildSlot = 1;
    sched_perf_timer(1, 0, 1);
    gSchedSlotStates[gSchedBuildSlot] = 1;
    __osRestoreInt(mask);
    sched_start_next_task();
}

/* Makes a camera cut the current one: the old one kept, a change flagged (Main.bg_changed and STATUS_CUT_CHANGED),
   and its Ccut_serach entry looked up. */
void set_camera_cut(s32 Cut_no) {
    Global *g = &G;

    g->Cut_no_old = g->Cut_no;
    if (g->Cut_no != Cut_no) {
        g->Cut_no = Cut_no;
        Main.bg_changed = 1;
        g->Status_flg |= STATUS_CUT_CHANGED;
    }
    g->Cccut = Ccut_serach(g->Cut_no);
}

/* Ends the frame: builds the four graphics tasks' lists (the first one only if frame_build_display_list has not
   run), starts them through the scheduler, waits out Main.vsync_wait frames and flips Cbuf_id.
   FAKE, the do-while round the first sched_perf_timer call: cse ends its first pass's block at the loop
   end note, so only the high half of gSchedSlotStates's address and the constant 1 are carried to the last two
   stores, as in the game (without it: 21 instructions differ). The block may end at any call from here to
   sched_wait_swap: a do-while round gfx_build_task2_dl, the count under the interrupt mask, sched_start_next_task or
   the two waits is the same code. A switch, an else, a goto, or either test, the count, the slot-wait test or the last
   stores in an inline function do not end it (17 to 27 differ). As a macro, at every place it is called, only
   gfx_build_task2_dl, frame_stage_set_current_10 and sched_wait_swap could hold it; the timer, the slot waits,
   sched_wait_frames, sched_start_next_task and frame_stage_set_status could not. */
void Swap_Cbuff(void) {
    MAIN_WORK *pMain = &Main;
    Global *pG = &G;
    s32 mask;

    if (gSchedSlotStates[0] == 1) {
        frame_build_display_list();
    }
    if (!(pG->System_flg & SYS_DOOR_FADE)) {
        System_trans();
    }
    do {
        sched_perf_timer(1, 0, 2);
    } while (0);
    gfx_build_task2_dl();
    if (!(pG->System_flg & SYS_MOVIE)) {
        pMain->bg_changed = 0;
    }
    frame_stage_set_current_10();
    if (gSchedFrameCount != 0) {
        sched_wait_slot2_done(0);
        sched_wait_slot3_done(0);
    }
    mask = __osDisableInt();
    gSchedFrameCount++;
    __osRestoreInt(mask);
    frame_stage_set_status(1, 4);
    sched_start_next_task();
    sched_perf_timer(2, 0, 1);
    frame_stage_run(2, gfx_build_task3_dl, 4);
    sched_perf_timer(2, 0, 2);
    sched_start_next_task();
    sched_perf_timer(3, 0, 1);
    frame_stage_run(3, gfx_build_task4_dl, 3);
    sched_perf_timer(3, 0, 2);
    frame_stage_set_current_10();
    sched_wait_slot1_done(0);
    if (gSchedHeldTickCount != 0) {
        osSendMesg(&gSchedSlot4StartQueue, NULL, 0);
        gSchedHeldTickCount--;
    }
    sched_wait_frames(pMain->vsync_wait);
    sched_wait_swap();
    if (gMoviePhase == 1) {
        gMoviePhase = 2;
    }
    mask = __osDisableInt();
    if (gSchedFrameCount == 2) {
        osViBlack(0);
    }
    gIsDrawingToFrameBuffer0 = gIsDrawingToFrameBuffer0 == 0;
    __osRestoreInt(mask);
    if (gMoviePhase == 2) {
        ovl_load_and_call(0);
        request_room_depth_redraw();
        gBgRedrawRequested = 1;
        gMoviePhase = 0;
        gIsDrawingToFrameBuffer0 = gMovieLastFrameBuffer == gSecondFramebuffer;
    }
    frame_stage_set_status(3, 4);
    sched_start_next_task();
    Snd_se_call();
    frame_stage_set_status(5, 8);
    frame_stage_set_status(6, 8);
    gFrameVblanks = gSchedVblankCount - gLastFrameVblankCount;
    gLastFrameVblankCount = gSchedVblankCount;
    mask = __osDisableInt();
    gSchedBuildSlot = 0;
    sched_perf_timer(0, 0, 1);
    gSchedSlotStates[gSchedBuildSlot] = 1;
    gSchedSlotStates[1] = 1;
    __osRestoreInt(mask);
    pG->Cbuf_id ^= 1;
}

/* The mode and colour each new frame is cleared with. */
void Bg_set_mode(u32 Mode, u32 Rgb) {
    MAIN_WORK *p = &Main;

    p->clear_color = Rgb;
    p->Bg_mode = Mode;
}

/* Sets up fade A0 & 0xFF, of the kind A0 names (FADE_COLOR or FADE_BLACK): its step a frame (doubled under
   SYS_DOOR_SCENE), its colours (Mask) and Pri; it starts full when it steps down, else at 0. */
void Fade_set(u16 A0, s16 Add, u32 Mask, u32 Pri) {
    FADE *pF;

    if (G.System_flg & SYS_DOOR_SCENE) {
        Add <<= 1;
    }
    pF = &Main.fades[(u8) A0];
    pF->Hrate = A0 >> 8;
    pF->Add = Add;
    pF->Pri = Pri;
    pF->Mask_r = (Mask & FADE_RED) ? 0xFF : 0;
    pF->Mask_g = (Mask & FADE_GREEN) ? 0xFF : 0;
    pF->Mask_b = (Mask & FADE_BLUE) ? 0xFF : 0;
    pF->Kido = (Add < 0) ? (u16)Add + 0x8000 : 0;
}

/* Sets a fade by hand: its level, its colour (in the rect of the buffer in use) and its box, the whole
   screen when Rect is NULL. */
void Fade_adjust(u32 No, u32 Kido, u32 Rgb, RECT *Rect) {
    FADE *pF = &Main.fades[No];
    Global *g = &G;

    Rgb |= (u8)pF->T[0].rgba.w << 24;
    pF->Kido = Kido;
    (pF->T + g->Cbuf_id)->rgba.w = Rgb;
    if (Rect != NULL) {
        pF->T[0].box.s.x = Rect->x;
        pF->T[0].box.s.y = Rect->y;
        pF->T[0].box.s.w = Rect->w;
        pF->T[0].box.s.h = Rect->h;
    } else {
        pF->T[0].box.w[0] = 0;
        pF->T[0].box.w[1] = (320 << 16) | 240;
    }
}

/* Turns fade No off; Fade_status then says it is done. */
void Fade_off(u32 No) {
    Main.fades[No].Kido = -1;
}

/* Returns 1 when fade No is done or was never started. */
s32 Fade_status(u32 No) {
    return Main.fades[No].Kido < 0;
}

/* Steps and draws the four fades, then the two letterbox bars. */
void System_trans(void) {
    FADE *pF;
    s32 i;
    s32 level;

    pF = Main.fades;
    prim_reset_state_cache();
    for (i = 4; i > 0; i--) {
        if (pF->Kido >= 0) {
            level = pF->Kido >> 7;
            if (pF->Hrate == 1) {
                pF->T->rgba.c.r = pF->Mask_r & level;
                pF->T->rgba.c.g = pF->Mask_g & level;
                pF->T->rgba.c.b = pF->Mask_b & level;
            } else {
                pF->T->rgba.c.r = pF->T->rgba.c.g = pF->T->rgba.c.b = 0;
            }
            pF->T->rgba.c.a = pF->Kido >> 7;
            pF->Kido += pF->Add;
            if (pF->T->rgba.c.a != 0 && Main.Bg_mode != 5) {
                G.pOt2 = prim_draw_fill_rect(G.pOt2, pF->T);
            }
        }
        pF++;
    }
    if (G.Status_flg & STATUS_SCENE) {
        if (Main.Curtain_kido < 0xF0) {
            Main.Curtain_kido += 0x10;
        }
    } else if (Main.Curtain_kido >= 0x10) {
        Main.Curtain_kido -= 0x10;
    }
    Curtain[0][0].rgba.c.a = Curtain[1][0].rgba.c.a = Main.Curtain_kido;
    if (!(G.System_flg & SYS_HIDE_LETTERBOX) && Main.Curtain_kido) {
        G.pOt2 = prim_draw_fill_rect(G.pOt2, &Curtain[0][0]);
        G.pOt2 = prim_draw_fill_rect(G.pOt2, &Curtain[1][0]);
    }
}

/* resets the game state from Status_flg on (0x1FC4 words), keeping options */
void Init_global(void) {
    MAIN_WORK *pMain = &Main;
    Global *pG = &G;
    FADE *pF = pMain->fades;
    u8 options = pG->options;

    Memclr(&pG->Status_flg, 0x1FC4);
    pF[0].Kido = -1;
    pF[1].Kido = -1;
    pF[2].Kido = -1;
    pF[3].Kido = -1;
    pG->Cut_no_old = -1;
    pG->Room_no_old = -1;
    pG->pad1_raw.w = 0xFFFF0000;
    pG->pad2_raw.w = 0xFFFF0000;
    pG->options = options;
    pG->System_flg &= SYS_KEPT;
    pG->Key_idx = pMain->Key_idx;
}

void frame_unused_stub(void) {

}

void rotate_quad_about_center(s16 *out, u16 *in, f32 angle) {
    f32 v[2] = { 0 };
    f32 x;
    f32 y;
    s32 i;

    out += 2;
    i = 0;
    while (i < 4) {
        u16 px;
        u16 py;

        px = in[0];
        py = in[1];
        v[0] = px - 0xA0;
        v[1] = py - 0x78;
        x = v[0] * cosf(angle) - v[1] * sinf(angle);
        y = v[0] * sinf(angle) + v[1] * cosf(angle);
        if (x > 0.0f) {
            x += 0.5f;
        }
        if (y > 0.0f) {
            y += 0.5f;
        }
        out[0] = (s32)x + 0xA0;
        out[1] = (s32)y + 0x78;
        out += 4;
        in += 2;
        i++;
    }
}

typedef struct QuadCornerCoords {
    /* 0x0 */ u16 v[8];
} QuadCornerCoords;

/* The two pictures before the title screen (0xFDB, 0x14B9), with a spinning one between them (0x15D8) that
   leaves a trail of its last ten angles: 2 seconds still, then it speeds up and fades until 4.65. */
void play_intro_logos(void) {
    TexImageHeader picture;
    u16 pos[2];
    QuadCornerCoords corners;
    QuadCornerCoords from;
    f32 trail[10];
    f32 fade;
    POLY_FT4 *quad;
    s32 id;
    f32 time;
    f32 angle;
    f32 prev;
    f32 pending;
    f32 count;
    f32 last;
    f32 speed;
    f32 d;
    u32 i;
    s32 j;
    u8 state;
    u16 w;
    u16 h;

    Bg_set_mode(0, 0);
    Main.Scrl_type = 1;
    if (gPadHistoryHandle->get(0) == NULL) {
        char *text = "No Controller";
        f32 blink = 0.0f;

        for (;;) {
            blink += 0.01666f;
            Bg_set_mode(2, 0);
            if (blink < 0.5f) {
                Print14(0x69, 0x6E, 2, MESS_ATTR_PROPORTIONAL, text);
            } else if (blink < 1.0f) {
                Print8(0x73, 0x6E, 2, MESS_ATTR_PROPORTIONAL, text);
            } else {
                blink = 0.0f;
            }
            Moji_trans_main();
            Task_sleep(1);
        }
    }
    Bg_set_mode(0, 0);
    Main.Scrl_type = 1;
    request_background_picture(0xFDB);
    Fade_set(FADE_BLACK, -0x400, FADE_ALL, 0);
    while (Fade_status(0) == 0) {
        Task_sleep(1);
    }
    for (i = 0; i < 80; i++) {
        Task_sleep(1);
    }
    Fade_set(FADE_BLACK, 0x400, FADE_ALL, 0);
    while (Fade_status(0) == 0) {
        Task_sleep(1);
    }
    Bg_set_mode(2, 0);
    Main.Scrl_type = 0;
    id = tim_load(gRoomHeap + 0x52C38, &picture, 0x15D8, 0);
    prim_reset_state_cache();
    quad = (POLY_FT4 *)id;
    quad->col.c.b = 0xFF;
    quad->col.c.g = 0xFF;
    quad->col.c.r = 0xFF;
    quad->col.c.code = PRIM_BLEND_ALPHA;
    quad->tpage = 0;
    quad->clut = 0;
    quad->in_use = 0;
    quad->depth = 0;
    quad->tex = &picture;
    w = quad->tex->width;
    h = quad->tex->height;
    pos[0] = (0x140 - w) * 0.5f;
    pos[1] = (0xF0 - h) * 0.5f;
    prim_set_uv4_ft4(quad, 0, 0, quad->tex->width - 1, 0, 0, quad->tex->height - 1,
                         quad->tex->width - 1, quad->tex->height - 1);
    prim_set_xy4_ft4(quad, pos[0], pos[1], (u16)(pos[0] + w), pos[1], pos[0], (u16)(pos[1] + h),
                         (u16)(pos[0] + w), (u16)(pos[1] + h));
    from.v[0] = quad->x0;
    from.v[1] = quad->y0;
    from.v[2] = quad->x1;
    from.v[3] = quad->y1;
    from.v[4] = quad->x2;
    from.v[5] = quad->y2;
    from.v[6] = quad->x3;
    from.v[7] = quad->y3;
    corners = from;
    Fade_set(FADE_BLACK, -0x400, FADE_ALL, 0);
    while (Fade_status(0) == 0) {
        Task_sleep(1);
    }
    Main.Pollhost_flg = 0;
    memset(trail, 0, sizeof(trail));
    state = 1;
    angle = 0.0f;
    fade = 255.0f;
    time = 0.0f;
    pending = 0.0f;
    while (state != 0) {
        f32 scale;

        if (state == 1) {
            if (time > 2.0f) {
                state = 2;
            }
            G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, quad, 0);
        } else if (state == 2) {
            d = time - 2.0f;
            prev = angle;
            if (d > 0.6f) {
                speed = 1.0f;
            } else {
                speed = d / 0.6f;
            }
            angle += speed * 0.5235988f + 0.0f;
            Bg_set_mode(2, 0);
            count = 0.0f;
            if (time > 2.0f) {
                fade = (4.65f - time) * 255.0f / 2.65f;
            }
            scale = time / 4.65f * 6.5f;
            for (j = 0; j < 10; j++) {
                count += 1.0f;
                if (trail[j] == 0.0f) {
                    trail[j] = angle;
                    break;
                }
            }
            j = 0;
            if (count == 10.0f) {
                pending = trail[0];
                trail[9] = angle;
            }
            last = count - 1.0f;
            while ((f32)j < last) {
                f32 part = (last - j) / count;

                if (part < 0.0f) {
                    part = 0.0f;
                }
                trail[j] = angle - (angle - prev) * part * scale;
                j++;
            }
            for (j = 0; j < 10; j++) {
                if (trail[j] != 0.0f) {
                    rotate_quad_about_center((s16 *)quad, corners.v, trail[j]);
                    quad->col.c.b = (j + 1) / count * fade;
                    G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, quad, 0);
                }
                if (pending != 0.0f) {
                    rotate_quad_about_center((s16 *)quad, corners.v, pending);
                    pending = 0.0f;
                    quad->col.c.b = 0;
                    G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, quad, 0);
                }
            }
            if (time > 4.6167f) {
                state = 0;
            }
        }
        time += 0.016666f;
        Task_sleep(1);
    }
    Bg_set_mode(0, 0);
    Main.Scrl_type = 1;
    request_background_picture(0x14B9);
    Fade_set(FADE_BLACK, -0x400, FADE_ALL, 0);
    while (Fade_status(0) == 0) {
        Task_sleep(1);
    }
    for (i = 0; i < 80; i++) {
        Task_sleep(1);
    }
    Main.Pollhost_flg = 1;
    do {
        Task_sleep(1);
    } while (Main.Pollhost_flg != 2);
    Fade_set(FADE_BLACK, 0x400, FADE_ALL, 0);
    while (Fade_status(0) == 0) {
        Task_sleep(1);
    }
    Bg_set_mode(2, 0);
    Main.Scrl_type = 0;
    Main.Pollhost_flg = 0;
    Task_exit();
}

void game_loop_thread(void *arg) {
    Init_system();
    for (;;) {
        game_run_frame();
    }
}

Global::Global() {
}
