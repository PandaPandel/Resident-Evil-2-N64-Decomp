#ifndef SND_H
#define SND_H

/* The game's side of the sound: effects, music, voices (GSM). */

#include "common.h"
#include "game.h"
#include "musyx.h"

/* libsnd's: a volume for each side. */
typedef struct SndVolume {
    /* 0x0 */ u16 left;
    /* 0x2 */ u16 right;
} SndVolume;

/* 0x24-byte element of Entory. */
typedef struct REQUEST {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 entry;
    /* 0x02 */ u16 SENo;
    /* 0x04 */ s16 Vid;
    /* 0x06 */ s16 Pno;
    /* 0x08 */ s16 Tno;
    /* 0x0A */ s16 Not;
    /* 0x0C */ s16 Fin;
    /* 0x0E */ s16 Vol;
    /* 0x10 */ s16 Vor;
    /* 0x12 */ s16 flg_3D;
    /* 0x14 */ f32 Pos_x;
    /* 0x18 */ f32 Pos_y;
    /* 0x1C */ f32 Pos_z;
    /* 0x20 */ u16 reverb;
    /* 0x22 */ u8 pad22[2];
} REQUEST;

/* A group and its songs, 0xFFFF where unset (snd_load_song takes one by value). */
typedef struct SndSongSet {
    /* 0x00 */ u16 set_id;
    /* 0x02 */ u16 song_ids[4];
    /* 0x0A */ u16 song_file_ids[4];
} SndSongSet;

/* 0x3C-byte element of gSndTracks. */
typedef struct SndTrack {
    /* 0x00 */ s16 vol_copy;
    /* 0x02 */ s16 vol;
    /* 0x04 */ s32 seq_handles[4];
    /* 0x14 */ struct ARR *song_files[4];
    /* 0x24 */ u8 part_vols[4];
    /* 0x28 */ s8 state;
    /* 0x29 */ u8 pad29;
    /* 0x2A */ SndSongSet songs;
} SndTrack;

/* 2-byte element of Se_pri. */
typedef struct SePri {
    /* 0x0 */ u8 Pri;
    /* 0x1 */ u8 Vch;
} SePri;

/* 8-byte record of Seq_ctr. */
typedef struct SEQ_CTR {
    /* 0x0 */ u8 Flg; /* 1 = on, 5 = paused (snd_bgm_pause) */
    /* 0x1 */ u8 Ctrl;
    /* 0x2 */ s8 Seq_no; /* its place in gSndTracks */
    /* 0x3 */ s8 Vab_id;
    /* 0x4 */ SndVolume Vol;
} SEQ_CTR;

/* gSndGsmSlots: two 0x1228-byte slots (snd_gsm_stop finds one by its handle at +0x1224). */
typedef struct GsmSlot {
    /* 0x0000 */ u8 pad0[0x166];
    /* 0x0166 */ s16 nrp;
    /* 0x0168 */ s16 LARpp[2][8]; /* two sets of eight coefficients, j picks one */
    /* 0x0188 */ s16 j;
    /* 0x018A */ s16 run_left; /* frames to decode (gsm_decode_ring_frame) */
    /* 0x018C */ s16 silence_left; /* silent frames */
    /* 0x018E */ u8 pad18E[0x190 - 0x18E];
    /* 0x0190 */ void (*read_fn)(s32, void *, s32, void *); /* reads into in_ring, signals read_mq */
    /* 0x0194 */ s32 src_addr;
    /* 0x0198 */ s32 out_buf;
    /* 0x019C */ s32 out_len;
    /* 0x01A0 */ union {
        u8 b[0x11A0 - 0x1A0];
        u32 w[(0x11A0 - 0x1A0) / 4]; /* the bit stream's ring (gsm_decode_ring_frame) */
    } in_ring;
    /* 0x11A0 */ u16 frames_left;
    /* 0x11A2 */ s16 header_word1_lo;
    /* 0x11A4 */ s32 read_left;
    /* 0x11A8 */ s32 drain_left;
    /* 0x11AC */ u8 read_mq[0x11C4 - 0x11AC]; /* a message queue */
    /* 0x11C4 */ u8 read_msg[0x11C8 - 0x11C4]; /* its one message */
    /* 0x11C8 */ s32 bit_pos;
    /* 0x11CC */ s32 decode_pos;
    /* 0x11D0 */ s32 read_pos;
    /* 0x11D4 */ s32 play_pos;
    /* 0x11D8 */ s32 write_pos;
    /* 0x11DC */ u8 reading;
    /* 0x11DD */ u8 stream_state;
    /* 0x11DE */ u8 frames_per_fill;
    /* 0x11DF */ u8 pad11DF;
    /* 0x11E0 */ u8 mq[0x11F8 - 0x11E0]; /* a message queue */
    /* 0x11F8 */ u8 mq_msgs[0x1200 - 0x11F8]; /* its two messages */
    /* 0x1200 */ volatile u8 state; /* nonzero: in use; the stream thread reads it */
    /* 0x1201 */ u8 vol;
    /* 0x1202 */ u8 pan;
    /* 0x1203 */ u8 surround_pan;
    /* 0x1204 */ u8 priority;
    /* 0x1205 */ u8 pad1205[0x1208 - 0x1205];
    /* 0x1208 */ u32 rate; /* the rate */
    /* 0x120C */ s32 voice;
    /* 0x1210 */ s32 buffer; /* the buffer */
    /* 0x1214 */ s32 buffer_len; /* its size */
    /* 0x1218 */ u8 stop_timer;
    /* 0x1219 */ u8 reverb;
    /* 0x121A */ u8 pad121A[0x121C - 0x121A];
    /* 0x121C */ u32 samples_played;
    /* 0x1220 */ f32 duration;
    /* 0x1224 */ s32 handle;
} GsmSlot; /* size = 0x1228 */

