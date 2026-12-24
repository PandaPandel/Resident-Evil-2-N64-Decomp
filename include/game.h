#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "flags.h"
#include "em_flags.h"
#include "event_flags.h"
#include "items.h"
#include "libgpu.h"
#include "PR/gu.h"
#include "PR/mbi.h" /* Gfx and the GBI macros: the state block holds display list pointers */

/* The game's shared types: one definition of each structure that more than one source file reads (the big state block
   G, its objects and their parts). Every field sits at the offset the game's loads and stores use, with their width
   and sign; a field the game reads with two different widths is a union. */

/* A position: the functions that test or move one take it by this pointer. */
typedef struct Vec3i {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
    /* 0x8 */ s32 z;
} Vec3i; /* size = 0xC */

/* A rotation and translation matrix, 4.12 fixed point, as the PlayStation library has it:
   RotMatrix fills one from an SVECTOR, CompM multiplies two. t is the position (an object's, a part's). */
typedef struct MATRIX {
    /* 0x00 */ s16 m[3][3];
    /* 0x14 */ Vec3i t;
} MATRIX; /* size = 0x20 */

/* The N64's Mtx: integer halves in m[0..1], fraction halves in m[2..3]. */
typedef struct {
    s32 m[4][4];
} N64Mtx;

/* Hit_ck_box: a box (corner and size) tested against a point's x and z. Its sizes are
   read unsigned (lhu). */
typedef struct BOX {
    /* 0x0 */ s16 X;
    /* 0x2 */ s16 Z;
    /* 0x4 */ u16 W;
    /* 0x6 */ u16 D;
} BOX;

/* The PlayStation library's short vector, three s16s and a pad: rotations, cleared as two words. */
typedef struct SVECTOR {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 pad;
} SVECTOR; /* size = 0x8 */

/* The PlayStation's VECTOR: a position and a pad word. */
typedef struct VECTOR {
    /* 0x0 */ Vec3i v;
    /* 0xC */ s32 pad;
} VECTOR; /* size = 0x10 */

typedef struct Vec3s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} Vec3s; /* size = 0x6 */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* A 3x3 rotation, row by row, then a translation (salApplyMatrix applies one,
   mtxf_invert_rigid inverts one). */
typedef struct MtxF34 {
    /* 0x00 */ f32 m[3][3];
    /* 0x24 */ Vec3f t;
} MtxF34;

/* A word the code also reads and writes by halves or by bytes. */
typedef union Word {
    s32 w;
    s16 h[2];
    u16 uh[2];
    u8 b[4];
} Word;

/* A wall (0x10 bytes): an element of ROOM_WORK.pSca (element 0 holds the element count, an s32, at
   +4); G.pSca_hit_data lists the ones a position touches. Sca_get_dir tests a
   point's x and z against its box (X, Z) + (W, D). */
typedef struct SCA_DATA {
    /* 0x0 */ s16 X;
    /* 0x2 */ s16 Z;
    /* 0x4 */ u16 W;
    /* 0x6 */ u16 D;
    /* 0x8 */ u16 Id;
    /* 0xA */ u16 Type;
    /* 0xC */ u32 Floor;
} SCA_DATA; /* size = 0x10 */

/* Element 0 of ROOM_WORK.pSca is not a wall: its word at +4 counts the elements, itself included. */
typedef struct SCA_HEAD {
    /* 0x0 */ s16 Cx;
    /* 0x2 */ s16 Cz;
    /* 0x4 */ s32 Num;
    /* 0x8 */ s32 Ceiling; /* Sca_get_ground starts Ceiling and Ceiling_in_pos from it */
    /* 0xC */ u8 padC[0x10 - 0xC];
} SCA_HEAD; /* size = 0x10 */

/* An eye: where its texture stands, where it is to go, and how. Tate is down the texture (t), Yoko across it (s). */
typedef struct MEDAMA {
    /* 0x00 */ s8 Tate; /* position */
    /* 0x01 */ s8 Yoko;
    /* 0x02 */ s8 Tate_d; /* target */
    /* 0x03 */ s8 Yoko_d;
    /* 0x04 */ s16 Tate_mv; /* speed */
    /* 0x06 */ s16 Yoko_mv;
    /* 0x08 */ s16 Tate_a; /* step direction (-1, 0, 1) */
    /* 0x0A */ s16 Yoko_a;
    /* 0x0C */ u8 *pMe3; /* a count and the numbers of the eye's triangles; nothing reads them */
    /* 0x10 */ u8 *pMe4; /* the same of its quads */
    /* 0x14 */ u8 Parts_no; /* index in pSin_parts_ptr */
    /* 0x15 */ s8 T_max; /* Tate's limits, then Yoko's */
    /* 0x16 */ s8 T_min;
    /* 0x17 */ s8 Y_max;
    /* 0x18 */ s8 Y_min;
    /* 0x19 */ u8 pad19[0x1C - 0x19];
} MEDAMA; /* size = 0x1C */

/* The head of an object's movement data (Kan_t_ptr): where its frames and its table of links between the parts are,
   and the parts' places before any movement. */
typedef struct AnimHdr {
    /* 0x0 */ u16 frames_off; /* from this head */
    /* 0x2 */ u16 links_off;
    /* 0x4 */ union {
        u32 w; /* >> 18: the words of a frame */
        struct {
            u16 frame_size;
            u16 num_parts;
        } h;
    } layout;
    /* 0x8 */ s16 positions[1];
} AnimHdr;

/* One key of the pose a part points to (PARTS_W.pSa_dat_head): its blend weight, 0 to 0x1000 (0 skips it), and the
   frame it reads. The pointer is to a PoseHeader; indexed as keys from its start, 3 is the first. */
typedef struct PoseKey {
    /* 0x0 */ s16 weight;
    /* 0x2 */ u16 frame;
} PoseKey;

/* What PARTS_W.pSa_dat_head points at when read as a pose header. */
typedef struct PoseHeader {
    /* 0x0 */ s32 pos_offset; /* where the positions sit, from the SABUN data's start */
    /* 0x4 */ u32 key_bytes; /* the halfwords of one key's positions, twice */
    /* 0x8 */ s32 num_keys;
    /* 0xC */ PoseKey keys[1];
} PoseHeader;

/* A mesh. A DrawBlock's mesh points at a PartMesh, whose items are runs of vertices drawn with one material.
   part_scroll_texcoords moves tc_s and tc_t of the vertices of each item whose material has its id. */
typedef struct MeshVtx {
    /* 0x0 */ s16 x; /* a position (MulJh writes it) */
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ u16 flag;
    /* 0x8 */ u16 tc_s;
    /* 0xA */ u16 tc_t;
    /* 0xC */ union {
        s8 s[4]; /* Om_explosion_set jitters [0]-[2] */
        u8 u[4]; /* Om_init sets all four to 0xFF */
    } cn;
} MeshVtx; /* size = 0x10 */

typedef struct MeshMaterial {
    /* 0x0 */ u8 prim[4]; /* the primitive colour (gDPSetPrimColor) */
    /* 0x4 */ u8 env[4]; /* the environment colour */
    /* 0x8 */ s32 tex_index; /* which texture of the part's table (part_scroll_texcoords looks for it) */
} MeshMaterial;

typedef struct SubMesh {
    /* 0x0 */ MeshVtx *vertices; /* num_vertices entries */
    /* 0x4 */ void *dlist;
    /* 0x8 */ MeshMaterial *material;
    /* 0xC */ s16 first_vertex;
    /* 0xE */ s16 num_vertices;
} SubMesh; /* size = 0x10 */

typedef struct PartMesh {
    /* 0x0 */ s32 num_items;
    /* 0x4 */ SubMesh *items;
    /* 0x8 */ SubMesh *buf_items; /* num_items of them, or NULL (Om_explosion_set) */
    /* 0xC */ s16 *shared_verts; /* a word count, then the shared vertices' lists (MulJh) */
} PartMesh;

/* A model's vertices, normals and polygons (the object record of the PlayStation's TMD format). */
typedef struct TMD_MEM {
    /* 0x00 */ s32 ver_top;
    /* 0x04 */ s32 n_ver;
    /* 0x08 */ s32 nor_top;
    /* 0x0C */ s32 n_nor;
    /* 0x10 */ s32 prim_top;
    /* 0x14 */ s32 n_poly;
    /* 0x18 */ s32 scale;
} TMD_MEM; /* its words 0, 8, 0x10 and 0x18 are offsets until mapModelingData relocates them */

/* A model file's head: what DrawBlock.model points at. */
typedef struct ModelHeader {
    /* 0x00 */ s16 version; /* Mapping_tmd compares it with 0x12D and 0x140 */
    /* 0x02 */ s16 relocated; /* set once Mapping_tmd has made the offsets pointers */
    /* 0x04 */ Word num_parts; /* the part count, read whole and by its low byte */
    /* 0x08 */ PartMesh *parts; /* num_parts.w of them (obj_alloc_part_records) */
    /* 0x0C */ void *unused_ptr;
    /* 0x10 */ s32 *ptrs; /* num_ptrs words, each an offset from this header */
    /* 0x14 */ s32 num_ptrs;
} ModelHeader;

/* gbi's Light and Lights3, with the count of lights behind them. */
typedef struct GbiLight {
    /* 0x0 */ u8 col[4];
    /* 0x4 */ u8 colc[4];
    /* 0x8 */ s8 dir[8];
} GbiLight;

typedef struct GbiLights {
    /* 0x00 */ u8 col[4]; /* the ambient colour */
    /* 0x04 */ u8 colc[4];
    /* 0x08 */ GbiLight l[3];
    /* 0x38 */ s32 count;
} GbiLights;

/* What the N64 adds to every model it draws: a member of MODEL_WORK, PARTS_W, ENEMY_WORK, PLAYER_WORK, DOOR_WORK,
   DoorScene and RoomOmodel. */
typedef struct DrawBlock {
    /* 0x00 */ GbiLights lights;
    /* 0x3C */ u8 pad3C[0x40 - 0x3C];
    /* 0x40 */ s32 *tex_files; /* a table of tex_rows rows of tex_cols words (part_select_tex_row) */
    /* 0x44 */ s32 *tex_handles; /* handles of gTexTable entries */
    /* 0x48 */ s32 vtx_buf; /* 0: the model has no copy of its vertices to move */
    /* 0x4C */ ModelHeader *model; /* Mem_ck_Parts_work reads a part's as a TMD_MEM, 20 bytes a triangle */
    /* 0x50 */ u32 *pPacket;
    /* 0x54 */ TMD_MEM *pTmd2; /* 26 bytes a quad */
    /* 0x58 */ u32 *pPacket2;
    /* 0x5C */ s16 tex_cols;
    /* 0x5E */ s16 tex_rows;
    /* 0x60 */ PartMesh *mesh; /* an entry of model->parts */
    /* 0x64 */ u32 prim_color; /* Emd_load sets it to -1 */
    /* 0x68 */ N64Mtx mtx; /* the display list's modelview matrix (draw_queued_nodes) */
} DrawBlock; /* size = 0xA8 */

/* What a part's Free holds, by what the part is doing. */
/* A part thrown by a blast (Parts_bomb). */
typedef struct PARTS_BOMB_FREE_WORK {
    /* 0x0 */ s16 V0_x; /* the direction it flies in */
    /* 0x2 */ s16 V0_y; /* its speed upward (negative is up) */
    /* 0x4 */ s16 V0_z; /* its speed along the ground */
    /* 0x6 */ s16 G; /* added to V0_y every frame */
    /* 0x8 */ u16 Cnt0; /* frames in the air; bit 0x8000 is apart */
    /* 0xA */ s16 Offset_y;
    /* 0xC */ s16 Gxz; /* added to V0_z every frame */
} PARTS_BOMB_FREE_WORK;

