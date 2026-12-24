#include "common.h"
#include "musyx.h"

static SAMPLE_INFO newsmp;
static MSTEP cstep; /* the command being run */
static u8 DebugMacroSteps; /* commands run this frame */
static u8 synth_last_fxstarted[32];
static u8 synth_last_started[8][16];

/* The wait command: h[2] is the time, in milliseconds (b[6] set) or ticks, or 0xFFFF for ever; bit 0 of h[0] takes a
   random time below it. b[2] lets a key off end the wait (VOICE_WAIT_KEY_OFF), b[0] the end of the hardware voice
   (VOICE_WAIT_SAMPLE_END). Nonzero while the voice has to wait. */
s32 mcmdWait(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 ms;
    u8 w;
    u32 end;

    ms = cmd->h[2];
    if (ms != 0) {
        if ((cmd->para[0] >> 8) & 1) {
            if (rec->cFlags & VOICE_KEY_OFF) {
                return 0;
            }
            rec->cFlags |= VOICE_WAIT_KEY_OFF;
        } else {
            rec->cFlags &= ~VOICE_WAIT_KEY_OFF;
        }
        if (cmd->b[0] & 1) {
            if (!(rec->cFlags & VOICE_START_SAMPLE) && !(u8) hwIsActive((u8) rec->id)) {
                return 0;
            }
            rec->cFlags |= VOICE_WAIT_SAMPLE_END;
        } else {
            rec->cFlags &= ~VOICE_WAIT_SAMPLE_END;
        }
        if (cmd->h[0] & 1) {
            ms = (u16) sndRand() % ms;
        }
        if (ms != 0xFFFF) {
            if (w = (cmd->para[1] >> 8) & 1) {
                sndConvertMs(&ms);
            } else {
                sndConvertTicks(&ms, rec);
            }
            if (w) {
                rec->wait = rec->time + ms;
            } else {
                end = rec->waitTime + ms;
                rec->wait = end;
                if (rec->time >= end) {
                    rec->waitTime = end;
                    rec->wait = 0;
                }
            }
        } else {
            rec->wait = -1;
        }
        return rec->wait != 0;
    }
    return 0;
}

/* The loop command: on its first pass loop takes the count (h[2], or a random number below it
   when bit 0 of h[0] is set; 0xFFFF loops for ever); each pass counts it down and jumps to command
   h[3] of the macro until it runs out, or at key off (b[2] set) or the end of the hardware voice (b[0] set).
   The goto is the game's: after the ++ it jumps straight to the count-down. */
s32 mcmdLoop(SYNTH_VOICE *rec, MSTEP *cmd) {
    if (rec->loop == 0) {
        if (cmd->h[0] & 1) {
            rec->loop = (u16) sndRand() % cmd->h[2];
        } else {
            rec->loop = cmd->h[2];
        }
        if (rec->loop != 0xFFFF) {
            rec->loop++;
            goto count;
        }
    } else if (rec->loop != 0xFFFF) {
    count:
        if (--rec->loop == 0) {
            return 0;
        }
    }
    if (((cmd->para[0] >> 8) & 1) && (rec->cFlags & (VOICE_KEY_OFF | VOICE_PEDAL)) == VOICE_KEY_OFF) {
        rec->loop = 0;
    } else if ((cmd->b[0] & 1) && !(rec->cFlags & VOICE_START_SAMPLE) && !(u8) hwIsActive((u8) rec->id)) {
        rec->loop = 0;
        return 0;
    } else {
        rec->curAddr = rec->addr + cmd->h[3];
    }
    return 0;
}

s32 mcmdPlayMacro(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 w;
    u32 id;
    s32 key;
    s32 c;
    s32 new_child;

    w = cmd->para[0];
    key = rec->orgNote + (s8)(w >> 8);
    id = ((w >> 16) << 16) | (cmd->b[5] << 8) | cmd->b[4];
    if (key >= 0) {
        if (key < 0x80) {
            c = key;
        } else {
            c = 0x7F;
        }
    } else {
        c = 0;
    }
    key = c;
    if (rec->fxFlag) {
        key |= SYNTH_KEY_FX;
    }
    rec->block = 1;
    new_child = macStart(id, rec->allocId, key, rec->volume >> 16, rec->panning >> 16,
                             rec->midi, rec->midiSet, cmd->h[3], rec->track, 0, rec->vGroup);
    rec->block = 0;
    if (new_child != -1) {
        synthVoice[new_child & 0xFF].parent = rec->id;
        if (rec->child != -1) {
            synthVoice[new_child & 0xFF].child = rec->child;
            synthVoice[(u8)rec->child].parent = new_child;
        }
        rec->child = new_child;
    }
    return 0;
}

/* voiceIsLastStarted as an inline, for the commands below: they test its result as a byte. */
static inline u8 snd_is_last_voice_inline(SYNTH_VOICE *voice) {
    u8 idx;

    if (voice->id != -1 && voice->midi != 0xFF) {
        idx = voice->id;
        if (voice->midiSet == 0xFF) {
            if (synth_last_fxstarted[idx] == idx) {
                return 1;
            }
        } else if (synth_last_started[voice->midiSet][voice->midi] == idx) {
            return 1;
        }
    }
    return 0;
}

s32 mcmdAddKey(SYNTH_VOICE *rec, MSTEP *cmd) {
    u16 vol;

    if ((cmd->para[0] >> 24) == 0) {
        rec->curNote = rec->curNote + (s8)(cmd->para[0] >> 8);
    } else {
        rec->curNote = rec->orgNote + (s8)(cmd->para[0] >> 8);
    }
    vol = rec->curNote;
    if ((s16)rec->curNote >= 0) {
        if (vol >= 0x80) {
            vol = 0x7F;
        }
    } else {
        vol = 0;
    }
    rec->curNote = vol;
    rec->curDetune = cmd->para[0] >> 16;
    if (snd_is_last_voice_inline(rec)) {
        inpSetMidiLastNote(rec->midi, rec->midiSet, rec->curNote);
    }
    cmd->para[0] = 4;
    return (u8)mcmdWait(rec, cmd);
}
/* The play command: sample id bytes 1-2 (now and then a random one while gSndJitterFlag is set and not 0x2A),
   started at an offset by b[0] (0: para[1]; 1 and 2: para[1] scaled by 0x7F less the volume, or by the volume); its
   info and address are kept in sInfo and sAddr. The hardware voice's envelope is reset unless an ADSR command has set
   one (VOICE_ADSR_SET). */
s32 mcmdStartSample(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 smp = cmd->para[0] >> 8;
    u16 ch;

    if (gSndJitterFlag != 0 && gSndJitterFlag != 0x2A
        && (sndRand() & 0x1F) == 0) {
        smp = (u8) sndRand();
    }
    if (dataGetSample(smp, &newsmp) == 0) {
        switch (cmd->b[0]) {
            case 0:
                newsmp.offset = cmd->para[1];
                break;
            case 1:
                newsmp.offset = (0x7F - ((u32) rec->volume >> 16)) * cmd->para[1] / 0x7F;
                break;
            case 2:
                newsmp.offset = ((u32) rec->volume >> 16) * cmd->para[1] / 0x7F;
                break;
            default:
                newsmp.offset = 0;
                break;
        }
        if (newsmp.offset >= newsmp.length) {
            newsmp.offset = newsmp.length - 1;
        }
        ch = (u8) rec->id;
        if (!(rec->cFlags & VOICE_ADSR_SET)) {
            hwInitSamplePlayback(ch, &newsmp, 1);
        } else {
            hwInitSamplePlayback(ch, &newsmp, 0);
        }
        rec->sInfo = newsmp.info;
        rec->sAddr = newsmp.addr;
        rec->cFlags |= VOICE_START_SAMPLE;
    }
    return 0;
}

