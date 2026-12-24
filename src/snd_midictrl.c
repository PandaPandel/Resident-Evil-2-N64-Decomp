#include "common.h"
#include "musyx.h"

static u8 midi_lastNote[8][16];
static u8 fx_lastNote[32];
static u8 midi_ctrl[8][16][0x86];
static u8 fx_ctrl[32][0x86];
static u8 midi_portstate[8][16];
static u8 fx_portstate[32];

/* Starts the sound library: at most 32 voices, freq the mixing rate wanted (hwInit replaces it with the
   real one). Returns hwInit's result, 0 for success. snd_lib_init_no_thread is the same over
   snd_hw_init_no_thread. */
s32 sndInit(s32 freq, u8 voices, u8 music, u8 sfx, u16 aux_buffer_ms, s32 flags) {
    s32 ret;
    s32 mixFrq;

    sndActive = 0;
    if (voices <= 32) {
        gSndVoiceCount = voices;
    } else {
        gSndVoiceCount = 32;
    }
    gSndMaxMusicVoices = music;
    gSndMaxFxVoices = sfx;
    ret = hwInit(&freq, gSndVoiceCount, aux_buffer_ms, flags);
    if (ret == 0) {
        mixFrq = freq;
        dataInitStack();
        dataInit();
        seqInit();
        synthIdleWaitActive = 0;
        synthInit(mixFrq);
        streamInit();
        s3dInit();
        sndActive = 1;
    }
    return ret;
}

void sndQuit(void) {
    if (sndActive != 0) {
        hwExit();
        s3dExit();
        sndActive = 0;
    }
}

s32 snd_lib_init_no_thread(s32 freq, u8 voices, u8 music, u8 sfx, u16 aux_buffer_ms, s32 flags) {
    s32 ret;
    s32 mixFrq;

    sndActive = 0;
    if (voices <= 32) {
        gSndVoiceCount = voices;
    } else {
        gSndVoiceCount = 32;
    }
    gSndMaxMusicVoices = music;
    gSndMaxFxVoices = sfx;
    ret = snd_hw_init_no_thread(&freq, gSndVoiceCount, aux_buffer_ms, flags);
    if (ret == 0) {
        mixFrq = freq;
        dataInitStack();
        dataInit();
        seqInit();
        synthIdleWaitActive = 0;
        synthInit(mixFrq);
        streamInit();
        s3dInit();
        sndActive = 1;
    }
    return ret;
}

void snd_lib_quit_no_thread(void) {
    if (sndActive != 0) {
        snd_hw_exit_no_thread();
        s3dExit();
        sndActive = 0;
    }
}

u8 sndIsInstalled(void) {
    return sndActive;
}

u8 *sndGetPlayBackInfo(void) {
    if (sndActive != 0) {
        return gSndDriverInfo;
    }
    return NULL;
}

void snd_unused_stub2(void) {

}

/* an inline twin of inpSetMidiCtrl */
static inline void SEQ_SET_VAR(u8 var, u8 ch, u8 grp, s32 val) {
    if (grp != 0xFF) {
        midi_ctrl[grp][ch][var] = val & 0x7F;
    } else {
        fx_ctrl[ch][var] = val & 0x7F;
    }
}

void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value) {
    if (ctrl < 0x40) {
        SEQ_SET_VAR(ctrl & 0x1F, channel, set, value >> 7);
        SEQ_SET_VAR((ctrl & 0x1F) | 0x20, channel, set, value & 0x7F);
    } else if (ctrl == 0x80 || ctrl == 0x81) {
        SEQ_SET_VAR(ctrl & 0xFE, channel, set, value >> 7);
        SEQ_SET_VAR(ctrl | 1, channel, set, value & 0x7F);
    } else {
        SEQ_SET_VAR(ctrl, channel, set, value >> 7);
    }
}