/* A neck that turns to look (Rot_neck_em). */
typedef struct PARTS_NECK_FREE_WORK {
    /* 0x0 */ s16 N_rot_y;
    /* 0x2 */ s16 N_rot_z;
    /* 0x4 */ s16 Add_dir_y;
    /* 0x6 */ s16 Add_dir_z;
    /* 0x8 */ s16 L_rot_y;
    /* 0xA */ s16 L_rot_z;
    /* 0xC */ u8 Sce_add_dir_y;
    /* 0xD */ u8 Sce_add_dir_z;
} PARTS_NECK_FREE_WORK;

/* A part fading between two colours. */
typedef struct PARTS_COLOR_CH_FREE_WORK {
    /* 0x0 */ s32 Color1;
    /* 0x4 */ s32 Color2;
} PARTS_COLOR_CH_FREE_WORK;

/* A part that melts and runs down (Parts_ryu). */
typedef struct PARTS_RYU_FREE_WORK {
    /* 0x0 */ s16 Gt3_y;
    /* 0x2 */ s16 Gt4_y;
    /* 0x4 */ s8 Gt3_gy; /* added to Gt3_y every frame */
    /* 0x5 */ s8 Gt4_gy; /* added to Gt4_y every frame */
    /* 0x6 */ s16 R_timer; /* frames left, and RYU_DROPS */
    /* 0x8 */ u8 Down_flg;
} PARTS_RYU_FREE_WORK;

/* One part of an object (0x178 bytes): ENEMY_WORK.pSin_parts_ptr points at an array of them. */
typedef struct PARTS_W {
    /* 0x000 */ s32 Be_flg; /* flags */
    /* 0x004 */ s32 Attribute;
    /* 0x008 */ MATRIX M; /* relative to its parent */
    /* 0x028 */ Vec3s Old;
    /* 0x02E */ Vec3s Old2; /* and Old_x2, Old_y2, Old_z2 */
    /* 0x034 */ u8 pad34[0x38 - 0x34];
    /* 0x038 */ MATRIX Workm; /* in the world */
    /* 0x058 */ SVECTOR Cdir; /* RotMatrix builds M from it */
    /* The PlayStation's tint, 0x00BBGGRR. Here no draw code reads it: only em36 and em37 pass theirs on, to
       block.prim_color. */
    /* 0x060 */ union {
        u32 w;
        u8 b[4];
    } Poly_rgb;
    /* 0x064 */ MATRIX *pSuper; /* the parent's matrix (CompM's first operand, ko_joint_trans3) */
    /* 0x068 */ DrawBlock block;
    /* 0x110 */ u8 Parts_no;
    /* 0x111 */ s8 Timer1;
    /* 0x112 */ s8 Timer2;
    /* 0x113 */ u8 pad113;
    /* 0x114 */ union {
        SVECTOR v; /* the part's rotation */
        s32 xy; /* x and y written as one word (J_seq2) */
    } Rot;
    /* 0x11C */ s16 Timer0;
    /* 0x11E */ s16 Timer3;
    /* 0x120 */ PoseKey *pSa_dat_head; /* the pose */
    /* 0x124 */ SVECTOR Size;
    /* 0x12C */ struct PARTS_W *pOya_parts; /* the parent */
    /* 0x130 */ union {
        struct {
            u8 R_0; /* the step, 0xFF: not in flight */
            u8 Hit_no; /* the part it is stuck in */
            s16 Dir_y;
            struct ENEMY_WORK *pAe; /* the object hit */
        } bow; /* pl_bow's */
        PARTS_BOMB_FREE_WORK bomb;
        PARTS_NECK_FREE_WORK neck;
        PARTS_COLOR_CH_FREE_WORK color;
        PARTS_RYU_FREE_WORK ryu;
        struct {
            s16 rot_z;
            s16 rot_x;
        } hair; /* a hanging lock's swing (Kami_rot05) */
        struct {
            u8 R0; /* the step */
        } em28; /* an arm of the plant (Em28_ude) */
        s32 w[5];
        u8 b[20];
    } Free; /* per kind of part, read with several widths */
    /* 0x144 */ u8 pad144[0x178 - 0x144];
} PARTS_W; /* size = 0x178 */

/* A part's scale (0x1000 is 1.0), used under PARTS_BE_SCALE. */
#define Parts_size_set(pP, X, Y, Z) \
    { \
        (pP)->Size.x = (X); \
        (pP)->Size.y = (Y); \
        (pP)->Size.z = (Z); \
    }

/* A second animation run on some of an object's parts: Joint_move_p's record (Em10_Kahannsin_walk keeps one). */
typedef struct JOINT_P {
    /* 0x00 */ u8 Move_no;
    /* 0x01 */ u8 Move_cnt;
    /* 0x02 */ u8 Hokan_flg; /* frames left of the blend */
    /* 0x03 */ u8 P0_parts_no; /* 0: part 0's turn is written to P0_sv and P0_m */
    /* 0x04 */ u32 On_parts_flg; /* a bit per part it moves */
    /* 0x08 */ MATRIX P0_m;
    /* 0x28 */ SVECTOR P0_sv;
} JOINT_P; /* size = 0x30 */

/* An object's shadow (ENEMY_WORK.pKage_work): two sizes, a position to follow and a colour. */
typedef struct KAGE_WORK {
    /* 0x00 */ u16 Off_x;
    /* 0x02 */ u16 Off_z;
    /* 0x04 */ s16 Half_x; /* half its size */
    /* 0x06 */ s16 Half_z;
    /* 0x08 */ s16 Pos_x; /* a position: Kage_work_sort draws the shadow at y - 6 */
    /* 0x0A */ s16 Pos_y;
    /* 0x0C */ s16 Pos_z;
    /* 0x0E */ u8 Be_flg; /* cleared with the colour's last step (Em27_die00); KAGE_BE_DRAW, _HIDDEN (Kage_work_sort) */
    /* 0x0F */ u8 padF;
    /* 0x10 */ s16 Dir_y; /* a heading (Kage_work_sort turns the shadow by it) */
    /* 0x12 */ u8 pad12[0x14 - 0x12];
    /* 0x14 */ Vec3i *pPos; /* a position to follow */
    /* 0x18 */ POLY_FT4 Prim[2]; /* Prim[0]'s colour is the shadow's */
} KAGE_WORK; /* size = 0x68 */

/* A hit box: its middle in the world, its size there (W, D turned with the object), its offsets from the object and
   its own size (At_w, At_d, At_h); Atw_x, Atw_z the offsets turned with the object. */
typedef struct AT_DATA {
    /* 0x00 */ s32 X;
    /* 0x04 */ s32 Y;
    /* 0x08 */ s32 Z;
    /* 0x0C */ u16 W;
    /* 0x0E */ u16 D;
    /* 0x10 */ s16 Ofs_x;
    /* 0x12 */ s16 Ofs_z;
    /* 0x14 */ s16 Ofs_y;
    /* 0x16 */ u16 At_w;
    /* 0x18 */ u16 At_d;
    /* 0x1A */ u16 At_h;
    /* 0x1C */ s16 Atw_x;
    /* 0x1E */ s16 Atw_z;
} AT_DATA; /* size = 0x20: Oba_set_ofs walks ENEMY_WORK.nOba of them */

/* The per-kind words from 0x2B4 of an object: each kind (the main program's, each overlay's) lays them out its own
   way. */

/* the main program's (Dest_x and Dest_z are also the scripts' member variables 41 and 42,
   Member_set_branch) */
typedef struct SPL_FREE {
    /* 0x2B4 */ s16 Dest_x;
    /* 0x2B6 */ s16 Dest_z;
    /* 0x2B8 */ u16 Move_flg;
    /* 0x2BA */ u16 Dest_ll;
    /* 0x2BC */ s16 Sake_dir;
    /* 0x2BE */ u8 Em_pos_flg;
    /* 0x2BF */ u8 pl_touch_count;
    /* 0x2C0 */ s16 Sake_timer;
    /* 0x2C2 */ u8 pad2C2[0x2C6 - 0x2C2];
    /* 0x2C6 */ u8 attack_wait;
    /* 0x2C7 */ u8 pad2C7[0x360 - 0x2C7];
    /* 0x360 */ struct CC_PARTS_WORK *tex_anim; /* the record it owns (Obj_model_set) */
    /* 0x364 */ u8 *tex_scroll; /* the gRoomTexScrolls entry's data (Om_init) */
} SPL_FREE;

typedef struct EM21F {
    /* 0x2B4 */ u8 Tmp;
    /* 0x2B5 */ u8 Cnt;
    /* 0x2B6 */ u8 Cnt2;
    /* 0x2B7 */ u8 Cnt3;
    /* 0x2B8 */ u8 Na_cnt;
    /* 0x2B9 */ u8 Sca_cnt;
    /* 0x2BA */ u8 Obj_cnt;
    /* 0x2BB */ u8 Idly_flg;
    /* 0x2BC */ u8 Idly_cnt;
    /* 0x2BD */ s8 Pl_dead_cnt;
    /* 0x2BE */ u8 pad2BE[0x2C0 - 0x2BE];
    /* 0x2C0 */ s16 Tmp_0;
    /* 0x2C2 */ s16 Tmp_1;
    /* 0x2C4 */ union {
        s32 w;
        struct {
            s16 hi;
            u16 lo; /* 0x2C6, the state flags */
        } h;
    } flags;
} EM21F;

typedef struct EM10_FREE {
    /* 0x2B4 */ u8 Walk_no;
    /* 0x2B5 */ u8 Kahan_r0;
    /* 0x2B6 */ u16 Etc_flg;
    /* 0x2B8 */ u8 K_move_no; /* with K_move_cnt, K_hokan_flg: Joint_move_p's three bytes (Em10_Kahannsin_walk) */
    /* 0x2B9 */ u8 K_move_cnt;
    /* 0x2BA */ u8 K_hokan_flg;
    /* 0x2BB */ u8 K_timer0;
    /* 0x2BC */ s16 K_dir_y;
    /* 0x2BE */ u8 Dm_r0;
    /* 0x2BF */ s8 Dm_cnt;
    /* 0x2C0 */ KAGE_WORK *pK_kage;
    /* 0x2C4 */ u32 Old_r;
    /* 0x2C8 */ u32 Next_r;
    /* 0x2CC */ u8 Hanare_cnt;
    /* 0x2CD */ u8 Die_r0;
    /* 0x2CE */ s16 Ground;
    /* 0x2D0 */ u8 Mot_dm;
    /* 0x2D1 */ u8 Rnd_area;
    /* 0x2D2 */ u16 A_timer;
    /* 0x2D4 */ u8 W_timer;
    /* 0x2D5 */ u8 Dam_s;
    /* 0x2D6 */ u8 Fire_c;
    /* 0x2D7 */ u8 Ude_down;
    /* 0x2D8 */ u8 Ude_down_r0;
    /* 0x2D9 */ u8 Ude_flg;
    /* 0x2DA */ u8 cooldown;
    /* 0x2DB */ u8 pad2DB;
    /* 0x2DC */ s16 U_pos_x;
    /* 0x2DE */ s16 U_pos_y;
    /* 0x2E0 */ s16 U_pos_z;
} EM10_FREE;

typedef struct EM20_FREE {
    /* 0x2B4 */ u8 Area_keep;
    /* 0x2B5 */ u8 Jump_flg;
    /* 0x2B6 */ s16 Stress;
    /* 0x2B8 */ u8 Spin_flg;
    /* 0x2B9 */ u8 Fix_cnt;
    /* 0x2BA */ u8 Hit_type;
    /* 0x2BB */ u8 Blood;
    /* 0x2BC */ u8 Em_next;
    /* 0x2BD */ u8 Kage_routine;
    /* 0x2BE */ u8 Bang_ok;
    /* 0x2BF */ u8 Combo_flg;
    /* 0x2C0 */ s16 Dash_turn;
    /* 0x2C2 */ u8 Kill_ok;
    /* 0x2C3 */ u8 Target_pl;
    /* 0x2C4 */ s16 Yori_fx;
    /* 0x2C6 */ s16 Yori_fz;
    /* 0x2C8 */ u8 No_hit;
    /* 0x2C9 */ u8 House_flg;
    /* 0x2CA */ u8 Outside;
    /* 0x2CB */ u8 No_atck;
    /* 0x2CC */ u8 Stay;
    /* 0x2CD */ u8 No_voice;
    /* 0x2CE */ u8 No_fire;
    /* 0x2CF */ u8 pad2CF;
} EM20_FREE;

