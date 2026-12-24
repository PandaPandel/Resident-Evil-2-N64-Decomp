#include "common.h"
#include "musyx.h"

u8 sndActive = 0;

u8 gSndJitterFlag = 0;

static s32 synthTicksPerSecond[9];
static u8 synthUnused[0x400]; /* not read anywhere */
u8 gSndMaxFxVoices;
static s32 synthUnusedWord;
SYNTH_VOICE synthVoice[32];
s32 gSndTickTime; /* ticks this frame */
u8 gSndDriverInfo[520];
u8 gSndVoiceCount;
u8 gSndMaxMusicVoices;
u8 synthTrackVolume[64];
static SYNTHMasterFader synthMasterFader[32];
s32 gSndTickSamples;
s32 gSndSynthRate;
volatile u8 synthIdleWaitActive;
u8 synthIsMono;
s16 synthGlobalVariable[16];

/* Portamento: hands every voice that plays on this MIDI channel to a new note, sliding there from its old pitch.
   The voices are chained by child and parent. Returns the first one's handle, or -1. */
s32 do_voice_portamento(u8 note, u8 midi, u8 midiSet) {
    SYNTH_VOICE *sv;
    SYNTH_VOICE *last_sv;
    s32 vid = -1;
    s32 id;
    u32 i;

    sv = synthVoice;
    for (i = 0; i < gSndVoiceCount; i++, sv++) {
        if (sv->id != -1 && sv->midi == midi && sv->midiSet == midiSet && (sv->cFlags & VOICE_SAMPLE_ON)
            && (sv->cFlags & (VOICE_KEY_OFF | VOICE_PEDAL)) != VOICE_KEY_OFF && (hwIsActive(i) & 0xFF)) {
            s32 bend = sv->curDetune;
            u8 key = sv->curNote;
            s32 from = sv->orgNote;
            u32 old;
            s32 d;
            s32 v;
            s32 n;

            from &= 0xFF;
            last_sv = sv;
            n = note;
            sv->orgNote = n;
            sv->curDetune = 0;
            sv->portTime = 0;
            d = key;
            d -= from;
            v = n + d;
            sv->lastNote = key;
            old = sv->curNote;
            sv->curNote = v;
            sv->cFlags |= VOICE_PORT_PITCH_SET;
            sv->portCurPitch = (old << 16) + (bend << 16) / 100;
            vidRemoveVoiceReferences(&synthVoice[i]);
            if (vid == -1) {
                sv->child = vid;
                sv->parent = vid;
                vid = vidMakeNew(&synthVoice[i]);
                id = sv->id;
            } else {
                synthVoice[id & 0xFF].child = last_sv->id;
                last_sv->parent = id;
                id = last_sv->id;
            }
        }
    }
    if (vid != -1) {
        voiceSetLastStarted(last_sv);
        inpSetMidiLastNote(last_sv->midi, last_sv->midiSet, last_sv->curNote);
    }
    return vid;
}

/* Inlined into StartLayer and synthStartSound; its own copy comes out at the end of the file, as in the
   game. */
inline s32 check_portamento(u8 key, u8 midi, u8 midiSet) {
    s32 vid;

    if (midi != 0xFF && inpGetMidiPortState(midi, midiSet)) {
        vid = do_voice_portamento(key & 0x7F, midi, midiSet);
        if (vid != -1) {
            return vid;
        }
    }
    return -1;
}

/* Starts every entry of layer table id_prio_max >> 16 whose note range holds key, chained by child and parent.
   Returns the first one's handle, or the handle check_portamento found, or -1. */

