#include "common.h"
#include "game.h"
#include "main.h"
#include "mojidisp.h"
#include "pad.h"
#include "pad_history.h"
#include "sched.h"

RumbleFade *gRumbleMotor0NewFade = gRumbleMotor0Pool;

RumbleFade *gRumbleMotor1NewFade = gRumbleMotor1Pool;

u32 gStickAsDpadStack = 0;

u16 Key_type[16] = {
    PADD_UP,
    PADD_RIGHT,
    PADD_DOWN,
    PADD_LEFT,
    PADD_UP,
    PADD_DOWN,
    PADD_A_Z,
    PADD_A_Z,
    PADD_R,
    PADD_B_RUN,
    PADD_LEFT,
    PADD_RIGHT,
    PADD_A_Z,
    PADD_B_CANCEL,
    PADD_START,
    0,
};

s32 gDpadEnabled = 1;

RumbleFade gRumbleMotor0Pool[0x21];
RumbleFade gRumbleMotor1Pool[0x21];
s32 gPadUnused;
s32 gStickDirsTrg;
s32 gStickDirs;

/* Reads both pads' rings into the button words and sticks. */
void pad_map_controllers(void) {
    Pad *pad;
    u16 bits = 0;
    s32 edge;

    gPadHistoryHandle->push_all();
    pad = gPadHistoryHandle->get(0);
    if (pad == NULL) {
        return;
    }
    if ((gStickAsDpadStack & 1) || gIsChoiceShown != 0) {
        if (gDpadEnabled != 0) {
            if (pad->history->count_held(L_JPAD)) {
                bits |= PADD_LEFT;
            }
            if (pad->history->count_held(R_JPAD)) {
                bits |= PADD_RIGHT;
            }
            if (pad->history->count_held(U_JPAD)) {
                bits |= PADD_UP;
            }
            if (pad->history->count_held(D_JPAD)) {
                bits |= PADD_DOWN;
            }
        }
        if (pad->history->stick_y(0) > 40) {
            bits |= PADD_UP;
        }
        if (pad->history->stick_y(0) < -40) {
            bits |= PADD_DOWN;
        }
        if (pad->history->stick_x(0) > 40) {
            bits |= PADD_RIGHT;
        }
        if (pad->history->stick_x(0) < -40) {
            bits |= PADD_LEFT;
        }
        gIsChoiceShown = 0;
    } else {
        G.pad1_stick_x = pad->history->stick_x(0);
        G.pad1_stick_y = pad->history->stick_y(0);
        if (gDpadEnabled != 0) {
            if (pad->history->count_held(L_JPAD)) {
                G.pad1_stick_x = G.Key_idx < 2 ? -80 : -40;
            }
            if (pad->history->count_held(R_JPAD)) {
                G.pad1_stick_x = G.Key_idx < 2 ? 80 : 40;
            }
            if (pad->history->count_held(U_JPAD)) {
                G.pad1_stick_y = 40;
            }
            if (pad->history->count_held(D_JPAD)) {
                G.pad1_stick_y = -40;
            }
        }
    }
    edge = 0;
    if (pad->history->stick_y(0) > 40) {
        edge |= PADD_UP;
    }
    if (pad->history->stick_y(0) < -40) {
        edge |= PADD_DOWN;
    }
    if (pad->history->stick_x(0) > 40) {
        edge |= PADD_RIGHT;
    }
    if (pad->history->stick_x(0) < -40) {
        edge |= PADD_LEFT;
    }
    gStickDirsTrg = (gStickDirs ^ edge) & edge;
    gStickDirs = edge;
    if (pad->history->count_held(L_TRIG)) {
        sched_reset_perf_timers();
    }
    if (pad->history->count_held(START_BUTTON)) {
        bits |= PADD_START;
    }
    if (pad->history->count_held(A_BUTTON)) {
        bits |= PADD_A_Z;
    }
    if (pad->history->count_held(B_BUTTON)) {
        bits |= PADD_B_RUN | PADD_B_CANCEL;
    }
    if (pad->history->count_held(U_CBUTTONS)) {
        bits |= PADD_C_UP;
    }
    if (pad->history->count_held(D_CBUTTONS)) {
        bits |= PADD_C_DOWN;
    }
    if (pad->history->count_held(L_CBUTTONS)) {
        bits |= PADD_C_LEFT;
    }
    if (pad->history->count_held(R_TRIG)) {
        bits |= PADD_R;
    }
    if (pad->history->count_held(L_TRIG)) {
        bits |= PADD_L;
    }
    if (pad->history->count_held(Z_TRIG)) {
        bits |= PADD_A_Z;
    }
    G.pad1_raw.b[3] = ~bits;
    G.pad1_raw.b[2] = ~((bits) >> 8);
    pad = gPadHistoryHandle->get(1);
    if (pad == NULL) {
        return;
    }
    bits = 0;
    if (pad->history->stick_y(0) > 60) {
        bits |= PADD2_UP;
    }
    if (pad->history->stick_y(0) < -60) {
        bits |= PADD2_DOWN;
    }
    if (pad->history->stick_x(0) > 60) {
        bits |= PADD2_RIGHT;
    }
    if (pad->history->stick_x(0) < -60) {
        bits |= PADD2_LEFT;
    }
    if (pad->history->count_held(L_CBUTTONS)) {
        bits |= PADD2_C_LEFT;
    }
    if (pad->history->count_held(R_CBUTTONS)) {
        bits |= PADD2_C_RIGHT;
    }
    if (pad->history->count_held(U_CBUTTONS)) {
        bits |= PADD2_C_UP;
    }
    if (pad->history->count_held(D_CBUTTONS)) {
        bits |= PADD2_C_DOWN;
    }
    if (pad->history->count_held(START_BUTTON)) {
        bits |= PADD2_START;
    }
    if (pad->history->count_held(B_BUTTON)) {
        bits |= PADD2_B;
    }
    if (pad->history->count_held(R_TRIG)) {
        bits |= PADD2_R;
    }
    G.pad2_raw.b[3] = ~bits;
    G.pad2_raw.b[2] = ~((bits) >> 8);
    G.pad2_stick_x = pad->history->stick_x(0);
    G.pad2_stick_y = pad->history->stick_y(0);
}