typedef struct EM22_FREE {
    /* 0x2B4 */ u8 Wall_dir_new;
    /* 0x2B5 */ u8 Sence_lv;
    /* 0x2B6 */ u8 Tongue_Rno;
    /* 0x2B7 */ u8 Kage_Rno;
    /* 0x2B8 */ u16 Kage_x;
    /* 0x2BA */ u16 Kage_z;
    /* 0x2BC */ SCA_DATA *pSca_dat;
    /* 0x2C0 */ SCA_DATA *pDest_wall;
    /* 0x2C4 */ struct ENEMY_WORK *pTarget;
    /* 0x2C8 */ u16 Attribute;
    /* 0x2CA */ u8 At_cnt;
    /* 0x2CB */ u8 Wep_no;
    /* 0x2CC */ u8 Wall_at;
    /* 0x2CD */ u8 pad2CD;
    /* 0x2CE */ u8 Gun_area;
    /* 0x2CF */ u8 Dm_eff_rtn;
    /* 0x2D0 */ s16 Dest_x;
    /* 0x2D2 */ s16 Dest_y;
    /* 0x2D4 */ s16 Dest_z;
    /* 0x2D6 */ s16 Sca_ofs;
    /* 0x2D8 */ void (*Dm_eff_func)(struct ENEMY_WORK *);
    /* 0x2DC */ u8 tongue_cnt;
    /* 0x2DD */ s8 accel_x; /* added to Spd.v.x (Em22_mv0a_em22) */
    /* 0x2DE */ s16 accel_y; /* added to Spd.v.y */
    /* 0x2E0 */ s16 start_y; /* the y it started from */
} EM22_FREE;

typedef struct EM23_FREE {
    /* 0x2B4 */ u16 Attribute;
    /* 0x2B6 */ u8 Turn_cnt;
    /* 0x2B7 */ u8 pad2B7;
    /* 0x2B8 */ s16 Def_x;
    /* 0x2BA */ s16 Def_z;
    /* 0x2BC */ s32 Rno_bak;
    /* 0x2C0 */ s8 Mouse_rtn;
    /* 0x2C1 */ s8 Turn_flg;
    /* 0x2C2 */ u8 Gget_rtn;
    /* 0x2C3 */ u8 Earthquake_ctr;
    /* 0x2C4 */ s16 Mouse_ctr;
    /* 0x2C6 */ s16 Neck_ctr;
    /* 0x2C8 */ u8 Stumble_cnt;
    /* 0x2C9 */ u8 Head_rtn;
    /* 0x2CA */ u8 Dm_timer;
    /* 0x2CB */ u8 Dm_flg;
    /* 0x2CC */ u8 Dm_rtn_type;
    /* 0x2CD */ u8 Dm_eff_rtn;
    /* 0x2CE */ union {
        u16 h;
        u8 b[2]; /* also read by its first byte */
    } timers;
    /* 0x2D0 */ void (*Dm_eff_func)(struct ENEMY_WORK *pEm);
    /* 0x2D4 */ u8 walk_timer;
} EM23_FREE;

/* handed whole to em25's helpers, and cleared as words (Em25_Init) */
typedef struct EM25_FREE {
    /* 0x2B4 */ s16 at_cnt;
    /* 0x2B6 */ s16 Flip;
    /* 0x2B8 */ s16 sch_flg;
    /* 0x2BA */ u16 sc_timer;
    /* 0x2BC */ u8 Foot_flg;
    /* 0x2BD */ u8 Foot_cnt;
    /* 0x2BE */ u8 Place;
    /* 0x2BF */ u8 Jump_flg;
    /* 0x2C0 */ u8 Die_weak;
    /* 0x2C1 */ u8 Kage_routine;
    /* 0x2C2 */ s16 Sc_dir;
    /* 0x2C4 */ SCA_DATA *pWall;
    /* 0x2C8 */ s32 Down_point;
    /* 0x2CC */ u8 Wall_pos;
    /* 0x2CD */ u8 Em_next;
    /* 0x2CE */ u8 Nowall_cnt;
    /* 0x2CF */ u8 Rno1_bak;
    /* 0x2D0 */ u8 Rno2_bak;
    /* 0x2D1 */ u8 Rno3_bak;
    /* 0x2D2 */ u8 Cont_flg;
    /* 0x2D3 */ u8 Target_pl;
    /* 0x2D4 */ u8 Foot_se;
    /* 0x2D5 */ u8 No_redie;
    /* 0x2D6 */ s8 Hitline;
    /* 0x2D7 */ u8 Spark_cnt;
    /* 0x2D8 */ u8 Dmg_type;
    /* 0x2D9 */ u8 No_fire;
    /* 0x2DA */ u8 Water_rno;
    /* 0x2DB */ u8 on_water;
    /* 0x2DC */ struct ENEMY_WORK *other;
    /* 0x2E0 */ s16 float_y;
    /* 0x2E2 */ s16 pad2E2;
} EM25_FREE;

typedef struct EM26_FREE {
    /* 0x2B4 */ struct ENEMY_WORK *pTarget_pl; /* the actor it goes for */
    /* 0x2B8 */ s16 No_catch_cnt;
    /* 0x2BA */ s8 kasakasarot;
    /* 0x2BB */ u8 pad2BB[0x2BD - 0x2BB];
    /* 0x2BD */ u8 Atck_flg;
    /* 0x2BE */ u8 Jump_flg;
    /* 0x2BF */ s8 Chase_rot;
} EM26_FREE;

typedef struct EM27_FREE {
    /* 0x2B4 */ u16 Drf[8];
    /* 0x2C4 */ s16 Dir_h; /* a facing, relative to G.Player.Cdir.y */
    /* 0x2C6 */ s16 Hajiki;
    /* 0x2C8 */ s16 Etc_flg;
} EM27_FREE;

typedef struct EM28_FREE {
    /* 0x2B4 */ u16 Ko_timer;
    /* 0x2B6 */ u16 Re_timer;
    /* 0x2B8 */ u8 Kudure_t;
    /* 0x2B9 */ u8 At_timer;
    /* 0x2BA */ u16 Etc_flg;
    /* 0x2BC */ s8 Ude_life;
    /* 0x2BD */ u8 Iki_timer;
    /* 0x2BE */ s8 Dm_cnt;
    /* 0x2BF */ u8 Mg_rout0;
    /* 0x2C0 */ s8 Mg_timer0;
    /* 0x2C1 */ u8 pad2C1;
    /* 0x2C2 */ s16 Mg_dir;
    /* 0x2C4 */ u8 Fire_c;
} EM28_FREE;

typedef struct EM29_FREE {
    /* 0x2B4 */ s16 R;
    /* 0x2B6 */ s16 Spd_r; /* turn step, added to R (Em29_run) */
    /* 0x2B8 */ u16 Dest_dir; /* target angle */
    /* 0x2BA */ u16 Attribute;
    /* 0x2BC */ s16 Dest_x;
    /* 0x2BE */ s16 Dest_y;
    /* 0x2C0 */ s16 Dest_z;
    /* 0x2C2 */ u8 Target_no;
    /* 0x2C3 */ u8 Foot_die_flg;
    /* 0x2C4 */ u8 Spark_timer;
} EM29_FREE;

typedef struct EM2A_FREE {
    /* 0x2B4 */ s32 Rno_bak;
    /* 0x2B8 */ s16 Pold_x;
    /* 0x2BA */ s16 Pold_z;
    /* 0x2BC */ void (*Dm_eff_func)(struct ENEMY_WORK *);
    /* 0x2C0 */ u16 Attribute;
    /* 0x2C2 */ s16 Old_dis;
    /* 0x2C4 */ u8 Dm_eff_rtn;
    /* 0x2C5 */ u8 Dm_wep;
    /* 0x2C6 */ u8 LRpunch_wait;
    /* 0x2C7 */ u8 Cfpunch_wait;
    /* 0x2C8 */ u8 blow_wait;
    /* 0x2C9 */ u8 grab_wait;
} EM2A_FREE;

typedef struct EM2B_FREE {
    /* 0x2B4 */ s32 Rno_bak;
    /* 0x2B8 */ u16 Attribute;
    /* 0x2BA */ u8 Breast_Rno;
    /* 0x2BB */ u8 Dm_wep;
    /* 0x2BC */ void (*Dm_eff_func)(struct ENEMY_WORK *);
    /* 0x2C0 */ void (*At_eff_func)(struct ENEMY_WORK *);
    /* 0x2C4 */ u8 Dm_eff_rtn;
    /* 0x2C5 */ u8 At_eff_rtn;
    /* 0x2C6 */ s8 At_wait;
    /* 0x2C7 */ s8 Old_dir;
    /* 0x2C8 */ u16 Pold_x; /* last frame's x and z of a part (Em2b_att_ck2) */
    /* 0x2CA */ u16 Pold_z;
    /* 0x2CC */ s16 Bak_x; /* the x and z the cutscene puts back */
    /* 0x2CE */ s16 Bak_z;
    /* 0x2D0 */ u16 Escape_cnt;
    /* 0x2D2 */ u8 glow_on;
} EM2B_FREE;

typedef struct EM2d_FREE {
    /* 0x2B4 */ s16 Dir_y;
    /* 0x2B6 */ u8 pad2B6[0x2B8 - 0x2B6];
    /* 0x2B8 */ s32 Pos_x;
    /* 0x2BC */ s32 Pos_z;
    /* 0x2C0 */ s16 Se_first;
} EM2d_FREE;

/* several of em2e's handlers take its address once and work from it */
typedef struct EM2E_FREE {
    /* 0x2B4 */ u8 Target_pl;
    /* 0x2B5 */ u8 Twins_flg;
    /* 0x2B6 */ u8 Nomove_flg;
    /* 0x2B7 */ u8 Atck_type;
    /* 0x2B8 */ u8 Flower_flg;
    /* 0x2B9 */ u8 Dmg_point;
    /* 0x2BA */ s16 Flower_rate;
    /* 0x2BC */ u8 No_atck;
    /* 0x2BD */ u8 No_catch;
    /* 0x2BE */ u8 No_poison;
    /* 0x2BF */ u8 Stick_cnt;
    /* 0x2C0 */ u8 Em_next;
    /* 0x2C1 */ u8 Hand_req;
    /* 0x2C2 */ u8 Hand_rest;
    /* 0x2C3 */ u8 Req_att;
    /* 0x2C4 */ s16 Life_half;
    /* 0x2C6 */ u8 Flower_r0;
    /* 0x2C7 */ u8 Flower_r1;
    /* 0x2C8 */ u8 Flower_free;
    /* 0x2C9 */ u8 Stay;
    /* 0x2CA */ u8 Rno1_stk;
    /* 0x2CB */ u8 Rno2_stk;
    /* 0x2CC */ u8 Rno3_stk;
    /* 0x2CD */ u8 Rev_flg;
    /* 0x2CE */ u8 No_rev;
    /* 0x2CF */ u8 Kage_routine;
    /* 0x2D0 */ struct ENEMY_WORK *pTg_em;
    /* 0x2D4 */ u16 Die_cnt;
    /* 0x2D6 */ u8 No_atck2[2]; /* one per side: Hand_atck_ck indexes it by side - 1 */
    /* 0x2D8 */ u8 Biri_cnt;
    /* 0x2D9 */ u8 Sick_flg;
    /* 0x2DA */ u8 Poison_type;
    /* 0x2DB */ u8 No_fire;
    /* 0x2DC */ u8 hold_cnt;
} EM2E_FREE;