s32 StartLayer(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid,
               u8 vGroup) {
    u16 n;
    LAYER *l;
    s32 vid = -1;
    s32 prev;
    s32 new_id;
    s32 i;

    l = (LAYER *)dataGetLayer(id_prio_max >> 16, &n);
    if (l != NULL) {
        for (i = 0; i < n; i++) {
            if (l[i].id != 0xFFFF && (key & 0x7F) >= l[i].keyLow && (key & 0x7F) <= l[i].keyHigh) {
                s32 k = (key & 0x7F) + l[i].transpose;
                s32 p;
                u8 v;
                s32 prio;
                s32 ofs;
                u32 id;

                s32 tmp_vid;

                k = k < 0x80 ? (k >= 0 ? k : 0) : 0x7F;
                tmp_vid = check_portamento(k, midi, midiSet);
                if (tmp_vid != -1) {
                    return tmp_vid;
                }
                if (!(l[i].panning & PANNING_FIXED)) {
                    p = l[i].panning - 0x40;
                    p += panning;
                    p = p >= 0 ? (p >= 0x80 ? 0x7F : p) : 0;
                } else {
                    p = 0x80;
                }
                v = vol * l[i].volume / 127;
                prio = (id_prio_max >> 8) & 0xFF;
                prio += l[i].prioOffset;
                prio = prio < 0x100 ? (prio >= 0 ? prio : 0) : 0xFF;
                id = (id_prio_max & 0xFF) | (prio << 8) | (l[i].id << 16);
                if (!(l[i].id & SND_ID_KIND_MASK)) {
                    if (vid == -1) {
                        prev = macStart(id, allocId, k | (key & SYNTH_KEY_FX), v, p, midi, midiSet,
                                                    step, trackid, 0, vGroup);
                        if (prev != -1) {
                            vid = vidMakeNew(&synthVoice[prev & 0xFF]);
                        }
                    } else {
                        new_id = macStart(id, allocId, k | (key & SYNTH_KEY_FX), v, p, midi, midiSet,
                                                 step, trackid, 0, vGroup);
                        if (new_id != -1) {
                            synthVoice[prev & 0xFF].child = new_id;
                            synthVoice[new_id & 0xFF].parent = prev;
                            prev = new_id;
                        }
                    }
                }
            }
        }
    }
    return vid;
}

/* Starts sound id_prio_max >> 16: a macro, or the ones a keymap or a layer table names (SND_ID_).
   prioOffset is added to the priority in bits 8-15. Returns the voice's handle, or -1. */
s32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup,
                    s16 prioOffset) {
    u16 id = id_prio_max >> 16;
    s32 prio = ((id_prio_max >> 8) & 0xFF) + prioOffset;
    s32 k;
    s32 r;
    s32 o;
    KEYMAP *keymap;

    prio = prio < 0 ? 0 : prio > 0xFF ? 0xFF : prio;
    id_prio_max = (id_prio_max & 0xFFFF00FF) | (prio << 8);
    switch (id & SND_ID_KIND_MASK) {
    case SND_ID_MACRO:
        r = check_portamento(key, midi, midiSet);
        if (r != -1) {
            return r;
        }
        return macStart(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet, step, trackid, 1, vGroup);
    case SND_ID_KEYMAP:
        keymap = (KEYMAP *) dataGetKeymap(id);
        if (keymap != NULL) {
            o = key & 0x7F;
            if (keymap[o].id == 0xFFFF) {
                return -1;
            }
            if (!(keymap[o].panning & PANNING_FIXED)) {
                r = keymap[key].panning - 0x40;
                r += panning;
                if (r < 0) {
                    panning = 0;
                } else if (r > 0x7F) {
                    panning = 0x7F;
                } else {
                    panning = r;
                }
            } else {
                panning = 0x80;
            }
            k = (key & 0x7F) + keymap[o].transpose;
            k = k < 0x80 ? (k >= 0 ? k : 0) : 0x7F;
            prio += keymap[o].prioOffset;
            prio = prio < 0x100 ? (prio >= 0 ? prio : 0) : 0xFF;
            id_prio_max &= 0xFF;
            id_prio_max |= prio << 8;
            id_prio_max |= keymap[o].id << 16;
            if (!(keymap[o].id & SND_ID_KIND_MASK)) {
                r = check_portamento(k, midi, midiSet);
                if (r != -1) {
                    return r;
                }
                return macStart(id_prio_max, id, k | (key & SYNTH_KEY_FX), vol, panning, midi, midiSet, step,
                                            trackid, 1, vGroup);
            }
            return StartLayer(id_prio_max, id, k | (key & SYNTH_KEY_FX), vol, panning, midi, midiSet, step, trackid,
                                        vGroup);
        }
        break;
    case SND_ID_LAYER:
        return StartLayer(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet, step, trackid, vGroup);
    default:
        return -1;
    }
    return -1;
}

#define CLAMP7F(x) ((s32)(x) < 0 ? 0 : ((u32)(x) > 0x7F0000 ? 0x7F0000 : (x)))

