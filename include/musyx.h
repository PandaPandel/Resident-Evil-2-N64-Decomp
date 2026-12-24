#ifndef MUSYX_H
#define MUSYX_H

/* MusyX, the sound driver (Factor 5's): the sequencer, the synthesiser, the 3D sound and the mixer. */

#include "common.h"
#include "game.h"

/* The flags of the driver's words; `canon bits` reads them like flags.h's. */

/* SND_PLAYPARA.flags: MusyX's names */
#define SND_PLAYPARA_TRACKMUTE 0x01 /* play_mask_lo and play_mask_hi hold: which tracks play, else all */
#define SND_PLAYPARA_SPEED     0x02 /* speed holds, else 0x100 */
#define SND_PLAYPARA_VOLUME    0x04 /* volume, fade_time and faded hold: it starts with that volume */
#define SND_PLAYPARA_SEQVOLDEF 0x08 /* seqVolDef holds: pairs of track and volume group; nothing here sets it */
#define SND_PLAYPARA_PAUSE     0x10 /* the sequence is set up but left paused */

/* SND_CROSSFADE.flags, SEQ_INSTANCE.request_flags: MusyX's names; the slot keeps the request's byte */
#define SND_CROSSFADE_PAUSE     0x01 /* the first sequence is paused, not stopped, once it has faded out */
#define SND_CROSSFADE_CONTINUE  0x02 /* seqId2 is resumed instead of a new song started */
#define SND_CROSSFADE_SYNC      0x04 /* the request waits in the first sequence's slot for its own controller 0x68
                                        event */
#define SND_CROSSFADE_PAUSENEW  0x08 /* the new song is set up but left paused */
#define SND_CROSSFADE_TRACKMUTE 0x10 /* mask_lo and mask_hi hold: which tracks of the second sequence play */
#define SND_CROSSFADE_SPEED     0x20 /* speed2 holds: the second sequence's speed */
#define SND_CROSSFADE_MUTE      0x40 /* the first sequence is muted, not stopped, once it has faded out */
#define SND_CROSSFADE_MUTENEW   0x80 /* the new song starts with all its tracks muted */

/* SND_EMITTER.flags: SND_EMITTER_ names are MusyX's, the others, the driver's own bits, ours */
#define SND_EMITTER_CONTINUOUS  0x00000001 /* its levels follow it each frame, and it is started by its group's
                                              loudness */
#define SND_EMITTER_RESTARTABLE 0x00000002 /* without a free voice, or once its sound ended, it waits to start again,
                                              else it goes */
#define SND_EMITTER_PAUSABLE    0x00000004 /* at volume 0 its sound is keyed off, or not started */
#define SND_EMITTER_DOPPLERFX   0x00000008 /* its pitch bends with its speed against the listener's */
#define EMITTER_LISTED          0x00010000 /* it is on s3dEmitterRoot's list */
#define EMITTER_WAITING         0x00020000 /* it waits to be started */
#define EMITTER_REMOVE          0x00040000 /* the next s3dHandle takes it off the list and keys its sound off */
#define EMITTER_SILENT          0x00080000 /* it was stopped at volume 0 and waits for the volume to come back */
#define EMITTER_FADE_IN         0x00100000 /* its volume is scaled by fade, which rises 0.3 a frame to 1 */
#define EMITTER_CALLER_MASK     0x0000FFFF /* the caller's own flags: all that is left when the emitter is taken off
                                              the list */
/* 0x0000FFF0: twelve bits (0x10 to 0x8000) no code sets or tests; removal keeps them */

/* SndEmitterFlagsView.flags */
#define EMITTER_VIEW_LISTED 0x0001 /* EMITTER_LISTED >> 16: this view reads the upper half of SND_EMITTER.flags */

/* SND_LISTENER.flags: MusyX's name */
#define SND_LISTENER_DOPPLERFX 0x01 /* doppler for every emitter, whatever its own flag; the game passes 0 */

/* SYNTH_VOICE.cFlags: what the voice is doing; MusyX's source has only numbers here, the names are ours */
#define VOICE_BREAK_FIRST         0x00000001 /* the hardware voice still played when it was taken: it is cut off
                                                before the macro starts */
#define VOICE_STARTING            0x00000002 /* a macro was given and has not run yet: controllers go to
                                                start_seq_slot */
#define VOICE_WAIT_KEY_OFF        0x00000004 /* the wait under way ends at key off */
#define VOICE_KEY_OFF             0x00000008 /* key off was sent to it */
#define VOICE_SAMPLE_ON           0x00000010 /* its sample was started and not keyed off since */
#define VOICE_START_SAMPLE        0x00000020 /* a sample is set up: the next update starts the hardware voice */
#define VOICE_CANCEL_START        0x00000040 /* a voice about to start is freed instead; nothing sets it */
#define VOICE_SAMPLE_KEY_OFF      0x00000080 /* the next update keys the hardware voice off, once the pedal is up */
#define VOICE_PITCH_SET           0x00000100 /* set by the macro's pitch command (mcmdSetPitch); never read */
#define VOICE_ADSR_SET            0x00000200 /* the macro gave an envelope: starting a sample does not reset it */
#define VOICE_PORTAMENTO          0x00000800 /* portamento is on: the pitch slides from the last note's */
#define VOICE_PORTAMENTO_BY_MACRO 0x00001000 /* the macro turned portamento on or off: the controller no longer does */
#define VOICE_PAST_FIRST_UPDATE   0x00002000 /* an update without a macro's portamento is over: portType 1 starts no
                                                slide any more */
#define VOICE_VIBRATO             0x00004000 /* vibrato is on */
#define VOICE_VIBRATO_BY_MOD      0x00008000 /* the vibrato's depth follows the modulation controller */
#define VOICE_PAN_SLIDE           0x00010000 /* the pan moves to panTarget over panTime */
#define VOICE_VOLUME_SLIDE        0x00020000 /* the volume moves to envTarget over volume_time */
#define VOICE_BEND_AFTER_KEY_OFF  0x00040000 /* pitch bend is followed even after the sample was keyed off */
#define VOICE_PORT_PITCH_SET      0x00080000 /* do_voice_portamento gave it a new note: portCurPitch already holds
                                                the old pitch */