/* the ivies Em2e_Init spawns and sets up */
typedef struct EM2F_FREE {
    /* 0x2B4 */ u8 Hand_no;
    /* 0x2B5 */ u8 Att;
    /* 0x2B6 */ u16 Set_fx;
    /* 0x2B8 */ u16 Set_fy;
    /* 0x2BA */ u16 Set_fz;
    /* 0x2BC */ u16 Set_dir;
    /* 0x2BE */ u8 No_atck;
    /* 0x2BF */ u8 Act_type;
    /* 0x2C0 */ u16 Base_dir;
    /* 0x2C2 */ s16 Set_dirz;
    /* 0x2C4 */ u8 On_flg;
    /* 0x2C5 */ u8 Hit_flg;
    /* 0x2C6 */ u8 Col_flg;
    /* 0x2C7 */ u8 Sick_flg;
    /* 0x2C8 */ u8 Set60A;
    /* 0x2C9 */ u8 Rno2_stk;
    /* 0x2CA */ u8 Rno3_stk;
    /* 0x2CB */ u8 Em_keep;
    /* 0x2CC */ u8 burst;
} EM2F_FREE;

typedef struct EM30_FREE {
    /* 0x2B4 */ u8 Dm_timer0;
    /* 0x2B5 */ u8 Dm_cnt;
    /* 0x2B6 */ u8 At_timer;
    /* 0x2B7 */ u8 Nige;
    /* 0x2B8 */ u16 Etc_flg;
    /* 0x2BA */ s8 Iki_timer;
    /* 0x2BB */ s8 Me_timer1;
    /* 0x2BC */ u8 Me_r_0;
    /* 0x2BD */ u8 Me_r_1;
    /* 0x2BE */ s16 Me_timer0;
    /* 0x2C0 */ u8 K_timer; /* frames left on this step (Em30_kuchi_mv) */
    /* 0x2C1 */ u8 K_seq; /* the step */
    /* 0x2C2 */ u8 K_zan; /* the step's first byte */
    /* 0x2C3 */ u8 Mg_rout0;
    /* 0x2C4 */ s8 Mg_timer0;
    /* 0x2C5 */ u8 pad2C5;
    /* 0x2C6 */ s16 Mg_dir;
    /* 0x2C8 */ u8 Fire_c;
} EM30_FREE;

typedef struct EM31_FREE {
    /* 0x2B4 */ u8 Dm_timer0;
    /* 0x2B5 */ u8 Dm_cnt;
    /* 0x2B6 */ u8 At_timer;
    /* 0x2B7 */ u8 plus_life;
    /* 0x2B8 */ u16 Etc_flg;
    /* 0x2BA */ s8 Iki_timer;
    /* 0x2BB */ s8 Me_timer1;
    /* 0x2BC */ u8 Me_r_0;
    /* 0x2BD */ u8 Me_r_1;
    /* 0x2BE */ s16 Me_timer0;
    /* 0x2C0 */ u16 life_timer;
    /* 0x2C2 */ u8 Yane_cnt;
    /* 0x2C3 */ u8 Yane_no;
    /* 0x2C4 */ u8 ikaku_num;
    /* 0x2C5 */ u8 Mg_rout0;
    /* 0x2C6 */ s8 Mg_timer0;
    /* 0x2C7 */ u8 pad2C7;
    /* 0x2C8 */ s16 Mg_dir;
    /* 0x2CA */ u8 Fire_c;
} EM31_FREE;

/* em33's code takes its address once and works through it */
typedef struct EM33_FREE {
    /* 0x2B4 */ u8 Status;
    /* 0x2B5 */ u8 Biri_cnt;
    /* 0x2B6 */ s16 Em_keep;
    /* 0x2B8 */ u8 No_atck[2]; /* indexed by Em_keep */
    /* 0x2BA */ u8 Rno1_stk;
    /* 0x2BB */ u8 Rno2_stk;
    /* 0x2BC */ u8 Rno3_stk;
    /* 0x2BD */ u8 Jump_flg;
    /* 0x2BE */ u8 Jump_on;
    /* 0x2BF */ u8 No_fire;
    /* 0x2C0 */ u8 Turn_on;
    /* 0x2C1 */ u8 Stay;
    /* 0x2C2 */ s16 Dmg_stk; /* set to 40 with sh (Em33_Init) */
    /* 0x2C4 */ u8 Core_rno0;
    /* 0x2C5 */ u8 Core_rno1;
    /* 0x2C6 */ u8 Core_free;
    /* 0x2C7 */ u8 No_jump;
    /* 0x2C8 */ u8 Heart_rno0;
    /* 0x2C9 */ u8 Heart_stop;
    /* 0x2CA */ s16 Heart_size;
    /* 0x2CC */ s8 Turn_keep;
    /* 0x2CD */ u8 Turn_rev;
    /* 0x2CE */ u8 Yure_time;
    /* 0x2CF */ u8 Yure_type;
    /* 0x2D0 */ u8 No_yoro;
    /* 0x2D1 */ u8 Padd00;
    /* 0x2D2 */ s16 Spdx_stk;
    /* 0x2D4 */ s16 Spdy_stk;
    /* 0x2D6 */ s16 Spdz_stk;
    /* 0x2D8 */ u8 Mg_r0;
    /* 0x2D9 */ u8 Mg_t0;
    /* 0x2DA */ s16 Mg_dir;
} EM33_FREE;

typedef struct EM34_FREE {
    /* 0x2B4 */ s16 Kabe_dir;
    /* 0x2B6 */ u16 Etc_flg;
    /* 0x2B8 */ u8 Dm_timer0;
    /* 0x2B9 */ u8 Dm_cnt;
    /* 0x2BA */ u8 At_timer;
    /* 0x2BB */ u8 Kabe_no;
    /* 0x2BC */ u8 Mg_rout0;
    /* 0x2BD */ s8 Mg_timer0;
    /* 0x2BE */ s16 Mg_dir;
    /* 0x2C0 */ s16 Jyu;
    /* 0x2C2 */ u8 Tj_r;
    /* 0x2C3 */ u8 Iki;
    /* 0x2C4 */ u8 Kuchi_r0;
    /* 0x2C5 */ u8 Kuchi_r1;
    /* 0x2C6 */ s16 Kuchi_t0;
    /* 0x2C8 */ s16 Kuchi_t1;
    /* 0x2CA */ u8 Kuchi_t2;
    /* 0x2CB */ s8 Kuchi_t3;
    /* 0x2CC */ s16 Kubi_dir_z;
    /* 0x2CE */ u8 J_timer0;
    /* 0x2CF */ u8 J_timer1;
    /* 0x2D0 */ u8 Kuchi_no;
    /* 0x2D1 */ u8 Kuchi_no1;
    /* 0x2D2 */ u8 Jump_num;
    /* 0x2D3 */ u8 Kin_cnt;
    /* 0x2D4 */ u16 Etc_timer;
    /* 0x2D6 */ u8 Cu_cnt;
    /* 0x2D7 */ u8 Up_cnt;
    /* 0x2D8 */ u8 seize_wait;
} EM34_FREE;

typedef struct EM36_FREE {
    /* 0x2B4 */ u8 R0;
    /* 0x2B5 */ u8 R1;
    /* 0x2B6 */ u8 R2;
    /* 0x2B7 */ s8 T1;
    /* 0x2B8 */ s16 T0;
    /* 0x2BA */ s16 T2;
    /* 0x2BC */ s8 T3; /* read with lb as an index (Em37_K_mv03) */
    /* 0x2BD */ u8 Dm_timer0;
    /* 0x2BE */ u8 Dm_cnt;
    /* 0x2BF */ u8 Q0_t;
    /* 0x2C0 */ u8 Q1_t;
    /* 0x2C1 */ u8 Q_timer;
    /* 0x2C2 */ u16 Etc_flg;
    /* 0x2C4 */ u8 Syoku_flg; /* the four arms: EM36_SYOKU_ */
    /* 0x2C5 */ u8 Kuchi_at_timer;
} EM36_FREE;

typedef struct EM37_FREE {
    /* 0x2B4 */ u8 No;
    /* 0x2B5 */ u8 Nemoto_no;
    /* 0x2B6 */ s16 Pos_x;
    /* 0x2B8 */ s16 Size_x;
    /* 0x2BA */ s16 Px;
    /* 0x2BC */ u16 etc_flg;
    /* 0x2BE */ u8 Q_timer;
    /* 0x2BF */ u8 part4_step;
    /* 0x2C0 */ u16 part4_timer;
    /* 0x2C2 */ u8 pad2C2[0x2C4 - 0x2C2];
} EM37_FREE;

/* Em3a_Wing passes its address to the wing_move_tbl handlers */
typedef struct EM3A_FREE {
    /* 0x2B4 */ u8 Target_pl;
    /* 0x2B5 */ s8 Wing_free;
    /* 0x2B6 */ s16 Fwing_ang;
    /* 0x2B8 */ s16 Bwing_ang;
    /* 0x2BA */ u8 Wroutine_0;
    /* 0x2BB */ u8 Wroutine_1;
    /* 0x2BC */ u8 Jump_flg;
    /* 0x2BD */ u8 Wing_flg;
    /* 0x2BE */ u8 Fly_type;
    /* 0x2BF */ s8 Turn_rate;
    /* 0x2C0 */ u8 Rno1_stk;
    /* 0x2C1 */ u8 Rno2_stk;
    /* 0x2C2 */ u8 Rno3_stk;
    /* 0x2C3 */ u8 Dmg_set;
    /* 0x2C4 */ u8 Wall_ok;
    /* 0x2C5 */ u8 On_wall;
    /* 0x2C6 */ u8 Catch_ok;
    /* 0x2C7 */ u8 Atck_ok;
    /* 0x2C8 */ u8 No_catch;
    /* 0x2C9 */ u8 Esc_limit;
    /* 0x2CA */ u8 pad2CA;
    /* 0x2CB */ s8 Burn_cnt;
    /* 0x2CC */ u8 Fire_cnt;
    /* 0x2CD */ u8 Kage_routine;
    /* 0x2CE */ u8 No_fire;
    /* 0x2CF */ u8 Biri_cnt;
    /* 0x2D0 */ s16 Spdx_stk;
    /* 0x2D2 */ s16 Spdy_stk;
    /* 0x2D4 */ s16 Spdz_stk;
    /* 0x2D6 */ u8 Old_dmg;
    /* 0x2D7 */ u8 No_snd;
    /* 0x2D8 */ s16 Em_keep;
    /* 0x2DA */ s16 takeoff_x;
    /* 0x2DC */ s16 takeoff_z;
    /* 0x2DE */ s8 near_hops;
    /* 0x2DF */ u8 short_wait;
} EM3A_FREE;

typedef struct EM3B_FREE {
    /* 0x2B4 */ u8 Target_pl;
    /* 0x2B5 */ u8 No_set;
    /* 0x2B6 */ u8 Set_cnt;
    /* 0x2B7 */ u8 Ck_cnt;
    /* 0x2B8 */ u8 No_atck;
    /* 0x2B9 */ s8 Em_keep;
    /* 0x2BA */ s16 Keep_x;
    /* 0x2BC */ s16 Keep_z;
    /* 0x2BE */ u8 Set_max;
    /* 0x2BF */ u8 pad2BF;
    /* 0x2C0 */ u8 Flgset;
} EM3B_FREE;

typedef struct Em3eFree {
    /* 0x2B4 */ s32 reverse;
    /* 0x2B8 */ s32 next_anim;
    /* 0x2BC */ s32 unused[8]; /* cleared at the start, read by nothing */
} Em3eFree;

