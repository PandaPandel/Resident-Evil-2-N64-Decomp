#ifndef ENEMY_H
#define ENEMY_H

/* What the enemies share: placing them, turning, chasing, the blood and the damage (em_sub.cpp, em_set.cpp, root_ck.cpp). */

#include "common.h"
#include "game.h"
#include "draw.h"
#include "model.h"

/* One entry of a joint's table: which group of vertices, and how much of the first part it takes
   (0x1000 all of it). */
typedef struct JH_TBL {
    /* 0x0 */ u16 Point;
    /* 0x2 */ u16 Per;
} JH_TBL;

/* A joint between two parts: the Aida_jh0_head tables (Jh_set fills the pointers). */
typedef struct JH_HEAD {
    /* 0x00 */ u8 Parts0_no; /* the first part */
    /* 0x01 */ u8 Parts1_no; /* the second part */
    /* 0x02 */ u16 Vn_num; /* the entries */
    /* 0x04 */ SVECTOR *p0Vec;
    /* 0x08 */ SVECTOR *p0Nor;
    /* 0x0C */ SVECTOR *p0Ovec; /* positions in the first part's frame */
    /* 0x10 */ SVECTOR *normals; /* normals */
    /* 0x14 */ SVECTOR Parts0_off;
    /* 0x1C */ SVECTOR *p1Vec;
    /* 0x20 */ SVECTOR *p1Nor;
    /* 0x24 */ SVECTOR *p1Ovec; /* positions in the second part's frame */
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ SVECTOR Parts1_off;
    /* 0x34 */ JH_TBL *pJh;
} JH_HEAD;

/* A shadow quad's vertex: a Vtx whose colour is stored as one word (Kage_work_sort). */
typedef struct ShadowVtx {
    /* 0x0 */ s16 ob[3];
    /* 0x6 */ u16 flag;
    /* 0x8 */ s16 tc[2];
    /* 0xC */ u32 rgba;
} ShadowVtx; /* size = 0x10 */

/* Enemy placements by room. Nothing reads the tables. */
typedef struct ROOM_ENEMY_TBL {
    /* 0x0 */ s16 Pos_x;
    /* 0x2 */ s16 Pos_y;
    /* 0x4 */ s16 Pos_z;
    /* 0x6 */ s16 Cdir_y;
    /* 0x8 */ s16 Type;
    /* 0xA */ u8 Work_no;
    /* 0xB */ u8 Id;
    /* 0xC */ u8 nFloor;
    /* 0xD */ u8 Sound_flg;
    /* 0xE */ u8 Model_type;
} ROOM_ENEMY_TBL; /* size = 0x10 */

typedef struct SET_EM_JMP {
    /* 0x0 */ u32 Num;
    /* 0x4 */ ROOM_ENEMY_TBL *pAdr;
} SET_EM_JMP; /* size = 0x8 */