/* The per-frame pad update: reads the pad or the demo's recorded words, maps the buttons to the
   16 game bits, then the pressed masks and the halves of each. */
void Pad_set(void) {
    static s32 Stp_bak = 0;
    static u8 Key_wait = 1;
    u8 Cnt;

    if (!(G.System_flg & SYS_DEMO) && !(G.Status_flg & STATUS_MENU_OPEN)) {
        gRumbleLevels[0] = rumble_step_pool(gRumbleMotor0Pool);
        gRumbleLevels[1] = rumble_step_pool(gRumbleMotor1Pool);
    } else {
        gRumbleLevels[1] = 0;
        gRumbleLevels[0] = 0;
    }
    G.Padd_trg.w = G.Padd.w;
    pad_map_controllers();
    if (!(G.System_flg & SYS_DEMO)) {
        G.Padd.w = ~(((G.pad2_raw.b[2] << 24) + (G.pad2_raw.b[3] << 16) + (G.pad1_raw.b[2] << 8)) | G.pad1_raw.b[3]);
    } else {
        G.Padd.w = ~(((G.pad2_raw.b[2] << 24) + (G.pad2_raw.b[3] << 16) + (G.pad1_raw.b[2] << 8)) | G.pad1_raw.b[3]);
        if (((G.Padd_trg.w ^ G.Padd.w) & G.Padd.w & PADD_START) ||
            G.Pdemo_cnt >= gGameLoop.demo_frames) {
            if (G.System_flg & SYS_IN_GAME) {
                if (G.Pdemo_cnt < gGameLoop.demo_frames) {
                    Main.demo_skipped = 1;
                }
                G.Padd.w = 0;
                G.Pdemo_cnt = gGameLoop.demo_frames + 1;
            } else {
                G.System_flg |= SYS_RESET;
            }
            Moji.Mess_flg = 0;
            Moji.Mess_r_no0 = 0;
            Moji.Mess_type = 0;
            Moji.Mess_item = 0;
        } else if (G.System_flg & SYS_IN_GAME) {
            G.pad1_stick_x = 0;
            G.pad1_stick_y = 0;
            G.Padd.w = gGameLoop.demo_input[G.Pdemo_cnt++];
        }
    }
    G.Key_old = G.Key;
    G.Key = 0;
    Cnt = 16;
    while (Cnt != 0) {
        Cnt--;
        if (G.Padd.w & Key_type[Cnt]) {
            G.Key |= KEY_FORWARD << Cnt;
        }
    }
    if (G.Stop_flg & STOP_CONTROLS) {
        Stp_bak = G.Stop_flg;
        G.pad1_stick_x = 0;
        G.pad1_stick_y = 0;
        G.Key &= KEY_CHOICE_LEFT | KEY_CHOICE_RIGHT | KEY_OK | KEY_CANCEL;
    } else if (Stp_bak & STOP_CONTROLS) {
        Stp_bak = 0;
        G.pad1_stick_x = 0;
        G.pad1_stick_y = 0;
        G.Key_old = G.Key;
    }
    G.Padd_trg.w = (G.Padd_trg.w ^ G.Padd.w) & G.Padd.w;
    G.Key_trg = (G.Key_old ^ G.Key) & G.Key;
    G.Padd1 = G.Padd.uh[1];
    G.Padd2 = (u32)G.Padd.w >> 16;
    G.Padd1_trg = G.Padd_trg.uh[1];
    G.Padd2_trg = (u32)G.Padd_trg.w >> 16;
    if (G.Padd_trg.w & Main.repeat_mask) {
        Key_wait = Main.repeat_times.b[0];
    } else if (Key_wait != 0) {
        if (G.Padd.w & Main.repeat_mask) {
            Key_wait--;
        }
        G.System_flg &= ~SYS_KEY_REPEAT;
        return;
    } else {
        Key_wait = Main.repeat_times.b[1];
    }
    G.System_flg |= SYS_KEY_REPEAT;
}

