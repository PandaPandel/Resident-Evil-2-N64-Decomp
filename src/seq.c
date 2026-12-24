#include "common.h"
#include "musyx.h"

static NOTE seqNote[256];
static NOTE *noteFree;
static SEQ_INSTANCE seqInstance[8];
static u32 curSeqId;
static u8 curFadeOutState;
static SEQ_INSTANCE *cseq;
static s32 seq_next_id;

/* Inlined into every function in this file that takes a handle: the slot index, with the seqId's
   top bit carried over, or -1 when no live slot has the handle. Never emitted on its own. */
static inline s32 seqGetPrivateId(s32 seqId) {
    u32 i;

    for (i = 0; i < 8; i++) {
        if (seqInstance[i].free == 0 && seqInstance[i].publicId == (seqId & ~SEQ_HANDLE_WAITING)) {
            return i | (seqId & SEQ_HANDLE_WAITING);
        }
    }
    return -1;
}

/* Inlined into seqStartPlay: the next handle no live slot holds, given to slot `seqId`. */
static inline s32 GetPublicId(u32 seqId) {
    s32 pub_id;
    u32 i;

    do {
        pub_id = seq_next_id;
        seq_next_id = (pub_id + 1) & 0x7FFFFFFF;
        for (i = 0; i < 8; i++) {
            if (seqInstance[i].free == 0 && seqInstance[i].publicId == pub_id) {
                pub_id = -1;
                break;
            }
        }
    } while (pub_id == -1);
    seqInstance[seqId].publicId = pub_id;
    return pub_id;
}

/* Inlined twice into seqStartPlay: the entry of each program in a program list, 0xFF for none. */
static inline void BuildTransTab(u8 *tab, PAGE *page) {
    u8 k;

    for (k = 0; k <= 0x7F; k++) {
        tab[k] = 0xFF;
    }
    k = 0;
    while (page->index != 0xFF) {
        tab[page->index] = k;
        k++;
        page++;
    }
}

/* Inlined: channel midi's program becomes prg, from the bank's list (channel 9 plays from the drum bank). */
static inline void DoPrgChange(SEQ_INSTANCE *seq, u8 prg, u8 midi) {
    if (midi != 9) {
        prg = seq->banks[0].index[prg];
        if (prg != 0xFF) {
            seq->prgState[midi] = (seq->banks[0].entries[prg].macro << 16) | (seq->banks[0].entries[prg].prio << 8) |
                                 seq->banks[0].entries[prg].maxVoices;
        }
    } else {
        prg = seq->banks[1].index[prg];
        if (prg != 0xFF) {
            seq->prgState[midi] = (seq->banks[1].entries[prg].macro << 16) | (seq->banks[1].entries[prg].prio << 8) |
                                 seq->banks[1].entries[prg].maxVoices;
        }
    }
}

/* Takes a free slot of seqInstance for the sequence file `song` with the banks `norm` and `drum`, sets every table
   up, and returns its new handle, or -1 with no slot free. Channel 9 (MIDI's drums) plays from `drum`. The sequence is
   left paused with SND_PLAYPARA_PAUSE. */