/* The vibrato command: h[2] is its period, in milliseconds (b[6] set) or ticks, b[2] and b[1] its range in keys and
   cents, where a range below 0 starts half a period in; a period of 0 turns it off (VOICE_VIBRATO). */
s32 mcmdVibrato(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 time;
    u32 w;
    u32 kr;
    u32 cr;
    u8 out;

    if (cmd->b[0] & 3) {
        rec->cFlags |= VOICE_VIBRATO_BY_MOD;
    } else {
        rec->cFlags &= ~VOICE_VIBRATO_BY_MOD;
    }
    time = cmd->h[2];
    if ((cmd->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, rec);
    }
    if (time != 0) {
        rec->vibPeriod = time;
        rec->cFlags |= VOICE_VIBRATO;
        w = cmd->para[0];
        kr = w >> 8;
        cr = w >> 16;
        out = kr;
        if ((s8) kr < 0) {
            if ((s8) cr < 0) {
                rec->vibCentRange = -cr;
            } else {
                rec->vibCentRange = cr;
            }
            rec->vibKeyRange = -out;
            rec->vibCurTime = rec->vibPeriod >> 1;
        } else {
            if ((s8) cr < 0) {
                if ((s8) kr == 0) {
                    rec->vibCentRange = -cr;
                    rec->vibCurTime = rec->vibPeriod >> 1;
                } else {
                    out = kr - 1;
                    rec->vibCentRange = 100 - cr;
                    rec->vibCurTime = 0;
                }
            } else {
                rec->vibCentRange = cr;
                rec->vibCurTime = 0;
            }
            rec->vibKeyRange = out;
        }
    } else {
        rec->cFlags &= ~VOICE_VIBRATO;
    }
    return 0;
}

/* the semitone ratios of an octave, 4.12 */
u16 kf[13] = { 4096, 4339, 4597, 4871, 5160, 5467, 5792, 6137, 6502, 6888, 7298, 7732, 8192 };

/* The rate command: turns the ratio of the command's rate (bytes 1-2) to the sample's own (sInfo's
   low 24 bits) into a note (curNote, from sInfo's top byte) and cents (curDetune). */
s32 mcmdSetPitch(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 frq = (u16) (cmd->para[0] >> 8);
    u32 ofrq = rec->sInfo & 0xFFFFFF;
    u32 f;
    u32 of;
    u32 no;
    s32 i;

    if (ofrq == frq) {
        rec->curNote = (u32) rec->sInfo >> 24;
        rec->curDetune = 0;
    } else if (ofrq < frq) {
        f = (frq << 12) / ofrq;
        of = f >> 12;
        for (no = 0; no < 11; no++) {
            if ((of >> (no + 1)) == 0) {
                break;
            }
        }
        i = 11;
        f /= 1 << no;
        for (;;) {
            u16 *t = &kf[i];

            if (*t < f) {
                break;
            }
            i--;
        }
        rec->curNote = ((u32) rec->sInfo >> 24) + no * 12 + i;
        rec->curDetune = (f - kf[i]) * 100
                     / (kf[i + 1] - kf[i]);
    } else {
        f = (ofrq << 12) / frq;
        of = f >> 12;
        for (no = 0; no < 11; no++) {
            if ((of >> (no + 1)) == 0) {
                break;
            }
        }
        i = 11;
        f /= 1 << no;
        for (;;) {
            u16 *t = &kf[i];

            if (*t < f) {
                break;
            }
            i--;
        }
        rec->curNote = ((u32) rec->sInfo >> 24) - no * 12 - i;
        rec->curDetune = -((f - kf[i]) * 100
                       / (kf[i + 1] - kf[i]));
    }
    rec->cFlags |= VOICE_PITCH_SET;
    return 0;
}

/* The volume (16.16) through a curve table: 0x80 bytes, straight lines between them. Curve 0: as it is. */
static inline u32 TranslateVolume(u32 volume, u16 curve) {
    u32 vhigh;
    u32 vlow;
    u8 *ptr;

    if (curve != 0) {
        ptr = (u8 *) dataGetCurve(curve);
        if (ptr != NULL) {
            vhigh = volume >> 16;
            vlow = volume & 0xFFFF;
            if (vhigh < 0x7F) {
                s32 d = (ptr[vhigh + 1] - ptr[vhigh]) * vlow;

                volume = (ptr[vhigh] << 16) + d;
            } else {
                volume = ptr[vhigh] << 16;
            }
        }
    }
    return volume;
}

/* The slide command: over h[2] milliseconds (b[6] set) or ticks, the volume moves from start_vol to its old
   value times b[2] / 128 plus b[1], put through curve table b[0] b[7]. */
s32 DoEnvelopeCalculation(SYNTH_VOICE *rec, MSTEP *cmd, s32 start_vol) {
    s32 mstime;
    u32 tvol;
    u16 curve;

    rec->volume_time = cmd->para[1] >> 16;
    if ((cmd->para[1] >> 8) & 1) {
        sndConvertMs((u32 *) &rec->volume_time);
    } else {
        sndConvertTicks((u32 *) &rec->volume_time, rec);
    }
    mstime = sndConvert2Ms(rec->volume_time);
    if (mstime == 0) {
        mstime = 1;
    }
    tvol = (u32)(rec->volume * (u8)(cmd->para[0] >> 8)) >> 7;
    tvol += (u8)(cmd->para[0] >> 16) << 16;
    if (tvol > 0x7F0000) {
        tvol = 0x7F0000;
    }
    curve = (u8)cmd->para[1];
    curve |= (cmd->para[0] >> 24) << 8;
    tvol = TranslateVolume(tvol, curve);
    rec->envTarget = tvol;
    rec->volume = start_vol;
    rec->cFlags |= VOICE_VOLUME_SLIDE;
    rec->envDelta = (s32)(tvol - start_vol) / mstime;
    return 0;
}

/* 0x19: note b[2] and b[1] cents, then the wait. */
static inline u8 mcmdSetKey(SYNTH_VOICE *rec, MSTEP *cmd) {
    rec->curNote = (cmd->para[0] >> 8) & 0x7F;
    rec->curDetune = cmd->para[0] >> 16;
    if (snd_is_last_voice_inline(rec)) {
        inpSetMidiLastNote(rec->midi, rec->midiSet, (u8) rec->curNote);
    }
    cmd->para[0] = 4;
    return mcmdWait(rec, cmd);
}

/* Picks a random note between b[2] and b[0] (b[6] set: curNote - b[2] to curNote + b[0], each clamped
   to 0-0x7F) with b[1] cents (b[7] set: random, -100 to 100), and keeps it in curNote and curDetune and
   in the command as opcode 0x19, which mcmdSetKey then runs. */