/* Sets which buttons (Mask) repeat while held, and how: Data's high byte is the frames before the first repeat, its
   low byte the frames between the next ones. */
void Pad_rep_set(u32 Mask, u16 Data) {
    Main.repeat_mask = Mask;
    Main.repeat_times.h = Data;
}

void rumble_add_motor0(s32 frames, s32 delay) {
    gRumbleInitRequested = 1;
    if (rumble_count_active(gRumbleMotor0Pool) < 0x20 && frames != 0) {
        gRumbleMotor0NewFade = rumble_find_free(gRumbleMotor0Pool);
        gRumbleMotor0NewFade->active = 1;
        gRumbleMotor0NewFade->frames_left = frames;
        gRumbleMotor0NewFade->level = frames != 0;
        gRumbleMotor0NewFade->delay = delay;
        gRumbleMotor0NewFade->step = 0;
    }
}

void rumble_add_motor1(s32 frames, s32 level, s32 delay) {
    gRumbleInitRequested = 1;
    if (rumble_count_active(gRumbleMotor1Pool) < 0x20 && frames != 0) {
        gRumbleMotor1NewFade = rumble_find_free(gRumbleMotor1Pool);
        gRumbleMotor1NewFade->active = 1;
        gRumbleMotor1NewFade->frames_left = frames;
        gRumbleMotor1NewFade->level = level;
        gRumbleMotor1NewFade->delay = delay;
        gRumbleMotor1NewFade->step = 0;
    }
}

void rumble_add_motor1_ramp(s32 frames, s32 start_level, s32 end_level, s32 delay) {
    gRumbleInitRequested = 1;
    if (rumble_count_active(gRumbleMotor1Pool) < 0x20 && frames != 0) {
        gRumbleMotor1NewFade = rumble_find_free(gRumbleMotor1Pool);
        gRumbleMotor1NewFade->active = 1;
        gRumbleMotor1NewFade->frames_left = frames;
        gRumbleMotor1NewFade->delay = delay;
        gRumbleMotor1NewFade->level_fixed = start_level << 7;
        gRumbleMotor1NewFade->step = ((end_level - start_level) << 7) / frames;
    }
}

void rumble_clear_all(void) {
    u32 i;

    for (i = 0; i < 0x21; i++) {
        gRumbleMotor0Pool[i].active = 0;
        gRumbleMotor1Pool[i].active = 0;
    }
    gRumbleMotor0NewFade = gRumbleMotor0Pool;
    gRumbleMotor1NewFade = gRumbleMotor1Pool;
    gRumbleLevels[1] = 0;
    gRumbleLevels[0] = 0;
}

/* steps the 32 fades at f; returns the largest value among them */
u32 rumble_step_pool(RumbleFade *f) {
    u8 max = 0;
    u32 i;

    for (i = 0; i < 32; i++, f++) {
        if (f->active == 0) {
            continue;
        }
        if (f->delay != 0) {
            f->delay--;
            continue;
        }
        if (--f->frames_left == 0) {
            f->active = 0;
        }
        if (f->step != 0) {
            f->level_fixed += f->step;
            f->level = f->level_fixed >> 7;
        }
        if (max < f->level) {
            max = f->level;
        }
    }
    return max;
}

RumbleFade *rumble_find_free(RumbleFade *pool) {
    u32 i = 0;

loop:
    i++;
    if (pool->active != 0) {
        pool++;
        if (i < 0x20) {
            goto loop;
        }
    }
    return pool;
}

u32 rumble_count_active(RumbleFade *pool) {
    u32 n = 0;
    u32 i;

    for (i = 0; i < 0x20; i++, pool++) {
        if (pool->active != 0) {
            n++;
        }
    }
    return n;
}