s32 seqStartPlay(void *norm, void *drum, MIDISETUP *midiSetup, ARR *song, SND_PLAYPARA *para) {
    u32 seqId;
    SEQ_INSTANCE *nseq;
    u8 *index;
    PAGE *entries;
    s32 *tracktab;
    s32 i;
    s32 b;
    u8 k;
    u8 s;

    for (seqId = 0; seqId < 8; seqId++) {
        if (seqInstance[seqId].free != 0) {
            break;
        }
    }
    if (seqId != 8) {
        nseq = &seqInstance[seqId];
        nseq->banks[0].entries = norm;
        nseq->syncActive = 0;
        nseq->banks[1].entries = drum;
        nseq->arrbase = song;
        BuildTransTab(nseq->banks[0].index, nseq->banks[0].entries);
        BuildTransTab(nseq->banks[1].index, nseq->banks[1].entries);
        nseq->defVGroup = seqId + 0x17;
        for (i = 0; i < 64; i++) {
            nseq->trackVolGroup[i] = nseq->defVGroup;
        }
        if (para == NULL) {
            nseq->trackMute[0] = -1;
            nseq->trackMute[1] = -1;
            nseq->speed = 0x100;
        } else {
            if (para->flags & SND_PLAYPARA_TRACKMUTE) {
                nseq->trackMute[0] = para->play_mask_lo;
                nseq->trackMute[1] = para->play_mask_hi;
            } else {
                nseq->trackMute[0] = -1;
                nseq->trackMute[1] = -1;
            }
            if (para->flags & SND_PLAYPARA_SPEED) {
                nseq->speed = para->speed;
            } else {
                nseq->speed = 0x100;
            }
            if (para->flags & SND_PLAYPARA_SEQVOLDEF) {
                for (i = 0; i < para->numSeqVolDef; i++) {
                    nseq->trackVolGroup[para->seqVolDef[i * 2]] = para->seqVolDef[i * 2 + 1];
                    synthSetMusicVolumeType(para->seqVolDef[i * 2 + 1], 0);
                }
            }
            if (para->flags & SND_PLAYPARA_VOLUME) {
                synthVolume(para->volume, para->fade_time, nseq->defVGroup, 0, 0);
                for (i = 0; i < para->numFaded; i++) {
                    synthVolume(para->volume, para->fade_time, para->faded[i], 0, 0);
                }
            }
        }
        nseq->bpm = song->info;
        synthSetBpm(nseq->bpm, seqId);
        if (song->mTrack != 0) {
            nseq->next_tempo = nseq->tempo_list = (MTRACK_DATA *)(song->mTrack + (s32)song);
            nseq->tempo_frac = 0;
            nseq->tempo_whole = 0;
        } else {
            nseq->tempo_list = NULL;
        }
        nseq->loopDisable = 0;
        tracktab = (s32 *)(song->tTab + (s32)song);
        for (i = 0; i < 64; i++) {
            synthTrackVolume[i] = 0x7F;
            nseq->track[i].frac = 0;
            nseq->track[i].whole = 0;
            nseq->pattern[i].addr = NULL;
            nseq->pattern[i].bend_script = NULL;
            nseq->pattern[i].mod_script = NULL;
            if (*tracktab != 0) {
                nseq->track[i].addr = nseq->track[i].base = (TENTRY *)(*tracktab + (s32)song);
            } else {
                nseq->track[i].base = NULL;
                nseq->track[i].addr = NULL;
            }
            tracktab++;
        }
        nseq->noteUsed = NULL;
        nseq->noteKeyOff = NULL;
        for (i = 0; i < 16; i++) {
            inpResetMidiCtrl((u8)i, (u8)seqId);
        }
        for (i = 0; i < 16; i++) {
            nseq->prgState[i] = -1;
        }
        entries = nseq->banks[0].entries;
        index = nseq->banks[0].index;
        for (b = 0; b < 2; b++) {
            for (i = 0; i < 0x80; i++) {
                k = index[i];
                if (k != 0xFF) {
                    s32 chan = entries[k].chan;

                    if (chan != 0xFF) {
                        nseq->prgState[chan] = (entries[k].macro << 16) | (entries[k].prio << 8) | entries[k].maxVoices;
                    }
                }
            }
            entries = nseq->banks[1].entries;
            index = nseq->banks[1].index;
        }
        if (midiSetup != NULL) {
            s = seqId;
            for (i = 0; i < 16; i++) {
                DoPrgChange(nseq, midiSetup->channel[i].program, i);
                inpSetMidiCtrl(7, i, s, midiSetup->channel[i].volume);
                inpSetMidiCtrl(10, i, s, midiSetup->channel[i].panning);
                inpSetMidiCtrl(0x5B, i, s, midiSetup->channel[i].reverb);
                inpSetMidiCtrl(0x5D, i, s, midiSetup->channel[i].chorus);
            }
        }
        nseq->loopCnt = 0;
        if (para == NULL || !(para->flags & SND_PLAYPARA_PAUSE)) {
            nseq->running = 1;
        }
        seqId = GetPublicId(seqId);
        nseq->free = 0;
        return seqId;
    }
    return -1;
}

static inline NOTE *AllocateNote(void) {
    NOTE *node = noteFree;

    if (node != NULL) {
        noteFree = node->next;
        if (noteFree != NULL) {
            noteFree->prev = NULL;
        }
        node->prev = NULL;
        node->next = cseq->noteUsed;
        if (node->next != NULL) {
            cseq->noteUsed->prev = node;
        }
        cseq->noteUsed = node;
    }
    return node;
}