/* Portamento: moves portCurPitch toward the target pitch; returns the pitch to play. */
static inline u32 apply_portamento(SYNTH_VOICE *svoice, u32 ccents) {
    u32 out = ccents;

    if (svoice->cFlags & VOICE_PORTAMENTO) {
        s32 n = (u32)(svoice->portDuration - svoice->portTime) >> 8;

        if (n > 0) {
            u32 old_portCurPitch = svoice->portCurPitch;

            svoice->portCurPitch = old_portCurPitch + (gSndTickTime * ((s32)(ccents - old_portCurPitch) >> 8)) / n;
            if ((old_portCurPitch < ccents && svoice->portCurPitch < ccents) || (ccents < old_portCurPitch && ccents < svoice->portCurPitch)) {
                out = svoice->portCurPitch;
                svoice->portTime += gSndTickTime;
            } else {
                svoice->portTime = svoice->portDuration;
            }
        }
    }
    return out;
}

/* Once per frame: updates every voice's LFOs, envelopes, pitch and volume, then the fades of
   synthMasterFader. */
void snd_synth_update_voices(void) {
    SYNTH_VOICE *rec;
    SYNTHMasterFader *p;
    s32 i;
    s32 j;
    s32 k;

    rec = synthVoice;
    for (i = 0; i < gSndVoiceCount; i++, rec++) {
        if (rec->addr != 0) {
            macHandleActive(rec);
        } else if (!(u8)hwIsActive(i)) {
            continue;
        }
        if (rec->block == 0) {
            u32 pitch;
            s32 bend;
            s32 vol;
            s32 pan;
            s32 rev;
            s32 echo;
            u8 inst;

            for (j = 0; j < 2; j++) {
                if (rec->lfo[j].period != 0) {
                    u32 ph = rec->lfo[j].time + gSndTickTime;

                    rec->lfo[j].time = ph;
                    rec->lfo[j].value = sndSin(
                        (u16)((ph % rec->lfo[j].period) * 16 / (rec->lfo[j].period >> 8)));
                }
            }
            if (rec->cFlags & VOICE_VIBRATO) {
                u32 ph = rec->vibCurTime + gSndTickTime;
                u32 per = rec->vibPeriod;

                rec->vibCurTime = ph;
                rec->vibCurOffset = sndSin((u16)((ph % per) * 16 / (per >> 8)));
            }
            for (j = 0; j < 2; j++) {
                if (rec->sweepNum[j] != 0) {
                    if (--rec->sweepCnt[j] == 0) {
                        rec->sweepCnt[j] = rec->sweepNum[j];
                        rec->sweepOff[j] = 0;
                    } else {
                        rec->sweepOff[j] += rec->sweepAdd[j];
                    }
                }
            }
            if (rec->midi != 0xFF && inpGetPedal(rec) > 0x1F80) {
                rec->cFlags |= VOICE_PEDAL;
            } else {
                rec->cFlags &= ~VOICE_PEDAL;
            }
            if (!(rec->cFlags & VOICE_PORTAMENTO_BY_MACRO)) {
                if (rec->midi != 0xFF) {
                    if (inpGetPortamento(rec) <= 0x1F80) {
                        rec->cFlags &= ~VOICE_PORTAMENTO;
                        inpSetMidiPortState(rec->midi, rec->midiSet, 0);
                    } else {
                        if (!(rec->cFlags & VOICE_PORTAMENTO)) {
                            if (!(rec->cFlags & VOICE_PORT_PITCH_SET)) {
                                if (rec->portType == 1 && !(rec->cFlags & VOICE_PAST_FIRST_UPDATE)) {
                                    rec->portTime = 0;
                                } else {
                                    rec->portTime = rec->portDuration;
                                }
                                rec->portCurPitch = rec->lastNote << 16;
                            }
                            if (rec->midi != 0xFF) {
                                inpSetMidiPortState(rec->midi, rec->midiSet, 1);
                            }
                        }
                        rec->cFlags |= VOICE_PORTAMENTO;
                    }
                }
                rec->cFlags |= VOICE_PAST_FIRST_UPDATE;
            }
            if (rec->cFlags & VOICE_START_SAMPLE) {
                rec->cFlags = (rec->cFlags & ~VOICE_START_SAMPLE) | VOICE_SAMPLE_ON;
                hwStart(i);
            }
            if (rec->cFlags & VOICE_SAMPLE_KEY_OFF) {
                if (!(rec->cFlags & VOICE_PEDAL)) {
                    rec->cFlags &= ~(VOICE_SAMPLE_ON | VOICE_SAMPLE_KEY_OFF);
                    hwKeyOff(i);
                }
            }
            if (rec->age != 0) {
                rec->age -= rec->ageSpeed * gSndTickTime;
                if (rec->age < 0) {
                    rec->age = 0;
                }
            }
            if (rec->cFlags & VOICE_PAN_SLIDE) {
                rec->panning = rec->panTarget - (rec->panTime >> 8) * rec->panDelta;
                rec->panning = CLAMP7F(rec->panning);
                if ((rec->panTime -= gSndTickTime) == 0) {
                    rec->cFlags &= ~VOICE_PAN_SLIDE;
                    rec->panning = rec->panTarget;
                }
            }
            pitch = (rec->curNote << 16) + (rec->curDetune << 16) / 100;
            if (rec->cFlags & (VOICE_SAMPLE_ON | VOICE_BEND_AFTER_KEY_OFF)) {
                if (rec->midi == 0xFF) {
                    goto no_bend;
                }
                bend = inpGetPitchBend(rec);
                rec->pbLast = bend;
            } else {
                bend = rec->pbLast;
            }
            if (bend != 0x2000) {
                bend -= 0x2000;
                if (bend < 0) {
                    pitch += (rec->pbLowerKeyRange * bend) << 3;
                } else {
                    pitch += (rec->pbUpperKeyRange * bend) << 3;
                }
            }
        no_bend:
            if (rec->cFlags & VOICE_VIBRATO) {
                s32 depth = (rec->vibKeyRange << 8) + (rec->vibCentRange << 8) / 100;
                s32 lfo;

                if ((rec->cFlags & VOICE_VIBRATO_BY_MOD) && rec->midi != 0xFF) {
                    lfo = (rec->vibCurOffset * (inpGetModulation(rec) >> 7)) >> 7;
                } else {
                    lfo = rec->vibCurOffset;
                }
                pitch += (depth * lfo) >> 4;
            }
            pitch = apply_portamento(rec, pitch);
            {
                u32 frac = pitch & 0xFFFF;
                u32 rate = sndGetPitch(pitch >> 16, rec->sInfo) << 16;

                if (frac != 0) {
                    u32 semi = rate >> 16;

                    rate += (sndPitchUpOne(semi) - semi) * frac;
                }
                pitch = rate + (rec->sweepOff[0] + rec->sweepOff[1]);
            }
            if (rec->midi != 0xFF) {
                pitch = ((pitch >> 16) * inpGetDoppler(rec)) >> 13;
            } else {
                pitch >>= 16;
            }
            if (gSndJitterFlag != 0 && gSndJitterFlag != 0x2A) {
                pitch += (u8)sndRand() - 0x80;
            }
            hwSetPitch(i, (u16)pitch);
            if (rec->cFlags & VOICE_VOLUME_SLIDE) {
                rec->volume = rec->envTarget - ((u32)rec->volume_time >> 8) * rec->envDelta;
                rec->volume = CLAMP7F(rec->volume);
                if ((rec->volume_time -= gSndTickTime) <= 0) {
                    rec->cFlags &= ~VOICE_VOLUME_SLIDE;
                    rec->volume = rec->envTarget;
                }
            }
            p = &synthMasterFader[rec->vGroup];
            vol = rec->volume;
            vol = (vol >> 7) * p->pauseVol.h.hi;
            vol = (vol >> 7) * p->volume.h.hi;
            pan = rec->panning;
            inst = rec->midi;
            vol = (vol >> 7) * synthMasterFader[rec->fxFlag ? 22 : 21].volume.h.hi;
            if (rec->track != 0xFF) {
                vol = (vol >> 7) * synthTrackVolume[rec->track];
            }
            if (synthIsMono == 0) {
                rev = 0;
                if (inst != 0xFF) {
                    vol = (vol >> 7) * (inpGetVolume(rec) >> 7);
                    if (pan != 0x800000) {
                        pan += ((inpGetPanning(rec) >> 7) - 0x40) << 16;
                        pan = pan < 0 ? 0 : (pan > 0x7F0000 ? 0x7F0000 : pan);
                    }
                    rev = inpGetSurPanning(rec) << 9;
                    if (rev > 0x7F0000) {
                        rev = 0x7F0000;
                    }
                }
            } else {
                if (inst != 0xFF) {
                    vol = (vol >> 7) * (inpGetVolume(rec) >> 7);
                }
                pan = 0x400000;
                rev = 0;
            }
            if (i == 0) {
                snd_clear_jitter_flag();
            }
            if (inst != 0xFF) {
                echo = ((inpGetReverb(rec) >> 7) * vol) >> 7;
                if (echo > 0x7F0000) {
                    echo = 0x7F0000;
                }
                echo = (echo >> 7) * rec->revVolScale;
                if (echo > 0x7F0000) {
                    echo = 0x7F0000;
                }
                echo += rec->revVolOffset << 16;
                if (echo > 0x7F0000) {
                    echo = 0x7F0000;
                }
            } else {
                echo = 0;
            }
            rec->curOutputVolume = vol >> 8;
            hwSetVolume(i, vol, pan, rev, echo);
        }
    }
    for (k = 0; k < 32; k++) {
        if (synthMasterFader[k].time != 0) {
            synthMasterFader[k].volume.w = synthMasterFader[k].target - (synthMasterFader[k].time >> 8) * synthMasterFader[k].step;
            if (synthMasterFader[k].volume.w < 0) {
                synthMasterFader[k].volume.w = 0;
            }
            if ((synthMasterFader[k].time -= gSndTickTime) <= 0) {
                synthMasterFader[k].time = 0;
                synthMasterFader[k].volume.w = synthMasterFader[k].target;
                switch (synthMasterFader[k].seqMode) {
                    case 1:
                        seqStop(synthMasterFader[k].seqId);
                        break;
                    case 2:
                        seqPause(synthMasterFader[k].seqId);
                        break;
                    case 3:
                        seqMute(synthMasterFader[k].seqId, 0, 0);
                        break;
                }
            }
        }
        if (synthMasterFader[k].pauseTime != 0) {
            synthMasterFader[k].pauseVol.w = synthMasterFader[k].pauseTarget - (synthMasterFader[k].pauseTime >> 8) * synthMasterFader[k].scale_step;
            if (synthMasterFader[k].pauseVol.w < 0) {
                synthMasterFader[k].pauseVol.w = 0;
            }
            if ((synthMasterFader[k].pauseTime -= gSndTickTime) <= 0) {
                synthMasterFader[k].pauseTime = 0;
                synthMasterFader[k].pauseVol.w = synthMasterFader[k].pauseTarget;
            }
        }
    }
    hwFrameDone();
}