#define VOICE_WAIT_SAMPLE_END     0x00100000 /* the wait under way ends when the hardware voice stops */
#define VOICE_OWN_VOLUME          0x00200000 /* the macro chose its own controllers for volume (inputs[0]) */
#define VOICE_OWN_PANNING         0x00400000 /* the macro chose its own controllers for panning (inputs[1]) */
#define VOICE_OWN_PITCH_BEND      0x00800000 /* the macro chose its own controllers for pitch bend (inputs[3]) */
#define VOICE_OWN_MODULATION      0x01000000 /* the macro chose its own controllers for modulation (inputs[5]) */
#define VOICE_OWN_REVERB          0x02000000 /* the macro chose its own controllers for reverb (inputs[8]) */
#define VOICE_OWN_PORTAMENTO      0x04000000 /* the macro chose its own controllers for portamento (inputs[7]) */
#define VOICE_OWN_PEDAL           0x08000000 /* the macro chose its own controllers for the pedal (inputs[6]) */
#define VOICE_OWN_SURROUND        0x10000000 /* the macro chose its own controllers for surround panning (inputs[2]) */
#define VOICE_OWN_DOPPLER         0x20000000 /* the macro chose its own controllers for doppler (inputs[4]) */
#define VOICE_PEDAL               0x40000000 /* the pedal is down: key off waits until it is up */

/* SndHwVoice.flags */
#define HWVOICE_CACHED 0x0001 /* its sample is not in RDRAM: it is read through the sample cache */

/* The words the library is given. */

/* sndInit's flags */
#define SND_INIT_CACHE_8         0x00010000 /* the sample cache has 8 blocks a voice, not 4; tested first */
#define SND_INIT_CACHE_12        0x00020000 /* the sample cache has 12 blocks a voice, not 4 */
#define SND_INIT_CACHE_16        0x00040000 /* the sample cache has 16 blocks a voice, not 4 */
#define SND_INIT_CACHE_3         0x00080000 /* the sample cache has 3 blocks a voice, not 4; the game asks for this
                                               one */
#define SND_INIT_HALF_FRAME_RATE 0x00100000 /* buffers are sized for 25 sound frames a second, not 50
                                               (gSndHalfFrameRate); the game sets it */

/* macStart's key */
#define SYNTH_KEY_FX 0x80 /* the voice is a sound effect's, not a MIDI note's: sets fxFlag */

/* a sound's id: KEYMAP.id, LAYER.id, the top half of synthStartSound's id_prio_max */
#define SND_ID_KIND_MASK 0xC000 /* what the id names; both bits on is nothing, as 0xFFFF is */
#define   SND_ID_MACRO     0x0000
#define   SND_ID_KEYMAP    0x4000
#define   SND_ID_LAYER     0x8000 /* a layer table */

/* KEYMAP.panning, LAYER.panning */
#define PANNING_FIXED 0x80 /* the panning is 0x80 whatever the caller's is; else the two are added, less 0x40 */

/* a sequence handle, seqId */
#define SEQ_HANDLE_WAITING 0x80000000 /* stands for the song a waiting cross-fade will start: calls change its
                                         request */

/* end of the flags */

/* What snd_hw_build_aux_fx is handed. */
typedef struct SndAuxFxCfg {
    /* 0x00 */ u16 buf_ms; /* the buffer's length in ms */
    /* 0x02 */ u16 tap_delays[8]; /* the taps' delays in ms */
    /* 0x12 */ u8 tap_gains[8]; /* their gains */
    /* 0x1A */ u8 tap_count; /* how many taps */
    /* 0x1B */ u8 feedback_gain;
    /* 0x1C */ u8 has_filter; /* 1: filter holds the filter */
    /* 0x1D */ u8 pad1D;
    /* 0x1E */ u16 filter[4];
} SndAuxFxCfg;

/* A controller that feeds one of a voice's nine inputs (SYNTH_VOICE.inputs): inpGetVolume and its
   siblings hand their input to _GetInputValue with the voice. */
typedef struct CTRL_SOURCE {
    /* 0x0 */ u8 midiCtrl; /* from inpTranslateExCtrl */
    /* 0x1 */ u8 combine;
    /* 0x2 */ s16 scale; /* a percentage, << 8 */
} CTRL_SOURCE;

typedef struct CTRL_DEST {
    /* 0x00 */ CTRL_SOURCE source[4];
    /* 0x10 */ u8 numSource; /* sources in use */
    /* 0x11 */ u8 pad11;
} CTRL_DEST; /* size = 0x12 */

/* gSndHwVoices points at an array of these. */
typedef struct SndHwVoice {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 key_on;
    /* 0x02 */ u16 flags; /* flags */
    /* 0x04 */ u16 pitch;
    /* 0x06 */ u8 pad6[0x8 - 0x6];
    /* 0x08 */ f64 pos;
    /* 0x10 */ s32 frame_pos;
    /* 0x14 */ s32 last_frame_pos;
    /* 0x18 */ s16 gain_left;
    /* 0x1A */ s16 gain_right;
    /* 0x1C */ s16 gain_surround;
    /* 0x1E */ s16 gain_reverb;
    /* 0x20 */ u16 aTime;
    /* 0x22 */ u16 dTime;
    /* 0x24 */ f32 sLevel;
    /* 0x28 */ u16 rTime;
    /* 0x2A */ u8 pad2A[0x2C - 0x2A];
    /* 0x2C */ s32 addr;
    /* 0x30 */ u32 length; /* the sample's length */
    /* 0x34 */ u32 loop; /* the loop's start */
    /* 0x38 */ u32 loopLength; /* the loop's length */
    /* 0x3C */ u32 tail_length;
    /* 0x40 */ s16 volL;
    /* 0x42 */ s16 volR;
    /* 0x44 */ s16 volS;
    /* 0x46 */ s16 vol_reverb;
    /* 0x48 */ u16 env_length;
    /* 0x4A */ u8 pad4A[0x4C - 0x4A];
    /* 0x4C */ f32 currentVolume;
    /* 0x50 */ u32 env_time; /* 16.16 (snd_hw_step_envelope) */
    /* 0x54 */ f32 env_to;
    /* 0x58 */ f32 env_from;
    /* 0x5C */ u8 env_stage;
    /* 0x5D */ u8 compType;
    /* 0x5E */ u8 pad5E[0x60 - 0x5E];
    /* 0x60 */ u8 mix_slot; /* 0xFF at the start (snd_hw_init_voices) */
    /* 0x61 */ u8 stopped;
    /* 0x62 */ u8 pad62[0x68 - 0x62];
} SndHwVoice; /* size = 0x68 */

typedef struct SndEmitterFlagsView {
    /* 0x0 */ u8 pad0[0x8];
    /* 0x8 */ u16 flags;
} SndEmitterFlagsView;

/* A doubly linked node: snd_hw_init_sample_cache allocates them, each with its 0x600-byte buffer at buf. */
typedef struct SndCacheBlock {
    /* 0x00 */ struct SndCacheBlock *next_block;
    /* 0x04 */ struct SndCacheBlock *prev_block;
    /* 0x08 */ u32 addr;
    /* 0x0C */ s32 tag;
    /* 0x10 */ s32 filled;
    /* 0x14 */ u8 *buf;
} SndCacheBlock; /* size = 0x18 */

