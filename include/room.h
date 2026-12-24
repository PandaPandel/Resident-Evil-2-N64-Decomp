#ifndef ROOM_H
#define ROOM_H

/* Rooms: loading one, its cuts, objects (OM), doors, and its background picture. */

#include "common.h"
#include "game.h"
#include "draw.h"
#include "sce.h"

/* 0x1C-byte record of gTexAnims. */
typedef struct CC_PARTS_WORK {
    /* 0x00 */ u8 Cc_ctr;   /* 0x80 and 0x40 pick the handler */
    /* 0x01 */ u8 Cc_cnt;
    /* 0x02 */ u8 Cc_wait;
    /* 0x03 */ u8 Cc_num;
    /* 0x04 */ u8 Cc_pos[4];
    /* 0x08 */ RECT Cc_dr_rect[2];
    /* 0x18 */ ENEMY_WORK *pOm;   /* the work it belongs to */
} CC_PARTS_WORK;

typedef struct TexAnimList {
    /* 0x000 */ CC_PARTS_WORK entries[30];
    /* 0x348 */ u8 Ccol_old[2];
    /* 0x34A */ u8 count;
} TexAnimList;

/* 8-byte entries of gRoomTexScrolls, up to room = -1: Om_init finds the one for
   the room and the slot. */
typedef struct RoomTexScroll {
    /* 0x0 */ s16 room;
    /* 0x2 */ s16 slot;
    /* 0x4 */ u8 tex_scroll[4];
} RoomTexScroll;

/* what gDoorScene points at (fields by offset) */
typedef struct DoorScene {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ s32 ndiv;
    /* 0x00C */ s32 pih;
    /* 0x010 */ s32 piv;
    /* 0x014 */ u8 pad14[0x22A - 0x14];
    /* 0x22A */ u16 frames; /* the door scene's frame count (Door_move) */
    /* 0x22C */ u8 pad22C[0x244 - 0x22C];
    /* 0x244 */ u16 exit_sound; /* nonzero: Door_exit plays a sound */
    /* 0x246 */ u8 pad246[0x248 - 0x246];
    /* 0x248 */ DrawBlock block; /* the door's model (Door_init) */
} DoorScene;

/* room.cpp */
extern s32 gRoomHeapLeftMin; /* the least the rooms' heap has had free */
void Em_init_move(void);
extern u8 gLoadTraceSteps[];   /* debug: stage markers, one per nesting depth */
extern u8 gCommonEspIds[];
extern u8 gLoadTraceDepth;     /* debug: the current depth */
void Set_room(void);
void Set_stage(void);
void Replace_rdt(void);

/* room_pr2.cpp */
s32 room_unpack_pr2(u8 *data, s32 size);
extern f32 gPr2DepthScale;
s32 zbuf_pack_depth(s32 z);
void room_draw_pr2_depth(u8 write_depth);
void room_draw_pr2_images(void);

/* cut_kind.cpp */
u32 lookup_cut_kind(u32 key);
void load_cut_kind_table(void);

/* door.cpp */
/* set while the door scene runs (Door_move); another thread's inflater reads it */
extern volatile s32 gIsDoorSceneActive;
void Door_main(void);
extern s32 gDoorHeapPeak; /* before pDwork, as in the game: C++ places a variable where it is first declared */
extern ENEMY_WORK *pDwork[];
void Door_init(void);
void Door_move(void);
void Door_exit(void);
extern u8 *gDoorTexHeapStart;
extern u8 *gDoorTexHeapEnd;
s32 Door_model_set(SCE_TASK *pSce);

/* om.cpp */
extern u32 gRoom507TexAnimFrame;
extern s32 gRoomObj1DrawCount;
extern s32 gList5Count;
extern TexAnimList gTexAnims;
void Col_chg_init(u32 Col_wk_no, CC_PARTS_WORK *pCcp);
void Tex_chg_init(u32 Col_wk_no, CC_PARTS_WORK *pCcp);
void Om_init(u32 Om_no, DrawBlock *pTmd_adr);
void Col_chg(CC_PARTS_WORK *pCcp, RECT *pRect, u32 Ctr);
void Tex_chg(CC_PARTS_WORK *pCcp, RECT *pRect, u32 Ctr);
void Oma_set_ofs(ENEMY_WORK *pOm);
extern RoomTexScroll gRoomTexScrolls[];
void Om_move(void);
void Om_trans(void);

/* picture_scene.cpp */
void fade_set_color_rect_first(s32 fade_no, s16 kido, s32 color, RECT *rect);
void picture_scene_set_tiles(s8 draw_flags, s32 clear_others);
void picture_scene_task(void);

/* model_ids.c */
extern u16 ***gRoomOmodelIds[];
extern u16 gRandomItemOmodelIds[];

#endif