/* Sends controller 10 (pan) to every voice in id's chain; -1 when there is none. */
s32 snd_synth_send_pan(s32 id, u8 value) {
    s32 ret = -1;
    s32 i;
    s32 h;
    SYNTH_VOICE *p;

    h = vidGetInternalId(id);
    while (h != -1) {
        i = h & 0xFF;
        p = &synthVoice[i];
        if (p->id != h) {
            return ret;
        }
        if (p->cFlags & VOICE_STARTING) {
            inpSetMidiCtrl(10, i, p->start_seq_slot, value);
        } else {
            inpSetMidiCtrl(10, i, p->midiSet, value);
        }
        h = synthVoice[i].child;
        ret = 0;
    }
    return ret;
}

/* snd_synth_send_pan for controller 0x83. */
s32 snd_synth_send_surround_pan(s32 id, u8 value) {
    s32 ret = -1;
    s32 i;
    s32 h;
    SYNTH_VOICE *p;

    h = vidGetInternalId(id);
    while (h != -1) {
        i = h & 0xFF;
        p = &synthVoice[i];
        if (p->id != h) {
            return ret;
        }
        if (p->cFlags & VOICE_STARTING) {
            inpSetMidiCtrl(0x83, i, p->start_seq_slot, value);
        } else {
            inpSetMidiCtrl(0x83, i, p->midiSet, value);
        }
        h = synthVoice[i].child;
        ret = 0;
    }
    return ret;
}