/* Steps the 64 tracks: plays every event that is due and returns whether any track is still running. */
u8 snd_seq_play_due_events(void) {
    s32 i;
    u8 active;
    s32 step;
    u32 time;
    u8 chan;
    s32 note;
    s32 vel;
    s32 cmd;
    s32 group;
    s32 sound;
    NOTE *node;
    SEQ_INSTANCE *pl;

    active = 0;
    for (i = 0; i < 64; i++) {
        while (cseq->pattern[i].addr != NULL) {
            active = 1;
            time = cseq->pattern[i].addr->time + cseq->pattern[i].lTime;
            if (cseq->pattern[i].pos.high + cseq->half_step < time) {
                break;
            }
            cseq->pattern[i].lTime = time;
            note = cseq->pattern[i].addr->key;
            vel = cseq->pattern[i].addr->velocity;
            chan = cseq->pattern[i].midi;
            if (note == 0xFF && vel == note) {
                cseq->pattern[i].addr = NULL;
                continue;
            }
            step = 4;
            if (note & 0x80) {
                if (vel == 0) {
                    DoPrgChange(cseq, note & 0x7F, chan);
                    goto advance;
                }
                if (vel == 1) {
                    inpSetMidiCtrl(0x82, chan, curSeqId, note & 0x7F);
                    goto advance;
                }
                if (vel & 0x80) {
                    cmd = vel & 0x7F;
                    if (cmd == 0x68) {
                        if (cseq->syncActive != 0) {
                            seqCrossFade((SND_CROSSFADE *) cseq->request, cseq->syncSeqIdPtr, 1);
                            cseq->syncActive = 0;
                        }
                    } else {
                        inpSetMidiCtrl(cmd, chan, curSeqId, note & 0x7F);
                    }
                    goto advance;
                }
            }
            if (note != 0 || vel != 0) {
                pl = cseq;
                group = pl->pattern[i].trackId;
                step = 6;
                if (pl->trackMute[group / 32] & (1 << (group & 0x1F))) {
                    sound = pl->prgState[chan];
                    if (sound != -1) {
                        note += pl->pattern[i].transpose;
                        note = note < 0x80 ? (note < 0 ? 0 : note) : 0x7F;
                        vel += cseq->pattern[i].velocityAdd;
                        vel = vel < 0x80 ? (vel < 0 ? 0 : vel) : 0x7F;
                        node = AllocateNote();
                        if (node != NULL) {
                            sound = synthStartSound(sound, note, vel, 0x40, chan, curSeqId,
                                                         0, group, cseq->trackVolGroup[group], curFadeOutState ? -1 : 0);
                            if (sound != -1) {
                                node->id = sound;
                                node->endTime = time + cseq->pattern[i].addr->length;
                                node->pos = cseq->pattern[i].pos;
                            } else {
                                if (node->next != NULL) {
                                    node->next->prev = node->prev;
                                }
                                if (node->prev != NULL) {
                                    node->prev->next = node->next;
                                } else {
                                    cseq->noteUsed = node->next;
                                }
                                node->next = noteFree;
                                if (noteFree != NULL) {
                                    noteFree->prev = node;
                                }
                                node->prev = NULL;
                                noteFree = node;
                            }
                        }
                    }
                }
            }
        advance:
            cseq->pattern[i].addr = (NOTE_DATA *) ((u8 *) cseq->pattern[i].addr + step);
        }
    }
    return active;
}

/* Moves every playing track on by one tick's step, from track i on. i is 0, or sometimes a random track when
   gSndJitterFlag is set (and not 0x2A). */
void snd_seq_advance_track_positions(void) {
    s32 i = 0;
    SEQ_INSTANCE *pl;
    s32 t;

    if (gSndJitterFlag != 0 && gSndJitterFlag != 0x2A && !(sndRand() & 3)) {
        i = (u16)((u32)(sndRand() & 0xFFFF) % 63);
    }
    if (i < 64) {
        pl = cseq;
        do {
            if (pl->pattern[i].addr != NULL || pl->pattern[i].bend_script != NULL || pl->pattern[i].mod_script != NULL) {
                t = pl->pattern[i].pos.low + pl->step_frac;
                pl->pattern[i].pos.low = t & 0xFFFF;
                pl->pattern[i].pos.high += (t >> 16) + pl->step_whole;
            }
            i++;
        } while (i < 64);
    }
}

s32 HandleNotes(void) {
    NOTE *note;
    NOTE *next;
    s32 t;

    if (cseq->noteUsed == NULL) {
        return 0;
    }
    note = cseq->noteUsed;
    do {
        next = note->next;
        if (note->pos.high + cseq->half_step >= note->endTime) {
            synthSendKeyOff(note->id);
            if (note->next != NULL) {
                note->next->prev = note->prev;
            }
            if (note->prev != NULL) {
                note->prev->next = note->next;
            } else {
                cseq->noteUsed = note->next;
            }
            note->next = cseq->noteKeyOff;
            if (note->next != NULL) {
                cseq->noteKeyOff->prev = note;
            }
            note->prev = NULL;
            cseq->noteKeyOff = note;
        } else {
            t = note->pos.low + cseq->step_frac;
            note->pos.low = t & 0xFFFF;
            note->pos.high += (t >> 16) + cseq->step_whole;
        }
        note = next;
    } while (note != NULL);
    return 1;
}

/* Walks each track's pitch bend script: a timed delta, then a signed step added to pitchBend.w and sent as two
   controller bytes. The 7-bit step is widened in two lines: in one, 8 instructions differ. */