/* A 16.16 number, also read by its halves (SYNTHMasterFader's levels). */
typedef union Fixed16 {
    s32 w;
    struct {
        s16 hi;
        u16 lo;
    } h;
} Fixed16;

typedef struct SYNTHMasterFader {
    /* 0x00 */ Fixed16 volume; /* level, fading to target */
    /* 0x04 */ s32 target;
    /* 0x08 */ s32 step;
    /* 0x0C */ s32 time; /* fade timer */
    /* 0x10 */ s32 seqId;
    /* 0x14 */ u8 type;
    /* 0x15 */ u8 seqMode; /* what to do when the fade ends */
    /* 0x16 */ u8 pad16[0x18 - 0x16];
    /* 0x18 */ Fixed16 pauseVol;
    /* 0x1C */ s32 pauseTarget;
    /* 0x20 */ s32 scale_step;
    /* 0x24 */ s32 pauseTime;
} SYNTHMasterFader; /* size = 0x28 */

typedef struct STREAM_INFO {
    /* 0x00 */ u8 state; /* 1: in use */
    /* 0x01 */ u8 pad1[0x4 - 0x1];
    /* 0x04 */ u8 (*updateFunction)(u16 *, s32, u16 *, s32, s32); /* the callback */
    /* 0x08 */ u16 *buffer; /* the ring, size samples long */
    /* 0x0C */ s32 size;
    /* 0x10 */ u32 last; /* the read position */
    /* 0x14 */ s32 user; /* the callback's argument */
} STREAM_INFO; /* size = 0x18 */

/* One piece of a gDmaJob job: dma_job_next_piece hands it to osPiStartDma. */
typedef struct DmaPiece {
    /* 0x0 */ u32 size;
    /* 0x4 */ u32 devAddr;
    /* 0x8 */ void *dramAddr;
} DmaPiece;

typedef struct TICKS {
    /* 0x0 */ s32 low; /* the low 16 bits of a 16.16 count */
    /* 0x4 */ s32 high;
} TICKS;

typedef struct NOTE_DATA {
    /* 0x0 */ u16 time;
    /* 0x2 */ u8 key;
    /* 0x3 */ u8 velocity;
    /* 0x4 */ u16 length;
} NOTE_DATA;

/* The master track's list (RewindMTrack): time is compared with the slot's time, -1 ends it; bpm goes to
   synthSetBpm and SEQ_INSTANCE.bpm. */
typedef struct MTRACK_DATA {
    /* 0x0 */ u32 time;
    /* 0x4 */ u32 bpm;
} MTRACK_DATA;

typedef struct CPAT {
    /* 0x00 */ TICKS pos;
    /* 0x08 */ u32 lTime;
    /* 0x0C */ NOTE_DATA *addr;
    /* 0x10 */ u8 *bend_script; /* snd_seq_update_bend_scripts's script */
    /* 0x14 */ u8 *mod_script; /* snd_seq_update_modulation_scripts's script */
    /* 0x18 */ union {
        u16 w;
        u8 b[2];
    } pitchBend;
    /* 0x1A */ union {
        u16 w;
        u8 b[2];
    } modulation;
    /* 0x1C */ u32 bend_time;
    /* 0x20 */ u32 mod_time;
    /* 0x24 */ u8 midi;
    /* 0x25 */ s8 velocityAdd;
    /* 0x26 */ s8 transpose;
    /* 0x27 */ u8 trackId;
} CPAT; /* size = 0x28 */

typedef struct PAGE {
    /* 0x0 */ u16 macro;
    /* 0x2 */ u8 prio;
    /* 0x3 */ u8 maxVoices;
    /* 0x4 */ u8 chan;
    /* 0x5 */ u8 index;
    /* 0x6 */ u8 pad6[2];
} PAGE;

/* A node on a slot's two lists, noteUsed and noteKeyOff (HandleNotes moves a node from the first
   to the second once pos.high + half_step reaches endTime), or on the free list: seqNote's 256, chained
   by seqInit, noteFree its head. */
typedef struct NOTE {
    /* 0x00 */ struct NOTE *next;
    /* 0x04 */ struct NOTE *prev;
    /* 0x08 */ s32 id; /* a handle for synthSendKeyOff */
    /* 0x0C */ s32 endTime;
    /* 0x10 */ TICKS pos;
} NOTE; /* size = 0x18 */

/* seqCrossFade's request: what to stop, what to start, and how; SEQ_INSTANCE keeps a copy at request. */
typedef struct SND_CROSSFADE {
    /* 0x00 */ s32 seqId1; /* the handle to stop */
    /* 0x04 */ u16 time1;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ s32 seqId2; /* the handle to resume */
    /* 0x0C */ u16 time2;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ struct ARR *arr2;
    /* 0x14 */ u16 gid2;
    /* 0x16 */ u16 sid2;
    /* 0x18 */ u8 vol2;
    /* 0x19 */ u8 pad19[3];
    /* 0x1C */ s32 mask_lo;
    /* 0x20 */ s32 mask_hi;
    /* 0x24 */ u16 speed2;
    /* 0x26 */ u8 flags; /* flags */
    /* 0x27 */ u8 pad27;
} SND_CROSSFADE;

/* A section's commands (snd_seq_run_sections): time is when it is due, pattern a track to start, or
   0xFFFE to jump to command param, or 0xFFFF to end. */
typedef struct TENTRY {
    /* 0x0 */ u32 time;
    /* 0x4 */ u8 prgChange;
    /* 0x5 */ u8 velocity;
    /* 0x6 */ u8 res[2];
    /* 0x8 */ u16 pattern;
    /* 0xA */ union {
        u16 w;
        u8 b[2];
    } param;
} TENTRY; /* size = 0xC */

typedef struct TRACK {
    /* 0x0 */ TENTRY *base;
    /* 0x4 */ TENTRY *addr; /* the next command */
    /* 0x8 */ u32 frac;
    /* 0xC */ u32 whole;
} TRACK;

/* The sequence file SEQ_INSTANCE.arrbase points at; its offsets are in bytes from its start. */
typedef struct ARR {
    /* 0x00 */ s32 tTab; /* to its table of byte offsets of the sections */
    /* 0x04 */ s32 pTab; /* to its table of byte offsets of the tracks */
    /* 0x08 */ s32 tmTab; /* to its u8 channel per track */
    /* 0x0C */ s32 mTrack; /* to its MTRACK_DATA list, or 0 */
    /* 0x10 */ u32 info; /* the first tempo */
    /* 0x14 */ u32 loopPoint;
} ARR;

