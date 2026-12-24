#ifndef MAIN_H
#define MAIN_H

/* The game's frame: its main loop, tasks, fades, memory, the cartridge's DMA and the saves. */

#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gmath.h"
#include "musyx.h"

/* one of Main's four fades */
typedef struct {
    /* 0x00 */ s16 Kido; /* negative when free (Fade_status) */
    /* 0x02 */ s16 Add;
    /* 0x04 */ u8 Hrate;
    /* 0x05 */ u8 Mask_r; /* 0xFF or 0, from Fade_set's flags 4, 2, 1 */
    /* 0x06 */ u8 Mask_g;
    /* 0x07 */ u8 Mask_b;
    /* 0x08 */ u8 Pri;
    /* 0x09 */ u8 pad9[0xC - 0x9];
    /* 0x0C */ TILE T[2]; /* one per frame buffer; [0] is the fade's rect */
} FADE; /* size 0x2C */

/* Main, what the main loop and the screen share: the frame's fades and how it is drawn */
typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 repeat_mask;
    /* 0x0C */ union {
        u16 h;
        u8 b[2]; /* [0]: frames before the first repeat; [1]: between two repeats */
    } repeat_times; /* a held button's */
    /* 0x0E */ u8 vsync_wait; /* with bg_changed, set to 2 by Cardaccess_exit */
    /* 0x0F */ u8 bg_changed; /* 1: the cut changed (set_camera_cut); 2 from status_load_textures and Cardaccess_exit */
    /* 0x10 */ FADE fades[4];
    /* 0xC0 */ s32 rect_xy;
    /* 0xC4 */ s32 rect_wh; /* 0x14000F0 from Init_system */
    /* 0xC8 */ u8 Bg_mode;
    /* 0xC9 */ u8 Curtain_kido; /* the curtain's alpha */
    /* 0xCA */ u8 Key_idx; /* copied to Key_idx (Init_global) */
    /* 0xCB */ u8 Scrl_type;
    /* 0xCC */ u8 Padoff_stop_flg;
    /* 0xCD */ u8 Pollhost_flg;
    /* 0xCE */ u8 skip_pad_set; /* Init_main leaves out one Pad_set */
    /* 0xCF */ u8 demo_skipped;
    /* 0xD0 */ u16 pause_held; /* the pad's buttons, held (game_run_frame) */
    /* 0xD2 */ u16 pause_pressed; /* and newly pressed */
    /* 0xD4 */ u8 padD4[0xD6 - 0xD4];
    /* 0xD6 */ u16 clear_color; /* RGBA5551 */
} MAIN_WORK;

/* The game loop's state (Game_loop). */
typedef struct GameLoopState {
    /* 0x000 */ u8 state; /* state, 0 to 7 */
    /* 0x001 */ u8 flash_flags;
    /* 0x002 */ u8 flash_frame; /* cleared with flash_flags once 2 or more (Gun_light_reset) */
    /* 0x003 */ u8 flash_r;
    /* 0x004 */ u8 flash_g;
    /* 0x005 */ u8 flash_b;
    /* 0x006 */ u8 pad6[0x8 - 0x6];
    /* 0x008 */ LIGHT_CUT_DATA saved_light; /* the room's current light, saved back by Gun_light_reset */
    /* 0x030 */ s32 flash_x;
    /* 0x034 */ s32 flash_y;
    /* 0x038 */ s32 flash_z;
    /* 0x03C */ u8 pad3C[0x40 - 0x3C];
    /* 0x040 */ s32 objs_updated;
    /* 0x044 */ s32 saved_stop_flg;
    /* 0x048 */ u8 demo_stage; /* the demo record Title_main_select loads here, read back by Title_game_init */
    /* 0x049 */ u8 demo_room;
    /* 0x04A */ u8 demo_cut;
    /* 0x04B */ u8 demo_equip_id;
    /* 0x04C */ u8 demo_equip_no;
    /* 0x04D */ u8 demo_key_idx;
    /* 0x04E */ u8 demo_pl_id;
    /* 0x04F */ u8 pad4F;
    /* 0x050 */ ItemWords demo_items; /* the demo's Item_work */
    /* 0x07C */ u16 demo_frames;
    /* 0x07E */ s16 demo_pos_x;
    /* 0x080 */ s16 demo_pos_y;
    /* 0x082 */ s16 demo_pos_z;
    /* 0x084 */ u16 demo_cdir_y;
    /* 0x086 */ u16 demo_input[900]; /* the pad, one a frame, demo_frames of them used (pad.cpp) */
    /* 0x78E */ u8 saved_key_idx;
    /* 0x78F */ u8 load_busy; /* Set_room clears it first and at its end waits for 0 */
} GameLoopState;