void snd_seq_update_bend_scripts(void) {
    s32 i;
    u8 done;
    s32 step;
    u8 *p;
    u8 b0;
    u8 b1;
    s32 delta;
    s32 len;
    u32 t;

    for (i = 0; i < 64; i++) {
        if (cseq->pattern[i].bend_script == NULL) {
            continue;
        }
        done = 0;
        while (!done) {
            p = cseq->pattern[i].bend_script;
            b0 = p[0];
            b1 = p[1];
            if (b0 == 0x80 && b1 == 0) {
                cseq->pattern[i].bend_script = NULL;
            } else {
                if (b0 & 0x80) {
                    delta = b1 | ((b0 & 0x7F) << 8);
                    len = 2;
                } else {
                    delta = b0;
                    len = 1;
                }
                t = delta + cseq->pattern[i].bend_time;
                if (cseq->pattern[i].pos.high + cseq->half_step >= t) {
                    cseq->pattern[i].bend_script += len;
                    cseq->pattern[i].bend_time = t;
                    b0 = cseq->pattern[i].bend_script[0];
                    b1 = cseq->pattern[i].bend_script[1];
                    if (b0 & 0x80) {
                        step = ((b1 | ((b0 & 0x7F) << 8)) << 17) >> 17;
                        cseq->pattern[i].bend_script += 2;
                    } else {
                        step = b0;
                        step = (step << 25) >> 25;
                        cseq->pattern[i].bend_script += 1;
                    }
                    cseq->pattern[i].pitchBend.w += step;
                    inpSetMidiCtrl(0x80, cseq->pattern[i].midi, curSeqId, (cseq->pattern[i].pitchBend.w >> 7) & 0xFF);
                    inpSetMidiCtrl(0x81, cseq->pattern[i].midi, curSeqId, cseq->pattern[i].pitchBend.b[1] & 0x7F);
                    continue;
                }
            }
            done = 1;
        }
    }
}

/* Walks each track's modulation script: a timed delta, then a signed step added to modulation.w and sent as two
   controller bytes. */
void snd_seq_update_modulation_scripts(void) {
    s32 i;
    u8 done;
    u8 *p;
    u8 b0;
    s32 b1;
    s16 value;
    s32 len;
    u32 t;

    for (i = 0; i < 64; i++) {
        if (cseq->pattern[i].mod_script == NULL) {
            continue;
        }
        done = 0;
        while (!done) {
            p = cseq->pattern[i].mod_script;
            b0 = p[0];
            b1 = p[1];
            if (b0 == 0x80 && b1 == 0) {
                cseq->pattern[i].mod_script = NULL;
            } else {
                if (b0 & 0x80) {
                    value = b1 | ((b0 & 0x7F) << 8);
                    len = 2;
                } else {
                    value = b0;
                    len = 1;
                }
                t = cseq->pattern[i].mod_time + value;
                if (cseq->pattern[i].pos.high + cseq->half_step >= t) {
                    cseq->pattern[i].mod_script += len;
                    cseq->pattern[i].mod_time = t;
                    b0 = cseq->pattern[i].mod_script[0];
                    b1 = cseq->pattern[i].mod_script[1];
                    if (b0 & 0x80) {
                        value = ((b1 | ((b0 & 0x7F) << 8)) << 17) >> 17;
                        cseq->pattern[i].mod_script += 2;
                    } else {
                        value = (s8) b0;
                        cseq->pattern[i].mod_script += 1;
                    }
                    cseq->pattern[i].modulation.w += value;
                    inpSetMidiCtrl(1, cseq->pattern[i].midi, curSeqId, (cseq->pattern[i].modulation.w >> 7) & 0xFF);
                    inpSetMidiCtrl(0x21, cseq->pattern[i].midi, curSeqId, cseq->pattern[i].modulation.b[1] & 0x7F);
                    continue;
                }
            }
            done = 1;
        }
    }
}

/* Runs the commands that are due on each of the 64 tracks: one starts a pattern, one jumps (the first jump of a tick
   also winds the tempo list back and counts a loop), one ends the track. Returns whether any track is live. */
s32 snd_seq_run_sections(void) {
    s32 i;
    u8 first = 1;
    u8 running = 0;
    SEQ_INSTANCE *pl;
    TENTRY *cmd;
    ARR *file;
    SEQ_PATTERN *hdr;
    s32 *tab;
    u32 w;
    u8 prog;
    u8 vol;

    for (i = 0; i < 64; i++) {
        if (cseq->track[i].addr == NULL) {
            continue;
        }
        running = 1;
        while (cseq->track[i].whole + cseq->half_step >= cseq->track[i].addr->time) {
            cmd = cseq->track[i].addr;
            switch (cmd->pattern) {
                case 0xFFFF:
                    cseq->track[i].addr = NULL;
                    goto next;
                case 0xFFFE:
                    if (cseq->loopDisable != 0) {
                        cseq->track[i].addr = NULL;
                        goto next;
                    }
                    w = cmd->param.w;
                    cseq->track[i].addr = cseq->track[i].base + w;
                    cseq->track[i].whole = cseq->arrbase->loopPoint;
                    cseq->track[i].frac = 0;
                    if (first != 0) {
                        first = 0;
                        RewindMTrack(cseq->arrbase->loopPoint);
                        cseq->loopCnt++;
                    }
                    break;
                default:
                    file = cseq->arrbase;
                    tab = (s32 *)(file->pTab + (s32)file);
                    hdr = (SEQ_PATTERN *)(tab[cmd->pattern] + (s32)file);
                    cseq->pattern[i].pos.high = 0;
                    cseq->pattern[i].pos.low = 0;
                    cseq->pattern[i].lTime = 0;
                    cseq->pattern[i].addr = hdr->noteData;
                    if (hdr->pitchBend != 0) {
                        cseq->pattern[i].bend_script = (u8 *)(hdr->pitchBend + (s32)cseq->arrbase);
                    } else {
                        cseq->pattern[i].bend_script = NULL;
                    }
                    cseq->pattern[i].bend_time = 0;
                    cseq->pattern[i].pitchBend.w = 0x2000;
                    if (hdr->modulation != 0) {
                        cseq->pattern[i].mod_script = (u8 *)(hdr->modulation + (s32)cseq->arrbase);
                    } else {
                        cseq->pattern[i].mod_script = NULL;
                    }
                    cseq->pattern[i].mod_time = 0;
                    cseq->pattern[i].modulation.w = 0;
                    cseq->pattern[i].midi = *(u8 *)(cseq->arrbase->tmTab + (s32)cseq->arrbase + i);
                    cseq->pattern[i].velocityAdd = cmd->param.b[1];
                    cseq->pattern[i].transpose = cmd->param.b[0];
                    cseq->pattern[i].trackId = i;
                    prog = cmd->prgChange;
                    if (prog != 0xFF) {
                        DoPrgChange(cseq, prog, cseq->pattern[i].midi);
                    }
                    vol = cmd->velocity;
                    if (vol != 0xFF) {
                        inpSetMidiCtrl(7, cseq->pattern[i].midi, curSeqId, vol);
                    }
                    cseq->track[i].addr++;
                    break;
            }
        }
        pl = cseq;
        w = pl->track[i].frac + pl->step_frac;
        pl->track[i].frac = w & 0xFFFF;
        w >>= 16;
        pl->track[i].whole += w + pl->step_whole;
    next:;
    }
    return running;
}