#define SETV(ch, prog, k, v)                              \
    {                                                     \
        u32 kk = (k);                                     \
        if ((u8)(prog) != 0xFF) {                         \
            midi_ctrl[(u8)(prog)][(u8)(ch)][kk] = (v);   \
        } else {                                          \
            fx_ctrl[(u8)(ch)][kk] = (v);               \
        }                                                 \
    }

void inpResetMidiCtrl(s32 ch, s32 set) {
    u32 i;

    if ((u8)set != 0xFF) {
        for (i = 0; i < 0x86; i++) {
            midi_ctrl[(u8)set][(u8)ch][i] = 0;
        }
    } else {
        for (i = 0; i < 0x86; i++) {
            fx_ctrl[(u8)ch][i] = 0;
        }
    }
    SETV(ch, set, 7, 0x7F);

    SETV(ch, set, 0xA, 0x40);
    SETV(ch, set, 0x80, 0x40);
    SETV(ch, set, 0x81, 0);
    SETV(ch, set, 0x40, 0);
    SETV(ch, set, 0x41, 0);
    SETV(ch, set, 0x5B, 0);
    SETV(ch, set, 0x83, 0);
    SETV(ch, set, 0x84, 0x40);
    SETV(ch, set, 0x85, 0);
    inpSetMidiLastNote(ch, set, 0xFF);
    inpSetMidiPortState(ch, set, 0);
}

/* A controller's value, 14 bits: a high and a low half below 0x40 and for 0x80-0x81, 0 or 0x3FFF for the
   switches 0x40-0x45, else the 7 bits shifted up. Set 0xFF reads the effects' controllers. */
s32 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set) {
    u8 hi;

    if (set != 0xFF) {
        if (ctrl < 0x40) {
            hi = midi_ctrl[set][channel][ctrl & 0x1F];
            return midi_ctrl[set][channel][(ctrl & 0x1F) + 0x20] | (hi << 7);
        }
        if (ctrl >= 0x80 && ctrl < 0x82) {
            hi = midi_ctrl[set][channel][ctrl & 0xFE];
            return midi_ctrl[set][channel][(ctrl & 0xFE) + 1] | (hi << 7);
        }
        if (ctrl < 0x46) {
            return midi_ctrl[set][channel][ctrl] < 0x40 ? 0 : 0x3FFF;
        }
        if (ctrl >= 0x60 && ctrl < 0x66) {
            return 0;
        }
        return midi_ctrl[set][channel][ctrl] << 7;
    }
    if (ctrl < 0x40) {
        hi = fx_ctrl[channel][ctrl & 0x1F];
        return fx_ctrl[channel][(ctrl & 0x1F) + 0x20] | (hi << 7);
    }
    if (ctrl >= 0x80 && ctrl < 0x82) {
        hi = fx_ctrl[channel][ctrl & 0xFE];
        return fx_ctrl[channel][(ctrl & 0xFE) + 1] | (hi << 7);
    }
    if (ctrl < 0x46) {
        return fx_ctrl[channel][ctrl] < 0x40 ? 0 : 0x3FFF;
    }
    if (ctrl >= 0x60 && ctrl < 0x66) {
        return 0;
    }
    return fx_ctrl[channel][ctrl] << 7;
}

/* Folds inp's sources into one 14-bit value: each source's controller, scaled by scale, is then set, added
   or multiplied as combine says. Another combine leaves vtmp as it stood, as the game does. */