/* Sends the doppler, controllers 0x84 and 0x85 (value's high and low 7 bits), to every voice in h's chain;
   -1 when there is none. */
s32 snd_synth_send_doppler(s32 h, s32 value) {
    s32 ret = -1;
    SYNTH_VOICE *rec;
    s32 i;

    h = vidGetInternalId(h);
    while (h != -1) {
        i = h & 0xFF;
        rec = &synthVoice[i];
        if (rec->id != h) {
            break;
        }
        if (rec->cFlags & VOICE_STARTING) {
            inpSetMidiCtrl(0x84, i, rec->start_seq_slot, (u8) ((u32) (value & 0xFFFF) >> 7));
            inpSetMidiCtrl(0x85, i, rec->start_seq_slot, (u8) (value & 0x7F));
        } else {
            inpSetMidiCtrl(0x84, i, rec->midiSet, (u8) ((u32) (value & 0xFFFF) >> 7));
            inpSetMidiCtrl(0x85, i, rec->midiSet, (u8) (value & 0x7F));
        }
        h = synthVoice[i].child;
        ret = 0;
    }
    return ret;
}

/* snd_synth_send_doppler for the pitch bend, controllers 0x80 and 0x81. */
s32 snd_synth_send_pitch_bend(s32 h, s32 value) {
    s32 ret = -1;
    s32 i;

    h = vidGetInternalId(h);
    while (h != -1) {
        i = h & 0xFF;
        if (synthVoice[i].id != h) {
            return ret;
        }
        if (synthVoice[i].cFlags & VOICE_STARTING) {
            inpSetMidiCtrl(0x80, i, synthVoice[i].start_seq_slot, (u8)((u32)(value & 0xFFFF) >> 7));
            inpSetMidiCtrl(0x81, i, synthVoice[i].start_seq_slot, (u8)(value & 0x7F));
        } else {
            inpSetMidiCtrl(0x80, i, synthVoice[i].midiSet, (u8)((u32)(value & 0xFFFF) >> 7));
            inpSetMidiCtrl(0x81, i, synthVoice[i].midiSet, (u8)(value & 0x7F));
        }
        h = synthVoice[i].child;
        ret = 0;
    }
    return ret;
}