/* Plays every entry of the slot's tempo list that is due. */
static inline void HandleMasterTrack(void) {
    if (cseq->tempo_list != NULL) {
        while (cseq->next_tempo->time != -1) {
            if (cseq->next_tempo->time > cseq->tempo_whole + cseq->half_step) {
                break;
            }
            cseq->bpm = cseq->next_tempo->bpm;
            synthSetBpm(cseq->bpm, curSeqId);
            cseq->next_tempo++;
        }
    }
}

/* Inlined: sets the slot's step for one tick (step_frac, step_whole, half_step) from its tempo and speed.
   ticks is used twice: with the shift by 8 in the store, 4 instructions differ. */
static inline void SetTickDelta(SEQ_INSTANCE *seq) {
    s32 ratio = (gSndTickSamples << 16) / gSndSynthRate;
    u32 ticks = seq->bpm * 0xC00 / 60 * ratio >> 3;
    u32 step = ticks * seq->speed;

    ticks = step >> 8;
    seq->step_frac = ticks & 0xFFFF;
    seq->step_whole = step >> 24;
    seq->half_step = seq->step_whole >> 1;
}

/* Starts the slot's tempo list at time start_time, plays every entry already due, then sets the step from the tempo. */
void RewindMTrack(u32 start_time) {
    SEQ_INSTANCE *seq = cseq;

    if (seq->tempo_list != NULL) {
        seq->next_tempo = seq->tempo_list;
        seq->tempo_whole = start_time;
        seq->tempo_frac = 0;
        HandleMasterTrack();
        SetTickDelta(cseq);
    }
}

s32 seqPause(s32 seqId) {
    SEQ_INSTANCE *slot;
    SEQ_INSTANCE *lists;
    NOTE *n;
    NOTE *tail;
    NOTE *head;

    seqId = seqGetPrivateId(seqId);
    if (seqId != -1) {
        if (seqId >= 0) {
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].running = 0;
                slot = &seqInstance[seqId];
                for (n = slot->noteUsed; n != NULL; n = n->next) {
                    voiceKillSound(n->id);
                }
                for (n = slot->noteKeyOff; n != NULL; n = n->next) {
                    voiceKillSound(n->id);
                }
                lists = &seqInstance[seqId];
                tail = lists->noteUsed;
                if (tail != NULL) {
                    while (tail->next != NULL) {
                        tail = tail->next;
                    }
                    if (noteFree != NULL) {
                        tail->next = noteFree;
                        noteFree->prev = tail;
                    }
                    head = lists->noteUsed;
                    lists->noteUsed = NULL;
                    noteFree = head;
                }
                tail = lists->noteKeyOff;
                if (tail != NULL) {
                    while (tail->next != NULL) {
                        tail = tail->next;
                    }
                    if (noteFree != NULL) {
                        tail->next = noteFree;
                        noteFree->prev = tail;
                    }
                    head = lists->noteKeyOff;
                    lists->noteKeyOff = NULL;
                    noteFree = head;
                }
            }
        } else {
            seqId &= ~SEQ_HANDLE_WAITING;
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].request_flags |= SND_CROSSFADE_PAUSENEW;
            }
        }
    }
}

/* As seqPause, but also frees the slot. A handle with SEQ_HANDLE_WAITING drops the sequence that the slot's waiting
   cross-fade would start. */