/* seqStartPlay's last argument: flags' bits say which of the others hold. */
typedef struct SND_PLAYPARA {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 play_mask_lo; /* with SND_PLAYPARA_TRACKMUTE: the tracks that play, into trackMute */
    /* 0x08 */ u32 play_mask_hi;
    /* 0x0C */ u16 speed; /* bit 1: into speed */
    /* 0x0E */ u16 fade_time; /* bit 2: synthVolume's first two arguments */
    /* 0x10 */ u8 volume;
    /* 0x11 */ u8 pad11;
    /* 0x12 */ u8 numSeqVolDef; /* bit 3: seqVolDef's count of (group, value) pairs */
    /* 0x13 */ u8 pad13;
    /* 0x14 */ u8 *seqVolDef;
    /* 0x18 */ u8 numFaded; /* faded's count */
    /* 0x19 */ u8 pad19[3];
    /* 0x1C */ u8 *faded;
} SND_PLAYPARA;

/* A song's channel setup, one per song of a sound set (the list ends at id 0xFFFF). */
typedef struct MIDISETUP {
    /* 0x00 */ u16 songId;
    /* 0x02 */ u16 reserved;
    /* 0x04 */ struct {
        /* 0x0 */ u8 program;
        /* 0x1 */ u8 volume;
        /* 0x2 */ u8 panning;
        /* 0x3 */ u8 reverb;
        /* 0x4 */ u8 chorus;
        /* 0x5 */ u8 pad5[3];
    } channel[16];
} MIDISETUP;

/* A track in the file; its events follow (snd_seq_run_sections). */
typedef struct SEQ_PATTERN {
    /* 0x0 */ s32 headerLen;
    /* 0x4 */ s32 pitchBend; /* a byte offset in the file: CPAT.bend_script, or 0 */
    /* 0x8 */ s32 modulation; /* the same: CPAT.mod_script */
    /* 0xC */ NOTE_DATA noteData[1];
} SEQ_PATTERN;

typedef struct SeqBank {
    /* 0x00 */ PAGE *entries;
    /* 0x04 */ u8 index[0x80];
} SeqBank; /* size = 0x84 */

/* seqInstance: eight 0xFF8-byte slots, found by a handle whose low 31 bits match publicId
   (seqGetPrivateId, inlined in seq.c). cseq points at the one being stepped
   (seqHandle). */
typedef struct SEQ_INSTANCE {
    /* 0x000 */ s32 publicId;
    /* 0x004 */ SeqBank banks[2];
    /* 0x10C */ ARR *arrbase;
    /* 0x110 */ u32 trackMute[2];
    /* 0x118 */ s32 step_frac;
    /* 0x11C */ s32 step_whole;
    /* 0x120 */ s32 half_step;
    /* 0x124 */ u32 bpm;
    /* 0x128 */ TRACK track[64];
    /* 0x528 */ u8 trackVolGroup[64];
    /* 0x568 */ CPAT pattern[64];
    /* 0xF68 */ MTRACK_DATA *tempo_list;
    /* 0xF6C */ MTRACK_DATA *next_tempo; /* the next entry (RewindMTrack) */
    /* 0xF70 */ s32 tempo_frac;
    /* 0xF74 */ u32 tempo_whole;
    /* 0xF78 */ NOTE *noteUsed; /* the slot's two node lists */
    /* 0xF7C */ NOTE *noteKeyOff;
    /* 0xF80 */ s32 prgState[0x10];
    /* 0xFC0 */ u8 running;
    /* 0xFC1 */ u8 free; /* nonzero: slot free */
    /* 0xFC2 */ u16 speed;
    /* 0xFC4 */ u8 defVGroup;
    /* 0xFC5 */ u8 loopDisable;
    /* 0xFC6 */ u16 loopCnt;
    /* 0xFC8 */ u8 request[0xFE0 - 0xFC8];
    /* 0xFE0 */ u8 request_vol; /* seqVolume stores its first argument */
    /* 0xFE1 */ u8 padFE1[0xFE4 - 0xFE1];
    /* 0xFE4 */ s32 request_play_mask_lo;
    /* 0xFE8 */ s32 request_play_mask_hi;
    /* 0xFEC */ u16 request_speed;
    /* 0xFEE */ u8 request_flags; /* flags */
    /* 0xFEF */ u8 padFEF;
    /* 0xFF0 */ s32 syncSeqIdPtr;
    /* 0xFF4 */ u8 syncActive;
    /* 0xFF5 */ u8 padFF5[0xFF8 - 0xFF5];
} SEQ_INSTANCE; /* size = 0xFF8 */

/* A node on the lists headed by s3dEmitterRoot and s3dListenerRoot: next, and the address of whatever
   points at this node (the previous node's next, or NULL when the head does). */
typedef struct SND_EMITTER {
    /* 0x00 */ struct SND_EMITTER *next;
    /* 0x04 */ struct SND_EMITTER **prev;
    /* 0x08 */ s32 flags;
    /* 0x0C */ Vec3f pos; /* its position (sndUpdateEmitter) */
    /* 0x18 */ Vec3f dir; /* its velocity */
    /* 0x24 */ f32 maxDis; /* set by sndAddEmitterEx */
    /* 0x28 */ f32 maxVol; /* the volume, 0..1 (arg / 127) */
    /* 0x2C */ f32 minVol; /* the lowest volume set */
    /* 0x30 */ f32 volPush;
    /* 0x34 */ s32 vid; /* the handle, or -1 */
    /* 0x38 */ s32 group; /* the group AddStartingEmitter files it under (startGroup[].id) */
    /* 0x3C */ u16 fxid; /* passed to synthFXStart (s3dHandle) */
    /* 0x3E */ u16 VolLevelCnt; /* cleared when queued (sndAddEmitterEx) */
    /* 0x40 */ f32 fade; /* stepped by 0.3 up to 1.0 while flags has EMITTER_FADE_IN */
} SND_EMITTER;

/* One of the 32 nodes in startListNum, kept on its group's list in descending vol (AddStartingEmitter). */
typedef struct START_LIST {
    /* 0x00 */ struct START_LIST *next;
    /* 0x04 */ f32 vol;
    /* 0x08 */ f32 xPan;
    /* 0x0C */ f32 yPan;
    /* 0x10 */ f32 zPan;
    /* 0x14 */ f32 pitch;
    /* 0x18 */ SND_EMITTER *em;
} START_LIST; /* size = 0x1C */

/* The sound listener sndUpdateListener sets (from snd_set_listener): its position, the point it looks at (dir),
   the direction there, its right and up vectors, the matrix from them, and a volume. */