/* snd_synth_send_pan for controller 7 (volume). */
s32 synthFXVolume(s32 vid, u8 vol) {
    s32 ret = -1;
    s32 i;
    s32 h;
    SYNTH_VOICE *p;

    h = vidGetInternalId(vid);
    while (h != -1) {
        i = h & 0xFF;
        p = &synthVoice[i];
        if (p->id != h) {
            return ret;
        }
        if (p->cFlags & VOICE_STARTING) {
            inpSetMidiCtrl(7, i, p->start_seq_slot, vol);
        } else {
            inpSetMidiCtrl(7, i, p->midiSet, vol);
        }
        h = synthVoice[i].child;
        ret = 0;
    }
    return ret;
}

/* Fades volume group vGroup to volume over time milliseconds; when it ends, seqMode stops (1), pauses (2) or
   mutes (3) the sequence seqId. The numbers from 0xFA up are kinds of groups, by type: 0xFF is 0 and 1,
   0xFC 2 and 3, 0xFA 2, 0xFB 3, 0xFD 0, 0xFE 1; their fades end with nothing to do.
   The step reads the stored target back (from volume << 16 itself: 53 instructions differ). */
void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, s32 seqId) {
    u32 ltime;
    u32 i;
    u8 type;

    if (time == 0) {
        time++;
    }
    ltime = time;
    sndConvertMs(&ltime);
    switch (vGroup) {
    case 0xFF:
        for (i = 0; i < 32; i++) {
            if (synthMasterFader[i].type < 2) {
                synthMasterFader[i].target = volume << 16;
                synthMasterFader[i].time = ltime;
                synthMasterFader[i].step = (synthMasterFader[i].target - synthMasterFader[i].volume.w) / time;
                synthMasterFader[i].seqId = -1;
            }
        }
        break;
    case 0xFC:
        for (i = 0; i < 32; i++) {
            if (synthMasterFader[i].type == 2 || synthMasterFader[i].type == 3) {
                synthMasterFader[i].target = volume << 16;
                synthMasterFader[i].time = ltime;
                synthMasterFader[i].step = (synthMasterFader[i].target - synthMasterFader[i].volume.w) / time;
                synthMasterFader[i].seqId = -1;
            }
        }
        break;
    case 0xFA:
        type = 2;
        goto all_of_kind;
    case 0xFB:
        type = 3;
        goto all_of_kind;
    case 0xFD:
        type = 0;
        goto all_of_kind;
    case 0xFE:
        type = 1;
    all_of_kind:
        for (i = 0; i < 32; i++) {
            if (synthMasterFader[i].type == type) {
                synthMasterFader[i].target = volume << 16;
                synthMasterFader[i].time = ltime;
                synthMasterFader[i].step = (synthMasterFader[i].target - synthMasterFader[i].volume.w) / time;
                synthMasterFader[i].seqId = -1;
            }
        }
        break;
    default:
        synthMasterFader[vGroup].target = volume << 16;
        synthMasterFader[vGroup].time = ltime;
        synthMasterFader[vGroup].step = (synthMasterFader[vGroup].target - synthMasterFader[vGroup].volume.w) / time;
        synthMasterFader[vGroup].seqMode = seqMode;
        synthMasterFader[vGroup].seqId = seqId;
        break;
    }
}