s32 _GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp) {
    u32 i;
    u32 value = 0;
    s32 vtmp;
    s32 tmp;
    u8 ctrl;

    for (i = 0; i < inp->numSource; i++) {
        ctrl = inp->source[i].midiCtrl;
        if (ctrl == 0x80 || ctrl == 1 || ctrl == 10 || ctrl == 0xA0 || ctrl == 0xA1 || ctrl == 0x83
            || ctrl == 0x84) {
            switch (ctrl) {
            case 0xA0:
                tmp = (s16)svoice->lfo[0].value * 2;
                break;
            case 0xA1:
                tmp = (s16)svoice->lfo[1].value * 2;
                break;
            default:
                tmp = (u16)inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) - 0x2000;
                break;
            }
            tmp = (tmp * inp->source[i].scale) >> 8;
            tmp = tmp < -0x2000 ? -0x2000 : (tmp >= 0x2000 ? 0x1FFF : tmp);
            switch (inp->source[i].combine) {
            case 0:
                vtmp = tmp;
                break;
            case 1:
                vtmp = value - 0x2000 + tmp;
                vtmp = vtmp < -0x2000 ? -0x2000 : (vtmp >= 0x2000 ? 0x1FFF : vtmp);
                break;
            case 2:
                vtmp = ((s32)(value - 0x2000) * tmp) >> 13;
                vtmp = vtmp < -0x2000 ? -0x2000 : (vtmp >= 0x2000 ? 0x1FFF : vtmp);
                break;
            }
            value = vtmp + 0x2000;
        } else {
            tmp = ((u16)inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) * inp->source[i].scale) >> 8;
            if (tmp >= 0x4000) {
                tmp = 0x3FFF;
            }
            switch (inp->source[i].combine) {
            case 0:
                value = tmp;
                break;
            case 1:
                value += tmp;
                value = value >= 0x4000 ? 0x3FFF : value;
                break;
            case 2:
                value = (value * tmp) >> 14;
                value = value >= 0x4000 ? 0x3FFF : value;
                break;
            }
        }
    }
    return value & 0xFFFF;
}

void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, s32 value) {
    if (set != 0xFF) {
        midi_ctrl[set][channel][ctrl] = value & 0x7F;
    } else {
        fx_ctrl[channel][ctrl] = value & 0x7F;
    }
}

void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key) {
    if (midiSet != 0xFF) {
        midi_lastNote[midiSet][midi] = key;
    } else {
        fx_lastNote[midi] = key;
    }
}

u8 inpGetMidiLastNote(u8 midi, u8 midiSet) {
    if (midiSet != 0xFF) {
        return midi_lastNote[midiSet][midi];
    }
    return fx_lastNote[midi];
}

void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state) {
    if (midiSet != 0xFF) {
        midi_portstate[midiSet][midi] = state;
    } else {
        fx_portstate[midi] = state;
    }
}

u8 inpGetMidiPortState(u8 midi, u8 midiSet) {
    if (midiSet != 0xFF) {
        return midi_portstate[midiSet][midi];
    }
    return fx_portstate[midi];
}

/* inputs[4], the doppler, is set last. */
void inpInit(SYNTH_VOICE *svoice) {
    svoice->inputs[0].source[0].midiCtrl = 7;
    svoice->inputs[0].source[0].combine = 0;
    svoice->inputs[0].source[0].scale = 0x100;
    svoice->inputs[0].numSource = 1;
    svoice->inputs[1].source[0].midiCtrl = 10;
    svoice->inputs[1].source[0].combine = 0;
    svoice->inputs[1].source[0].scale = 0x100;
    svoice->inputs[1].numSource = 1;
    svoice->inputs[2].source[0].midiCtrl = 0x83;
    svoice->inputs[2].source[0].combine = 0;
    svoice->inputs[2].source[0].scale = 0x100;
    svoice->inputs[2].numSource = 1;
    svoice->inputs[3].source[0].midiCtrl = 0x80;
    svoice->inputs[3].source[0].combine = 0;
    svoice->inputs[3].source[0].scale = 0x100;
    svoice->inputs[3].numSource = 1;
    svoice->inputs[5].source[0].midiCtrl = 1;
    svoice->inputs[5].source[0].combine = 0;
    svoice->inputs[5].source[0].scale = 0x100;
    svoice->inputs[5].numSource = 1;
    svoice->inputs[6].source[0].midiCtrl = 0x40;
    svoice->inputs[6].source[0].combine = 0;
    svoice->inputs[6].source[0].scale = 0x100;
    svoice->inputs[6].numSource = 1;
    svoice->inputs[7].source[0].midiCtrl = 0x41;
    svoice->inputs[7].source[0].combine = 0;
    svoice->inputs[7].source[0].scale = 0x100;
    svoice->inputs[7].numSource = 1;
    svoice->inputs[8].source[0].midiCtrl = 0x5B;
    svoice->inputs[8].source[0].combine = 0;
    svoice->inputs[8].source[0].scale = 0x100;
    svoice->inputs[8].numSource = 1;
    svoice->inputs[4].source[0].midiCtrl = 0x84;
    svoice->inputs[4].source[0].combine = 0;
    svoice->inputs[4].source[0].scale = 0x100;
    svoice->inputs[4].numSource = 1;
}