typedef struct SND_LISTENER {
    /* 0x00 */ struct SND_LISTENER *next; /* on s3dListenerRoot's list (sndAddListener) */
    /* 0x04 */ struct SND_LISTENER **prev;
    /* 0x08 */ s32 flags;
    /* 0x0C */ Vec3f pos; /* the position */
    /* 0x18 */ Vec3f dir;
    /* 0x24 */ Vec3f heading; /* the direction it faces, a unit vector */
    /* 0x30 */ Vec3f right; /* right: up x heading (salCrossProduct) */
    /* 0x3C */ Vec3f up; /* up: the given vector negated */
    /* 0x48 */ MtxF34 mat; /* salInvertMatrix's from the basis and the position */
    /* 0x78 */ f32 surroundDisFront;
    /* 0x7C */ f32 surroundDisBack;
    /* 0x80 */ f32 soundSpeed;
    /* 0x84 */ f32 vol; /* the volume, 0..1 (arg / 127) */
} SND_LISTENER;

/* A node (0xC bytes) of runList (runListNum in use): an emitter on its group's second list, in
   ascending vol (AddRunningEmitter). */
typedef struct RUN_LIST {
    /* 0x0 */ struct RUN_LIST *next;
    /* 0x4 */ f32 vol;
    /* 0x8 */ SND_EMITTER *em;
} RUN_LIST; /* size = 0xC */

/* One of the 32 groups in startGroup (startGroupNum in use): an emitter's group and its two lists. */
typedef struct START_GROUP {
    /* 0x0 */ s32 id;
    /* 0x4 */ START_LIST *list;
    /* 0x8 */ RUN_LIST *running;
} START_GROUP; /* size = 0xC */

/* An 8-byte macro command (macHandleActive): its opcode is the low 7 bits of para[0]. */
typedef union MSTEP {
    u32 para[2];
    u16 h[4];
    u8 b[8];
} MSTEP;

/* synthVoice: 0x1A0-byte records (voiceBlock). */
typedef struct SYNTH_VOICE {
    /* 0x000 */ MSTEP *addr; /* the macro */
    /* 0x004 */ MSTEP *curAddr; /* the next command */
    /* 0x008 */ MSTEP *ret_macro; /* the macro and command to return to (mcmdGosub) */
    /* 0x00C */ MSTEP *ret_cmd;
    /* 0x010 */ s32 child; /* the next record's handle, or -1 */
    /* 0x014 */ s32 parent; /* the previous record's handle, or -1 */
    /* 0x018 */ struct VID_LIST *vidList;
    /* 0x01C */ MSTEP *trapEventAddr; /* the macro to go to at key off (mcmdTrapEvent) */
    /* 0x020 */ MSTEP *trapEventCurAddr;
    /* 0x024 */ s32 cFlags; /* flags */
    /* 0x028 */ s32 age;
    /* 0x02C */ u16 ageSpeed;
    /* 0x02E */ u8 prio;
    /* 0x02F */ u8 track; /* index into synthTrackVolume, or 0xFF */
    /* 0x030 */ s32 volume;
    /* 0x034 */ u32 orgVolume;
    /* 0x038 */ s32 panning;
    /* 0x03C */ s32 panDelta;
    /* 0x040 */ s32 sweepOff[2];
    /* 0x048 */ u8 sweepNum[2];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 fxFlag;
    /* 0x04D */ u8 pad4D;
    /* 0x04E */ u16 orgNote;
    /* 0x050 */ u16 curNote;
    /* 0x052 */ u8 start_volume;
    /* 0x053 */ u8 start_pan;
    /* 0x054 */ u8 start_chan;
    /* 0x055 */ u8 start_seq_slot;
    /* 0x056 */ u8 start_seq_group;
    /* 0x057 */ u8 pad57;
    /* 0x058 */ s32 sAddr; /* the sample's address and info (mcmdStartSample) */
    /* 0x05C */ s32 sInfo;
    /* 0x060 */ s32 id; /* handle; its low byte is the record's index */
    /* 0x064 */ s16 macroId; /* the macro's id (macStart) */
    /* 0x066 */ u8 pad66[0x68 - 0x66];
    /* 0x068 */ u16 loop; /* a loop count, 0xFFFF forever (mcmdLoop) */
    /* 0x06A */ u8 pbLowerKeyRange;
    /* 0x06B */ u8 pbUpperKeyRange;
    /* 0x06C */ u32 vibCurTime; /* LFO phase */
    /* 0x070 */ u32 vibPeriod; /* LFO period */
    /* 0x074 */ s32 vibCurOffset; /* LFO output */
    /* 0x078 */ u8 vibKeyRange;
    /* 0x079 */ u8 vibCentRange;
    /* 0x07A */ u8 pad7A[0x7C - 0x7A];
    /* 0x07C */ s32 sweepAdd[2];
    /* 0x084 */ s32 envDelta;
    /* 0x088 */ s32 envTarget;
    /* 0x08C */ s32 portTime;
    /* 0x090 */ s32 portDuration;
    /* 0x094 */ u32 portCurPitch;
    /* 0x098 */ u8 portType;
    /* 0x099 */ u8 revVolScale;
    /* 0x09A */ u8 revVolOffset;
    /* 0x09B */ u8 pad9B;
    /* 0x09C */ u32 wait; /* wait until time reaches this */
    /* 0x0A0 */ u32 waitTime;
    /* 0x0A4 */ u32 time; /* time */
    /* 0x0A8 */ u32 panTime;
    /* 0x0AC */ s32 panTarget;
    /* 0x0B0 */ u8 sweepCnt[2];
    /* 0x0B2 */ u8 padB2[0xB4 - 0xB2];
    /* 0x0B4 */ s32 volume_time;
    /* 0x0B8 */ u16 pbLast;
    /* 0x0BA */ u16 allocId; /* macStart's second argument (mcmdPlayMacro) */
    /* 0x0BC */ u8 padBC;
    /* 0x0BD */ u8 block;
    /* 0x0BE */ u8 vGroup; /* index into synthMasterFader */
    /* 0x0BF */ u8 start_vol_group;
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 lastNote;
    /* 0x0C2 */ u16 curOutputVolume;
    /* 0x0C4 */ CTRL_DEST inputs[9]; /* inpGetVolume and its siblings */
    /* 0x166 */ u8 pad166[0x168 - 0x166];
    /* 0x168 */ struct SYNTH_LFO {
        /* 0x0 */ u32 time;
        /* 0x4 */ u32 period;
        /* 0x8 */ u16 value; /* read as u16 (lhu: inpGetExCtrl) */
        /* 0xA */ u8 padA[0xC - 0xA];
    } lfo[2];
    /* 0x180 */ s16 local_vars[16]; /* registers 0-15 (16-31 are synthGlobalVariable): mcmdIfVarCompare */
} SYNTH_VOICE; /* size = 0x1A0 */

/* vidList: 32 nodes chained into a list by vidInit; vidFree is its head. */
typedef struct VID_LIST {
    /* 0x0 */ struct VID_LIST *next;
    /* 0x4 */ struct VID_LIST *prev;
    /* 0x8 */ u32 vid; /* key: the vidRoot list is sorted by it */
    /* 0xC */ s32 root;
} VID_LIST; /* size = 0x10 */