/* The same for the pause volume (pauseVol), which always ends with nothing to do. */
void synthPauseVolume(u8 volume, u16 time, u8 vGroup) {
    u32 ltime;
    u32 i;
    u8 type;

    if (time == 0) {
        time++;
    }
    ltime = time;
    sndConvertMs(&ltime);
    switch (vGroup) {
    case 0xFF:
        for (i = 0; i < 32; i++) {
            if (synthMasterFader[i].type < 2) {
                synthMasterFader[i].pauseTarget = volume << 16;
                synthMasterFader[i].pauseTime = ltime;
                synthMasterFader[i].scale_step = (synthMasterFader[i].pauseTarget - synthMasterFader[i].pauseVol.w) / time;
            }
        }
        break;
    case 0xFC:
        for (i = 0; i < 32; i++) {
            if (synthMasterFader[i].type == 2 || synthMasterFader[i].type == 3) {
                synthMasterFader[i].pauseTarget = volume << 16;
                synthMasterFader[i].pauseTime = ltime;
                synthMasterFader[i].scale_step = (synthMasterFader[i].pauseTarget - synthMasterFader[i].pauseVol.w) / time;
            }
        }
        break;
    case 0xFA:
        type = 2;
        goto all_of_kind;
    case 0xFB:
        type = 3;
        goto all_of_kind;
    case 0xFD:
        type = 0;
        goto all_of_kind;
    case 0xFE:
        type = 1;
    all_of_kind:
        for (i = 0; i < 32; i++) {
            if (synthMasterFader[i].type == type) {
                synthMasterFader[i].pauseTarget = volume << 16;
                synthMasterFader[i].pauseTime = ltime;
                synthMasterFader[i].scale_step = (synthMasterFader[i].pauseTarget - synthMasterFader[i].pauseVol.w) / time;
            }
        }
        break;
    default:
        synthMasterFader[vGroup].pauseTarget = volume << 16;
        synthMasterFader[vGroup].pauseTime = ltime;
        synthMasterFader[vGroup].scale_step = (synthMasterFader[vGroup].pauseTarget - synthMasterFader[vGroup].pauseVol.w) / time;
        break;
    }
}

/* Clears the 32 voices, the 32 synthMasterFader entries (23 to 30 get type 0, 31 type 1, the others 4), the
   global variables and the lists of voice handles. mixFrq is the output rate. */
void synthInit(s32 mixFrq) {
    SYNTH_VOICE *rec;
    SYNTHMasterFader *e;
    s32 i;

    gSndSynthRate = mixFrq;
    synthUnusedWord = 0x2800;
    synthTicksPerSecond[8] = 0x1800;
    synthIsMono = 0;
    for (i = 0; i < 0x20; i++) {
        rec = &synthVoice[i];
        rec->id = -1;
        rec->addr = NULL;
        rec->cFlags = 0;
        rec->age = 0;
        rec->prio = 0;
        rec->loop = 0;
        rec->midi = 0xFF;
        rec->volume = 0;
        rec->revVolScale = 0x80;
        rec->revVolOffset = 0;
        rec->panning = 0x3F0000;
        rec->sweepOff[0] = 0;
        rec->sweepOff[1] = 0;
        rec->sweepNum[0] = 0;
        rec->sweepNum[1] = 0;
        rec->block = 0;
        rec->vGroup = 0x17;
        rec->lfo[0].period = 0;
        rec->lfo[0].value = 0;
        rec->lfo[1].period = 0;
        rec->lfo[1].value = 0;
        rec->portTime = 0x1F4;
        rec->portType = 0;
    }
    for (i = 0; i < 0x20; i++) {
        e = &synthMasterFader[i];
        e->volume.w = 0;
        e->target = 0;
        e->time = 0;
        e->type = 4;
        e->pauseVol.w = 0x7F0000;
    }
    synthMasterFader[31].type = 1;
    for (i = 0; i < 8; i++) {
        synthMasterFader[i + 23].type = 0;
    }
    synthMasterFader[21].volume.w = 0x7F0000;
    synthMasterFader[22].volume.w = 0x7F0000;
    vidInit();
    synthInitAllocationAids();
    for (i = 15; i >= 0; i--) {
        synthGlobalVariable[i] = 0;
    }
    voiceInitLastStarted();
}