s32 mcmdRandomKey(SYNTH_VOICE *rec, MSTEP *cmd) {
    u8 k1;
    u8 k2;
    u8 detune;
    u32 note;

    if (cmd->b[6] == 0) {
        k1 = cmd->para[0] >> 8;
        k2 = cmd->para[0] >> 24;
        if (k1 > k2) {
            u8 t = k1;

            k1 = k2;
            k2 = t;
        }
    } else {
        s16 lo = rec->curNote - (u8)(cmd->para[0] >> 8);
        s16 hi = rec->curNote + (cmd->para[0] >> 24);

        k1 = lo >= 0 ? (lo >= 0x80 ? 0x7F : lo) : 0;
        k2 = hi >= 0 ? (hi >= 0x80 ? 0x7F : hi) : 0;
    }
    if ((u8)cmd->para[1]) {
        detune = (u16)sndRand() % 201 - 100;
    } else {
        detune = cmd->para[0] >> 16;
    }
    note = (k1 + (u16)sndRand() % (k2 - k1 + 1)) << 8 | 0x19;
    cmd->para[0] = detune << 16 | note;
    cmd->para[1] = 0;
    mcmdSetKey(rec, cmd);
    return 0;
}

static inline s16 varGet(SYNTH_VOICE *rec, u8 ctrl, u8 index) {
    if (ctrl != 0) {
        return inpGetExCtrl(rec, index);
    }
    index &= 0x1F;
    return index < 0x10 ? rec->local_vars[index] : synthGlobalVariable[index - 0x10];
}

static inline void varSet(SYNTH_VOICE *rec, u8 ctrl, u8 index, s16 v) {
    if (ctrl != 0) {
        inpSetExCtrl(rec, index, v);
        return;
    }
    index &= 0x1F;
    if (index < 0x10) {
        rec->local_vars[index] = v;
    } else {
        synthGlobalVariable[index - 0x10] = v;
    }
}

/* The arithmetic command: s1 is the variable b[0] and b[7] name, s2 the one b[6] and b[5] name (op 4: the
   halfword at b[5] itself); by op s1 + s2, s1 - s2, s1 * s2 or s1 / s2 (0 for s2 = 0), clamped to s16,
   goes to the variable b[2] and b[1] name. */
s32 mcmdVarCalculation(SYNTH_VOICE *rec, MSTEP *cmd, u8 op) {
    s32 t;
    s16 s1;
    s16 s2;

    s1 = varGet(rec, cmd->para[0] >> 24, cmd->para[1]);
    if (op == 4) {
        s2 = (s16)(cmd->para[1] >> 8);
    } else {
        s2 = varGet(rec, cmd->para[1] >> 8, cmd->para[1] >> 16);
    }
    switch (op) {
    case 0:
    case 4:
        t = s1 + s2;
        break;
    case 1:
        t = s1 - s2;
        break;
    case 2:
        t = s1 * s2;
        break;
    case 3:
        if (s2 != 0) {
            t = s1 / s2;
        } else {
            t = 0;
        }
        break;
    }
    varSet(rec, cmd->para[0] >> 8, cmd->para[0] >> 16, t < -0x8000 ? -0x8000 : (t > 0x7FFF ? 0x7FFF : t));
    return 0;
}

/* The compare-and-jump command: two operands (a variable through inpGetExCtrl when their flag byte is set, else
   register index & 0x1F: the voice's local_vars below 16, synthGlobalVariable above), compared equal (cmp 0) or less
   (cmp 1), b[6] inverting; on true it jumps to the command the high half of para[1] gives. */
s32 mcmdIfVarCompare(SYNTH_VOICE *rec, MSTEP *cmd, u8 cmp) {
    s16 a;
    s16 b;
    u8 result;

    a = varGet(rec, cmd->para[0] >> 8, cmd->para[0] >> 16);
    b = varGet(rec, cmd->para[0] >> 24, cmd->para[1]);
    switch (cmp) {
        case 0:
            result = (a == b);
            break;
        case 1:
            result = (a < b);
            break;
    }
    if ((u8)(cmd->para[1] >> 8)) {
        result = !result;
    }
    if (result) {
        rec->curAddr = rec->addr + (cmd->para[1] >> 16);
    }
    return 0;
}

u8 gSndAdsrApplyToggle = 0;

/* The rest of the macro commands. Each is an inline function like the ones above (same parameters, nonzero when the
   voice has to wait or is gone), and macHandleActive picks one by its opcode. */

/* 0x00: the end; the voice is free again. */
static inline u8 mcmdEndOfMacro(SYNTH_VOICE *rec) {
    vidRemoveVoiceReferences(rec);
    voiceFree(rec);
    return 1;
}

/* 0x01: back to the macro that called this one (b[2] set and there is one), or the end. */
static inline u8 snd_macro_cmd_return(SYNTH_VOICE *rec, MSTEP *cmd) {
    if (((cmd->para[0] >> 8) & 0xFF) && rec->ret_macro != NULL) {
        rec->addr = rec->ret_macro;
        rec->curAddr = rec->ret_cmd;
        return 0;
    }
    vidRemoveVoiceReferences(rec);
    voiceFree(rec);
    return 1;
}

/* 0x02: from note b[2] up, on to command h[3] of macro h[0]. */
static inline u8 mcmdIfKey(SYNTH_VOICE *rec, MSTEP *cmd) {
    MSTEP *addr;

    if (rec->curNote >= ((cmd->para[0] >> 8) & 0xFF)) {
        addr = (MSTEP *) dataGetMacro(cmd->para[0] >> 16);
        if (addr != NULL) {
            rec->addr = addr;
            rec->curAddr = &addr[cmd->h[3]];
        }
    }
    return 0;
}

/* 0x03: the same from volume b[2] up. */
static inline u8 mcmdIfVelocity(SYNTH_VOICE *rec, MSTEP *cmd) {
    MSTEP *addr;

    if (((u32) rec->volume >> 16) >= ((cmd->para[0] >> 8) & 0xFF)) {
        addr = (MSTEP *) dataGetMacro(cmd->para[0] >> 16);
        if (addr != NULL) {
            rec->addr = addr;
            rec->curAddr = &addr[cmd->h[3]];
        }
    }
    return 0;
}

/* 0x06: calls macro h[0] at command h[3]; 0x01 comes back. No such macro ends the voice. */
static inline u8 mcmdGosub(SYNTH_VOICE *rec, MSTEP *cmd) {
    MSTEP *addr;

    addr = (MSTEP *) dataGetMacro(cmd->h[0]);
    if (addr != NULL) {
        rec->ret_macro = rec->addr;
        rec->addr = addr;
        rec->ret_cmd = rec->curAddr;
        rec->curAddr = &addr[cmd->h[3]];
        return 0;
    }
    vidRemoveVoiceReferences(rec);
    voiceFree(rec);
    return 1;
}

/* 0x07: 0x04 with the wait in milliseconds. */
static inline u8 mcmdWaitMs(SYNTH_VOICE *rec, MSTEP *cmd) {
    cmd->b[6] = 1;
    return mcmdWait(rec, cmd);
}