/* dataMacMainTab: per key >> 6, how many dataMacSubTabmem records and the first one's index
   (dataGetMacro). */
typedef struct MAC_MAINTAB {
    /* 0x0 */ u16 num;
    /* 0x2 */ u16 subTabIndex;
} MAC_MAINTAB;

/* dataMacSubTabmem: 8-byte records searched by id (dataGetMacro). */
typedef struct MAC_SUBTAB {
    /* 0x0 */ s32 data;
    /* 0x4 */ s16 id;
    /* 0x6 */ u16 refCount; /* references (dataInsertMacro, dataRemoveMacro) */
} MAC_SUBTAB; /* size = 0x8 */

/* Eight words, copied whole into salHooks by sndSetHooks. */
typedef struct SND_HOOKS {
    /* 0x00 */ void (*start_task)(OSTask *task); /* starts a task (snd_hw_start_rsp_task) */
    /* 0x04 */ void (*wait_task)(void);
    /* the library's calls expect a value; the game's returns none */
    /* 0x08 */ s32 (*set_callback)(void (*func)(void));
    /* 0x0C */ void (*clear_callback)(void (*func)(void));
    /* 0x10 */ s32 (*start_dma)(DmaPiece *pieces, s32 num_pieces, s32 done_queue);
    /* 0x14 */ s32 (*rom_to_pi)(s32 rom_addr); /* opens (snd_gsm_open_table) */
    /* 0x18 */ void *(*malloc)(s32 size, u16 tag); /* allocates (snd_hw_init_sample_cache) */
    /* 0x1C */ void (*free)(void *ptr); /* frees what alloc gave (snd_gsm_quit) */
} SND_HOOKS; /* size = 0x20 */

/* What dataGetSample fills for an id and hwInitSamplePlayback starts (mcmdStartSample). */
typedef struct SAMPLE_INFO {
    /* 0x00 */ s32 info;
    /* 0x04 */ s32 addr;
    /* 0x08 */ u32 offset; /* the start offset, below length */
    /* 0x0C */ u32 length;
    /* 0x10 */ s32 loop;
    /* 0x14 */ s32 loopLength;
    /* 0x18 */ u8 compType;
} SAMPLE_INFO;

/* dataCurveTab and dataKeymapTab: sorted 8-byte records, counted by dataCurveNum and dataKeymapNum. */
typedef struct DATA_TAB {
    /* 0x0 */ s32 data;
    /* 0x4 */ u16 id; /* key */
    /* 0x6 */ u16 refCount; /* references */
} DATA_TAB; /* size = 0x8 */

/* The key sndBSearch searches with (dataGetCurve and its siblings). */
typedef struct SndDataKey {
    /* 0x0 */ u8 pad0[0x4];
    /* 0x4 */ s16 id;
} SndDataKey;

/* The 12-byte records dataGetLayer searches by id. */
typedef struct LAYER_TAB {
    /* 0x0 */ s32 data;
    /* 0x4 */ u16 id; /* key */
    /* 0x6 */ u16 num;
    /* 0x8 */ u16 refCount; /* references */
    /* 0xA */ u8 reserved[0xC - 0xA];
} LAYER_TAB; /* size = 0xC */

/* A layer table's entries (StartLayer): a key range, note, volume, priority and pan offsets. */
typedef struct LAYER {
    /* 0x0 */ u16 id; /* an id, or 0xFFFF */
    /* 0x2 */ u8 keyLow;
    /* 0x3 */ u8 keyHigh;
    /* 0x4 */ s8 transpose;
    /* 0x5 */ u8 volume;
    /* 0x6 */ s16 prioOffset;
    /* 0x8 */ u8 panning;
    /* 0x9 */ u8 reserved[0xC - 0x9];
} LAYER; /* size = 0xC */

/* The 12-byte records of the tables in dataFXGroups (dataInsertFX sets vGroup to 31). */
typedef struct FX_TAB {
    /* 0x0 */ u16 id;
    /* 0x2 */ u16 macro;
    /* 0x4 */ u8 maxVoices;
    /* 0x5 */ u8 priority;
    /* 0x6 */ u8 volume;
    /* 0x7 */ u8 panning;
    /* 0x8 */ u8 key;
    /* 0x9 */ u8 vGroup;
    /* 0xA */ u8 padA[0xC - 0xA];
} FX_TAB; /* size = 0xC */

/* dataGetFX searches each of these tables in turn. */
typedef struct FX_GROUP {
    /* 0x0 */ u16 gid;
    /* 0x2 */ u16 fxNum; /* count */
    /* 0x4 */ void *fxTab; /* table of 12-byte records */
} FX_GROUP; /* size = 0x8 */

/* A node of a chain in a POOL_DATA (InsertCurves and its two siblings). */
typedef struct MEM_DATA {
    /* 0x0 */ s32 nextOff; /* byte offset to the next node; -1 ends the chain */
    /* 0x4 */ u16 id;
    /* 0x6 */ u8 reserved[0x8 - 0x6];
    /* 0x8 */ u8 body[0xA - 0x8]; /* the data of the first three chains starts here */
    /* 0xA */ u16 layer_count;
    /* 0xC */ u8 layers[1]; /* the data of the fourth chain */
} MEM_DATA;

typedef struct POOL_DATA {
    /* 0x0 */ s32 macroOff; /* byte offsets of four chains of nodes */
    /* 0x4 */ s32 curveOff;
    /* 0x8 */ s32 keymapOff;
    /* 0xC */ s32 layerOff;
} POOL_DATA;

/* dataSmpSDirs: dataSmpSDirNum entries of 12 bytes, one per loaded table (dataAddSampleReference). */
typedef struct SDIR_TAB {
    /* 0x0 */ void *data; /* the table */
    /* 0x4 */ s32 base; /* its base */
    /* 0x8 */ u16 numSmp; /* its record count */
    /* 0xA */ u8 res[0xC - 0xA];
} SDIR_TAB; /* size = 0xC */

/* The 0x1C-byte records of such a table; an id of 0xFFFF ends it. */
typedef struct SAMPLE_HEADER {
    /* 0x0 */ s32 info;
    /* 0x4 */ Word length;
    /* 0x8 */ s32 loopOffset;
    /* 0xC */ s32 loopLength;
} SAMPLE_HEADER;

/* One sample of a sample directory. */
typedef struct SDIR_DATA {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 ref_cnt; /* use count */
    /* 0x04 */ s32 offset;
    /* 0x08 */ s32 addr;
    /* 0x0C */ SAMPLE_HEADER header;
} SDIR_DATA; /* size = 0x1C */