typedef struct DmaJob {
    /* 0x0 */ u8 busy;
    /* 0x1 */ u8 pad1;
    /* 0x2 */ u16 num_pieces; /* the pieces */
    /* 0x4 */ u16 num_started; /* the pieces started */
    /* 0x6 */ u8 pad6[0x8 - 0x6];
    /* 0x8 */ DmaPiece *pieces;
    /* 0xC */ s32 done_queue;
} DmaJob;

/* A block header of the heap at gHeapFirstBlock; the next header follows 0x10 + size bytes on. */
typedef struct HeapBlock {
    /* 0x0 */ u16 state; /* 1 free, 2 in use, 8 end */
    /* 0x2 */ u16 tag;
    /* 0x4 */ s32 size;
    /* 0x8 */ u8 pad8[0x10 - 0x8];
} HeapBlock; /* size = 0x10 */

/* main.cpp, C++. Its uninitialised variables come first, in the order the game has them: the compiler places each
   where it is first declared. */
extern s32 gNextBgBuffer;
extern s32 gBgBufferRecomputeRequested;
extern MATRIX GsWSMATRIX; /* the camera's matrix */
extern MATRIX GsMWSMATRIX;
extern MAIN_WORK Main;
extern s32 gBgPictureFile;
extern s32 gVideoMode;
extern s32 gMovieLastFrameBuffer; /* movie_play_list's */
void Swap_Cbuff(void);
void System_trans(void);
extern s32 gBgBuffer0PictureFile;
extern s32 gBgBuffer1PictureFile;
extern s32 gTask1DlPeak;
extern s32 gTask2DlPeak;
extern s32 gOt2DlPeak;
extern s32 gRumbleStopRequested;
extern s32 gFrameVblanks;
void request_background_picture(s32 file_id);
void select_video_mode(s32 id);
void request_room_depth_redraw(void);
void request_bg_buffer_recompute(void);
void Bg_set_mode(u32 Mode, u32 Rgb);
void Fade_set(u16 A0, s16 Add, u32 Mask, u32 Pri);
void Fade_adjust(u32 No, u32 Kido, u32 Rgb, RECT *Rect); /* Rect: NULL for the whole screen */
void Fade_off(u32 No);
s32 Fade_status(u32 No);
void Init_main(void); /* the step Init_system hands to Task_execute */
extern MATRIX gIdentityMatrix;
extern MATRIX LIGHTMATRIX; /* three light directions (model_disp, Door_model_init) */
extern MATRIX COLORMATRIX; /* and their three colours */
void set_camera_cut(s32 Cut_no); /* makes camera cut Cut_no the current one */
void Init_global(void);
void update_background_picture(void);
extern s16 gIdentityRotation[3][3];
extern s32 gRequestedVideoMode;
void game_run_frame(void);
void Init_system(void);
extern s32 gRumbleInitRequested;
void request_framebuffer_swap(void);
void request_framebuffer_swap_if_slot1_done(void);
void game_loop_thread(void *arg);
void frame_build_display_list(void);
void _GLOBAL_I_main(void); /* written by the compiler: constructs G */