s32 synthSendKeyOff(s32 voiceid) {
    s32 ret = -1;
    s32 h;
    SYNTH_VOICE *p;

    if (sndActive != 0) {
        h = vidGetInternalId(voiceid);
        if (h != -1) {
            do {
                p = &synthVoice[h & 0xFF];
                if (p->id == h) {
                    ret = 0;
                    p->cFlags |= VOICE_KEY_OFF;
                }
                h = p->child;
            } while (h != -1);
        }
    }
    return ret;
}

/* synthTicksPerSecond[set, 0xFF meaning 8] = bpm * 0x3000 / 240 (in one product: 4 instructions differ) */
void synthSetBpm(s32 bpm, u8 set) {
    if (set == 0xFF) {
        set = 8;
    }
    synthTicksPerSecond[set] = (u32)((bpm << 3) * 1536) / 240;
}

void synthSetMusicVolumeType(u8 vGroup, u8 type) {
    if (sndActive != 0) {
        synthMasterFader[vGroup].type = type;
    }
}

s32 synthIsFadeOutActive(u8 vGroup) {
    if (synthMasterFader[vGroup].type != 4 && synthMasterFader[vGroup].time != 0 && synthMasterFader[vGroup].step < 0) {
        return 1;
    }
    return 0;
}

s32 synthFXStart(s32 fid, u8 vol, u8 pan) {
    s32 v;
    u8 fx_vol;
    u8 fx_pan;
    FX_TAB *fx;

    fx_vol = vol;
    fx_pan = pan;
    v = -1;
    fx = dataGetFX(fid);
    if (fx != NULL) {
        if (fx_vol == 0xFF) {
            fx_vol = fx->volume;
        }
        if (fx_pan == 0xFF) {
            fx_pan = fx->panning;
        }
        v = synthStartSound((fx->macro << 0x10) | (fx->priority << 8) | fx->maxVoices, fx->key | SYNTH_KEY_FX,
                                      fx_vol, fx_pan, 0xFF, 0xFF, 0, 0xFF, fx->vGroup, 0);
    }
    return v;
}

void synthHandle(void) {
    s32 scaled_samples;

    if (gSndTickSamples != 0) {
        scaled_samples = gSndTickSamples * 0x7D00;
        if (gSndSynthRate == 0) {

        }
        if ((gSndSynthRate == -1) && (scaled_samples == 0x80000000)) {

        }
        gSndTickTime = (scaled_samples / gSndSynthRate) * 8;
        snd_synth_update_voices();
    }
}

s32 synthGetTicksPerSecond(SYNTH_VOICE *svoice) {
    return synthTicksPerSecond[svoice->midiSet != 0xFF ? svoice->midiSet : 8];
}

void synthInitPortamento(SYNTH_VOICE *svoice) {
    s32 flags;

    flags = svoice->cFlags;
    if (!(flags & VOICE_PORT_PITCH_SET)) {
        if ((svoice->portType == 1) && !(flags & VOICE_PAST_FIRST_UPDATE)) {
            svoice->portTime = 0;
        } else {
            svoice->portTime = svoice->portDuration;
        }
        svoice->portCurPitch = svoice->lastNote << 0x10;
    }
    if (svoice->midi != 0xFF) {
        inpSetMidiPortState(svoice->midi, svoice->midiSet, 1);
    }
}

u16 synthGetVolume(s32 vid) {
    s32 h;
    s32 i;
    SYNTH_VOICE *base;
    SYNTH_VOICE *p;

    h = vidGetInternalId(vid);
    if (h == -1) {
        return 0;
    }
    i = h & 0xFF;
    base = synthVoice;
    p = &base[i];
    if (p->id != h) {
        return 0;
    }
    if (p->cFlags & VOICE_STARTING) {
        return 0;
    }
    return p->curOutputVolume;
}

void snd_clear_jitter_flag(void) {
    gSndJitterFlag = 0x2A;
}