/* em_sub.cpp */
void Kage_work_sort(void);
s32 Hani_ck(Vec3i *pV, s16 *pPxzhw);
void Add_speedXZ(ENEMY_WORK *pEm, s32 muki);
void Add_speedXYZ(ENEMY_WORK *pEm, s32 muki_y, s32 muki_z);
void Add_speedXYZsuper(ENEMY_WORK *pEm, s32 muki_y, s32 muki_z);
s16 Direction_ck(s16 Hontai_x, s16 Hontai_z, s16 Target_x, s16 Target_z);
void Goto00(ENEMY_WORK *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
void Op_PartsSort05(ENEMY_WORK *pEm);
void Op_PartsSort06(ENEMY_WORK *pEm);
s16 W_rot(s16 rxz, s16 ry);
s16 W_rot_x(s16 rxz, s16 ry);
void room_load_anim_file(void);
void Rbj_set(void);
s32 Aida_Jh_init(ENEMY_WORK *pEm, u32 Mem_top);
void Aida_Jh_move(ENEMY_WORK *pEm);
s32 Goto00_ck(ENEMY_WORK *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
void Goto01(ENEMY_WORK *pEm, s16 Dir, s16 Add_dir);
s32 Goto01_ck(ENEMY_WORK *pEm, s16 Dir, s16 Add_dir);
s32 Dir_pos_ck(Vec3i *pV, Vec3i *pP, s16 Hed_dir, s16 Hani_dir);
s32 L_pos_ckXZ(Vec3i *pV, Vec3i *pP, u32 Ll);
s32 L_pos_ckXZM(MATRIX *pM, Vec3i *pP, u32 Ll, SVECTOR *pSv);
u8 Cdir_ck(ENEMY_WORK *pEm, ENEMY_WORK *pT);
u8 Cdir_ck2(ENEMY_WORK *pEm, ENEMY_WORK *pT);
s32 Gacha_ch(void);
void Set_base_pos(ENEMY_WORK *pEm, u32 Kan, u32 Seq, u32 R_flg);
void Null_pos_set(ENEMY_WORK *pEm, u32 Kan, u32 Seq, u32 R_flg);
void Spd_get(ENEMY_WORK *pEm, u32 Kan, u32 Seq, u32 R_flg);
u8 Rnd(void);
void Em_seq_sound(ENEMY_WORK *pEm);
void Foot_set_pl(ENEMY_WORK *pEm, u32 Mode, u32 Foot_no);
void Kage_work_set(KAGE_WORK **pK, u32 Off, u32 Half, u32 Color, Vec3i *pPos);
void Kage_work_color_set(KAGE_WORK *pK, u32 Color);
void Texture_Move(MODEL_WORK *pMw, u16 tex_page, u32 mvmu, s16 clut_plus); /* empty */
void part_scroll_texcoords(PARTS_W *part, s32 dx, s32 dy, s32 id);
void Rot_neck(ENEMY_WORK *pPm, s16 Cdir_y);
extern s32 gEyeTexColumn;
void Rot_neck_em(ENEMY_WORK *pPm, s16 Cdir_y);
void Rot_neck_em_n(ENEMY_WORK *pPm, s16 Cdir_y, s16 *pDir);
void Em_dead_flg_on(ENEMY_WORK *pEm);
s32 Jh_set(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh, u32 Mem_top);
void MulJh(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh);
void Aida_Jh_sort(ENEMY_WORK *pEm);
void Jh_sort(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
/* The shadows' three fixed turns, applied to gIdentityMatrix (Kage_work_sort). */
extern s32 gShadowRotX;
extern s32 gShadowRotY;
extern s32 gShadowRotZ;
void Kami_rot05(PARTS_W *pP_ptr, MATRIX *opw, s16 jyu, s16 mg, s16 ow, s16 air_u, s16 z_under, s16 jyu_x, s16 mg_x,
                s16 ow_x, s16 air_u_x, s16 x_under, s16 now_y);
void Kage_work_init(void);
s32 Kg_Jh_init(ENEMY_WORK *pEm, u32 Mem_top);
void MulKage(KAGE_WORK *pKw, s16 Grand, s16 Dir_y, u32 Flg);
s32 obj_heap_load_stub(ENEMY_WORK *pEm, s32 mem_top);
void Kg_Jh_move(ENEMY_WORK *pEm);
extern JH_HEAD Aida_jh0_head[];
extern JH_HEAD Aida_jh1_head[];
extern JH_HEAD Aida_jh2_head[];
extern JH_HEAD Aida_jh4_head[];
extern JH_HEAD Aida_jh5_head[];
extern JH_HEAD Kg_jh0_head[];
void obj_skin_draw_with_mirror(ENEMY_WORK *pEm);

/* em_sub2.c */
s32 Approach(Vec3i *pPos, Vec3i *pDest, s16 Spd);
s32 Approach_one(s32 *pX, s32 Dx, s16 Spd);
s32 Mot_play(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg);
s32 Mot_play2(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg);
void Mot_play_init(ENEMY_WORK *pEm, u32 Routine_bak);
s32 Mot_play_sp(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg);
s32 Mot_play2_sp(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg);
void Em_init_super(ENEMY_WORK *pEm);
s32 Branch(u32 N, u32 A, u32 B, u32 C);
s32 Ck_em_id(ENEMY_WORK *pEm, ENEMY_WORK **ppWk, u32 Id, u32 Max);
void Goto01_super(ENEMY_WORK *pEm, s32 Dir, s16 Add_dir);
s32 Mot_play2_spxz(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg);

/* em_set.cpp */
ENEMY_WORK *Set_enemy_work(u8 Id);
void Kill_enemy_work(ENEMY_WORK *pEm);
void Em_bin_load(u32 Id);
void Em_set(void);
void Em_move_tbl_set(void);
s32 Emd_load(u32 Id, ENEMY_WORK *pEm, u32 Mem_top);
s32 obj_alloc_part_records(DrawBlock *block, s32 addr);

/* root_ck.cpp */
u8 Root_ck(ENEMY_WORK *pEm, Vec3i *Dest, u8 Dest_area, u8 Mode);
u8 Rnd_area(void);
u16 Guide_check(s16 target_x, s16 target_z);

#endif