typedef union ObjVars {
    SPL_FREE spl;
    EM21F em21;
    EM10_FREE em10;
    EM20_FREE em20;
    EM22_FREE em22;
    EM23_FREE em23;
    EM25_FREE em25;
    EM26_FREE em26;
    EM27_FREE em27;
    EM28_FREE em28;
    EM29_FREE em29;
    EM2A_FREE em2a;
    EM2B_FREE em2b;
    EM2d_FREE em2d;
    EM2E_FREE em2e;
    EM2F_FREE em2f;
    EM30_FREE em30;
    EM31_FREE em31;
    EM33_FREE em33;
    EM34_FREE em34;
    EM36_FREE em36;
    EM37_FREE em37;
    EM3A_FREE em3a;
    EM3B_FREE em3b;
    Em3eFree em3e;
    s32 w[(0x368 - 0x2B4) / 4]; /* cleared as words by the kinds' inits (Em126) */
    u8 raw[0x368 - 0x2B4];
} ObjVars;

/* An object (0x368 bytes): the player at G.Player (only its first 0x2B8 bytes: the object list follows it in G), a
   room's own in G.Ob_model. From 0x1E8 on, a room object has its Parts block instead. */
typedef struct ENEMY_WORK {
#ifdef __cplusplus
    ENEMY_WORK() {} /* the game has it: G's constructor walks Ob_model */
#endif
    /* 0x000 */ s32 Be_flg; /* flags */
    /* 0x004 */ u8 Routine_0; /* the routine indices; all four are often written as one word */
    /* 0x005 */ u8 Routine_1;
    /* 0x006 */ u8 Routine_2;
    /* 0x007 */ u8 Routine_3;
    /* 0x008 */ u8 Id; /* kind: 0x10 and up index the update table G.Em_move_tbl */
    /* 0x009 */ u8 Sc_id;
    /* 0x00A */ u8 At_obj_no;
    /* 0x00B */ u8 At_sce_no;
    /* 0x00C */ u8 Work_no;
    /* 0x00D */ u8 At_em_no;
    /* 0x00E */ u16 At_em_flg;
    /* 0x010 */ s32 Attribute;
    /* 0x014 */ MATRIX M; /* the root's matrix; t is the position */
    /* 0x034 */ s16 Old_x; /* last frame's position */
    /* 0x036 */ s16 Old_y;
    /* 0x038 */ s16 Old_z;
    /* 0x03A */ s16 Old_x2;
    /* 0x03C */ s16 Old_y2;
    /* 0x03E */ s16 Old_z2;
    /* 0x040 */ s32 dummy00; /* read by nothing */
    /* 0x044 */ MATRIX Workm; /* the matrix in the world: pSuper times M (Obj_model_set) */
    /* 0x064 */ SVECTOR Cdir; /* the root's rotation */
    /* 0x06C */ s32 Poly_rgb; /* set to 0x808080 by Om_init */
    /* 0x070 */ MATRIX *pSuper; /* Rot_vector_super multiplies by it (MulMatrix2) */
    /* 0x074 */ u8 pad74[0x78 - 0x74];
    /* 0x078 */ DrawBlock block;
    /* 0x120 */ AT_DATA Atd[4]; /* the boxes Sca_ck_em and Oma test; em37 chains the four positions (Em37_ob_at) */
    /* 0x1A0 */ u8 Tpage;
    /* 0x1A1 */ u8 Clut;
    /* 0x1A2 */ u8 nFloor;
    /* 0x1A3 */ u8 Parts_num;
    /* 0x1A4 */ s32 pKan_t_ptr; /* with pSeq_t_ptr: what Joint_move and its siblings run */
    /* 0x1A8 */ u16 Water;
    /* 0x1AA */ u16 Type;
    /* 0x1AC */ Word Sca_info; /* Sca_ck_hit's result: SCA_HIT_ */
    /* 0x1B0 */ SCA_DATA *pSca_hit_data; /* the first wall Sca_ck_hit found (Sca_ck_em) */
    /* 0x1B4 */ s16 Sca_old_x;
    /* 0x1B6 */ s16 Sca_old_z;
    /* 0x1B8 */ MATRIX Super_matrix;
    /* 0x1D8 */ SVECTOR Super_vector; /* RotMatrix builds Super_matrix from it */
    /* 0x1E0 */ union {
        SVECTOR v; /* a velocity, in the object's frame */
        s32 w; /* cleared as one word (pl_die00) */
        u8 b[8]; /* script variable 27 reads b[0] (Load_member_addr_branch) */
        u16 uh[4]; /* the door scene tests uh[0] bit 15 (lhu, Door_move) */
    } Spd;
    /* 0x1E8 */ Word anim; /* set whole by Spl_sce07 and its siblings; b[0] is the
                               animation in the table obj_step_anim_frame is given, b[1] its frame */
    /* 0x1EC */ u8 Root_ck_cnt;
    /* 0x1ED */ s8 D_life_u;
    /* 0x1EE */ s8 D_life_c;
    /* 0x1EF */ s8 D_life_d;
    /* 0x1F0 */ u16 Status_flg;
    /* 0x1F2 */ s16 Life; /* health */
    /* 0x1F4 */ s16 Timer0;
    /* 0x1F6 */ s16 Timer1;
    /* 0x1F8 */ s16 Fpos_x;
    /* 0x1FA */ s16 Fpos_y;
    /* 0x1FC */ s16 Fpos_z;
    /* 0x1FE */ s16 Max_life; /* maximum health */
    /* 0x200 */ s16 Base_pos_x;
    /* 0x202 */ s16 Base_pos_y;
    /* 0x204 */ s16 Base_pos_z;
    /* 0x206 */ s8 Timer2;
    /* 0x207 */ s8 Timer3;
    /* 0x208 */ KAGE_WORK *pKage_work;
    /* 0x20C */ s16 Neck_point_x;
    /* 0x20E */ s16 Neck_point_y;
    /* 0x210 */ s16 Neck_point_z;
    /* 0x212 */ s16 Size;
    /* 0x214 */ u32 *pNow_seq;
    /* 0x218 */ s32 pSeq_t_ptr;
    /* 0x21C */ s32 pSub0_kan_t_ptr; /* another such pair */
    /* 0x220 */ s32 pSub0_seq_t_ptr;
    /* 0x224 */ s32 pSub1_kan_t_ptr;
    /* 0x228 */ s32 pSub1_seq_t_ptr;
    /* 0x22C */ s32 pRoom_kan_t_ptr;
    /* 0x230 */ s32 pRoom_seq_t_ptr;
    /* 0x234 */ PARTS_W *pSin_parts_ptr; /* the parts */
    /* 0x238 */ u32 *pParts_tmd;
    /* 0x23C */ u32 *pParts_packet;
    /* 0x240 */ PARTS_W *pM_char_ptr; /* the parts drawn in a mirror (obj_skin_draw_with_mirror) */
    /* 0x244 */ u32 *pM_option_tmd;
    /* 0x248 */ u32 *pM_option_packet;
    /* 0x24C */ u32 *pM_Kage_work;
    /* 0x250 */ struct ENEMY_WORK *pEnemy_ptr; /* another object; its Id - 0x10 indexes routine tables */
    /* 0x254 */ struct ENEMY_WORK *pEnemy_neck;
    /* 0x258 */ s32 pSa_dat; /* Emd_load: the address of the SABUN data, or 0 */
    /* 0x25C */ u8 Neck_flg;
    /* 0x25D */ u8 Neck_no;
    /* 0x25E */ s16 Ground;
    /* 0x260 */ s16 Dest_x;
    /* 0x262 */ s16 Dest_z;
    /* 0x264 */ s16 Down_cnt;
    /* 0x266 */ u8 At_hit_flg;
    /* 0x267 */ u8 Set_flg_no;
    /* 0x268 */ u16 Sce_flg;
    /* 0x26A */ u8 Em_set_flg;
    /* 0x26B */ u8 Model_type;
    /* 0x26C */ s16 Damage_flg;
    /* 0x26E */ u8 Damage_no;
    /* 0x26F */ u8 Damage_cnt;
    /* 0x270 */ s16 Sce_free0;
    /* 0x272 */ s16 Sce_free1;
    /* 0x274 */ s16 Sce_free2; /* with Sce_free3 as one word: the enemy the weapon hit (pl_wep.cpp) */
    /* 0x276 */ s16 Sce_free3; /* index into the object table at G.pEnemy (em10) */
    /* 0x278 */ s16 Spl_flg;
    /* 0x27A */ s16 Parts0_pos_y;
    /* 0x27C */ SCA_DATA *pT_xz;
    /* 0x280 */ struct ENEMY_WORK *pOn_om; /* the object it stands on */
    /* 0x284 */ s32 nOba;
    /* 0x288 */ u8 Attw_timer;
    /* 0x289 */ u8 Attw_seq_no;
    /* 0x28A */ s16 Eff_at_r;
    /* 0x28C */ u32 L_pl; /* distance to the player */
    /* 0x290 */ s32 L_spl;
    /* 0x294 */ s16 Dir_spl;
    /* 0x296 */ s8 Se_type; /* Sce_se_set */
    /* 0x297 */ u8 Area_no;
    /* 0x298 */ s32 Tmp_routine;
    /* 0x29C */ PARTS_W *pDamage_work;
    /* 0x2A0 */ void (*pTbefore_func)(struct ENEMY_WORK *); /* before Joint_trans2 */
    /* 0x2A4 */ void (*pTafter_func)(struct ENEMY_WORK *); /* after */
    /* 0x2A8 */ s16 Spd_base_x; /* the last frame's root position (Spd_get) */
    /* 0x2AA */ s16 Spd_base_y;
    /* 0x2AC */ s16 Spd_base_z;
    /* 0x2AE */ u16 Kage_ofs;
    /* 0x2B0 */ s16 climb_dir; /* the heading it set out on (Oma_Spl_updown_ck) */
    /* 0x2B2 */ u8 pad2B2[0x2B4 - 0x2B2];
    /* 0x2B4 */ ObjVars Free;
} ENEMY_WORK; /* size = 0x368 */

typedef void (*ObjFunc)(ENEMY_WORK *pEm);
typedef void (*ObjMoveFunc)(ENEMY_WORK *pEm, u32 Kan, u32 Seq); /* a step with its animation set and sequence */