/* The two bytes of a room's sound entry: its music (Main, channel 0) and its second music (Sub, channels 1 and 2).
   Above the track, a bit of 0xC0 in Main holds channel 0 back or fades it out here; in Sub 0x40 does so for channel 1,
   0x80 for channel 2. */
#define BGM_NO_MASK 0x3F /* a number: the track; a whole byte of 0xFF is none */
typedef struct BgmPair {
    /* 0x0 */ u8 Main;
    /* 0x1 */ u8 Sub;
} BgmPair;

/* A 4-byte entry of the tables at pEdt_adr: -1 as a word when empty. b[0]: */
#define EDT_OTHER_BANK 0x80 /* the sound is played from the bank below, not from the table's own */
#define EDT_BANK_MASK  0x7F /* a number: that bank */
/* The low four bits of b[2], Snd_se_pri_ck's Sv_pri: */
#define SE_PRI_MASK   0x07 /* a number: the priority */
#define SE_PRI_YIELDS 0x08 /* does not take a channel from a sound of its own priority */
typedef union EDT_TABLE_WORK {
    s32 w;
    u8 b[4];
} EDT_TABLE_WORK;

/* snd.cpp */
extern BgmPair *pBgm; /* the pair Snd_bgm_main plays */
extern u8 *BgmSadr;
extern s8 Vab_id[8]; /* the sound bank loaded for each kind (the top byte of Snd_se_stad's bits), -1 for none */
extern u32 *pVh_tbl[7];
extern EDT_TABLE_WORK *pEdt_adr[6];
extern SEQ_CTR Seq_ctr[3];
extern SePri Se_pri[];
extern REQUEST Entory[24];
extern u8 Bgm_sw;
extern u8 gSndUnusedByte;
extern u8 Reverb_flg;
extern u8 gVoiceUserVolume;
extern u32 RoomVbSize;
extern u16 *gSndBankSfxIds[]; /* each bank's sound ids: door, arms, room, enemy, core */
extern s32 gSndSeHandles[];
extern s32 gSndInitUnused1;
extern s32 gSndInitUnused2;
extern u16 gDoorSoundsLoaded;
extern SndTrack gSndTracks[15];
extern s32 gSndProjectData;
extern s32 gSndSampleRomAddr;
extern s32 gSndSampleDir;
extern s32 gSndPoolData;
extern s32 gSndUnusedWord; /* not read anywhere */
extern s32 gSndLoadAddr;
extern u16 *gCurrentVoiceTable; /* the voice table: a sound id per line, bit 15 = 8000 Hz */