s32 seqStop(s32 seqId) {
    SEQ_INSTANCE *slot;
    SEQ_INSTANCE *lists;
    NOTE *n;
    NOTE *tail;
    NOTE *head;

    seqId = seqGetPrivateId(seqId);
    if (seqId != -1) {
        if (seqId >= 0) {
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].running = 0;
                slot = &seqInstance[seqId];
                for (n = slot->noteUsed; n != NULL; n = n->next) {
                    voiceKillSound(n->id);
                }
                for (n = slot->noteKeyOff; n != NULL; n = n->next) {
                    voiceKillSound(n->id);
                }
                lists = &seqInstance[seqId];
                tail = lists->noteUsed;
                if (tail != NULL) {
                    while (tail->next != NULL) {
                        tail = tail->next;
                    }
                    if (noteFree != NULL) {
                        tail->next = noteFree;
                        noteFree->prev = tail;
                    }
                    head = lists->noteUsed;
                    lists->noteUsed = NULL;
                    noteFree = head;
                }
                tail = lists->noteKeyOff;
                if (tail != NULL) {
                    while (tail->next != NULL) {
                        tail = tail->next;
                    }
                    if (noteFree != NULL) {
                        tail->next = noteFree;
                        noteFree->prev = tail;
                    }
                    head = lists->noteKeyOff;
                    lists->noteKeyOff = NULL;
                    noteFree = head;
                }
            }
            seqInstance[seqId].free = 1;
        } else {
            seqId &= ~SEQ_HANDLE_WAITING;
            if (seqInstance[seqId].running != 0 && seqInstance[seqId].free == 0) {
                seqInstance[seqId].syncSeqIdPtr = 0;
            }
        }
    }
}

/* Sets a sequence's speed (0x100 is normal), or that of the one a waiting cross-fade will start. Inlined into its
   callers; the compiler puts its own copy last in the file (0x800A2430). */
inline void seqSpeed(s32 seqId, s32 speed) {
    seqId = seqGetPrivateId(seqId);
    if (seqId != -1) {
        if (seqId >= 0) {
            seqInstance[seqId].speed = speed;
        } else {
            seqId &= ~SEQ_HANDLE_WAITING;
            seqInstance[seqId].request_speed = speed;
            seqInstance[seqId].request_flags |= SND_CROSSFADE_SPEED;
        }
    }
}

void sndSeqSpeed(s32 seqId, s32 speed) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqSpeed(seqId, speed);
        hwEnableIrq();
    }
}

void seqContinue(s32 seqId) {
    seqId = seqGetPrivateId(seqId);
    if (seqId != -1) {
        if (seqId >= 0) {
            seqInstance[seqId].running = 1;
        } else {
            seqInstance[seqId & ~SEQ_HANDLE_WAITING].request_flags &= ~SND_CROSSFADE_PAUSENEW;
        }
    }
}

void seqMute(s32 seqId, s32 mask1, s32 mask2) {
    seqId = seqGetPrivateId(seqId);
    if (seqId != -1) {
        if (seqId >= 0) {
            seqInstance[seqId].trackMute[0] = mask1;
            seqInstance[seqId].trackMute[1] = mask2;
        } else {
            seqId &= ~SEQ_HANDLE_WAITING;
            seqInstance[seqId].request_play_mask_lo = mask1;
            seqInstance[seqId].request_play_mask_hi = mask2;
            seqInstance[seqId].request_flags |= SND_CROSSFADE_TRACKMUTE;
        }
    }
}

void seqVolume(u8 volume, u16 time, s32 seqId, u8 mode) {
    s32 pub_id;
    s32 h;
    u32 i;

    pub_id = seqId;
    h = seqGetPrivateId(seqId);
    if (h != -1) {
        if (h >= 0) {
            synthVolume(volume, time, seqInstance[h].defVGroup, mode, pub_id);
            for (i = 0; i < 64; i++) {
                if (seqInstance[h].trackVolGroup[i] != seqInstance[h].defVGroup) {
                    synthVolume(volume, time, seqInstance[h].trackVolGroup[i], 0, 0);
                }
            }
        } else {
            h &= 0x7FFFFFFF;
            switch (mode & 0xF) {
            case 0:
                seqInstance[h].request_vol = volume;
                break;
            case 1:
                seqInstance[h].syncSeqIdPtr = 0;
                break;
            case 2:
                seqInstance[h].request_vol = volume;
                seqInstance[h].request_flags |= SND_CROSSFADE_PAUSENEW;
                break;
            case 3:
                seqInstance[h].request_vol = volume;
                seqInstance[h].request_flags |= SND_CROSSFADE_MUTENEW;
                break;
            }
        }
    }
}

static inline void seqVolumeLocked(u8 volume, u16 fade_ms, s32 handle, u8 mode) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqVolume(volume, fade_ms, handle, mode);
        hwEnableIrq();
    }
}

static inline void seqContinueLocked(s32 handle) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqContinue(handle);
        hwEnableIrq();
    }
}

static inline void seqMuteLocked(s32 handle, s32 mask_lo, s32 mask_hi) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqMute(handle, mask_lo, mask_hi);
        hwEnableIrq();
    }
}