/* game.cpp */
extern s32 gMoviesEnabled;
extern Camera gCamera;
extern GameLoopState gGameLoop;
extern s32 gControllerPakEnabled[4]; /* only [0] is read */
void game_loop_start_nop(void);
s32 is_fade_in_deferred(void);
void Gun_light_set(void);
void Set_door(void);
void Gun_light_reset(void);
void game_loop_exit_wait_task(void);
void Game_loop(void);

/* game_thread.cpp */
extern s32 gFrameBuffer0; /* two frame buffers (addresses as words) */
extern s32 gSecondFramebuffer;
extern u32 *gBgImageBuffer0; /* a load buffer: Config_lrgb reads the config file into it */
extern u32 *gBgImageBuffer1;
extern s32 gTopMemEnd;
extern s32 gTopMemStart;
extern s32 gBgDepthImage;
extern s32 gDepthBuffer; /* its address; the background buffer follows it (gBgImageBuffer0) */
void game_thread_start(void);
extern OSThread gGameThread;
void game_thread_main(void *arg);

/* heap.cpp */
void heap_init_for_sound(void);
extern SND_HOOKS gHeapSndHooks;
void heap_init(HeapBlock *heap, s32 size);

/* topmem.cpp */
void topmem_reset(void);
s32 topmem_get_free_size(void);
void topmem_set_align_mode(s32 mode);
int topmem_alloc(s32 size); /* int, not s32: the bytes of Snd_sys_init need it */

/* dma.cpp */
void dma_start_thread(void);
extern s32 gDmaInFlightCount; /* DMAs in flight */
extern s32 gDmaInFlightMax; /* the most ever in flight */
void dma_read_rom_args_swapped(s32 rom, void *dst, s32 size);
s32 dma_job_start(DmaPiece *pieces, s32 num_pieces, s32 done_queue);
s32 dma_job_next_piece(void);
void dma_read_rom(void *dst, s32 rom, s32 size); /* dst, rom, size */

/* str.cpp */
void memset(void *dst, s8 byte, s32 len); /* fills len bytes with byte */
u8 *strncpy(u8 *dst, u8 *src, u32 n); /* copies n bytes */
char *strcpy(char *dst, const char *src);
s32 strcmp(u8 *a, u8 *b);
s32 str_len(u8 *str); /* a string's length */

/* sram.cpp */
s32 sram_read_or_format(void *dst);
s32 sram_write_verify(s32 *buf);
u32 save_checksum(u16 *data, s32 len); /* the checksum */
s32 sram_get_flags(SramHeader *header);
void sram_set_flags(SramHeader *header, s32 flags);
void clear_free_ptr_and_checksum(void);

/* asset_ids.c */
extern u16 gTextureGrids[];
extern u16 gEnemyFiles[];
extern u16 gEnemyFileIndex_Leon[];
extern u16 gEnemyFileIndex_Claire[];
extern u16 gEnemyFileIndex_PlayerE[];
extern u16 gEnemyFileIndex_PlayerCD[];
extern u16 **pRoomRbjFilesLeon; /* per room set, per room: a file id, 0xFFFF none */
extern u16 **pRoomRbjFilesClaire; /* the same when Status_flg's top bit is set */
extern u16 *gRoomRidFiles[];
extern u16 *gRoomRvdFiles[];
extern u16 *gRoomBlkFiles[];
extern u16 *gRoomFlrFiles[];
extern u16 *gRoomLitFiles[];
extern u16 *gRoomScaFiles[];
extern u16 *gRoomScdxFiles[];
extern u16 *gRoomScdFiles_Leon[];
extern u16 *gRoomScdFiles_Claire[];
extern u16 *gRoomMsgFiles[];
extern s32 gRandomItemSeeds[];
extern u8 **gRandomItemPicks[];

/* The state of the game: every other file reaches it as G. */
extern Global G;

#endif
