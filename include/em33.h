#ifndef EM33_H
#define EM33_H

#include "common.h"
#include "game.h"

/* The objects, parts, poses and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em33. Sa_parts_allmv reads a part's pose at pSa_dat_head. */

/* blood_id_tbl_em33: 6-byte entries, picked by Set_blood_em33's third argument. */
typedef struct EM33_BLOOD_TBL {
    /* 0x0 */ u8 Id; /* BLOOD_ON_PART and BLOOD_ESP_NO_MASK, the effect */
    /* 0x1 */ u8 Type;
    /* 0x2 */ u16 Pal;
    /* 0x4 */ u16 Zoom;
} EM33_BLOOD_TBL; /* size = 0x6 */


/* This overlay's handler tables (.rodata). */
extern ObjMoveFunc Em33_Move_tbl[];
extern ObjMoveFunc Mv_tojo_tbl[];
extern ObjMoveFunc Mv_atck_tbl[];
extern ObjMoveFunc Mv_combo_tbl[];
extern ObjMoveFunc Mv_critical_tbl[];
extern ObjMoveFunc Mv_jump_tbl[];
extern ObjMoveFunc Em33_sce_tbl[];
extern ObjMoveFunc pldamage_tbl[];
extern void (*Mv_core_tbl[])(ENEMY_WORK *, EM33_FREE *);

extern s16 touch_tbl[];
extern u8 dieblood_type_tbl_em33[];
extern u8 blood_rnd[];
extern u8 Mof_parts[];
extern s8 jump_dest_tbl[2][11][11]; /* by low life, em33's area and the player's (Guide_check) */
extern u8 catch_parts_tbl[];
extern EM33_BLOOD_TBL blood_id_tbl_em33[];
extern s8 Em33_me_tate_d;
extern s8 Em33_me_yoko_d;

s32 jump_ck_main(ENEMY_WORK *pEm, s32 Type);
void Em33_dmg_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_magdmg(ENEMY_WORK *pEm);
void Mv_kill_ck(ENEMY_WORK *pEm);
void Pldamage_Em233(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em233(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_core(ENEMY_WORK *pEm, EM33_FREE *pFp);
void Em33_Mv_heart(ENEMY_WORK *pEm, EM33_FREE *pFp);
void Em33_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
s32 Ck_core_tate(s16 Add);
s32 Ck_core_yoko(s16 Add);
void Em33_dmg_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_blood_em33(ENEMY_WORK *pEm, u8 parts, u8 type);
s32 Combo_atck_ck(ENEMY_WORK *pEm, u32 Type);
s32 Mv_atck_ck(ENEMY_WORK *pEm);
void Mv_jump_ck(ENEMY_WORK *pEm);
s32 Arm_spark_ck(ENEMY_WORK *pEm, u8 no);
void Mv_turn_ck(ENEMY_WORK *pEm);
void Em33_Pl_to_dmg(u8 dir);
void Em33_Pl_to_dmg2(ENEMY_WORK *pEm, u8 Type, u8 Dir);
void Em33_Pl_to_die(void);
s32 Arm_touch_ck(ENEMY_WORK *pEm, u32 Type);
s32 Ck_schit(ENEMY_WORK *pEm, u32 no, s32 r);
void Set_sabun(ENEMY_WORK *pEm, u32 Parts, u32 Ofs, s16 Rate);
void em33_update_camera_shake(ENEMY_WORK *pEm);
void Em33_Mv_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Die_move_rot(ENEMY_WORK *pEm, s16 rot);

extern s16 esc_rot_tbl[]; /* indexed by Guide_check's result */
void enemy_spawn_blood_offset(ENEMY_WORK *pEm, u8 part_no, u8 blood_no, SVECTOR *pOf);

s32 Arm_atck_ck(ENEMY_WORK *pEm, u32 Type);

#endif