/* The 8-byte entries of the table dataGetKeymap returns, indexed by a note (0x7F mask) */
typedef struct KEYMAP {
    /* 0x0 */ u16 id; /* 0xFFFF: none; SND_ID_KIND_MASK says what it names */
    /* 0x2 */ s8 transpose;  /* added to the note */
    /* 0x3 */ u8 panning;  /* PANNING_FIXED, or added to the caller's panning, less 0x40 */
    /* 0x4 */ s16 prioOffset; /* added to the id's priority byte (bits 8-15) */
    /* 0x6 */ u8 reserved[0x8 - 0x6];
} KEYMAP; /* size = 0x8 */

/* seq.c */
void RewindMTrack(u32 start_time);
void sndSeqVolume(u8 volume, u16 time, s32 seqId, u8 mode);
void sndSeqStop(s32 seqId);
s32 seqStartPlay(void *norm, void *drum, MIDISETUP *midiSetup, ARR *song, SND_PLAYPARA *para);
void seqHandle(void);
u8 sndSeqGetValid(s32 seqId);
void sndSeqPause(s32 seqId);
void sndSeqContinue(s32 seqId);
void seqInit(void);
s32 seqStop(s32 seqId);
void sndSeqSpeed(s32 seqId, s32 speed);
void seqVolume(u8 volume, u16 time, s32 seqId, u8 mode);
s32 snd_seq_run_sections(void);
s32 seqPause(s32 seqId);
void seqMute(s32 seqId, s32 mask1, s32 mask2);
void seqKillAllInstances(void);
void seqCrossFade(SND_CROSSFADE *ci, s32 new_seqId, s32 irq_call);
void seqContinue(s32 seqId);

/* hardware.c */
void hwIRQEnterCritical(void);
void hwIRQLeaveCritical(void);
void hwInitSamplePlayback(s32 voice, SAMPLE_INFO *sample, s32 reset_adsr);
s32 hwGetPos(s32 voice);
void hwFlushStream(u16 *samples, s32 num_samples);
void hwSaveSample(); /* K&R (void): its one caller passes four values it never reads */
void hwRemoveSample(); /* K&R (void): its one caller passes two values it never reads */
void snd_hw_write_guard_samples(u16 *ring, s32 ring_len);
void snd_hw_set_aux_fx(SndAuxFxCfg *cfg);
s32 snd_hw_init_no_thread(s32 *freq, u16 voices, u16 aux_buffer_ms, s32 flags);
s32 hwInit(s32 *freq, u16 voices, u16 aux_buffer_ms, s32 flags);
void hwDisableIrq(void);
s32 hwEnableIrq(void);
void hwInitSampleMem(void);
s32 hwTransAddr(s32 samples);
s32 hwIsActive(s32 voice);
void hwBreak(s32 voice);
void hwRelease(s32 voice);
s32 hwGlobalActivity(void);
void hwSetVolume(s32 voice, s32 vol, s32 pan, s32 surround_pan, s32 reverb);
void hwKeyOff(s32 voice);
void hwStart(s32 voice);
void hwSetPitch(s32 voice, s32 pitch);
void hwFrameDone(void);
void snd_hw_build_aux_fx(SndAuxFxCfg *cfg);
void snd_hw_halt_output(void);
void snd_hw_remove_aux_fx(void);
void hwExit(void);
void snd_hw_exit_no_thread(void);
void snd_hw_set_quick_release(s32 voice, u8 release_now);
void hwSetADSR(s32 voice, u16 *adsr);
extern u16 gSndDmaCmdCount;
extern s32 gSndDmaCmdEnd;
extern void (*gSndDmaFrameHook)(void); /* called each frame by snd_handle_irq when set */
extern void (*gSndFrameHook)(void); /* called each frame while set (snd_gsm_update) */
extern s32 gSndDmaCmdCacheEnd;
extern u8 gSndHalfFrameRate;
extern DmaPiece *gSndDmaCmds;
extern SND_HOOKS salHooks;

/* snd_rate.c */
u32 *snd_get_release_string(void);
u32 hwFrq2Pitch(u32 frq);

/* hw_volconv.c */
f64 snd_trunc_f64(f64 x);
void salCalcVolume(s16 *vr, s16 *vl, s32 volIn, s32 panIn, s32 posIn, s16 *vs, s32 vol2In, s16 *outVol2);
u32 sndGetPitch(u8 key, s32 sInfo);
u16 sndPitchUpOne(u16 note);

/* synth.c */
void synthHandle(void);
void synthSetBpm(s32 bpm, u8 set);
extern u8 gSndJitterFlag;
extern u8 sndActive;
void synthInit(s32 mixFrq);
s32 synthSendKeyOff(s32 voiceid);
u16 synthGetVolume(s32 vid);
s32 snd_synth_send_pan(s32 id, u8 value);
s32 snd_synth_send_surround_pan(s32 id, u8 value);
s32 snd_synth_send_doppler(s32 h, s32 value);
s32 snd_synth_send_pitch_bend(s32 h, s32 value);
s32 synthFXVolume(s32 vid, u8 vol);
void synthSetMusicVolumeType(u8 vGroup, u8 type);
s32 do_voice_portamento(u8 note, u8 midi, u8 midiSet);
s32 synthIsFadeOutActive(u8 vGroup);
void snd_clear_jitter_flag(void);
s32 synthGetTicksPerSecond(SYNTH_VOICE *svoice);
void synthInitPortamento(SYNTH_VOICE *svoice);
s32 synthFXStart(s32 fid, u8 vol, u8 pan);
void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, s32 seqId);
void synthPauseVolume(u8 volume, u16 time, u8 vGroup);
s32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup,
                    s16 prioOffset);
s32 StartLayer(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid,
               u8 vGroup);
extern u8 gSndMaxFxVoices;
extern SYNTH_VOICE synthVoice[32];
extern s32 gSndTickTime; /* ticks this frame */
extern u8 gSndDriverInfo[520];
extern u8 gSndVoiceCount;
extern u8 gSndMaxMusicVoices;
extern u8 synthTrackVolume[64];
extern s32 gSndTickSamples;
extern s32 gSndSynthRate;
extern volatile u8 synthIdleWaitActive;
extern u8 synthIsMono;
extern s16 synthGlobalVariable[16];

/* s_data.c */
s32 sndStreamAllocLength(s32 num);
void sndStreamFree(s32 stid);
void sndStreamMixParameter(s32 stid, u8 vol, u8 pan, u8 span, u8 fxvol);
s32 sndSeqPlay(s32 sgid, s32 sid, ARR *arrfile, SND_PLAYPARA *para);
s32 seqPlaySong(s32 sgid, s32 sid, ARR *arrfile, SND_PLAYPARA *para, u8 irq_call);
s32 sndPushGroup(); /* K&R: it takes pointers to records this header does not declare */
s32 sndPopGroup(void);
void streamHandle(void);
void streamCorrectLoops(void);
void dataInitStack(void);
void streamInit(void);
s32 sndStreamAlloc(); /* K&R */