extern BgmPair Bgm;
s16 Snd_se_dir_ck(s32 B_x, s32 B_z, s32 T_x, s32 T_z);
void Snd_sys_Allvoff(void);
void Snd_sys_init_sub(void);
void Snd_sys_pset(void);
void Snd_sys_start(u8 ck);
s32 snd_is_main_bgm_listed(s32 id);
extern u16 gRoomVoiceTables_LeonStage0[]; /* a voice table */
extern u16 gDeathSfxIds[6][2]; /* two sound ids for each character model */
void Snd_se_stad(u32 bits, Vec3i *pVec);
void snd_select_voice_table(void);
void Snd_sys_enem_set(void);
void Snd_bgm_set(void);
void Snd_bgm_play_ck(void);
void Snd_bgm_ctr(u32 code);
void Snd_se_enem(u8 SENo, ENEMY_WORK *pEm);
void Snd_se_walk(u16 no, u16 lr, ENEMY_WORK *pEm);
extern u8 Volume_Se;
extern u8 Volume_Bgm;
void snd_apply_master_volume(s32 update_voice_volume);
void snd_clear_songs(void);
void Snd_sys_init2(void);
void snd_reset_state(void);
void Snd_sys_stereo(u8 sorm);
void Snd_se_call(void);
void snd_bgm_pause(s32 resume);
u16 snd_push_group(u16 id, u16 slot, u16 wait);
u16 snd_remove_group(u16 slot, u16 wait); /* returns gSndGroupStackDepth, or 0 when it was 0 on entry */
s8 Snd_bgm_main(void);
s8 Snd_bgm_sub(void);
void Snd_bgm_fade_ON(u8 time, u8 mode);
void Snd_sys_init(void);
void Snd_sys_init_sub2(void);
void Snd_sys_arms_set(u8 arms_type_no);
void Snd_sys_room_set(void);
void Snd_bgm_ck(void);
void snd_load_door_sounds(void);
void Snd_bgm_tbl_set(u32 code);
extern u8 gMainBgmMuteList[];   /* 0xFF-terminated id list */
extern u8 nroom[];
extern s32 gBgmEnabled;
extern u8 gSubBgmMuteList[];   /* 0xFF-terminated id list */
extern u8 Fade_rtn;
extern u8 Fade_time;
extern u8 Fade_mode;
extern volatile s32 gVoiceTableSelected;   /* written 0 then 1: both stores are kept */
extern u16 **gRoomVoiceTables[2];
void snd_set_listener(Vec3i *from, Vec3i *to);
void snd_reset_unpinned_voices(void);

/* snd_track.c */
void snd_track_start(s16 idx, u8 mode, s32 l_count, s16 mute);
void snd_track_apply_volume(s16 idx);
void snd_track_set_volume(s16 idx, s16 x, s16 y);
void snd_track_resume(s16 idx);
void snd_track_release(s16 idx);
void snd_track_stop(s16 idx);
s16 snd_track_is_playing(s16 idx, s32 seq_num);
void snd_track_pause(s16 idx);
void snd_set_bus_levels(s16 level, s16 right);
void snd_track_fade_out(s16 idx, s32 vol, s32 v_time);
/* Called with an argument it does not read (Snd_sys_Allvoff passes 0 in a0). */
void snd_track_kill_all(s32 unused);

/* snd_gsm.c */
s32 snd_gsm_stop(s32 handle);
/* plays sound id at a rate (8000/16000 for the voices, Xa_play), then volume */
s32 snd_gsm_play(u32 id, u32 rate, u8 priority, u8 vol, u8 pan, u8 surround_pan, u8 reverb);
s32 snd_gsm_open_table(u32 *file, s32 rom_addr);
#define SND_GSM_KEEP_BUFFERS 1 /* snd_gsm_init: the two buffers are allocated once, there, not with each stream */
void snd_gsm_init(s32 flags);
void snd_gsm_stop_slot(u32 slot);
void snd_gsm_rom_read(s32 src, s32 dst, s32 len, void *mq);
u8 snd_gsm_stream_fill(u16 *buffer1, s32 len1, u16 *buffer2, s32 len2, s32 slot);

/* snd_gsm_slot.c */
void snd_gsm_slot_init(GsmSlot *slot, s32 src_addr, s32 out_buf, s32 out_len, s32 read_fn);
void snd_gsm_slot_fill(GsmSlot *gsm);
u32 snd_gsm_slot_consume(GsmSlot *gsm, u32 samples);
void snd_gsm_slot_set_playing(GsmSlot *slot);
void snd_gsm_slot_set_ended(GsmSlot *slot);

/* gsm_decode.c */
void gsm_decode_lar_and_filter(GsmSlot *slot, const s16 *lar_codes, s32 residual, s32 pcm_out);
void Gsm_RPE_Decoding(s16, s16, u8 *, s16 *);
void Gsm_Long_Term_Synthesis_Filtering(GsmSlot *, s16, s16, s16 *);
void Gsm_Short_Term_Synthesis_Filter(GsmSlot *, s32, s32);
s32 gsm_decode_ring_frame(GsmSlot *slot, s32 pcm_out);

/* snd_dma.c */
void snd_dma_read_wait(s32 ram_addr, s32 rom_addr, s32 size);
void snd_dma_remove_hook(void);
void snd_dma_read_async(s32 ram_addr, s32 rom_addr, s32 size);
void snd_dma_flush_requests(void);
s32 snd_cache_create_dirty(s32 from, s32 to);

#endif