/* 0x09: key off (VOICE_KEY_OFF) for every voice that plays macro h[0] b[2] keys above this one. */
static inline u8 mcmdSendKeyOff(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 i;
    u32 voiceid = (rec->orgNote + ((cmd->para[0] >> 8) & 0xFF)) << 8;

    voiceid |= (cmd->para[0] >> 16) << 16;
    for (i = 0; i < gSndVoiceCount; i++) {
        s32 id = synthVoice[i].id;

        if (id == (voiceid | i) && id != -1) {
            SYNTH_VOICE *voice = &synthVoice[id & 0xFF];

            if (voice->id == id) {
                voice->cFlags |= VOICE_KEY_OFF;
            }
        }
    }
    return 0;
}

/* 0x0A: 0x02 from modulation b[2] up. */
static inline u8 mcmdIfModulation(SYNTH_VOICE *rec, MSTEP *cmd) {
    MSTEP *addr;

    if (rec->midi != 0xFF
        && (u8) (inpGetModulation(rec) >> 7) >= (u8) (cmd->para[0] >> 8)) {
        addr = (MSTEP *) dataGetMacro(cmd->para[0] >> 16);
        if (addr != NULL) {
            rec->addr = addr;
            rec->curAddr = &addr[cmd->h[3]];
        }
    }
    return 0;
}

/* 0x0B: pan by key: b[0] at key b[1], and b[2] (signed) / 128 more for each key above it. */
static inline u8 mcmdSetPianoPanning(SYNTH_VOICE *rec, MSTEP *cmd) {
    s32 delta = (s32) (((rec->curNote << 16) - (cmd->para[0] & 0xFF0000)) * ((s32) (cmd->para[0] << 16) >> 24)) >> 7;
    s32 pan;

    delta += (cmd->para[0] >> 24) << 16;
    pan = delta >= 0 ? (delta > 0x7F0000 ? 0x7F0000 : delta) : 0;
    rec->panning = pan;
    return 0;
}

static inline u16 snd_swap16(u16 v) {
    return (v >> 8) | (v << 8);
}

/* 0x0C: the ADSR in table b[1] b[2], whose halfwords are stored low byte first. */
static inline u8 mcmdSetADSR(SYNTH_VOICE *rec, MSTEP *cmd) {
    s16 adsr[4];

    if (gSndJitterFlag == 0 || gSndJitterFlag == 0x2A || (gSndAdsrApplyToggle ^= 1) != 0) {
        u16 *adsr_ptr = (u16 *) dataGetCurve((cmd->para[0] >> 8) & 0xFFFF);

        if (adsr_ptr != NULL) {
            adsr[0] = snd_swap16(adsr_ptr[0]);
            adsr[1] = snd_swap16(adsr_ptr[1]);
            adsr[2] = snd_swap16(adsr_ptr[2]);
            adsr[3] = snd_swap16(adsr_ptr[3]);
            hwSetADSR((u8) rec->id, (u16 *) adsr);
            rec->cFlags |= VOICE_ADSR_SET;
        }
    }
    return 0;
}

/* 0x0D: the volume (b[6] set: the one it started with) times b[2] / 128, plus b[1], through curve b[0] b[7]. */
static inline u8 mcmdScaleVolume(SYNTH_VOICE *rec, MSTEP *cmd) {
    u16 curve;

    if (cmd->b[6] == 0) {
        rec->volume = (u32) (rec->volume * ((cmd->para[0] >> 8) & 0xFF)) >> 7;
    } else {
        rec->volume = (u32) (rec->orgVolume * ((cmd->para[0] >> 8) & 0xFF)) >> 7;
    }
    rec->volume += cmd->b[1] << 16;
    if ((u32) rec->volume > 0x7F0000) {
        rec->volume = 0x7F0000;
    }
    curve = (u8)cmd->para[1];
    curve |= (cmd->para[0] >> 24) << 8;
    rec->volume = TranslateVolume(rec->volume, curve);
    return 0;
}

/* 0x0E: pan from b[2], by b[7] (signed) over h[0] milliseconds. */
static inline u8 mcmdSetPanning(SYNTH_VOICE *rec, MSTEP *cmd) {
    u16 width;
    u32 delta;
    s32 pan;

    rec->cFlags |= VOICE_PAN_SLIDE;
    width = cmd->h[0];
    rec->panTime = width;
    sndConvertMs(&rec->panTime);
    delta = (s8) cmd->b[7] << 16;
    pan = ((cmd->para[0] >> 8) & 0xFF) << 16;
    rec->panning = pan;
    rec->panTarget = delta + pan;
    if (rec->panTime != 0) {
        rec->panDelta = delta / width;
    } else {
        rec->panDelta = delta;
    }
    return 0;
}

/* 0x11: the hardware voice's quick release. */
static inline u8 mcmdStopSample(SYNTH_VOICE *rec) {
    snd_hw_set_quick_release((u8) rec->id, 1);
    return 0;
}

/* 0x12: VOICE_SAMPLE_KEY_OFF, the hardware voice's key off on the synth's next frame. */
static inline u8 mcmdKeyOff(SYNTH_VOICE *rec) {
    rec->cFlags |= VOICE_SAMPLE_KEY_OFF;
    return 0;
}

/* 0x13: 0x02 by chance, (0x100 - b[2]) in 0x100. */
static inline u8 mcmdIfRandom(SYNTH_VOICE *rec, MSTEP *cmd) {
    MSTEP *addr;

    if ((sndRand() & 0xFF) >= ((cmd->para[0] >> 8) & 0xFF)) {
        addr = (MSTEP *) dataGetMacro(cmd->para[0] >> 16);
        if (addr != NULL) {
            rec->addr = addr;
            rec->curAddr = &addr[cmd->h[3]];
        }
    }
    return 0;
}

/* 0x1A: the channel's last note plus b[2] (signed), kept in 0-0x7F, and b[1] cents, then the wait. */
static inline u8 mcmdLastKey(SYNTH_VOICE *rec, MSTEP *cmd) {
    rec->curNote = rec->lastNote + (s8) (cmd->para[0] >> 8);
    rec->curNote = (s16) rec->curNote >= 0 ? (rec->curNote >= 0x80 ? 0x7F : rec->curNote) : 0;
    rec->curDetune = cmd->para[0] >> 16;
    if (rec->midi != 0xFF) {
        inpSetMidiLastNote(rec->midi, rec->midiSet, (u8) rec->curNote);
    }
    cmd->para[0] = 4;
    return mcmdWait(rec, cmd);
}

/* 0x1B: portamento: mode b[1], h[2] ticks or milliseconds (b[6]), and off (b[2] 0) or on (1). */
static inline u8 mcmdPortamento(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 time;

    rec->portType = cmd->para[0] >> 16;
    time = cmd->para[1] >> 16;
    if ((cmd->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, rec);
    }
    rec->portDuration = time;
    switch (cmd->b[2]) {
    case 0:
        rec->cFlags = (rec->cFlags & ~VOICE_PORTAMENTO) | VOICE_PORTAMENTO_BY_MACRO;
        if (rec->midi != 0xFF) {
            inpSetMidiPortState(rec->midi, rec->midiSet, 0);
        }
        break;
    case 1:
        if (!(rec->cFlags & VOICE_PORTAMENTO)) {
            synthInitPortamento(rec);
        }
        rec->cFlags |= VOICE_PORTAMENTO | VOICE_PORTAMENTO_BY_MACRO;
        break;
    }
    return 0;
}