/* snd3d.c */
s32 sndUpdateListener(SND_LISTENER *li, Vec3f *pos, Vec3f *dir, Vec3f *heading, Vec3f *up, u8 vol);
void s3dHandle(void);
s32 sndAddListener(SND_LISTENER *li, Vec3f *pos, Vec3f *dir, Vec3f *heading, Vec3f *up, f32 front_sur, f32 back_sur, f32 soundSpeed, s32 flags, u8 vol);
void CalcEmitter(SND_EMITTER *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan, f32 *zPan);
void SetFXParameters(SND_EMITTER *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 doppler);
void AddRunningEmitter(SND_EMITTER *em, f32 vol);
u8 AddStartingEmitter(SND_EMITTER *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch);
s32 sndAddEmitter(SND_EMITTER *em_buffer, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, s32 flags, u16 fxid, u8 maxVol, u8 minVol);
s32 sndAddEmitterEx(SND_EMITTER *em_buffer, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, s32 flags, u16 fxid, u16 groupid, u8 maxVol, u8 minVol);
void StartContinousEmitters(void);
void s3dInit(void);
void s3dKillAllEmitter(void);
void s3dExit(void);

/* snd_math.c */
u32 sndConvert2Ms(u32 time);
void salInvertMatrix(MtxF34 *out, MtxF34 *in);
f32 salNormalizeVector(Vec3f *vec);
void salApplyMatrix(MtxF34 *mat, Vec3f *in, Vec3f *out);
void salCrossProduct(Vec3f *out, Vec3f *a, Vec3f *b);
void *sndBSearch(void *key, void *base, s32 num, s32 len, s32 (*cmp)(void *, void *));
s16 sndSin(s32 angle);
s32 sndRand(void);
void sndConvertMs(u32 *time);
void sndConvertTicks(u32 *out, SYNTH_VOICE *svoice);

/* snd_midictrl.c */
s32 sndInit(s32 freq, u8 voices, u8 music, u8 sfx, u16 aux_buffer_ms, s32 flags);
void inpSetExCtrl(SYNTH_VOICE *svoice, u8 ctrl, s16 v);
u16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl); /* a sequence variable's value*/
void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, s32 value);
s32 _GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp);
u8 inpGetMidiPortState(u8 midi, u8 midiSet);
void inpResetMidiCtrl(s32 ch, s32 set);
u16 inpGetVolume(SYNTH_VOICE *svoice);
u16 inpGetPanning(SYNTH_VOICE *svoice);
u16 inpGetSurPanning(SYNTH_VOICE *svoice);
u16 inpGetPitchBend(SYNTH_VOICE *svoice);
u16 inpGetDoppler(SYNTH_VOICE *svoice);
u16 inpGetModulation(SYNTH_VOICE *svoice);
u16 inpGetPedal(SYNTH_VOICE *svoice);
u16 inpGetPortamento(SYNTH_VOICE *svoice);
u16 inpGetReverb(SYNTH_VOICE *svoice);
void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
u8 inpGetMidiLastNote(u8 midi, u8 midiSet);
void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);
void inpInit(SYNTH_VOICE *svoice);
u8 inpTranslateExCtrl(u8 ctrl);

/* synthdata.c */
s32 dataRemoveCurve(s32 sid);
s32 dataRemoveKeymap(s32 sid);
s32 dataRemoveLayer(s32 sid);
s32 dataRemoveMacro(s32 mid);
u8 dataRemoveSampleReference(s32 sid);
s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp); /* nonzero: no such id */
s32 dataGetCurve(); /* K&R (s16 key): the entry found (a byte table's address), or 0 */
s32 dataGetLayer(u16 cid, u16 *n);
FX_TAB *dataGetFX(u16 fid);
void dataInit(void);
s32 dataInsertFX(u16 gid, FX_TAB *fx, u16 fxNum);
s32 dataAddSampleReference(u16 sid, SDIR_DATA *sdir);
u8 dataInsertSDir(SDIR_DATA *sdir, s32 smp_data);
s32 curvecmp(void *key, void *entry);
s32 layercmp(void *key, void *entry);
s32 fxcmp(void *key, void *entry);
s32 maccmp(void *key, void *entry);
s32 smpcmp(u16 *key, u16 *entry);
s32 dataGetMacro(); /* K&R: macStart passes the macro's id unextended */
/* Add a reference to the record keyed cid (dataCurveTab, dataKeymapTab, dataLayerTab; mid, the macros' tables),
   inserting it in key order when new; TRUE when inserted. */
s32 dataInsertCurve(u16 cid, void *curvedata);
s32 dataInsertMacro(u16 mid, void *macroaddr);
s32 dataInsertKeymap(u16 cid, void *keymapdata);
s32 dataInsertLayer(u16 cid, void *layerdata, u16 size);
s32 dataRemoveFX(u16 gid);
s32 dataGetKeymap();

/* synthvoice.c */
s32 voiceKillSound(s32 voiceid);
s32 vidGetInternalId(s32 vid);
void voiceUnblock(s32 voice);
void vidRemoveVoiceReferences(SYNTH_VOICE *svoice);
s32 vidMakeNew(SYNTH_VOICE *svoice);
void synthInitAllocationAids(void);
void vidInit(void);
void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio);
s32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag);
void voiceFree(SYNTH_VOICE *svoice);
s32 voiceBlock(u8 prio);
void synthKillAllVoices(u8 musiconly);

/* synthmacros.c */
void sndVolume(s32 volume, s32 time, s32 volgroup);
void sndMasterVolume(s32 volume, s32 time, s32 music, s32 fx);
void snd_set_mono_mode(s8 mono);
s32 sndFXStart(s32 fid, s32 vol, s32 pan);
void snd_set_aux_fx(SndAuxFxCfg *cfg);
void sndSilence(void);
void snd_halt_output(void);
s32 sndFXCheck(s32 vid);
s32 sndFXKeyOff(s32 vid);
s32 sndFXVolume(s32 vid, u8 vol);
s32 sndFXReverb(s32 vid, u8 reverb);
void sndSetHooks(SND_HOOKS *hooks);
s32 mcmdWait(SYNTH_VOICE *rec, MSTEP *cmd);
s32 mcmdAddKey(SYNTH_VOICE *rec, MSTEP *cmd);
s32 mcmdPlayMacro(SYNTH_VOICE *rec, MSTEP *cmd);
s32 macStart(u32 id, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid,
             u8 vGroup);
void voiceInitLastStarted(void);
void voiceResetLastStarted(SYNTH_VOICE *svoice);
void voiceSetLastStarted(SYNTH_VOICE *svoice);
void macHandleActive(SYNTH_VOICE *rec);

#endif