/* The player's record in Global: an ENEMY_WORK's fields up to Free, then its own */
typedef struct PLAYER_WORK {
    /* 0x000 */ s32 Be_flg; /* flags */
    /* 0x004 */ u8 Routine_0; /* the routine indices; all four are often written as one word */
    /* 0x005 */ u8 Routine_1;
    /* 0x006 */ u8 Routine_2;
    /* 0x007 */ u8 Routine_3;
    /* 0x008 */ u8 Id; /* kind: 0x10 and up index the update table G.Em_move_tbl */
    /* 0x009 */ u8 Sc_id;
    /* 0x00A */ u8 At_obj_no;
    /* 0x00B */ u8 At_sce_no;
    /* 0x00C */ u8 Work_no;
    /* 0x00D */ u8 At_em_no;
    /* 0x00E */ u16 At_em_flg;
    /* 0x010 */ s32 Attribute;
    /* 0x014 */ MATRIX M; /* the root's matrix; t is the position */
    /* 0x034 */ s16 Old_x; /* last frame's position */
    /* 0x036 */ s16 Old_y;
    /* 0x038 */ s16 Old_z;
    /* 0x03A */ s16 Old_x2;
    /* 0x03C */ s16 Old_y2;
    /* 0x03E */ s16 Old_z2;
    /* 0x040 */ s32 dummy00; /* read by nothing */
    /* 0x044 */ MATRIX Workm; /* the matrix in the world: pSuper times M */
    /* 0x064 */ SVECTOR Cdir; /* the root's rotation */
    /* 0x06C */ s32 Poly_rgb; /* set to 0x808080 by Om_init */
    /* 0x070 */ MATRIX *pSuper; /* Rot_vector_super multiplies by it (MulMatrix2) */
    /* 0x074 */ u8 pad74[0x78 - 0x74];
    /* 0x078 */ DrawBlock block;
    /* 0x120 */ AT_DATA Atd[4]; /* the boxes Sca_ck_em and Oma test; em37 chains the four positions (Em37_ob_at) */
    /* 0x1A0 */ u8 Tpage;
    /* 0x1A1 */ u8 Clut;
    /* 0x1A2 */ u8 nFloor;
    /* 0x1A3 */ u8 Parts_num;
    /* 0x1A4 */ s32 pKan_t_ptr; /* with pSeq_t_ptr: what Joint_move and its siblings run */
    /* 0x1A8 */ u16 Water;
    /* 0x1AA */ u16 Type;
    /* 0x1AC */ Word Sca_info; /* Sca_ck_hit's result: SCA_HIT_ */
    /* 0x1B0 */ SCA_DATA *pSca_hit_data; /* the first wall Sca_ck_hit found (Sca_ck_em) */
    /* 0x1B4 */ s16 Sca_old_x;
    /* 0x1B6 */ s16 Sca_old_z;
    /* 0x1B8 */ MATRIX Super_matrix;
    /* 0x1D8 */ SVECTOR Super_vector; /* RotMatrix builds Super_matrix from it */
    /* 0x1E0 */ union {
        SVECTOR v; /* a velocity, in the object's frame */
        s32 w; /* cleared as one word (pl_die00) */
        u8 b[8]; /* script variable 27 reads b[0] (Load_member_addr_branch) */
        u16 uh[4]; /* the door scene tests uh[0] bit 15 (lhu, Door_move) */
    } Spd;
    /* 0x1E8 */ Word anim; /* set whole by Spl_sce07 and its siblings; b[0] is the
                               animation in the table obj_step_anim_frame is given, b[1] its frame */
    /* 0x1EC */ u8 Root_ck_cnt;
    /* 0x1ED */ s8 D_life_u;
    /* 0x1EE */ s8 D_life_c;
    /* 0x1EF */ s8 D_life_d;
    /* 0x1F0 */ u16 Status_flg;
    /* 0x1F2 */ s16 Life; /* health */
    /* 0x1F4 */ s16 Timer0;
    /* 0x1F6 */ s16 Timer1;
    /* 0x1F8 */ s16 Fpos_x;
    /* 0x1FA */ s16 Fpos_y;
    /* 0x1FC */ s16 Fpos_z;
    /* 0x1FE */ s16 Max_life; /* maximum health */
    /* 0x200 */ s16 Base_pos_x;
    /* 0x202 */ s16 Base_pos_y;
    /* 0x204 */ s16 Base_pos_z;
    /* 0x206 */ s8 Timer2;
    /* 0x207 */ s8 Timer3;
    /* 0x208 */ KAGE_WORK *pKage_work;
    /* 0x20C */ s16 Neck_point_x;
    /* 0x20E */ s16 Neck_point_y;
    /* 0x210 */ s16 Neck_point_z;
    /* 0x212 */ s16 Size;
    /* 0x214 */ u32 *pNow_seq;
    /* 0x218 */ s32 pSeq_t_ptr;
    /* 0x21C */ s32 pSub0_kan_t_ptr; /* another such pair */
    /* 0x220 */ s32 pSub0_seq_t_ptr;
    /* 0x224 */ s32 pSub1_kan_t_ptr;
    /* 0x228 */ s32 pSub1_seq_t_ptr;
    /* 0x22C */ s32 pRoom_kan_t_ptr;
    /* 0x230 */ s32 pRoom_seq_t_ptr;
    /* 0x234 */ PARTS_W *pSin_parts_ptr; /* the parts */
    /* 0x238 */ u32 *pParts_tmd;
    /* 0x23C */ u32 *pParts_packet;
    /* 0x240 */ PARTS_W *pM_char_ptr; /* the parts drawn in a mirror (obj_skin_draw_with_mirror) */
    /* 0x244 */ u32 *pM_option_tmd;
    /* 0x248 */ u32 *pM_option_packet;
    /* 0x24C */ u32 *pM_Kage_work;
    /* 0x250 */ struct ENEMY_WORK *pEnemy_ptr; /* another object; its Id - 0x10 indexes routine tables */
    /* 0x254 */ struct ENEMY_WORK *pEnemy_neck;
    /* 0x258 */ s32 pSa_dat; /* Emd_load: the address of the SABUN data, or 0 */
    /* 0x25C */ u8 Neck_flg;
    /* 0x25D */ u8 Neck_no;
    /* 0x25E */ s16 Ground;
    /* 0x260 */ s16 Dest_x;
    /* 0x262 */ s16 Dest_z;
    /* 0x264 */ s16 Down_cnt;
    /* 0x266 */ u8 At_hit_flg;
    /* 0x267 */ u8 Set_flg_no;
    /* 0x268 */ u16 Sce_flg;
    /* 0x26A */ u8 Em_set_flg;
    /* 0x26B */ u8 Model_type;
    /* 0x26C */ s16 Damage_flg;
    /* 0x26E */ u8 Damage_no;
    /* 0x26F */ u8 Damage_cnt;
    /* 0x270 */ s16 Sce_free0;
    /* 0x272 */ s16 Sce_free1;
    /* 0x274 */ s16 Sce_free2; /* with Sce_free3 as one word: the enemy the weapon hit (pl_wep.cpp) */
    /* 0x276 */ s16 Sce_free3; /* index into the object table at G.pEnemy (em10) */
    /* 0x278 */ s16 Spl_flg;
    /* 0x27A */ s16 Parts0_pos_y;
    /* 0x27C */ SCA_DATA *pT_xz;
    /* 0x280 */ struct ENEMY_WORK *pOn_om; /* the object it stands on */
    /* 0x284 */ s32 nOba;
    /* 0x288 */ u8 Attw_timer;
    /* 0x289 */ u8 Attw_seq_no;
    /* 0x28A */ s16 Eff_at_r;
    /* 0x28C */ u32 L_pl; /* distance to the player */
    /* 0x290 */ s32 L_spl;
    /* 0x294 */ s16 Dir_spl;
    /* 0x296 */ s8 Se_type; /* Sce_se_set */
    /* 0x297 */ u8 Area_no;
    /* 0x298 */ s32 Tmp_routine;
    /* 0x29C */ PARTS_W *pDamage_work;
    /* 0x2A0 */ void (*pTbefore_func)(struct ENEMY_WORK *); /* before Joint_trans2 */
    /* 0x2A4 */ void (*pTafter_func)(struct ENEMY_WORK *); /* after */
    /* 0x2A8 */ s16 Spd_base_x; /* the last frame's root position (Spd_get) */
    /* 0x2AA */ s16 Spd_base_y;
    /* 0x2AC */ s16 Spd_base_z;
    /* 0x2AE */ u16 Kage_ofs;
    /* 0x2B0 */ s16 climb_dir; /* the heading it set out on (Oma_Spl_updown_ck) */
    /* 0x2B2 */ u8 pad2B2[0x2B4 - 0x2B2];
    /* 0x2B4 */ u16 Poison_timer;
    /* 0x2B6 */ u8 Poison_down;
    /* 0x2B7 */ u8 pad2B7;
} PLAYER_WORK; /* size = 0x2B8 */

/* 0x14-byte records found by their byte at +2 (Ccut_serach): ROOM_WORK.pVcut's elements. */
typedef struct VCUT {
    /* 0x00 */ u8 Be_flg;
    /* 0x01 */ u8 nFloor; /* 0xFF: any */
    /* 0x02 */ u8 Fcut;   /* the cut this record belongs to */
    /* 0x03 */ u8 Tcut;   /* the cut to switch to inside Xz (Cut_check) */
    /* 0x04 */ s16 Xz[4][2]; /* a quad's x and z (Hit_ck_point4) */
} VCUT; /* size = 0x14 */

/* 0x20-byte records at ROOM_WORK.pRcut, picked by G.Cut_no. */
typedef struct RCUT {
    /* 0x00 */ u16 end_flg; /* 1: the last record (Set_room) */
    /* 0x02 */ u16 ViewR;
    /* 0x04 */ s32 View_p[3];
    /* 0x10 */ s32 View_r[3];
    /* 0x1C */ s32 pSp; /* -1: none (room_draw_pr2_images) */
} RCUT; /* size = 0x20 */

/* A cut's lights, ROOM_WORK.pLight's elements: three, and the ambient colour. */
typedef struct LIGHT_CUT_DATA {
    /* 0x00 */ u8 Mag;
    /* 0x01 */ u8 Mode[3];
    /* 0x04 */ u8 Col[3][3]; /* set by the scripts (Light_color_set2; index 3 is Ambient) */
    /* 0x0D */ u8 Ambient[3];
    /* 0x10 */ s16 Pos[3][3]; /* set by the scripts (Light_pos_set) */
    /* 0x22 */ u16 L[3];      /* each light's reach (light_build_room_lights divides by it) */
} LIGHT_CUT_DATA; /* size = 0x28 */

/* A zone of a floor of the room: what the ground is made of there. */
typedef struct FloorZone {
    /* 0x0 */ BOX rect;
    /* 0x8 */ u8 pad8;
    /* 0x9 */ u8 surface;
    /* 0xA */ s16 floor_no; /* & 0x7F: the floor; & 0x80: switched off (Flr_set) */
} FloorZone; /* size = 0xC */

/* The room's floor list. */
typedef struct RoomFloors {
    /* 0x0 */ s16 count;
    /* 0x2 */ FloorZone zones[1]; /* count zones */
} RoomFloors;

/* An x/z box: inside when (u16)(x - x0) < (u16)(x1 - x0), the same for z. */
typedef struct RoomArea {
    /* 0x0 */ u16 x0;
    /* 0x2 */ u16 z0;
    /* 0x4 */ u16 x1;
    /* 0x6 */ u16 z1;
    /* 0x8 */ u8 Dir_bit[2];
    /* 0xA */ u16 links; /* a bit per area, kara_rootck2's search */
} RoomArea;

/* Area i of ROOM_WORK.pBlock: halfwords, the count, a spare one, then six per area. */
#define ROOM_AREA(list, i) ((RoomArea *) ((list) + (i) * 6 + 2))

/* A 0xB0-byte element of ROOM_WORK.pOmodel: Obj_model_set hands element id's block to
   Om_init when its block.model is set. */
typedef struct RoomOmodel {
    /* 0x00 */ s32 unused0; /* Set_room clears it, nothing reads it */
    /* 0x04 */ u8 pad4[0x8 - 0x4];
    /* 0x08 */ DrawBlock block;
} RoomOmodel; /* size = 0xB0 */

/* The record G.pRoom points at. */
typedef struct ROOM_WORK {
    /* 0x00 */ u8 nSprite;
    /* 0x01 */ u8 nCut; /* the camera records in pRcut */
    /* 0x02 */ u8 nOmodel; /* Sce_model_init spins this many empty loops */
    /* 0x03 */ u8 nItem;
    /* 0x04 */ u8 nDoor;
    /* 0x05 */ u8 nRoom_at;
    /* 0x06 */ u8 Reverb_lv;
    /* 0x07 */ u8 nSprite_max;
    /* 0x08 */ u32 *pEdt0;
    /* 0x0C */ s32 pVh0;
    /* 0x10 */ s32 pVb0;
    /* 0x14 */ s32 padd0;
    /* 0x18 */ s32 padd1;
    /* 0x1C */ s32 pRbj_end;
    /* 0x20 */ SCA_DATA *pSca;
    /* 0x24 */ RCUT *pRcut;
    /* 0x28 */ VCUT *pVcut;
    /* 0x2C */ LIGHT_CUT_DATA *pLight;
    /* 0x30 */ RoomOmodel *pOmodel;
    /* 0x34 */ RoomFloors *pFloor;
    /* 0x38 */ u16 *pBlock;
    /* 0x3C */ u8 *pMessage;
    /* 0x40 */ u8 *pMessage_sub;
    /* 0x44 */ s32 pScrl;
    /* 0x48 */ s16 *pScdx;
    /* 0x4C */ s16 *pScd;
    /* 0x50 */ s32 *pEsp_hed;
    /* 0x54 */ s32 pEsp_end;
    /* 0x58 */ u32 *pEsp_tim;
    /* 0x5C */ u32 *pEsp_tim_end;
    /* 0x60 */ u32 *pRbj; /* where room_load_anim_file loaded the room's file */
    /* 0x64 */ u8 pad64[4];
    /* 0x68 */ RCUT Cut[1]; /* picked by G.Cut_no */
} ROOM_WORK; /* size = 0x88 */