/* 0x1D and 0x1E: sweep num's length and its signed rate (h[0]) as a pitch, then the wait. */
static inline u8 mcmdPitchSweep(SYNTH_VOICE *rec, MSTEP *cmd, s32 num) {
    s32 delta;

    rec->sweepOff[num] = 0;
    rec->sweepCnt[num] = rec->sweepNum[num] = cmd->para[0] >> 8;
    delta = (s16) cmd->h[0];
    if (delta >= 0) {
        delta = hwFrq2Pitch(delta);
    } else {
        delta = -hwFrq2Pitch(-delta);
    }
    rec->sweepAdd[num] = delta << 16;
    cmd->para[0] = 0;
    return mcmdWait(rec, cmd);
}

/* 0x28: command h[3] of macro h[0] is where the voice goes at key off. */
static inline u8 mcmdTrapEvent(SYNTH_VOICE *rec, MSTEP *cmd) {
    MSTEP *addr;

    addr = (MSTEP *) dataGetMacro(cmd->h[0]);
    if (addr != NULL) {
        rec->trapEventAddr = addr;
        rec->trapEventCurAddr = &addr[cmd->h[3]];
    }
    return 0;
}

/* 0x29: nowhere again. */
static inline u8 mcmdUntrapEvent(SYNTH_VOICE *rec) {
    rec->trapEventCurAddr = NULL;
    rec->trapEventAddr = NULL;
    return 0;
}

/* 0x30: h[0] (signed) more to live, kept in 0-0xFFFF. */
static inline u8 mcmdAddAgeCounter(SYNTH_VOICE *rec, MSTEP *cmd) {
    s32 age = ((u32) rec->age >> 15) + (s16) cmd->h[0];

    if (age < 0) {
        rec->age = 0;
    } else if (age > 0xFFFF) {
        rec->age = 0x7FFF8000;
    } else {
        rec->age = age << 15;
    }
    return 0;
}

/* 0x31: h[0] to live. */
static inline u8 mcmdSetAgeCounter(SYNTH_VOICE *rec, MSTEP *cmd) {
    rec->age = cmd->h[0] << 15;
    return 0;
}

/* 0x32: global variable b[2] = b[1]. */
static inline u8 mcmdSendFlag(MSTEP *cmd) {
    synthGlobalVariable[(cmd->para[0] >> 8) & 0xFF] = (cmd->para[0] >> 16) & 0xFF;
    return 0;
}

/* 0x33: the pitch bend's range, down b[1] and up b[2]. */
static inline u8 mcmdSetPitchWheelRange(SYNTH_VOICE *rec, MSTEP *cmd) {
    rec->pbLowerKeyRange = cmd->para[0] >> 16;
    rec->pbUpperKeyRange = cmd->para[0] >> 8;
    return 0;
}

/* 0x34: reverb, times b[2] plus b[1]. */
static inline u8 mcmdScaleReverb(SYNTH_VOICE *rec, MSTEP *cmd) {
    rec->revVolScale = cmd->para[0] >> 8;
    rec->revVolOffset = cmd->para[0] >> 16;
    return 0;
}

/* 0x35: sets VOICE_BEND_AFTER_KEY_OFF. */
static inline u8 mcmdSetPitchbendAfterKeyOff(SYNTH_VOICE *rec) {
    rec->cFlags |= VOICE_BEND_AFTER_KEY_OFF;
    return 0;
}

/* 0x36: priority b[2]. */
static inline u8 mcmdSetPriority(SYNTH_VOICE *rec, MSTEP *cmd) {
    voiceSetPriority(rec, (cmd->para[0] >> 8) & 0xFF);
    return 0;
}

/* 0x37: h[0] more priority, kept in 0-0xFF. */
static inline u8 mcmdAddPriority(SYNTH_VOICE *rec, MSTEP *cmd) {
    s32 add = cmd->h[0];
    s32 prio = rec->prio + add;

    if ((s16) prio >= 0) {
        if ((s16) prio >= 0x100) {
            prio = 0xFF;
        }
    } else {
        prio = 0;
    }
    voiceSetPriority(rec, prio);
    return 0;
}

/* 0x38: the life left runs out in w[1] (0: it does not run out). */
static inline u8 mcmdSetAgeCounterSpeed(SYNTH_VOICE *rec, MSTEP *cmd) {
    if (cmd->para[1] != 0) {
        rec->ageSpeed = ((u32) rec->age >> 8) / cmd->para[1];
    } else {
        rec->ageSpeed = 0;
    }
    return 0;
}

/* 0x39: h[0] to live, plus the volume times h[3] / 128, 0xEA60 at most. */
static inline u8 mcmdSetAgeCounterByVolume(SYNTH_VOICE *rec, MSTEP *cmd) {
    u32 age = cmd->h[0] + ((u32) (((u32) rec->volume >> 16) * cmd->h[3]) >> 7);

    rec->age = (age > 0xEA60 ? 0xEA60 : age) << 15;
    return 0;
}

/* 0x40-0x48: controller b[2] times h[0] percent, joined by b[7] (0: the first), one more source of dest (4 at most).
   tstflag: the input has sources of its own. */
static inline u8 SelectSource(SYNTH_VOICE *rec, MSTEP *cmd, CTRL_DEST *dest, s32 tstflag) {
    u8 comb = cmd->b[7];
    s32 flags = rec->cFlags;
    u8 n;
    u32 i;

    if (!(flags & tstflag) || comb == 0) {
        rec->cFlags = flags | tstflag;
        dest->numSource = 0;
    }
    n = dest->numSource;
    i = n;
    if (i < 4) {
        dest->numSource = n + 1;
        dest->source[i].midiCtrl = inpTranslateExCtrl(cmd->b[2]);
        dest->source[i].combine = comb;
        dest->source[i].scale = ((s16) cmd->h[0] << 8) / 100;
    }
    return 0;
}

/* 0x50: LFO b[2]'s period, h[0] milliseconds. */
static inline u8 mcmdSetupLFO(SYNTH_VOICE *rec, MSTEP *cmd) {
    u8 n = cmd->para[0] >> 8;
    u32 time;
    s32 i;

    time = cmd->para[0] >> 16;
    sndConvertMs(&time);
    i = n;
    if (rec->lfo[i].period != 0) {
        rec->lfo[i].time = 0;
    }
    rec->lfo[i].period = time;
    return 0;
}

/* 0x65: variable b[1] of kind b[2] = h[3]. */
static inline u8 mcmdSetVarImmediate(SYNTH_VOICE *rec, MSTEP *cmd) {
    varSet(rec, cmd->para[0] >> 8, cmd->para[0] >> 16, cmd->h[3]);
    return 0;
}