/* Fades out the sequence ci->seqId1, then resumes ci->seqId2 (SND_CROSSFADE_CONTINUE) or starts song ci->sid2 of
   group ci->gid2, and writes the new handle to *new_seqId. With SND_CROSSFADE_SYNC the request waits in the slot
   until the sequence's own controller 0x68 event. irq_call: the caller holds the lock. */
void seqCrossFade(SND_CROSSFADE *ci, s32 new_seqId, s32 irq_call) {
    SND_PLAYPARA pp;
    SEQ_INSTANCE *base;
    SEQ_INSTANCE *pl;
    SND_CROSSFADE *dst;
    s32 seqId;
    s32 second;
    s32 third;
    s32 h;
    u8 flags;

    seqId = seqGetPrivateId(ci->seqId1);
    if (seqId == -1) {
        return;
    }
    flags = ci->flags;
    if (flags & SND_CROSSFADE_SYNC) {
        base = seqInstance;
        pl = &base[seqId];
        dst = (SND_CROSSFADE *)pl->request;
        *dst = *ci;
        seqInstance[seqId].syncActive = 1;
        seqInstance[seqId].syncSeqIdPtr = new_seqId;
        seqInstance[seqId].request_flags &= ~SND_CROSSFADE_SYNC;
        *(s32 *)new_seqId = ci->seqId1 | SEQ_HANDLE_WAITING;
        return;
    }
    if (irq_call & 0xFF) {
        if (flags & SND_CROSSFADE_PAUSE) {
            seqVolume(0, ci->time1, ci->seqId1, 2);
        } else if (flags & SND_CROSSFADE_MUTE) {
            seqVolume(0, ci->time1, ci->seqId1, 3);
        } else {
            seqVolume(0, ci->time1, ci->seqId1, 1);
        }
    } else if (flags & SND_CROSSFADE_PAUSE) {
        seqVolumeLocked(0, ci->time1, ci->seqId1, 2);
    } else if (flags & SND_CROSSFADE_MUTE) {
        seqVolumeLocked(0, ci->time1, ci->seqId1, 3);
    } else {
        seqVolumeLocked(0, ci->time1, ci->seqId1, 1);
    }
    if (new_seqId == 0) {
        return;
    }
    if (ci->flags & SND_CROSSFADE_CONTINUE) {
        second = seqGetPrivateId(ci->seqId2);
        if (second != -1) {
            if (irq_call & 0xFF) {
                seqContinue(ci->seqId2);
                seqVolume(ci->vol2, ci->time2, ci->seqId2, 0);
                if (ci->flags & SND_CROSSFADE_TRACKMUTE) {
                    seqMute(ci->seqId2, ci->mask_lo, ci->mask_hi);
                }
                if (ci->flags & SND_CROSSFADE_SPEED) {
                    seqSpeed(ci->seqId2, ci->speed2);
                }
            } else {
                seqContinueLocked(ci->seqId2);
                seqVolumeLocked(ci->vol2, ci->time2, ci->seqId2, 0);
                if (ci->flags & SND_CROSSFADE_TRACKMUTE) {
                    seqMuteLocked(ci->seqId2, ci->mask_lo, ci->mask_hi);
                }
                if (ci->flags & SND_CROSSFADE_SPEED) {
                    sndSeqSpeed(ci->seqId2, ci->speed2);
                }
            }
            *(s32 *)new_seqId = ci->seqId2;
        } else {
            *(s32 *)new_seqId = second;
        }
        return;
    }
    pp.flags = SND_PLAYPARA_VOLUME;
    if (ci->flags & SND_CROSSFADE_PAUSENEW) {
        pp.flags = SND_PLAYPARA_VOLUME | SND_PLAYPARA_PAUSE;
    }
    if (ci->flags & SND_CROSSFADE_SPEED) {
        pp.flags |= SND_PLAYPARA_SPEED;
        pp.speed = ci->speed2;
    }
    if (ci->flags & SND_CROSSFADE_TRACKMUTE) {
        pp.flags |= SND_PLAYPARA_TRACKMUTE;
        pp.play_mask_lo = ci->mask_lo;
        pp.play_mask_hi = ci->mask_hi;
    }
    pp.fade_time = ci->time2;
    pp.volume = ci->vol2;
    pp.numFaded = 0;
    if (irq_call & 0xFF) {
        third = seqPlaySong(ci->gid2, ci->sid2, ci->arr2, &pp, 1);
        *(s32 *)new_seqId = third;
        if (third != -1 && (ci->flags & SND_CROSSFADE_MUTENEW)) {
            seqMute(third, 0, 0);
        }
    } else {
        h = sndSeqPlay(ci->gid2, ci->sid2, ci->arr2, &pp);
        *(s32 *)new_seqId = h;
        if (h != -1 && (ci->flags & SND_CROSSFADE_MUTENEW) && sndActive != 0) {
            hwDisableIrq();
            seqMute(h, 0, 0);
            hwEnableIrq();
        }
    }
}
/* One sequencer tick: for each of the 8 running slots, plays the due tempo entries, sets the step,
   runs the scripts and frees the notes that have ended; a slot with nothing left running is freed. */