/* The head of the cartridge's SRAM (sram_read_or_format): the saves follow. */
typedef struct SramHeader {
    /* 0x0 */ s32 magic; /* 'BIO2' */
    /* 0x4 */ s32 flags; /* SRAM_SCENARIO_B_DONE */
} SramHeader; /* size = 0x8 */

/* A 4-byte record of G.Item_work. */
typedef struct ITEM_WORK {
    /* 0x0 */ u8 Id; /* read with lbu by Search_item_id */
    /* 0x1 */ u8 Num; /* how many; Card_access takes one ink ribbon off for a save */
    /* 0x2 */ u8 Size;
    /* 0x3 */ u8 dummy;
} ITEM_WORK;

/* An Item_work (eleven entries), for copying it whole by words. */
typedef struct ItemWords {
    s32 w[11];
} ItemWords;

/* An area of the room (Sce_aot): its handler, what sets it off, then a rect or a
   quad and the handler's data. */
typedef struct SCE_AOT {
    /* 0x0 */ u8 Id; /* the handler in Sce_at_jump_tbl */
    /* 0x1 */ u8 Type; /* 0x80: a quad, not a rect; 0x40/0x20: the object's point / the point ahead */
    /* 0x2 */ u8 nFloor; /* 0x80: any, else it must equal the object's nFloor */
    /* 0x3 */ u8 Super; /* 0x80: moves with an object, 0x40: of pEnemy, not Ob_model; & 0x3F: which */
    /* 0x4 */ u16 v[8]; /* a rect's X, Z, W, D or four corners; then the handler's own data */
} SCE_AOT;

/* An item's area: its data, after the rect or the quad. */
typedef struct SceItemData {
    /* 0x0 */ u16 get_id;
    /* 0x2 */ u16 count;
    /* 0x4 */ u16 taken_flag;
    /* 0x6 */ u8 model_no;
    /* 0x7 */ u8 flags;
} SceItemData;

/* The item of a rect area. */
#define AOT_ITEM(p) ((SceItemData *)&(p)->v[4])

/* A door's data, handed to Sce_Door; Set_door places the player from it. */
typedef struct IN_DOOR_WORK {
    /* 0x00 */ u16 Next_pos_x; /* x */
    /* 0x02 */ u16 Next_pos_y; /* y */
    /* 0x04 */ u16 Next_pos_z; /* z */
    /* 0x06 */ u16 Next_cdir_y; /* the heading */
    /* 0x08 */ u8 Next_stage;
    /* 0x09 */ u8 Next_room;
    /* 0x0A */ u8 Next_cut;
    /* 0x0B */ u8 Next_nfloor;
    /* 0x0C */ u8 Dtex_type; /* the door's kind: indexes gDoorModelFiles (Door_init) */
    /* 0x0D */ u8 Door_type;
    /* 0x0E */ u8 Knock_type;
    /* 0x0F */ u8 Key_id; /* 0x80: locked, & 0x3F: its bit in the flags */
    /* 0x10 */ u8 Key_type; /* the item that opens it; 0xFE: none, the first use sets its bit; 0xFF: never */
} IN_DOOR_WORK;

typedef struct EM_BIN_INFO {
    /* 0x0 */ u16 Id; /* a kind */
    /* 0x2 */ u16 Use;
} EM_BIN_INFO;

/* A PlayStation memory card file's first block: its title, its icon's colours and pictures. */
typedef struct _CARD {
    /* 0x000 */ u8 magic[2];
    /* 0x002 */ u8 type;
    /* 0x003 */ u8 blockEntry; /* how many blocks of 0x2000 bytes the file takes */
    /* 0x004 */ u8 title[64];
    /* 0x044 */ u8 reserve[28];
    /* 0x060 */ u8 clut[32];
    /* 0x080 */ u8 icon[3][128];
} _CARD; /* size = 0x200 */

/* What a save holds: G from Save_data_head to its end, the members as there. */
typedef struct SAVE_DATA {
    /* 0x000 */ s32 Game_play_time;
    /* 0x004 */ s32 Front_play_time;
    /* 0x008 */ u8 Max_item_num;
    /* 0x009 */ u8 Stereo;
    /* 0x00A */ u8 Pl_id;
    /* 0x00B */ u8 Save_area;
    /* 0x00C */ u8 Vol_Se;
    /* 0x00D */ u8 Vol_Bgm;
    /* 0x00E */ u8 Key_idx;
    /* 0x00F */ u8 Pl_poison_down;
    /* 0x010 */ u16 Pl_poison_timer;
    /* 0x012 */ u16 Dummy16;
    /* 0x014 */ s32 Status_bak;
    /* 0x018 */ u8 Equip_id;
    /* 0x019 */ u8 Equip_no;
    /* 0x01A */ u16 Pl_life;
    /* 0x01C */ u16 Zonbi_cnt;
    /* 0x01E */ u16 Cure_cnt;
    /* 0x020 */ u16 Save_cnt;
    /* 0x022 */ s16 Pl_pos_x;
    /* 0x024 */ s16 Pl_pos_y;
    /* 0x026 */ s16 Pl_pos_z;
    /* 0x028 */ s32 Weapon_mugen;
    /* 0x02C */ u16 Bgm_tbl[0x8E];
    /* 0x148 */ s16 F_atari;
    /* 0x14A */ s16 U_atari;
    /* 0x14C */ s16 Use_id;
    /* 0x14E */ s16 Get_id;
    /* 0x150 */ s16 Sce_work[8];
    /* 0x160 */ s16 DSce_work[4];
    /* 0x168 */ s16 Sce_tmp_work[8];
    /* 0x178 */ s16 Stage_no;
    /* 0x17A */ s16 Room_no;
    /* 0x17C */ s16 Cut_no;
    /* 0x17E */ s16 Room_no_old;
    /* 0x180 */ s16 Cut_no_old;
    /* 0x182 */ u16 Sce_random;
    /* 0x184 */ u16 Player_life;
    /* 0x186 */ s16 Sce_timer;
    /* 0x188 */ s16 Change_player;
    /* 0x18A */ s16 Def_em_set;
    /* 0x18C */ s16 Def_aot_set;
    /* 0x18E */ u16 Count_down_timer;
    /* 0x190 */ u32 Scenario_flg[8];
    /* 0x1B0 */ u32 Common_flg[8];
    /* 0x1D0 */ u32 Room_flg[2];
    /* 0x1D8 */ u32 Enemy_flg[8];
    /* 0x1F8 */ u32 Enemy_flg2[8];
    /* 0x218 */ u32 Item_flg[8];
    /* 0x238 */ u32 Item_flg2[4];
    /* 0x248 */ u32 Item_c_flg[7];
    /* 0x264 */ u32 Map_o_flg;
    /* 0x268 */ u32 Map_flg[5];
    /* 0x27C */ u32 Map_c_flg[1];
    /* 0x280 */ u32 Map_i_flg;
    /* 0x284 */ u32 Pri_be_flg[16][4];
    /* 0x384 */ u32 File_flg;
    /* 0x388 */ u32 Zapping_flg[2];
    /* 0x390 */ u32 Key_flg[2];
    /* 0x398 */ ITEM_WORK Item_work[11];
    /* 0x3C4 */ ITEM_WORK Item_boxwork[64];
    /* 0x4C4 */ u8 File_tag_bk[24];
    /* 0x4DC */ u16 saved_cdir_y;
    /* 0x4DE */ u8 clear_count;
    /* 0x4DF */ u8 partner_flags;
    /* 0x4E0 */ s16 partner_life;
    /* 0x4E2 */ u8 options;
    /* 0x4E3 */ u8 file_list3[8];
    /* 0x4EB */ u8 file_list3_count;
} SAVE_DATA; /* size = 0x4EC */

/* G from Card_head to its end: what a save and each entry of the init table file hold. */
typedef struct SaveBlock {
    /* 0x000 */ _CARD Head;
    /* 0x200 */ SAVE_DATA Save_data;
} SaveBlock; /* size = 0x6EC */

/* G: the game's big state block (0x2196C bytes). 0x19A80-0x19D38 is the player
   object (G.Player; ENEMY_WORK's fields at +0x19A80), as the code addresses it through this
   symbol. */