/* A voice's frame: starts it (VOICE_BREAK_FIRST and _STARTING; not with VOICE_CANCEL_START, which frees it), sends
   it to its key-off macro, then runs its macro, up to 32 8-byte commands copied into cstep one at a time, until one has
   to wait. A voice that is waiting stops waiting at key off (VOICE_WAIT_KEY_OFF), when its hardware voice ends
   (VOICE_WAIT_SAMPLE_END), or when its time is up. */
void macHandleActive(SYNTH_VOICE *rec) {
    s32 flags;
    s32 i;
    MSTEP *next;
    u8 ex;

    if (rec->cFlags & (VOICE_BREAK_FIRST | VOICE_STARTING)) {
        s32 first = rec->cFlags;
        u8 lastNote;

        if (first & VOICE_BREAK_FIRST) {
            rec->cFlags = first & ~VOICE_BREAK_FIRST;
            hwBreak((u8) rec->id);
        }
        if (!(rec->cFlags & VOICE_CANCEL_START)) {
            inpInit(rec);
            rec->midi = rec->start_chan;
            rec->midiSet = rec->start_seq_slot;
            rec->panning = rec->start_pan << 16;
            rec->orgVolume = rec->volume = rec->start_volume << 16;
            rec->track = rec->start_seq_group;
            lastNote = inpGetMidiLastNote(rec->midi, rec->midiSet);
            if (lastNote != 0xFF) {
                rec->lastNote = lastNote;
            } else {
                rec->lastNote = rec->orgNote;
            }
            inpSetMidiLastNote(rec->midi, rec->midiSet, rec->orgNote);
            if (rec->id != -1 && rec->midi != 0xFF) {
                u8 idx = rec->id;

                if (rec->midiSet == 0xFF) {
                    synth_last_fxstarted[idx] = idx;
                } else {
                    synth_last_started[rec->midiSet][rec->midi] = idx;
                }
            }
            rec->portDuration = 0x1F4;
            rec->sInfo = 0x4000AC44;
            rec->pbLowerKeyRange = 2;
            rec->pbUpperKeyRange = 2;
            rec->revVolScale = 0x80;
            rec->portTime = 0;
            rec->portType = 0;
            rec->revVolOffset = 0;
            rec->loop = 0;
            rec->sweepNum[0] = 0;
            rec->sweepNum[1] = 0;
            rec->sweepOff[0] = 0;
            rec->sweepOff[1] = 0;
            rec->lfo[0].period = 0;
            rec->lfo[0].value = 0;
            rec->lfo[1].period = 0;
            rec->lfo[1].value = 0;
            rec->trapEventAddr = NULL;
            rec->trapEventCurAddr = NULL;
            rec->pbLast = 0x2000;
            rec->curOutputVolume = 0;
            rec->vGroup = rec->start_vol_group;
            rec->cFlags &= VOICE_KEY_OFF;
            for (i = 0; (u8) i < 0x10; i++) {
                rec->local_vars[(u8) i] = 0;
            }
            rec->waitTime = 0;
            rec->time = 0;
        } else {
            rec->cFlags = 0;
            voiceFree(rec);
            return;
        }
    }
    next = rec->trapEventCurAddr;
    if (next != NULL) {
        if (!(rec->cFlags & VOICE_PEDAL)) {
            if (rec->cFlags & VOICE_KEY_OFF) {
                rec->addr = rec->trapEventAddr;
                rec->curAddr = next;
                rec->wait = 0;
                rec->trapEventCurAddr = NULL;
                rec->trapEventAddr = NULL;
            }
        }
    }
    if (rec->wait == 0) {
        DebugMacroSteps = 0;
        while (++DebugMacroSteps < 0x21) {
            cstep.para[0] = rec->curAddr->para[0];
            cstep.para[1] = rec->curAddr->para[1];
            rec->curAddr++;
            switch (cstep.para[0] & 0x7F) {
            case 0x00:
                ex = mcmdEndOfMacro(rec);
                break;
            case 0x01:
                ex = snd_macro_cmd_return(rec, &cstep);
                break;
            case 0x02:
                ex = mcmdIfKey(rec, &cstep);
                break;
            case 0x03:
                ex = mcmdIfVelocity(rec, &cstep);
                break;
            case 0x04:
                ex = mcmdWait(rec, &cstep);
                break;
            case 0x05:
                ex = mcmdLoop(rec, &cstep);
                break;
            case 0x06:
                ex = mcmdGosub(rec, &cstep);
                break;
            case 0x07:
                ex = mcmdWaitMs(rec, &cstep);
                break;
            case 0x08:
                ex = mcmdPlayMacro(rec, &cstep);
                break;
            case 0x09:
                ex = mcmdSendKeyOff(rec, &cstep);
                break;
            case 0x0A:
                ex = mcmdIfModulation(rec, &cstep);
                break;
            case 0x0B:
                ex = mcmdSetPianoPanning(rec, &cstep);
                break;
            case 0x0C:
                ex = mcmdSetADSR(rec, &cstep);
                break;
            case 0x0D:
                ex = mcmdScaleVolume(rec, &cstep);
                break;
            case 0x0E:
                ex = mcmdSetPanning(rec, &cstep);
                break;
            case 0x0F:
                ex = DoEnvelopeCalculation(rec, &cstep, rec->volume);
                break;
            case 0x10:
                ex = mcmdStartSample(rec, &cstep);
                break;
            case 0x11:
                ex = mcmdStopSample(rec);
                break;
            case 0x12:
                ex = mcmdKeyOff(rec);
                break;
            case 0x13:
                ex = mcmdIfRandom(rec, &cstep);
                break;
            case 0x14:
                ex = DoEnvelopeCalculation(rec, &cstep, 0);
                break;
            case 0x17:
                ex = mcmdRandomKey(rec, &cstep);
                break;
            case 0x18:
                ex = mcmdAddKey(rec, &cstep);
                break;
            case 0x19:
                ex = mcmdSetKey(rec, &cstep);
                break;
            case 0x1A:
                ex = mcmdLastKey(rec, &cstep);
                break;
            case 0x1B:
                ex = mcmdPortamento(rec, &cstep);
                break;
            case 0x1C:
                ex = mcmdVibrato(rec, &cstep);
                break;
            case 0x1D:
                ex = mcmdPitchSweep(rec, &cstep, 0);
                break;
            case 0x1E:
                ex = mcmdPitchSweep(rec, &cstep, 1);
                break;
            case 0x1F:
                ex = mcmdSetPitch(rec, &cstep);
                break;
            case 0x28:
                ex = mcmdTrapEvent(rec, &cstep);
                break;
            case 0x29:
                ex = mcmdUntrapEvent(rec);
                break;
            case 0x30:
                ex = mcmdAddAgeCounter(rec, &cstep);
                break;
            case 0x31:
                ex = mcmdSetAgeCounter(rec, &cstep);
                break;
            case 0x32:
                ex = mcmdSendFlag(&cstep);
                break;
            case 0x33:
                ex = mcmdSetPitchWheelRange(rec, &cstep);
                break;
            case 0x34:
                ex = mcmdScaleReverb(rec, &cstep);
                break;
            case 0x35:
                ex = mcmdSetPitchbendAfterKeyOff(rec);
                break;
            case 0x36:
                ex = mcmdSetPriority(rec, &cstep);
                break;
            case 0x37:
                ex = mcmdAddPriority(rec, &cstep);
                break;
            case 0x38:
                ex = mcmdSetAgeCounterSpeed(rec, &cstep);
                break;
            case 0x39:
                ex = mcmdSetAgeCounterByVolume(rec, &cstep);
                break;
            case 0x40:
                ex = SelectSource(rec, &cstep, &rec->inputs[0], VOICE_OWN_VOLUME);
                break;
            case 0x41:
                ex = SelectSource(rec, &cstep, &rec->inputs[1], VOICE_OWN_PANNING);
                break;
            case 0x42:
                ex = SelectSource(rec, &cstep, &rec->inputs[3], VOICE_OWN_PITCH_BEND);
                break;
            case 0x43:
                ex = SelectSource(rec, &cstep, &rec->inputs[5], VOICE_OWN_MODULATION);
                break;
            case 0x44:
                ex = SelectSource(rec, &cstep, &rec->inputs[6], VOICE_OWN_PEDAL);
                break;
            case 0x45:
                ex = SelectSource(rec, &cstep, &rec->inputs[7], VOICE_OWN_PORTAMENTO);
                break;
            case 0x46:
                ex = SelectSource(rec, &cstep, &rec->inputs[8], VOICE_OWN_REVERB);
                break;
            case 0x47:
                ex = SelectSource(rec, &cstep, &rec->inputs[2], VOICE_OWN_SURROUND);
                break;
            case 0x48:
                ex = SelectSource(rec, &cstep, &rec->inputs[4], VOICE_OWN_DOPPLER);
                break;
            case 0x50:
                ex = mcmdSetupLFO(rec, &cstep);
                break;
            case 0x60:
                ex = mcmdVarCalculation(rec, &cstep, 0);
                break;
            case 0x61:
                ex = mcmdVarCalculation(rec, &cstep, 1);
                break;
            case 0x62:
                ex = mcmdVarCalculation(rec, &cstep, 2);
                break;
            case 0x63:
                ex = mcmdVarCalculation(rec, &cstep, 3);
                break;
            case 0x64:
                ex = mcmdVarCalculation(rec, &cstep, 4);
                break;
            case 0x65:
                ex = mcmdSetVarImmediate(rec, &cstep);
                break;
            case 0x70:
                ex = mcmdIfVarCompare(rec, &cstep, 0);
                break;
            case 0x71:
                ex = mcmdIfVarCompare(rec, &cstep, 1);
                break;
            default:
                ex = 0;
                break;
            }
            if (ex) {
                break;
            }
        }
        rec->time += gSndTickTime;
        return;
    }
    flags = rec->cFlags;
    rec->time += gSndTickTime;
    if (flags & VOICE_WAIT_KEY_OFF) {
        if (!(flags & VOICE_PEDAL)) {
            if (flags & VOICE_KEY_OFF) {
                rec->cFlags = flags & ~VOICE_WAIT_KEY_OFF;
                rec->wait = 0;
                rec->waitTime = rec->time;
            }
        }
    }
    if ((rec->cFlags & VOICE_WAIT_SAMPLE_END) && !(hwIsActive((u8) rec->id) & 0xFF)) {
        rec->wait = 0;
        rec->cFlags &= ~VOICE_WAIT_SAMPLE_END;
        rec->waitTime = rec->time;
    }
    if (rec->wait != -1U && rec->time >= rec->wait) {
        rec->waitTime = rec->wait;
        rec->wait = 0;
    }
}

