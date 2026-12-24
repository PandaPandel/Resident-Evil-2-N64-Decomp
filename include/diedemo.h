#ifndef DIEDEMO_H
#define DIEDEMO_H

#include "common.h"
#include "game.h"
#include "draw.h"

/* The death screen's work: a mesh that falls and is drawn twice, and the blood over it. */
typedef struct DIESPR {
    /* 0x00000 */ u16 Rno; /* the state: pDie_spr_tbl's index */
    /* 0x00002 */ s16 Ctr;
    /* 0x00004 */ u8 Addpos; /* how far the mesh sinks each frame */
    /* 0x00005 */ u8 Addctr; /* frames until Addpos drops */
    /* 0x00006 */ s16 Ctr2; /* the blood's own count */
    /* 0x00008 */ POLY_GT4 Pgt4[2][256];
    /* 0x06808 */ SVECTOR Pos[17][17];
    /* 0x07110 */ s16 Dist[17][17]; /* each point's distance from the middle */
    /* 0x07354 */ POLY_GT4 Blood[3][2][128];
    /* 0x10F54 */ s16 Move_start; /* the count the fall starts at */
    /* 0x10F56 */ s16 Free; /* set to 1 each frame of the ending state (Die_move_main) */
} DIESPR; /* size = 0x10F58 */

extern DIESPR *pDiespr;

void Die_spr_init(void);
void Die_spr_move_init(void);
void Die_blood_move_init(void);

/* One camera script of the death scene (an entry of Cutinfo); it lasts Wait_ctr frames. */
typedef struct CUTINFO {
    /* 0x00 */ s32 Radius;
    /* 0x04 */ s32 P_radius;
    /* 0x08 */ u16 Addpos;
    /* 0x0A */ u16 Prad;
    /* 0x0C */ u16 P_theta;
    /* 0x0E */ u16 Mrad;
    /* 0x10 */ u16 M_theta;
    /* 0x12 */ s16 P_viewp;
    /* 0x14 */ u16 Wait_ctr;
    /* 0x16 */ s16 R_obj; /* whose part it orbits (Spiral_move): 0 the player's, or the partner's if the partner
                             died; 1 G.Player.pEnemy_ptr's */
    /* 0x18 */ s16 R_ptr; /* the model part it orbits */
    /* 0x1A */ s16 Free;
} CUTINFO; /* size = 0x1C */
void Die_demo_move(void);

typedef struct DIEDEMO {
    /* 0x00 */ s16 Addpos;
    /* 0x02 */ u16 Rno;
    /* 0x04 */ s16 Ctr;
    /* 0x06 */ s16 Free; /* 0x400 at the start (Die_move_fade_out) */
    /* 0x08 */ RCUT Rcut;
    /* 0x28 */ s32 Radius;
    /* 0x2C */ s16 Theta; /* the camera's angle (Spiral_move) */
    /* 0x2E */ s16 Prad;
    /* 0x30 */ s32 P_radius;
    /* 0x34 */ u8 Free2;
    /* 0x35 */ u8 S_trans_flg;
    /* 0x36 */ s16 Daddpos;
    /* 0x38 */ s16 wait_timer;
    /* 0x3A */ u8 pad3A[0x3C - 0x3A];
    /* 0x3C */ CUTINFO *pCutinfo;
} DIEDEMO;

extern DIEDEMO Diedemo;
extern VCUT Dievcut;
extern CUTINFO Cutinfo[];
void Die_move_set_cut(void);
void Die_move_set_cut_usual(void);
void Die_enemy_set(void);
void Die_vcut_set(void);

extern TexImageHeader gDeathTex;
void Die_snd_trans(u32 Size);
void Spiral_move(void);
void Die_light_set(void);
void Die_move_pause(void);
void Die_spr_load(void);

extern s32 gDeathSavedScreenMode;

void Die_move_end(void);
extern void (*pDie_move_tbl[])(void);

/* diedemo.c */
extern Gfx *gDeathGdl; /* this overlay's display list, built at gBgDepthImage */
void Die_demo(void);

/* diespr.c */
void Die_spr_move(void);

#endif