typedef struct Global {
#ifdef __cplusplus
    Global(); /* main.cpp */
#endif
    /* 0x00000 */ u32 blood_color; /* an RGBA word: em22/em24 read its bytes with lbu/srl */
    /* 0x00004 */ s32 blood_color_inv; /* the blood's own colour (blood_color is taken away from the picture) */
    /* 0x00008 */ u8 pad8[0x10 - 0x8];
    /* 0x00010 */ Gfx task1_dl[4900]; /* the main display list (gfx_build_task1_dl) */
    /* 0x09930 */ Gfx task2_dl[6800]; /* list 1 branches here (gfx_build_task2_dl) */
    /* 0x16DB0 */ Gfx ot2_dl[650]; /* list 2 branches here */
    /* 0x18200 */ Gfx *task1_gdl; /* three display lists being built */
    /* 0x18204 */ Gfx *task2_gdl;
    /* 0x18208 */ Gfx *pOt2;
    /* 0x1820C */ Word pad1_raw; /* reset to 0xFFFF0000 (Init_global); b[2], b[3]: the pad update's */
    /* 0x18210 */ u8 pad1_stick_x; /* stick x, y: signed values kept in unsigned bytes */
    /* 0x18211 */ u8 pad1_stick_y;
    /* 0x18212 */ u8 pad18212[0x18230 - 0x18212];
    /* 0x18230 */ Word pad2_raw; /* reset to 0xFFFF0000 (Init_global); b[2], b[3]: the pad update's */
    /* 0x18234 */ s8 pad2_stick_x; /* the second pad's stick x, y */
    /* 0x18235 */ s8 pad2_stick_y;
    /* 0x18236 */ u8 pad18236[0x18254 - 0x18236];
    /* 0x18254 */ Word Padd; /* buttons held */
    /* 0x18258 */ Word Padd_trg; /* buttons pressed; the first pad's in the low half */
    /* 0x1825C */ u16 Padd1; /* buttons */
    /* 0x1825E */ u16 Padd1_trg;
    /* 0x18260 */ u16 Padd2;
    /* 0x18262 */ u16 Padd2_trg;
    /* 0x18264 */ s32 Key;
    /* 0x18268 */ s32 Key_trg;
    /* 0x1826C */ s32 Key_old;
    /* 0x18270 */ union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } Random; /* the random number generator's state (Rnd) */
    /* 0x18274 */ s32 pPl_emd_top; /* the player's parts and what follows them (Player_set) */
    /* 0x18278 */ s32 pPl_pac_top;
    /* 0x1827C */ ROOM_WORK *pRoom;
    /* 0x18280 */ s32 pFree_work_head;
    /* 0x18284 */ s32 pFree_work;
    /* 0x18288 */ ENEMY_WORK *pEm; /* the object being updated */
    /* 0x1828C */ ENEMY_WORK **ppEnemy_end; /* the end of the object list pEnemy */
    /* 0x18290 */ VCUT *Cccut;
    /* 0x18294 */ VCUT *Cccut_next; /* Ccut_serach's result */
    /* 0x18298 */ void (*pPldamage_Em[0x40])(ENEMY_WORK *, u32, u32); /* by pEnemy_ptr->Id - 0x10 */
    /* 0x18398 */ void (*pPldie_Em[0x40])(ENEMY_WORK *, u32, u32);
    /* 0x18498 */ s32 pBs_check_sum;
    /* 0x1849C */ u8 pad1849C[0x184A0 - 0x1849C];
    /* 0x184A0 */ s32 pOld_tim;
    /* 0x184A4 */ s32 pOld_tmd;
    /* 0x184A8 */ IN_DOOR_WORK *pSce_aot_on;
    /* 0x184AC */ s32 Sp_bak;
    /* 0x184B0 */ SCE_AOT *Sce_aot[32]; /* the room's areas, by id */
    /* 0x18530 */ SCE_AOT *pAot_data; /* the area being acted on */
    /* 0x18534 */ s32 Game_time_offset; /* the clock last read by Save_push */
    /* 0x18538 */ u8 Cbuf_id;
    /* 0x18539 */ u8 Sound_mode;
    /* 0x1853A */ u8 Bk_equip_no; /* St.Equip_item_no, saved by St_chenge_pl */
    /* 0x1853B */ u8 Bk_item_num; /* Max_item_num, saved */
    /* 0x1853C */ ITEM_WORK Bk_item_work[10]; /* Item_work, saved */
    /* 0x18564 */ KAGE_WORK Kage[50]; /* the shadows (Kage_work_set takes the first whose Be_flg is 0) */
    /* 0x199B4 */ s32 pFree;
    /* 0x199B8 */ SCA_DATA *pSca_hit_data[0x20]; /* up to 32 matches, NULL-ended (Sca_search) */
    /* 0x19A38 */ s32 Rbj_set_flg; /* a bit per entry of the room's animation file, top first (Replace_rdt);
                                        Sca_search's NULL after 32 matches lands on it */
    /* 0x19A3C */ s32 System_flg;
    /* 0x19A40 */ u8 Window_no;
    /* 0x19A41 */ u8 Mirror_flg;
    /* 0x19A42 */ s16 Mirror_pos; /* the mirror line on axis Mirror_flg (Mirror_view) */
    /* 0x19A44 */ s16 Mirror_max; /* with Mirror_min, the range Mirror_in_view tests */
    /* 0x19A46 */ s16 Mirror_min;
    /* 0x19A48 */ u8 Save_cursor; /* the save slot under the cursor, and the scroll in its top four bits */
    /* 0x19A49 */ u8 pad19A49;
    /* 0x19A4A */ u8 scenario; /* picks Snd_sys_core_set's first argument (Title_game_init) */
    /* 0x19A4B */ u8 demo_no; /* which demo plays next (Title_main_select) */
    /* 0x19A4C */ Vec3i Wep_hit_pos;
    /* 0x19A58 */ s32 Wep_hit_pad; /* the word after Wep_hit_pos; nothing uses it by name */
    /* 0x19A5C */ s32 Status_flg; /* flags */
    /* 0x19A60 */ s32 Stop_flg;
    /* 0x19A64 */ s32 Use_flg[4];
    /* 0x19A74 */ s8 Ctpage; /* the texture page and palette in use; often set as one halfword */
    /* 0x19A75 */ s8 Cclut;
    /* 0x19A76 */ u8 Enemy_num; /* the enemies alive */
    /* 0x19A77 */ u8 pad19A77;
    /* 0x19A78 */ u16 Room_enemy_flg; /* with Room_player_flg also read and written as one word */
    /* 0x19A7A */ u16 Room_player_flg;
    /* 0x19A7C */ u8 pad19A7C[0x19A80 - 0x19A7C];
    /* 0x19A80 */ PLAYER_WORK Player;
    /* 0x19D38 */ ENEMY_WORK *pEnemy[34]; /* the objects, up to ppEnemy_end; the player first */
    /* per kind - 0x10; the helpers' (0x40 up) are all set to Spl by Spl_set */
    /* 0x19DC0 */ void (*Em_move_tbl[96])(ENEMY_WORK *pEm);
    /* 0x19F40 */ void (*Em_ov_mtbl[2][0x60])(ENEMY_WORK *); /* per slot of Em_bin_info, per kind - 0x10 */
    /* 0x1A240 */ EM_BIN_INFO Em_bin_info[2];
    /* 0x1A248 */ ENEMY_WORK Ob_model[0x20]; /* the objects (G.Ob_model); cleared by Sce_model_init */
    /* 0x20F48 */ ENEMY_WORK *pObj_work_end; /* the end of the array G.Ob_model */
    /* 0x20F4C */ s16 Root_rot;
    /* 0x20F4E */ s16 Root_area_no;
    /* 0x20F50 */ s16 Root_dest_x;
    /* 0x20F52 */ s16 Root_dest_z;
    /* 0x20F54 */ u8 nSce_aot;
    /* 0x20F55 */ u8 Get_item_id;
    /* 0x20F56 */ u16 Pdemo_cnt;
    /* 0x20F58 */ u8 Up_event_no; /* cleared by Computer_exit */
    /* 0x20F59 */ u8 Up_eve_rtn;
    /* 0x20F5A */ u8 Up_key_rtn;
    /* 0x20F5B */ u8 Up_wnd_rtn; /* set while Computer_exit waits */
    /* 0x20F5C */ u16 Movie_Isrgb24;
    /* 0x20F5E */ u8 Movie_id;
    /* 0x20F5F */ u8 Ibox_Futa_no;
    /* 0x20F60 */ s16 Light3_pos_x;
    /* 0x20F62 */ s16 Light3_pos_y;
    /* 0x20F64 */ s16 Light3_pos_z;
    /* 0x20F66 */ u16 Light3_L;
    /* 0x20F68 */ u8 Light3_col[4];
    /* 0x20F6C */ u8 Memcard_rtn;
    /* 0x20F6D */ u8 Front_func_rtn;
    /* 0x20F6E */ u8 Back_func_rtn;
    /* 0x20F6F */ u8 Em_se_set_no;
    /* 0x20F70 */ u8 Em_default[0x21270 - 0x20F70]; /* an empty object: every free slot of pEnemy points at it */
    /* 0x21270 */ s16 Scrl_y;
    /* 0x21272 */ s16 Scrl_flg;
    /* 0x21274 */ void (*Front_func)(void);
    /* 0x21278 */ void (*Back_func)(void); /* Save_entrance or Item_box_entrance */
    /* 0x2127C */ u8 Font_type;
    /* 0x2127D */ u8 Dummy8_3[3];
    /* 0x21280 */ _CARD Card_head; /* the save file's header; a save copies from here to the end of G */
    /* 0x21480 */ u32 Save_data_head[0];
    /* 0x21480 */ s32 Game_play_time; /* Save_push adds the time since Game_time_offset */
    /* 0x21484 */ s32 Front_play_time;
    /* 0x21488 */ u8 Max_item_num; /* entries in Item_work */
    /* 0x21489 */ u8 Stereo; /* Load_pop restores 0x21489-0x2149B into the game */
    /* 0x2148A */ u8 Pl_id;
    /* 0x2148B */ u8 Save_area;
    /* 0x2148C */ u8 Vol_Se;
    /* 0x2148D */ u8 Vol_Bgm;
    /* 0x2148E */ u8 Key_idx;
    /* 0x2148F */ u8 Pl_poison_down;
    /* 0x21490 */ u16 Pl_poison_timer;
    /* 0x21492 */ u16 Dummy16;
    /* 0x21494 */ s32 Status_bak;
    /* 0x21498 */ u8 Equip_id;
    /* 0x21499 */ u8 Equip_no;
    /* 0x2149A */ u16 Pl_life;
    /* 0x2149C */ u16 Zonbi_cnt;
    /* 0x2149E */ u16 Cure_cnt; /* counted up by St_com_use_equip */
    /* 0x214A0 */ u16 Save_cnt;
    /* 0x214A2 */ s16 Pl_pos_x; /* a saved position (Title_game_init) */
    /* 0x214A4 */ s16 Pl_pos_y;
    /* 0x214A6 */ s16 Pl_pos_z;
    /* 0x214A8 */ s32 Weapon_mugen; /* bit 0: set from the options screen (Config_padd_con) */
    /* 0x214AC */ u16 Bgm_tbl[0x8E];
    /* 0x215C8 */ s16 F_atari;
    /* 0x215CA */ s16 U_atari;
    /* 0x215CC */ s16 Use_id;
    /* 0x215CE */ s16 Get_id;
    /* 0x215D0 */ s16 Sce_work[8];
    /* 0x215E0 */ s16 DSce_work[4]; /* the door scene's (Door_init); [3] 0x32 and 0x34: its captions (Door_move) */
    /* 0x215E8 */ s16 Sce_tmp_work[8];
    /* 0x215F8 */ s16 Stage_no; /* with Room_no also read and written as one word */
    /* 0x215FA */ s16 Room_no;
    /* 0x215FC */ s16 Cut_no; /* the current camera cut */
    /* 0x215FE */ s16 Room_no_old; /* reset to -1 with Cut_no_old (Init_global) */
    /* 0x21600 */ s16 Cut_no_old; /* the cut before it (set_camera_cut) */
    /* 0x21602 */ u16 Sce_random;
    /* 0x21604 */ u16 Player_life;
    /* 0x21606 */ s16 Sce_timer;
    /* 0x21608 */ s16 Change_player; /* the player's kind (Player_set) */
    /* 0x2160A */ s16 Def_em_set;
    /* 0x2160C */ s16 Def_aot_set;
    /* 0x2160E */ u16 Count_down_timer; /* a clock, in seconds; read as an s16 */
    /* 0x21610 */ u32 Scenario_flg[8]; /* the flag banks: bits by Flg_ck, Flg_on and Flg_addr */
    /* 0x21630 */ u32 Common_flg[8];
    /* 0x21650 */ u32 Room_flg[2];
    /* 0x21658 */ u32 Enemy_flg[8];
    /* 0x21678 */ u32 Enemy_flg2[8];
    /* 0x21698 */ u32 Item_flg[8];
    /* 0x216B8 */ u32 Item_flg2[4];
    /* 0x216C8 */ u32 Item_c_flg[7];
    /* 0x216E4 */ u32 Map_o_flg;
    /* 0x216E8 */ u32 Map_flg[5];
    /* 0x216FC */ u32 Map_c_flg[1];
    /* 0x21700 */ u32 Map_i_flg;
    /* 0x21704 */ u32 Pri_be_flg[16][4];
    /* 0x21804 */ u32 File_flg;
    /* 0x21808 */ u32 Zapping_flg[2];
    /* 0x21810 */ u32 Key_flg[2];
    /* 0x21818 */ ITEM_WORK Item_work[11]; /* counted by Max_item_num,
                                            which runs on into Item_boxwork */
    /* 0x21844 */ ITEM_WORK Item_boxwork[64]; /* indexed & 0x3F by St_select_item_m */
    /* 0x21944 */ u8 File_tag_bk[24]; /* lists 0-2 of the file menu (St_menu0_file), 8 each, read flat
                                      as [row * 8 + col]; 0xFF: empty */
    /* 0x2195C */ u16 saved_cdir_y;
    /* 0x2195E */ u8 clear_count;
    /* 0x2195F */ u8 partner_flags;
    /* 0x21960 */ s16 partner_life;
    /* 0x21962 */ u8 options; /* two nibbles: item_random_seed_save_or_restore */
    /* 0x21963 */ u8 file_list3[8]; /* list 3, two 4-bit entries a byte */
    /* 0x2196B */ u8 file_list3_count; /* list 3's count, 0xFF: empty */
} Global; /* size = 0x2196C */

#endif