/* Starts macro id >> 16 on a voice from voiceAllocate, with the priority and the most voices from id's two low
   bytes (SYNTH_KEY_FX in key: a sound effect, a channel of its own); returns the voice's handle, or vidMakeNew's
   result when new_vid is set; -1 when there is no such macro or no voice. */
s32 macStart(u32 id, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid,
             u8 vGroup) {
    MSTEP *addr;
    SYNTH_VOICE *rec;
    u8 note = key;
    u8 priority = id >> 8;
    u32 macid = id >> 16;
    u8 maxVoices = id;
    s32 voice;

    addr = (MSTEP *)dataGetMacro(macid);
    if (addr != NULL) {
        voice = voiceAllocate(priority, maxVoices, allocId, note >> 7);
        if (voice != -1) {
            rec = &synthVoice[voice];
            vidRemoveVoiceReferences(rec);
            rec->cFlags = (rec->cFlags & VOICE_SAMPLE_ON) | VOICE_STARTING;
            if ((u8)hwIsActive(voice)) {
                rec->cFlags |= VOICE_BREAK_FIRST;
            }
            rec->wait = 0;
            if (key & SYNTH_KEY_FX) {
                note = key & ~SYNTH_KEY_FX;
                rec->fxFlag = 1;
                inpResetMidiCtrl((u8) voice, 0xFF);
                rec->start_chan = voice;
                rec->start_seq_slot = 0xFF;
            } else {
                rec->fxFlag = 0;
                rec->start_chan = midi;
                rec->start_seq_slot = midiSet;
            }
            rec->macroId = macid;
            rec->allocId = allocId;
            rec->age = 0x75300000;
            rec->ageSpeed = 0x400;
            rec->addr = addr;
            rec->curAddr = &addr[step];
            rec->curDetune = 0;
            rec->curNote = rec->orgNote = note;
            rec->start_volume = vol;
            rec->start_pan = panning;
            rec->start_seq_group = trackid;
            rec->child = -1;
            rec->parent = -1;
            rec->ret_macro = NULL;
            rec->start_vol_group = vGroup;
            rec->id = (macid << 16) | (note << 8) | voice;
            voiceSetPriority(rec, priority);
            if (new_vid != 0) {
                return vidMakeNew(rec);
            }
            return rec->id;
        }
    }
    return -1;
}

void voiceInitLastStarted(void) {
    u32 i;
    u32 j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 16; j++) {
            synth_last_started[i][j] = 0xFF;
        }
    }
    for (j = 0; j < 32; j++) {
        synth_last_fxstarted[j] = 0xFF;
    }
}

void voiceResetLastStarted(SYNTH_VOICE *svoice) {
    u8 i;

    if (svoice->id != -1 && svoice->midi != 0xFF) {
        i = svoice->id;
        if (svoice->midiSet == 0xFF) {
            if (synth_last_fxstarted[i] == i) {
                synth_last_fxstarted[i] = 0xFF;
            }
        } else {
            if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
                synth_last_started[svoice->midiSet][svoice->midi] = 0xFF;
            }
        }
    }
}

void voiceSetLastStarted(SYNTH_VOICE *svoice) {
    u8 i;

    if (svoice->id != -1 && svoice->midi != 0xFF) {
        i = svoice->id;
        if (svoice->midiSet == 0xFF) {
            synth_last_fxstarted[i] = i;
        } else {
            synth_last_started[svoice->midiSet][svoice->midi] = i;
        }
    }
}

s32 voiceIsLastStarted(SYNTH_VOICE *svoice) {
    u8 i;

    if (svoice->id != -1 && svoice->midi != 0xFF) {
        i = svoice->id;
        if (svoice->midiSet == 0xFF) {
            if (synth_last_fxstarted[i] == i) {
                return 1;
            }
        } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
            return 1;
        }
    }
    return 0;
}

