#include "common.h"
#include "musyx.h"
#include "snd.h"

void snd_track_kill_all(s32 unused) {
    sndSilence();
}

void snd_track_release(s16 idx) {
    s32 i;

    if (gSndTracks[idx].state != 0) {
        for (i = 0; i < 4; i++) {
            if (gSndTracks[idx].song_files[i] == NULL) {
                break;
            }
            if (sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                sndSeqStop(gSndTracks[idx].seq_handles[i]);
            }
            gSndTracks[idx].seq_handles[i] = -1;
        }
        gSndTracks[idx].state = 0;
    }
}

void snd_track_start(s16 idx, u8 mode, s32 l_count, s16 mute) {
    s32 i;

    if (gSndTracks[idx].state != 0) {
        if (gSndTracks[idx].state > 0) {
            for (i = 0; i < 4; i++) {
                if (gSndTracks[idx].song_files[i] == NULL) {
                    break;
                }
                if (gSndTracks[idx].seq_handles[i] != -1 && sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                    sndSeqStop(gSndTracks[idx].seq_handles[i]);
                }
                gSndTracks[idx].seq_handles[i] =
                    sndSeqPlay(gSndTracks[idx].songs.set_id, gSndTracks[idx].songs.song_ids[i],
                                         gSndTracks[idx].song_files[i], NULL);
                gSndTracks[idx].state = -2;
                if (mute) {
                    gSndTracks[idx].part_vols[i] = 0;
                } else {
                    gSndTracks[idx].part_vols[i] = 0x7F;
                }
            }
            snd_track_apply_volume(idx);
        }
        i = 0;
        if (mode == 0) {
            for (; i < 4; i++) {
                if (gSndTracks[idx].song_files[i] == NULL) {
                    break;
                }
                if (gSndTracks[idx].state == -2 && sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                    sndSeqPause(gSndTracks[idx].seq_handles[i]);
                }
            }
            gSndTracks[idx].state = -1;
        } else if (mode == 1) {
            for (; i < 4; i++) {
                if (gSndTracks[idx].song_files[i] == NULL) {
                    break;
                }
                if (gSndTracks[idx].state == -1 && sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                    sndSeqContinue(gSndTracks[idx].seq_handles[i]);
                }
            }
            gSndTracks[idx].state = -2;
        }
    }
}

void snd_track_fade_out(s16 idx, s32 vol, s32 v_time) {
    s32 i;

    if (gSndTracks[idx].state != 0) {
        i = 0;
        v_time <<= 4;
        while (i < 4) {
            if (gSndTracks[idx].song_files[i] == NULL) {
                break;
            }
            if (sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                sndSeqVolume(0, v_time, gSndTracks[idx].seq_handles[i], 1);
                gSndTracks[idx].state = 1;
            }
            i++;
        }
    }
}

void snd_track_resume(s16 idx) {
    s32 i;

    if (gSndTracks[idx].state != 0) {
        i = 0;
        if (gSndTracks[idx].state == -1) {
            for (; i < 4; i++) {
                if (gSndTracks[idx].song_files[i] == NULL) {
                    break;
                }
                if (sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                    sndSeqContinue(gSndTracks[idx].seq_handles[i]);
                }
            }
        }
        gSndTracks[idx].state = -2;
    }
}

void snd_track_stop(s16 idx) {
    s32 i;

    if (gSndTracks[idx].state != 0) {
        for (i = 0; i < 4; i++) {
            if (gSndTracks[idx].song_files[i] == NULL) {
                break;
            }
            if (sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                sndSeqStop(gSndTracks[idx].seq_handles[i]);
            }
            gSndTracks[idx].seq_handles[i] = -1;
        }
        gSndTracks[idx].state = 1;
    }
}

void snd_track_pause(s16 idx) {
    s32 i;

    if (gSndTracks[idx].state != 0) {
        for (i = 0; i < 4; i++) {
            if (gSndTracks[idx].song_files[i] == NULL) {
                break;
            }
            if (gSndTracks[idx].state == -2) {
                if (sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                    sndSeqPause(gSndTracks[idx].seq_handles[i]);
                }
            }
            gSndTracks[idx].state = -1;
        }
    }
}

void snd_track_apply_volume(s16 idx) {
    s32 i;
    u32 vol;

    i = 0;
    if (gSndTracks[idx].state != 0) {
        while (i < 4) {
            if (gSndTracks[idx].song_files[i] == NULL) {
                break;
            }
            vol = (u32)((u16)gSndTracks[idx].vol * gSndTracks[idx].part_vols[i]) >> 7;
            if (sndSeqGetValid(gSndTracks[idx].seq_handles[i])) {
                sndSeqVolume(vol, 0, gSndTracks[idx].seq_handles[i], 0);
            }
            i++;
        }
    }
}

void snd_track_set_volume(s16 idx, s16 x, s16 y) {
    SndTrack *table = gSndTracks;
    SndTrack *e = &table[idx];

    if (e->state != 0) {
        e->vol_copy = e->vol = (x + y) >> 1;
        snd_track_apply_volume(idx);
    }
}

void snd_set_bus_levels(s16 level, s16 right) {
    sndMasterVolume(((Volume_Se * level) >> 7) & 0xFF, 0, 0, 1);
    sndMasterVolume(((Volume_Bgm * level) >> 7) & 0xFF, 0, 1, 0); /* sic: level again, right is never read */
}

s16 snd_track_is_playing(s16 idx, s32 seq_num) {
    if (gSndTracks[idx].state == 0) {
        return 0;
    }
    return sndSeqGetValid(gSndTracks[idx].seq_handles[0]);
}
