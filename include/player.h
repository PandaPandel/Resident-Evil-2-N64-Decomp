#ifndef PLAYER_H
#define PLAYER_H

/* The player: moving (player.cpp), the weapons and what they hit (pl_wep.cpp), and the helpers in sub.cpp. */

#include "common.h"
#include "game.h"
#include "draw.h"
#include "model.h"

/* What one weapon does to one kind of enemy: Damage holds three 10-bit damages, picked by the attack's top bits;
   then the heights a high, a middle and a low hit reach (Japanese jyo, tyu and ge), each from ue down to ge. */
typedef struct ATTACK_WEAPON_EM {
    /* 0x00 */ u32 Damage;
    /* 0x04 */ u32 SubDamage;
    /* 0x08 */ s16 Jyo_ue;
    /* 0x0A */ s16 Jyo_ge;
    /* 0x0C */ s16 Tyu_ue;
    /* 0x0E */ s16 Tyu_ge;
    /* 0x10 */ s16 Ge_ue;
    /* 0x12 */ s16 Ge_ge;
} ATTACK_WEAPON_EM; /* size = 0x14 */

/* The area an attack reaches, seen from the attacker: where it starts, how long it is, and half its width. */
typedef struct ATTACK_WORK {
    /* 0x0 */ s16 Off_x;
    /* 0x2 */ s16 Off_z;
    /* 0x4 */ s16 R_x;
    /* 0x6 */ s16 Half_R_z; /* kept divided by 4, as Attack_r_ck0 multiplies it back */
} ATTACK_WORK;

/* A weapon's reach near, in the middle and far (Weapon_at_ck). */
typedef struct ATTACK_WORK3 {
    /* 0x00 */ u8 Status;
    /* 0x01 */ u8 Ck[3]; /* the heights each one hits (Set_MinMax): near, middle, far */
    /* 0x04 */ ATTACK_WORK At[3]; /* near, middle, far */
} ATTACK_WORK3; /* size = 0x1C */

/* The four parts of a kind that a bow's bolt goes for. */
typedef struct BowHitParts {
    /* 0x0 */ u8 Hit0_parts, Hit0_ren4;
    /* 0x2 */ u8 Hit1_parts, Hit1_ren4;
    /* 0x4 */ u8 Hit2_parts, Hit2_ren4;
    /* 0x6 */ u8 Hit3_parts, Hit3_ren4;
} BowHitParts; /* size = 0x8 */

/* A step of an attack: which ATTACK_WORK3 strikes, for how many frames (Weapon_at_ck). */
typedef struct AttackSeq {
    /* 0x0 */ u8 Tbl_no; /* 0xFF: none strikes, 0xFE: from the start again */
    /* 0x1 */ u8 Timer; /* 0xFF: the attack is over */
} AttackSeq; /* size = 0x2 */

typedef struct ATTACK_WEAPON_TBL {
    /* 0x0 */ ATTACK_WORK3 *At_work_top;
    /* 0x4 */ AttackSeq *At_seq_top;
} ATTACK_WEAPON_TBL;

/* An SVECTOR also cleared by words. */
typedef union SVecWords {
    SVECTOR v;
    s32 w[2];
} SVecWords;


/* 6-byte record of Pl_mag (Mag_set). */
typedef struct PL_MAG_TBL {
    /* 0x0 */ u8 Parts_no; /* a part index */
    /* 0x1 */ s8 V_y;
    /* 0x2 */ u8 V_xz;
    /* 0x3 */ u8 Flg;
    /* 0x4 */ u16 Dir; /* an angle added to the object's */
} PL_MAG_TBL;

/* player.cpp */
void Pl_life_up(s32 Up_life);
extern s32 No_death;
extern s8 gStickUpThreshold;
extern s8 gStickDownThreshold;
void Player_move(ENEMY_WORK *pEm);
s32 Pl_life_down(s32 Down_life, u32 Mode);
void player_update_cam_yaw(void);
void Player_set(ENEMY_WORK *pEm);
void weapon_flash_toward_camera(ENEMY_WORK *pEm, PARTS_W *part);
extern ObjMoveFunc Pl_dm[];
extern ObjMoveFunc Pl_die_t[];
extern ObjMoveFunc Pl_mv_pad[];
extern ObjMoveFunc Pl_mv[];
extern u16 gPlayerStandAnims[];
extern s8 gStickRightThreshold; /* pl_mv05_w1_t3 turns right while the stick x is above it */
extern s8 gStickLeftThreshold; /* and left while it is below this one */