void seqHandle(void) {
    SEQ_INSTANCE *si;
    SEQ_INSTANCE *pl;
    NOTE *n;
    NOTE *nn;
    u32 i;
    s32 t;
    u8 c;
    u8 b;
    u8 a;

    if (gSndTickSamples != 0) {
        for (i = 0; i < 8; i++) {
            si = &seqInstance[i];
            if (si->running != 0) {
                cseq = si;
                curSeqId = i;
                t = synthIsFadeOutActive(si->defVGroup);
                curFadeOutState = t;
                HandleMasterTrack();
                SetTickDelta(cseq);
                pl = cseq;
                if (pl->tempo_list != NULL) {
                    u32 sum = pl->tempo_frac + pl->step_frac;

                    pl->tempo_frac = sum & 0xFFFF;
                    pl->tempo_whole += (sum >> 16) + pl->step_whole;
                }
                a = snd_seq_run_sections();
                b = snd_seq_play_due_events();
                snd_seq_update_bend_scripts();
                snd_seq_update_modulation_scripts();
                snd_seq_advance_track_positions();
                c = HandleNotes();
                n = cseq->noteKeyOff;
                while (n != NULL) {
                    nn = n->next;
                    t = sndFXCheck(n->id);
                    if (t == -1) {
                        if (n->next != NULL) {
                            n->next->prev = n->prev;
                        }
                        if (n->prev != NULL) {
                            n->prev->next = n->next;
                        } else {
                            cseq->noteKeyOff = n->next;
                        }
                        n->next = noteFree;
                        if (noteFree != NULL) {
                            noteFree->prev = n;
                        }
                        n->prev = NULL;
                        noteFree = n;
                    }
                    n = nn;
                }
                if (a == 0 && b == 0 && c == 0) {
                    si->running = 0;
                    si->free = 1;
                }
            }
        }
    }
}
void seqInit(void) {
    u32 i;
    NOTE *ln;
    NOTE *p;
    s32 j;

    for (i = 0; i < 8; i++) {
        seqInstance[i].running = 0;
        seqInstance[i].free = 1;
    }
    ln = NULL;
    noteFree = seqNote;
    for (j = 0, p = seqNote; j < 256; j++, p++) {
        p->prev = ln;
        if (ln != NULL) {
            ln->next = p;
        }
        ln = p;
    }
    ln->next = NULL;
    seq_next_id = 0;
}

void sndSeqStop(s32 seqId) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqStop(seqId);
        hwEnableIrq();
    }
}

void sndSeqPause(s32 seqId) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqPause(seqId);
        hwEnableIrq();
    }
}

void sndSeqContinue(s32 seqId) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqContinue(seqId);
        hwEnableIrq();
    }
}

void sndSeqMute(s32 seqId, s32 mask1, s32 mask2) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqMute(seqId, mask1, mask2);
        hwEnableIrq();
    }
}

u16 sndSeqGetLoopCnt(s32 seqId) {
    s32 h;

    if (sndActive != 0) {
        h = seqGetPrivateId(seqId);
        if (h != -1) {
            if (h >= 0) {
                return seqInstance[h].loopCnt;
            }
        }
    }
    return 0;
}

s32 sndSeqLoop(s32 seqId, u8 on) {
    s32 h;

    if (sndActive != 0) {
        h = seqGetPrivateId(seqId);
        if (h != -1) {
            if (h >= 0) {
                seqInstance[h].loopDisable = (on == 0);
                return 1;
            }
        }
    }
    return 0;
}

u8 sndSeqGetValid(s32 seqId) {
    if (sndActive != 0) {
        return seqGetPrivateId(seqId) != -1;
    }
    return 0;
}

void sndSeqVolume(u8 volume, u16 time, s32 seqId, u8 mode) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqVolume(volume, time, seqId, mode);
        hwEnableIrq();
    }
}

u8 sndSeqGetVolGroup(s32 seqId) {
    s32 h;

    if (sndActive != 0) {
        h = seqGetPrivateId(seqId);
        if (h != -1) {
            return seqInstance[h].defVGroup;
        }
    }
    return 0;
}

void sndSeqAssignVolGroup2Track(s32 seqId, u8 track, s8 vGroup) {
    if (sndActive != 0) {
        seqId = seqGetPrivateId(seqId);
        if (seqId != -1) {
            seqInstance[seqId].trackVolGroup[track] = vGroup;
            synthSetMusicVolumeType(vGroup, 2);
        }
    }
}

void sndSeqCrossFade(s32 ci, s32 new_seqId) {
    if (sndActive != 0) {
        hwDisableIrq();
        seqCrossFade((SND_CROSSFADE *)ci, new_seqId, 0);
        hwEnableIrq();
    }
}

s32 sndSeqCrossFadeDone(s32 *new_seqId) {
    s32 v = *new_seqId;

    if (v != -1) {
        return ((u32)v >> 31) ^ 1;
    }
    return 1;
}

void seqKillAllInstances(void) {
    u32 i;

    for (i = 0; i < 8; i++) {
        seqStop(seqInstance[i].publicId);
    }
}