u16 inpGetVolume(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[0]);
}

u16 inpGetPanning(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[1]);
}

u16 inpGetSurPanning(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[2]);
}

u16 inpGetPitchBend(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[3]);
}

u16 inpGetDoppler(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[4]);
}

u16 inpGetModulation(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[5]);
}

u16 inpGetPedal(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[6]);
}

u16 inpGetPortamento(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[7]);
}

u16 inpGetReverb(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inputs[8]);
}

u8 inpTranslateExCtrl(u8 ctrl) {
    switch (ctrl) {
        case 0x80:
            ctrl = 0x80;
            break;
        case 0x81:
            ctrl = 0x82;
            break;
        case 0x82:
            ctrl = 0xA0;
            break;
        case 0x83:
            ctrl = 0xA1;
            break;
        case 0x84:
            ctrl = 0x83;
            break;
        case 0x85:
            ctrl = 0x84;
            break;
    }
    return ctrl;
}

/* A controller's value for the voice: ctrl 0x82/0x83 (mapped as inpTranslateExCtrl maps them) read the
   two LFOs' outputs (doubled, around 0x2000); any other is inpGetMidiCtrl's for the voice's
   midi/midiSet, or 0 when midi is 0xFF. */
u16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl) {
    u8 k = ctrl;
    s32 v;

    switch (ctrl) {
        case 0x80:
            k = 0x80;
            break;
        case 0x81:
            k = 0x82;
            break;
        case 0x82:
            k = 0xA0;
            break;
        case 0x83:
            k = 0xA1;
            break;
        case 0x84:
            k = 0x83;
            break;
        case 0x85:
            k = 0x84;
            break;
    }
    switch (k) {
        case 0xA0:
            v = svoice->lfo[0].value * 2 + 0x2000;
            break;
        case 0xA1:
            v = svoice->lfo[1].value * 2 + 0x2000;
            break;
        default:
            if (svoice->midi != 0xFF) {
                v = inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet);
            } else {
                v = 0;
            }
            break;
    }
    return v;
}

/* Sets a controller to v (clamped to 0..0x3FFF) through inpSetMidiCtrl14, unless it maps to an LFO
   output (0xA0, 0xA1: inpGetExCtrl reads those) or the voice's midi is 0xFF. */
void inpSetExCtrl(SYNTH_VOICE *svoice, u8 ctrl, s16 v) {
    u8 k;

    v = v < 0 ? 0 : v >= 0x4000 ? 0x3FFF : v;
    k = ctrl;
    switch (ctrl) {
        case 0x80:
            k = 0x80;
            break;
        case 0x81:
            k = 0x82;
            break;
        case 0x82:
            k = 0xA0;
            break;
        case 0x83:
            k = 0xA1;
            break;
        case 0x84:
            k = 0x83;
            break;
        case 0x85:
            k = 0x84;
            break;
    }
    switch (k) {
        case 0xA0:
        case 0xA1:
            break;
        default:
            if (svoice->midi != 0xFF) {
                inpSetMidiCtrl14(ctrl, svoice->midi, svoice->midiSet, v);
            }
            break;
    }
}