/* pl_wep.cpp */
s32 Goto_pro(s16 Tdir, s16 Pdir, s16 Add_dir, s16 *pDir);
extern s32 gPlEmdAreaOverflow;
/* by the lowest set bit: a pair of heights, moved by a third of their difference */
s32 Set_MinMax(ATTACK_WEAPON_EM *pAwe, u8 Ck_flg, s32 *pMax, s32 *pMin);
void Mag_set(ENEMY_WORK *pEm);
void Pl_water(ENEMY_WORK *pEm);
ENEMY_WORK *Pos_em_at_ck(Vec3i *pP, s16 Cdir_y, ATTACK_WORK *pAtw, u32 W_no);
ENEMY_WORK *Bow_Lim_dir_ck(Vec3i *pV, s16 Cdir_y, u32 Lim, s16 Dir); /* the nearest live object in reach */
void Bow_3D(SVECTOR *pTs, SVECTOR *pRot);
s32 Bow_goto_parts_no(ENEMY_WORK *work, MATRIX *m, BowHitParts *); /* the nearest of four parts: index | n << 16 */
extern ATTACK_WEAPON_EM Em34_damage_tbl0[];
extern ATTACK_WEAPON_EM Em34_damage_tbl1[];
extern ATTACK_WEAPON_EM *pEnemy_damage_tbl[]; /* by kind - 0x10 */
void Mag_down(ENEMY_WORK *pEm);
void G_rot(ENEMY_WORK *pEm);
void Gat_rot(ENEMY_WORK *pEm);
u8 pl_bow_clr(ENEMY_WORK *pEm);
void pl_bow(ENEMY_WORK *pEm);
ENEMY_WORK *Pos_pl_at_ck(Vec3i *pP, u32 Len, s32 Down_life);
extern void (*pl_mv05_w0_tbl[])(ENEMY_WORK *, u32, u32, u32);
extern void (*pl_mv05_w1_tbl[])(ENEMY_WORK *, u32, u32, u32);
extern void (*pl_mv05_w2_tbl[])(ENEMY_WORK *, u32, u32, u32);
extern void (*pl_mv05_w3_tbl[])(ENEMY_WORK *, u32, u32, u32);
extern void (*pl_mv05_w4_tbl[])(ENEMY_WORK *, u32, u32, u32);
extern void (*pl_mv05_w5_tbl[])(ENEMY_WORK *, u32, u32, u32);
void init_Weapon_at(ENEMY_WORK *pEm, ATTACK_WEAPON_TBL *At_tbl_top);
extern ATTACK_WEAPON_TBL Pl_weapon_tbl[18][3]; /* by weapon - 1, then by Gun_jtg_bit[id] */
extern u8 Gun_jtg_bit[]; /* by Be_flg >> 29: which of a weapon's three */
s32 Weapon_at_ck(ENEMY_WORK *pEm, u32 W_no, ATTACK_WEAPON_TBL *At_tbl_top);
s32 Attack_r_ck1(Vec3i *pH, s16 Cdir_y, Vec3i *pT, ATTACK_WORK *pAt);
s32 Attack_r_ck0(MODEL_WORK *pOm, MODEL_WORK *pPm, ATTACK_WORK *pAt);
extern s16 G_rot_data_z[];   /* 0x8000 ends the run */
/* By the weapon (Type & EM_TYPE_NUMBER_MASK) - 1: its routine, and three bytes (the first two for Id & 1). */
extern void (*pl_mv05_w_tbl[])(ENEMY_WORK *pEm, u32 Kan, u32 Seq, u32 key);
extern u8 Pl_weapon_kyan[][3];
extern u8 gPlWeaponRumbles[][6];
void Plw0c_init(ENEMY_WORK *pEm);
void pl_w0a_t2_move(ENEMY_WORK *pEm);
void pl_w0b_t2_move(ENEMY_WORK *pEm);
void Weapon_cls(ENEMY_WORK *pEm);
void Pl_weapon_ch(ENEMY_WORK *pEm);
extern s16 Ghand_len[][4];
extern s8 Mw_ck[];
void Hand_ck(ENEMY_WORK *pEm, s32 Ck_pos_y, s16 Type);
void pl_mv05_sub(ENEMY_WORK *pEm);
u8 pl_bow_init(ENEMY_WORK *pEm, u32 No);
s32 Rot_3D(s32 Vx, s32 Vz);   /* an angle from two lengths */
extern u8 Pl_wep_mag_type[]; /* by (Type & EM_TYPE_NUMBER_MASK) - 1: 1 + an index into Pl_mag, or 0 */
extern PL_MAG_TBL Pl_mag[];
void pl_mv05_pad(ENEMY_WORK *pEm, u32 Key, u32 Key_trg);
void pl_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* sub.cpp */
extern u16 **gRoomCutPictures[];
void Flg_on(u32 *p, u32 x);
u32 Flg_ck(u32 *p, u32 x);
void Rot_vector(s16 dir, SVECTOR *p, SVECTOR *q);
void Memcpy(u8 *p, u8 *q, s32 r); /* copies len bytes */
void Memclr(s32 *p, s32 r); /* clears count words */
VCUT *Ccut_serach(u32 Fc);
void cut_request_bg_image(void);
void Rot_vector_super(s16 dir, MATRIX *pM, SVECTOR *p, SVECTOR *q);
void Rot_add_matrix(Vec3i *pPos, SVECTOR *pDir, MATRIX *pM, SVECTOR *Add_dir);
void Cut_change(u32 Fc);
s32 Hit_ck_point4(Vec3i *p, VCUT *cp);
void Set_view(s32 *pVp, s32 *pVr); /* the camera from an eye and a target */
PARTS_W *model_copy_for_obj(ENEMY_WORK *src, ENEMY_WORK *obj, void *dest);
s32 Cut_check(u32 Flg);
s32 byteswap16(s32 half); /* converts one pixel (image_load_rect_swap16) */
s32 byteswap32(u32 word);
void Vram_clr(u16 x, u16 y, u16 w, u16 h); /* empty */
void Mapping_tmd(ModelHeader *model);
void light_build_room_lights(GbiLights *set, Vec3i *pos);
void draw_set_obj_position_stub(Vec3i *pos); /* empty */
void Flg_off(u32 *p, u32 x);
s32 Hit_ck_box(Vec3i *p, BOX *q);
void cam_set_mirror_view(void *eye_pos, void *at_pos);
s32 calc_view_screen_mode(void);
void cam_get_eye_at(s32 *eye, s32 *at);
void Mapping_tim(u8 *tim); /* empty */
void Set_front_pos(ENEMY_WORK *pEm);
void game_main_loop_stub(void);

#endif