/* Sets the modulation (controllers 1 and 0x21) of every voice on vid's chain to modu's high and low
   7 bits; -1 when the chain is empty or sound is off. */
s32 sndFXModulation(s32 vid, u16 modu) {
    s32 ret = -1;
    SYNTH_VOICE *rec;
    s32 i;

    if (sndActive != 0) {
        hwDisableIrq();
        vid = vidGetInternalId(vid);
        while (vid != -1) {
            i = vid & 0xFF;
            rec = &synthVoice[i];
            if (rec->id != vid) {
                break;
            }
            if (rec->cFlags & VOICE_STARTING) {
                inpSetMidiCtrl(1, i, rec->start_seq_slot, (u8) ((modu) >> 7));
                inpSetMidiCtrl(0x21, i, rec->start_seq_slot, (u8) (modu & 0x7F));
            } else {
                inpSetMidiCtrl(1, i, rec->midiSet, (u8) ((modu) >> 7));
                inpSetMidiCtrl(0x21, i, rec->midiSet, (u8) (modu & 0x7F));
            }
            vid = synthVoice[i].child;
            ret = 0;
        }
        hwEnableIrq();
    }
    return ret;
}

/* Sets the reverb (controller 0x5B) of every voice on vid's chain; -1 when the chain is empty or
   sound is off. */
s32 sndFXReverb(s32 vid, u8 reverb) {
    s32 ret = -1;
    s32 i;

    if (sndActive != 0) {
        hwDisableIrq();
        vid = vidGetInternalId(vid);
        while (vid != -1) {
            i = vid & 0xFF;
            if (synthVoice[i].id != vid) {
                break;
            }
            if (synthVoice[i].cFlags & VOICE_STARTING) {
                inpSetMidiCtrl(0x5B, i, synthVoice[i].start_seq_slot, reverb);
            } else {
                inpSetMidiCtrl(0x5B, i, synthVoice[i].midiSet, reverb);
            }
            vid = synthVoice[i].child;
            ret = 0;
        }
        hwEnableIrq();
    }
    return ret;
}

/* sndFXReverb for the pedal, controller 0x40. */
s32 sndFXPedal(s32 vid, u8 pedal) {
    s32 ret = -1;
    s32 i;

    if (sndActive != 0) {
        hwDisableIrq();
        vid = vidGetInternalId(vid);
        while (vid != -1) {
            i = vid & 0xFF;
            if (synthVoice[i].id != vid) {
                break;
            }
            if (synthVoice[i].cFlags & VOICE_STARTING) {
                inpSetMidiCtrl(0x40, i, synthVoice[i].start_seq_slot, pedal);
            } else {
                inpSetMidiCtrl(0x40, i, synthVoice[i].midiSet, pedal);
            }
            vid = synthVoice[i].child;
            ret = 0;
        }
        hwEnableIrq();
    }
    return ret;
}

void sndSetHooks(SND_HOOKS *hooks) {
    salHooks = *hooks;
}

void snd_halt_output(void) {
    snd_hw_halt_output();
}

void sndVolume(s32 volume, s32 time, s32 volgroup) {
    if (sndActive != 0) {
        hwDisableIrq();
        synthVolume(volume, time, volgroup, 0, 0);
        hwEnableIrq();
    }
}

void sndMasterVolume(s32 volume, s32 time, s32 music, s32 fx) {
    if (sndActive != 0) {
        hwDisableIrq();
        if (music & 0xFF) {
            synthVolume(volume, time, 0x15, 0, 0);
        }
        if (fx & 0xFF) {
            synthVolume(volume, time, 0x16, 0, 0);
        }
        hwEnableIrq();
    }
}

void snd_set_mono_mode(s8 mono) {
    synthIsMono = mono;
}

void sndPauseVolume(s32 volume, s32 time, s32 vGroup) {
    if (sndActive != 0) {
        hwDisableIrq();
        synthPauseVolume(volume, time, vGroup);
        hwEnableIrq();
    }
}

void sndSilence(void) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqKillAllInstances();
        s3dKillAllEmitter();
        synthKillAllVoices(0);
        hwEnableIrq();
    }
}

/* TRUE when no sound slot is busy. */
s32 sndIsIdle(void) {
    u8 flag = 0;
    s32 i;

    if (sndActive != 0) {
        synthIdleWaitActive = 1;
        if (!(u8)hwGlobalActivity()) {
            for (i = 0; i < gSndVoiceCount; i++) {
                flag |= hwIsActive(i);
            }
        } else {
            flag = 1;
        }
        synthIdleWaitActive = 0;
    }
    return flag == 0;
}

s32 sndFXStart(s32 fid, s32 vol, s32 pan) {
    s32 v;

    v = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        v = synthFXStart(fid & 0xFFFF, vol, pan);
        hwEnableIrq();
    }
    return v;
}

s32 sndFXCheck(s32 vid) {
    s32 t = vidGetInternalId(vid);

    if (t != -1) {
        return vid;
    }
    return -1;
}

s32 sndFXKeyOff(s32 vid) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = synthSendKeyOff(vid);
        hwEnableIrq();
    }
    return ret;
}

s32 sndFXPanning(s32 vid, u8 pan) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = snd_synth_send_pan(vid, pan);
        hwEnableIrq();
    }
    return ret;
}

s32 sndFXSurroundPanning(s32 vid, u8 span) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = snd_synth_send_surround_pan(vid, span);
        hwEnableIrq();
    }
    return ret;
}

s32 sndFXPitchBend(s32 vid, u16 pb) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = snd_synth_send_pitch_bend(vid, pb);
        hwEnableIrq();
    }
    return ret;
}

s32 sndFXDoppler(s32 vid, u16 doppler) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = snd_synth_send_doppler(vid, doppler);
        hwEnableIrq();
    }
    return ret;
}

s32 sndFXVolume(s32 vid, u8 vol) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = synthFXVolume(vid, vol);
        hwEnableIrq();
    }
    return ret;
}

void sndFXAssignVolGroup2FXId(u16 fid, u8 vGroup) {
    FX_TAB *fx;

    if (sndActive != 0) {
        hwDisableIrq();
        fx = dataGetFX(fid);
        if (fx != NULL) {
            if (vGroup != 0xFE) {
                fx->vGroup = vGroup;
                synthSetMusicVolumeType(vGroup, 3);
            } else {
                fx->vGroup = 0x1F;
            }
        }
        hwEnableIrq();
    }
}

s16 sndReadFlag(s32 num) {
    return synthGlobalVariable[num & 0xF];
}

s16 sndWriteFlag(s32 num, s16 value) {
    u16 old;

    num &= 0xF;
    hwDisableIrq();
    old = synthGlobalVariable[num];
    synthGlobalVariable[num] = value;
    hwEnableIrq();
    return old;
}

void snd_set_aux_fx(SndAuxFxCfg *cfg) {
    if (sndActive != 0) {
        snd_hw_set_aux_fx(cfg);
    }
}

void snd_remove_aux_fx(void) {
    if (sndActive != 0) {
        hwDisableIrq();
        snd_hw_remove_aux_fx();
        hwEnableIrq();
    }
}
