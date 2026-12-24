#include "common.h"
#include "items.h"
#include "status.h"

/* The items: what each one combines with, and its counts and names. */

ItemMix Mix_nodata[1] = { { ITEM_NONE, 0, ITEM_NONE, 0 } };

ItemMix Mix_beretta[] = {
    { ITEM_H_GUN_BULLETS, 5, ITEM_HAND_GUN_VP70, -1 },
    { ITEM_H_GUN_PARTS, 4, ITEM_C_HAND_GUN, 0 },
};

ItemMix Mix_magnam[] = {
    { ITEM_M_BULLETS, 5, ITEM_MAGNUM, -1 },
    { ITEM_MAGNUM_PARTS, 4, ITEM_C_MAGNUM, 1 },
};

ItemMix Mix_shotgun[] = {
    { ITEM_SHOTGUN_SHELLS, 5, ITEM_SHOTGUN, -1 },
    { ITEM_SHOTGUN_PARTS, 4, ITEM_C_SHOTGUN, 2 },
};

ItemMix Mix_machinegun[] = {
    { ITEM_MG_BULLETS, 5, ITEM_S_MACHINE_GUN, -1 },
};

ItemMix Mix_fire[] = {
    { ITEM_FUEL, 5, ITEM_FLAMETHROWER, -1 },
};

ItemMix Mix_bowgun[] = {
    { ITEM_BOW_GUN_BOLTS, 5, ITEM_BOW_GUN, -1 },
};

ItemMix Mix_g_n[] = {
    { ITEM_G_ROUNDS, 5, ITEM_G_LAUNCHER_GRENADE, -1 },
    { ITEM_FLAME_ROUNDS, 7, ITEM_G_LAUNCHER_GRENADE, 3 },
    { ITEM_ACID_ROUNDS, 7, ITEM_G_LAUNCHER_GRENADE, 3 },
};

ItemMix Mix_g_f[] = {
    { ITEM_FLAME_ROUNDS, 5, ITEM_G_LAUNCHER_FLAME, -1 },
    { ITEM_G_ROUNDS, 7, ITEM_G_LAUNCHER_FLAME, 4 },
    { ITEM_ACID_ROUNDS, 7, ITEM_G_LAUNCHER_FLAME, 4 },
};

ItemMix Mix_g_a[] = {
    { ITEM_ACID_ROUNDS, 5, ITEM_G_LAUNCHER_ACID, -1 },
    { ITEM_G_ROUNDS, 7, ITEM_G_LAUNCHER_ACID, 5 },
    { ITEM_FLAME_ROUNDS, 7, ITEM_G_LAUNCHER_ACID, 5 },
};

ItemMix Mix_spark[] = {
    { ITEM_S_SHOT_BULLETS, 5, ITEM_SPARK_SHOT, -1 },
};

ItemMix Mix_bullet[] = {
    { ITEM_HAND_GUN_VP70, 6, ITEM_HAND_GUN_VP70, -1 },
    { ITEM_HAND_GUN_BROWNING, 6, ITEM_HAND_GUN_BROWNING, -1 },
    { ITEM_C_HAND_GUN, 6, ITEM_C_HAND_GUN, -1 },
    { ITEM_COLT_SAA, 6, ITEM_COLT_SAA, -1 },
    { ITEM_H_GUN_BULLETS, 5, ITEM_H_GUN_BULLETS, -1 },
};

ItemMix Mix_dot380[] = {
    { ITEM_S_MACHINE_GUN, 6, ITEM_S_MACHINE_GUN, -1 },
    { ITEM_MG_BULLETS, 5, ITEM_MG_BULLETS, -1 },
};

ItemMix Mix_shot_dan[] = {
    { ITEM_SHOTGUN, 6, ITEM_SHOTGUN, -1 },
    { ITEM_C_SHOTGUN, 6, ITEM_C_SHOTGUN, -1 },
    { ITEM_SHOTGUN_SHELLS, 5, ITEM_SHOTGUN_SHELLS, -1 },
};

ItemMix Mix_arrow[] = {
    { ITEM_BOW_GUN, 6, ITEM_BOW_GUN, -1 },
    { ITEM_BOW_GUN_BOLTS, 5, ITEM_BOW_GUN_BOLTS, -1 },
};

ItemMix Mix_mag_dan[] = {
    { ITEM_MAGNUM, 6, ITEM_MAGNUM, -1 },
    { ITEM_C_MAGNUM, 6, ITEM_C_MAGNUM, -1 },
    { ITEM_M_BULLETS, 5, ITEM_M_BULLETS, -1 },
};

ItemMix Mix_nen[] = {
    { ITEM_FLAMETHROWER, 6, ITEM_FLAMETHROWER, -1 },
    { ITEM_FUEL, 5, ITEM_FUEL, -1 },
};

ItemMix Mix_battley[] = {
    { ITEM_SPARK_SHOT, 6, ITEM_SPARK_SHOT, -1 },
    { ITEM_S_SHOT_BULLETS, 5, ITEM_S_SHOT_BULLETS, -1 },
};

ItemMix Mix_g_normal[] = {
    { ITEM_G_LAUNCHER_GRENADE, 6, ITEM_G_LAUNCHER_GRENADE, -1 },
    { ITEM_G_LAUNCHER_FLAME, 8, ITEM_G_LAUNCHER_GRENADE, 4 },
    { ITEM_G_LAUNCHER_ACID, 8, ITEM_G_LAUNCHER_GRENADE, 5 },
    { ITEM_G_ROUNDS, 5, ITEM_G_ROUNDS, -1 },
    { ITEM_CHEMICAL_FR_W09, 9, ITEM_G_LAUNCHER_FLAME, 4 },
    { ITEM_CHEMICAL_AC_W24, 9, ITEM_G_LAUNCHER_ACID, 5 },
};

ItemMix Mix_g_fire[] = {
    { ITEM_G_LAUNCHER_FLAME, 6, ITEM_G_LAUNCHER_FLAME, -1 },
    { ITEM_G_LAUNCHER_GRENADE, 8, ITEM_G_LAUNCHER_FLAME, 3 },
    { ITEM_G_LAUNCHER_ACID, 8, ITEM_G_LAUNCHER_FLAME, 5 },
    { ITEM_FLAME_ROUNDS, 5, ITEM_FLAME_ROUNDS, -1 },
};

ItemMix Mix_g_acid[] = {
    { ITEM_G_LAUNCHER_ACID, 6, ITEM_G_LAUNCHER_ACID, -1 },
    { ITEM_G_LAUNCHER_GRENADE, 8, ITEM_G_LAUNCHER_ACID, 3 },
    { ITEM_G_LAUNCHER_FLAME, 8, ITEM_G_LAUNCHER_ACID, 4 },
    { ITEM_ACID_ROUNDS, 5, ITEM_ACID_ROUNDS, -1 },
};

ItemMix Mix_ink_ribbon[] = {
    { ITEM_INK_RIBBON, 5, ITEM_INK_RIBBON, -1 },
};

ItemMix Mix_parts_a[] = {
    { ITEM_HAND_GUN_VP70, 4, ITEM_C_HAND_GUN, 0 },
};

ItemMix Mix_parts_b[] = {
    { ITEM_MAGNUM, 4, ITEM_C_MAGNUM, 1 },
};

ItemMix Mix_parts_c[] = {
    { ITEM_SHOTGUN, 4, ITEM_C_SHOTGUN, 2 },
};

ItemMix Mix_m_a[] = {
    { ITEM_G_ROUNDS, 0xA, ITEM_FLAME_ROUNDS, 4 },
};

ItemMix Mix_m_b[] = {
    { ITEM_G_ROUNDS, 0xA, ITEM_ACID_ROUNDS, 5 },
};

ItemMix Mix_g[] = {
    { ITEM_RED_HERB, 0xB, ITEM_MIXED_HERB_GR, 8 },
    { ITEM_GREEN_HERB, 0xB, ITEM_MIXED_HERB_GG, 9 },
    { 0x28, 0xB, 0x2B, 0xA },
    { 0x29, 0xB, 0x2C, 0xB },
    { 0x2B, 0xB, 0x2D, 0xC },
};

ItemMix Mix_r[] = {
    { ITEM_GREEN_HERB, 0xB, ITEM_MIXED_HERB_GR, 8 },
    { 0x2B, 0xB, 0x2E, 0xD },
};

ItemMix Mix_b[] = {
    { 0x26, 0xB, 0x2B, 0xA },
    { 0x2A, 0xB, 0x2E, 0xD },
    { 0x29, 0xB, 0x2D, 0xC },
};

ItemMix Mix_gr[] = {
    { 0x28, 0xB, 0x2E, 0xD },
};

ItemMix Mix_gg[] = {
    { 0x28, 0xB, 0x2D, 0xC },
    { 0x26, 0xB, 0x2C, 0xB },
};

ItemMix Mix_gb[] = {
    { 0x27, 0xB, 0x2E, 0xD },
    { 0x26, 0xB, 0x2D, 0xC },
};

ItemMix Mix_p_bomb[] = {
    { ITEM_DETONATOR, 4, ITEM_BOMB_AND_DETONATOR, 6 },
};

ItemMix Mix_fuse[] = {
    { ITEM_PLASTIC_BOMB, 4, ITEM_BOMB_AND_DETONATOR, 6 },
};

ItemMix Mix_Jaguar_a[] = {
    { ITEM_BLUE_STONE_B, 4, ITEM_JAGUAR_STONE, 7 },
};

ItemMix Mix_Jaguar_b[] = {
    { ITEM_BLUE_STONE_A, 4, ITEM_JAGUAR_STONE, 7 },
};

ITEM_DATA Item_data_tbl[] = {
    { 0, 0, 4, 0, Mix_nodata }, /* ITEM_NONE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_KNIFE */
    { 0x12, 0, 0, 2, Mix_beretta }, /* ITEM_HAND_GUN_VP70 */
    { 0xD, 0, 0, 1, Mix_beretta }, /* ITEM_HAND_GUN_BROWNING */
    { 0x12, 0, 0, 1, Mix_beretta }, /* ITEM_C_HAND_GUN */
    { 8, 0, 0, 2, Mix_magnam }, /* ITEM_MAGNUM */
    { 8, 0, 0, 1, Mix_magnam }, /* ITEM_C_MAGNUM */
    { 5, 0, 0, 2, Mix_shotgun }, /* ITEM_SHOTGUN */
    { 7, 0, 0, 1, Mix_shotgun }, /* ITEM_C_SHOTGUN */
    { 0xFA, 0, 3, 3, Mix_g_n }, /* ITEM_G_LAUNCHER_GRENADE */
    { 0xFA, 0, 1, 3, Mix_g_f }, /* ITEM_G_LAUNCHER_FLAME */
    { 0xFA, 0, 2, 3, Mix_g_a }, /* ITEM_G_LAUNCHER_ACID */
    { 0x12, 0, 0, 1, Mix_bowgun }, /* ITEM_BOW_GUN */
    { 6, 0, 0, 1, Mix_beretta }, /* ITEM_COLT_SAA */
    { 0x64, 0, 0x80, 1, Mix_spark }, /* ITEM_SPARK_SHOT */
    { 0x64, 0, 0x80, 1, Mix_machinegun }, /* ITEM_S_MACHINE_GUN */
    { 0x64, 0, 0x81, 1, Mix_fire }, /* ITEM_FLAMETHROWER */
    { 4, 0, 0, 0, Mix_nodata }, /* ITEM_R_LAUNCHER */
    { 0x64, 0, 0x80, 0, Mix_nodata }, /* ITEM_GATLING_GUN */
    { 0x64, 0, 0x80, 0, Mix_nodata }, /* ITEM_MACHINE_GUN */
    { 0xFA, 0, 3, 5, Mix_bullet }, /* ITEM_H_GUN_BULLETS */
    { 0xFA, 0, 3, 3, Mix_shot_dan }, /* ITEM_SHOTGUN_SHELLS */
    { 0xFA, 0, 3, 3, Mix_mag_dan }, /* ITEM_M_BULLETS */
    { 0x64, 0, 0x81, 2, Mix_nen }, /* ITEM_FUEL */
    { 0xFA, 0, 3, 6, Mix_g_normal }, /* ITEM_G_ROUNDS */
    { 0xFA, 0, 1, 4, Mix_g_fire }, /* ITEM_FLAME_ROUNDS */
    { 0xFA, 0, 2, 4, Mix_g_acid }, /* ITEM_ACID_ROUNDS */
    { 0x64, 0, 0x83, 2, Mix_dot380 }, /* ITEM_MG_BULLETS */
    { 0x64, 0, 0x83, 2, Mix_battley }, /* ITEM_S_SHOT_BULLETS */
    { 0xF0, 0, 3, 2, Mix_arrow }, /* ITEM_BOW_GUN_BOLTS */
    { 0xFA, 0, 0, 1, Mix_ink_ribbon }, /* ITEM_INK_RIBBON */
    { 0xFA, 0, 0, 0, Mix_nodata }, /* ITEM_SMALL_KEY */
    { 1, 0, 4, 1, Mix_parts_a }, /* ITEM_H_GUN_PARTS */
    { 1, 0, 4, 1, Mix_parts_b }, /* ITEM_MAGNUM_PARTS */
    { 1, 0, 4, 1, Mix_parts_c }, /* ITEM_SHOTGUN_PARTS */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_F_AID_SPRAY */
    { 1, 0, 4, 1, Mix_m_a }, /* ITEM_CHEMICAL_FR_W09 */
    { 1, 0, 4, 1, Mix_m_b }, /* ITEM_CHEMICAL_AC_W24 */
    { 1, 0, 4, 5, Mix_g }, /* ITEM_GREEN_HERB */
    { 1, 0, 4, 2, Mix_r }, /* ITEM_RED_HERB */
    { 1, 0, 4, 3, Mix_b }, /* ITEM_BLUE_HERB */
    { 1, 0, 4, 2, Mix_gg }, /* ITEM_MIXED_HERB_GG */
    { 1, 0, 4, 1, Mix_gr }, /* ITEM_MIXED_HERB_GR */
    { 1, 0, 4, 2, Mix_gb }, /* ITEM_MIXED_HERB_GB */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_MIXED_HERB_GGG */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_MIXED_HERB_GGB */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_MIXED_HERB_GRB */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_LIGHTER */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_LOCKPICK */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_PICTURE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_VALVE_HANDLE */
    { 1, 6, 4, 0, Mix_nodata }, /* ITEM_RED_JEWEL */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_RED_CARD_KEY */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_BLUE_CARD_KEY */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_SERPENT_STONE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_JAGUAR_STONE */
    { 1, 0, 4, 1, Mix_Jaguar_a }, /* ITEM_BLUE_STONE_A */
    { 1, 0, 4, 1, Mix_Jaguar_b }, /* ITEM_BLUE_STONE_B */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_EAGLE_STONE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_BISHOP_PLUG */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_ROOK_PLUG */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_KNIGHT_PLUG */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_KING_PLUG */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_W_BOX_KEY */
    { 1, 0, 4, 1, Mix_fuse }, /* ITEM_DETONATOR */
    { 1, 0, 4, 1, Mix_p_bomb }, /* ITEM_PLASTIC_BOMB */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_BOMB_AND_DETONATOR */
    { 1, 7, 4, 0, Mix_nodata }, /* ITEM_CRANK */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_FILM_A */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_FILM_B */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_FILM_C */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_UNICORN_MEDAL */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_EAGLE_MEDAL */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_WOLF_MEDAL */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_G_COGWHEEL */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_MANHOLE_OPENER */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_MAIN_FUSE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_FUSE_CASE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_VACCINE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_VACCINE_CART */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_FILM_D */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_BASE_VACCINE */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_G_VIRUS */
    { 1, 0xA, 4, 0, Mix_nodata }, /* ITEM_SPECIAL_KEY */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_JOINT_S_PLUG */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_JOINT_N_PLUG */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_CORD */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_FILM_E */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_CABIN_KEY */
    { 1, 1, 4, 0, Mix_nodata }, /* ITEM_PRECINCT_KEY_SPADE */
    { 1, 2, 4, 0, Mix_nodata }, /* ITEM_PRECINCT_KEY_DIAMOND */
    { 1, 4, 4, 0, Mix_nodata }, /* ITEM_PRECINCT_KEY_HEART */
    { 1, 5, 4, 0, Mix_nodata }, /* ITEM_PRECINCT_KEY_CLUB */
    { 1, 8, 4, 0, Mix_nodata }, /* ITEM_C_PANEL_KEY_D */
    { 1, 9, 4, 0, Mix_nodata }, /* ITEM_C_PANEL_KEY_U */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_P_ROOM_KEY */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_MO_DISK */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_LAB_CARD_KEY */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_MASTER_KEY */
    { 1, 0, 4, 0, Mix_nodata }, /* ITEM_PLATFORM_KEY */
    { 1, 0, 4, 0, Mix_nodata },
};

FilePages File_data[] = {
    { 5, 0x70 },
    { 5, 0x50 },
    { 1, 0x50 },
    { 2, 0x50 },
    { 9, 0x50 },
    { 9, 0x50 },
    { 9, 0x50 },
    { 6, 0x70 },
    { 4, 0x70 },
    { 4, 0x50 },
    { 1, 0x80 },
    { 1, 0x90 },
    { 2, 0x90 },
    { 1, 0x90 },
    { 3, 0x70 },
    { 8, 0x50 },
    { 6, 0x50 },
    { 9, 0x50 },
    { 5, 0x50 },
    { 0, 0x90 },
    { 6, 0x50 },
    { 5, 0x50 },
    { 4, 0x50 },
    { 2, 0x50 },
    { 2, 0x50 },
};

FilePages gExFileData[] = {
    { 3, 0x70 },
    { 3, 0x70 },
    { 2, 0x70 },
    { 3, 0x70 },
    { 4, 0x70 },
    { 5, 0x70 },
    { 4, 0x70 },
    { 3, 0x70 },
    { 4, 0x70 },
    { 2, 0x70 },
    { 3, 0x70 },
    { 2, 0x70 },
    { 3, 0x70 },
    { 8, 0x70 },
    { 5, 0x70 },
    { 3, 0x50 },
};

MAP_DATA Map_stage1_0[] = {
    { 0, 0x30, 0x6D, 0x56, 105, 27, 86, 99, 0, 0, 0, 0 },
    { 0xA8, 0x80, 0x19, 0x21, 81, 79, 71, 112, 1, 0, 0, 0 },
    { 0x90, 0x10, 0x26, 0x50, 81, 112, 75, 216, 2, 0, 0, 0 },
    { 0, 0x90, 0x7D, 0x29, 169, 164, 165, 201, 3, 0, 0, 0 },
    { 0x98, 0xA8, 0x2B, 0x49, 40, 119, 33, 189, 0x18, 0, 0, 0 },
    { 0, 0xC8, 0x42, 0x1A, 43, 191, -2, 216, 0x19, 0, 0, 0 },
    { 0xC8, 0x80, 0x30, 0xC, 91, 191, 45, 252, 0x1A, 0, 0, 0 },
    { 0x48, 0xC8, 0x48, 0x1C, 120, 191, 85, 215, 0x1B, 0, 0, 0 },
};

MAP_DATA Map_stage1_1[] = {
    { 0, 0x48, 0x7E, 0x1E, 61, 67, 54, 91, 4, 0, 0, 0 },
    { 0, 0x20, 0x5D, 0x26, 107, 95, 85, 128, 5, 0, 0, 0 },
    { 0x80, 0x10, 0x18, 0x14, 199, 95, 193, 166, 6, 0, 0, 0 },
    { 0xA0, 0x10, 0x31, 0x4A, 223, 95, 192, 164, 7, 0, 0, 0 },
};

MAP_DATA Map_stage1_2[] = {
    { 0x90, 0x38, 0x36, 0x39, 227, 75, 219, 130, 8, 0, 0, 0 },
    { 0x80, 0x78, 0x3D, 0x3D, 216, 108, 209, 165, 9, 0, 0, 0 },
    { 0xC8, 0x68, 0x21, 0x63, 207, 70, 201, 163, 0xA, 1, 0, 0 },
    { 0x80, 0x10, 0x18, 0x20, 216, 128, 208, 157, 0xB, 0, 0, 0 },
    { 0, 0x58, 0x50, 0x2D, 41, 73, 34, 135, 0xC, 0, 0, 0 },
    { 0x28, 0x20, 0x29, 0x28, 180, 104, 173, 141, 0xD, 0, 1, 0 },
    { 0xE8, 0x38, 0x16, 0x20, 186, 112, 179, 139, 0xE, 0, 1, 0 },
    { 0xD0, 0x10, 0x1D, 0x1A, 179, 143, 173, 164, 0xF, 0, 0, 0 },
    { 0x28, 0x88, 0x54, 0x5A, 100, 77, 113, 163, 0x10, 0, 0, 0 },
    { 0x58, 0x38, 0x30, 0x25, 72, 106, 65, 138, 0x12, 0, 0, 0 },
    { 0xA0, 0xC0, 0x21, 0x3D, 64, 106, 59, 162, 0x13, 0, 0, 0 },
    { 0, 0x88, 0x23, 0x3A, 31, 109, 28, 162, 0x14, 0, 0, 0 },
    { 0xC8, 0x38, 0x18, 0x28, 42, 118, 34, 154, 0x15, 0, 0, 0 },
    { 0x80, 0xC0, 0x1F, 0x12, 248, 151, 242, 165, 0x81, 0, 0, 0 },
    { 0xA0, 0x10, 0x30, 0x1D, 179, 75, 172, 100, 0x39, 2, 1, 0 },
};

MAP_DATA Map_stage1_3[] = {
    { 0, 0x20, 7, 0x5A, 168, 75, 161, 161, 0x17, 0, 0, 0 },
    { 0x40, 0x20, 0x14, 0x1F, 150, 139, 144, 160, 0x11, 0, 0, 0 },
    { 8, 0x20, 0x33, 0x26, 120, 102, 114, 135, 0x80, 0, 0, 0 },
};

MAP_DATA Map_stage2_0[] = {
    { 0, 0x70, 0x5C, 0x5A, 127, 92, 118, 169, 0x1E, 0, 0, 0 },
    { 0x18, 0x50, 0x20, 0x19, 99, 139, 92, 160, 0x1F, 0, 0, 0 },
    { 0x80, 0x10, 0x34, 0x26, 79, 115, 72, 152, 0x20, 0, 0, 0 },
    { 0x40, 0x40, 0x16, 0x1E, 57, 123, 50, 151, 0x21, 0, 0, 0 },
    { 0xA8, 0x50, 0x35, 0x31, 46, 115, 21, 180, 0x22, 0, 0, 0 },
    { 0x60, 0x70, 0x39, 0x2D, 46, 70, 40, 111, 0x23, 0, 0, 0 },
    { 0x80, 0x38, 0x20, 0x2E, 53, 77, 50, 120, 0x24, 0, 0, 0 },
    { 0x20, 0x20, 0x1E, 0x2D, 102, 70, 95, 112, 0x25, 0, 0, 0 },
    { 0x40, 0x20, 0x15, 0x1C, 111, 87, 94, 112, 0x26, 0, 0, 0 },
    { 0xC0, 0x88, 0x18, 0x12, 79, 97, 71, 111, 0x27, 0, 0, 0 },
    { 0xB8, 0x10, 0x40, 0x39, 179, 117, 152, 189, 0x28, 0, 0, 0 },
    { 0x60, 0xA0, 0x3D, 0x26, 191, 136, 184, 169, 0x29, 0, 0, 0 },
    { 0x58, 0x30, 0x28, 0x31, 203, 80, 196, 125, 0x2A, 0, 0, 0 },
    { 0, 0x20, 0x1C, 0x26, 209, 91, 206, 125, 0x2B, 0, 0, 0 },
    { 0xE0, 0x50, 0x19, 0x25, 178, 80, 172, 113, 0x2C, 8, 0, 0 },
    { 0xA0, 0x88, 0x19, 0x3A, 243, 80, 236, 132, 0x2D, 0, 0, 0 },
    { 0, 0x48, 0x12, 0x20, 243, 93, 235, 121, 0x2E, 0, 0, 0 },
    { 0xC0, 0xA0, 0x13, 0x12, 251, 156, 232, 170, 0x82, 0, 0, 0 },
};

MAP_DATA Map_stage2_1[] = {
    { 0x50, 0x60, 0x16, 0x1E, 140, 74, 113, 120, 0x3A, 0, 3, 3 },
    { 0, 0x90, 0x1E, 0x1E, 33, 147, 27, 169, 0x3B, 0, 0, 1 },
    { 0x20, 0x90, 0x31, 0x26, 152, 66, 125, 120, 0x42, 0, 3, 3 },
    { 0x80, 0x10, 0x5A, 0x4D, 184, 87, 178, 159, 0x2F, 0, 0, 0 },
    { 0x98, 0x60, 0x2A, 0x2B, 232, 78, 226, 117, 0x30, 0, 0, 0 },
    { 0x58, 0x30, 0x21, 0x2D, 200, 86, 194, 127, 0x31, 0, 0, 0 },
    { 0x80, 0x90, 0x11, 0x1D, 184, 102, 158, 147, 0x32, 0, 0, 0 },
    { 0x70, 0x60, 0x1E, 0x27, 240, 139, 234, 174, 0x33, 0, 0, 0 },
    { 0, 0x20, 0x4F, 0x4A, 106, 114, 88, 207, 0x34, 0xD, 0, 0 },
    { 0, 0x70, 0x49, 0x1A, 33, 138, 28, 170, 0x37, 0, 0, 1 },
    { 0x58, 0x90, 0x1F, 0x25, 75, 118, 47, 172, 0x38, 0, 0, 1 },
};

MAP_DATA Map_stage3_0[] = {
    { 0x60, 0x30, 0x1A, 0x43, 85, 135, 57, 216, 0x3C, 0, 0, 1 },
    { 0x30, 0x20, 0x2F, 0x20, 95, 71, 96, 99, 0x3D, 0, 0, 1 },
    { 0x80, 0x40, 0x3A, 0x15, 103, 50, 97, 68, 0x3E, 0, 0, 1 },
    { 0x80, 0x10, 0x4C, 0x2A, 142, 70, 135, 107, 0x3F, 0, 0, 0 },
    { 0, 0x58, 0x20, 0x15, 158, 50, 152, 68, 0x40, 0, 0, 0 },
    { 0x68, 0x78, 0x28, 0x3E, 216, 102, 190, 179, 0x41, 0, 0, 0 },
    { 0, 0x20, 0x1C, 0x31, 134, 139, 109, 203, 0x43, 0, 1, 0 },
    { 0x80, 0x58, 0x3A, 0x12, 134, 122, 108, 155, 0x44, 0, 1, 0 },
    { 0x30, 0x48, 0x28, 0x21, 103, 103, 77, 151, 0x45, 4, 0, 0 },
    { 0xC8, 0x58, 0xD, 0xE, 91, 114, 65, 143, 0x46, 0, 0, 1 },
    { 0xE0, 0x58, 0xD, 0xD, 236, 135, 209, 163, 0x47, 0, 0, 0 },
};

MAP_DATA Map_stage3_0_Claire[] = {
    { 0x60, 0x30, 0x1A, 0x43, 85, 135, 57, 216, 0x3C, 0, 0, 1 },
    { 0x30, 0x20, 0x2F, 0x20, 95, 71, 96, 99, 0x3D, 0, 0, 1 },
    { 0x80, 0x40, 0x3A, 0x15, 103, 50, 97, 68, 0x3E, 0, 0, 1 },
    { 0x80, 0x10, 0x4C, 0x2A, 142, 70, 135, 107, 0x3F, 0, 0, 0 },
    { 0, 0x58, 0x20, 0x15, 158, 50, 152, 68, 0x40, 0, 0, 0 },
    { 0xD0, 0x10, 0x28, 0x3E, 216, 102, 190, 179, 0x41, 3, 0, 0 },
    { 0, 0x20, 0x1C, 0x31, 134, 139, 109, 203, 0x43, 0, 1, 0 },
    { 0x80, 0x58, 0x3A, 0x12, 134, 122, 108, 155, 0x44, 0, 1, 0 },
    { 0x28, 0x78, 0x14, 0x12, 123, 102, 77, 151, 0x45, 4, 0, 0 },
    { 0xC8, 0x58, 0xD, 0xE, 91, 114, 65, 143, 0x46, 0, 0, 1 },
    { 0xE0, 0x58, 0xD, 0xD, 236, 135, 209, 163, 0x47, 0, 0, 0 },
};

MAP_DATA Map_stage4_0[] = {
    { 0xB0, 0x38, 0x2E, 0x1D, 232, 190, 226, 214, 0x48, 0, 3, 0 },
    { 0xB0, 0x10, 0x26, 0x22, 220, 166, 213, 196, 0x83, 0, 3, 0 },
    { 0x38, 0x20, 0x1D, 0x32, 259, 94, 252, 139, 0x4A, 0, 0, 3 },
    { 0x80, 0x10, 0x26, 0x22, 242, 78, 240, 108, 0x85, 0, 0, 3 },
    { 0, 0x20, 0x32, 0x32, 109, 122, 69, 209, 0x51, 0, 0, 0 },
    { 0x78, 0x40, 0x2D, 0xA, 158, 145, 151, 150, 0x53, 0, 3, 3 },
};

MAP_DATA Map_stage4_1[] = {
    { 0xB0, 0x38, 0x28, 0x16, 238, 190, 226, 216, 0x48, 0, 3, 0 },
    { 0xB0, 0x10, 0x26, 0x22, 220, 166, 213, 196, 0x84, 0xA, 3, 0 },
    { 0x80, 0x10, 0x26, 0x22, 242, 78, 240, 108, 0x86, 0, 0, 3 },
    { 0xD0, 0x58, 0x25, 0x40, 217, 107, 210, 167, 0x4C, 0, 0, 0 },
    { 0, 0x50, 0x2D, 0x3E, 177, 102, 170, 159, 0x4D, 0, 0, 0 },
    { 0x38, 0x68, 0x39, 0x15, 120, 102, 113, 119, 0x4F, 0, 0, 0 },
    { 0, 0x20, 0x31, 0x24, 109, 122, 68, 209, 0x50, 0, 0, 0 },
    { 0x78, 0x68, 0x4E, 0x42, 66, 144, 59, 205, 0x52, 0, 0, 0 },
    { 0xE0, 0x10, 0x19, 0x16, 153, 164, 155, 181, 0x54, 0, 3, 3 },
    { 0x38, 0x88, 0x2D, 0x1F, 76, 82, 71, 108, 0x55, 0, 0, 0 },
    { 0x38, 0x30, 0x3E, 0x2E, 74, 37, 69, 79, 0x56, 0, 0, 0 },
    { 0, 0x98, 0x2C, 0xA, 177, 170, 170, 176, 0x57, 0, 3, 3 },
    { 0x80, 0x38, 0x22, 0x24, 120, 162, 60, 205, 0x58, 0, 0, 0 },
};

MAP_DATA Map_stage5_0[] = {
    { 0x40, 0x20, 0x1D, 0xD, 85, 113, 79, 121, 0x59, 0, 0, 0 },
    { 0x40, 0x38, 0x2A, 0x1A, 85, 100, -3, 122, 0x5A, 0, 0, 0 },
    { 0, 0x20, 0x31, 0x37, 126, 95, 119, 145, 0x5B, 0, 0, 0 },
    { 0x80, 0x10, 0x37, 0x3F, 173, 87, 166, 145, 0x61, 0, 0, 0 },
};

MAP_DATA Map_stage5_1[] = {
    { 0, 0x20, 0x1A, 0x13, 138, 125, 132, 139, 0x5C, 0, 0, 0 },
    { 0x80, 0x10, 0x60, 0x30, 120, 90, 113, 133, 0x5D, 0, 0, 0 },
    { 0x28, 0x20, 0x1C, 0xA, 182, 109, 167, 114, 0x5E, 0, 0, 0 },
};

MAP_DATA Map_stage5_2[] = {
    { 0, 0x20, 0x1A, 0x13, 143, 113, 137, 127, 0x5C, 0, 0, 0 },
    { 0x80, 0x10, 0x45, 0x24, 125, 90, 118, 121, 0x5F, 0, 0, 0 },
    { 0x28, 0x20, 0x18, 0x29, 169, 123, 163, 163, 0x60, 0, 0, 0 },
};

MAP_DATA Map_stage5_3[] = {
    { 0xB0, 0x10, 0x60, 0x30, 120, 90, 66, 133, 0x62, 0, 0, 0 },
    { 0x28, 0x20, 0x1C, 0xA, 135, 109, 120, 115, 0x5E, 0, 0, 0 },
};

MAP_DATA Map_stage6_0[] = {
    { 0x78, 0x50, 0x3F, 0x30, 130, 49, 90, 92, 0x63, 0, 0, 0 },
    { 0x60, 0x30, 0x10, 0x10, 91, 67, 83, 79, 0x64, 0, 0, 0 },
    { 0xC0, 0x10, 0x19, 0x35, 106, 69, 82, 129, 0x65, 0, 0, 0 },
    { 0x80, 0x10, 0x3A, 0x3A, 121, 121, 113, 174, 0x87, 0, 0, 0 },
    { 0, 0x20, 0x4E, 0x34, 177, 106, 168, 153, 0x67, 0, 0, 0 },
    { 0, 0x58, 0x1C, 0xA, 159, 68, 144, 73, 0x5E, 0, 0, 0 },
};

MAP_DATA Map_stage6_1[] = {
    { 0x80, 0x10, 0x42, 0x3A, 92, 106, 87, 159, 0x88, 0, 0, 0 },
};

MAP_DATA Map_stage6_4[] = {
    { 0, 0x20, 0x4E, 0x34, 128, 90, 124, 137, 0x68, 0, 0, 0 },
};

MAP_DATA Map_stage6_2[] = {
    { 0x80, 0x10, 0x57, 0x31, 126, 39, 110, 82, 0x69, 0, 0, 0 },
    { 0x60, 0x30, 0x16, 0x1B, 135, 35, 126, 60, 0x6A, 0, 0, 0 },
    { 0, 0x20, 0x52, 0x52, 117, 87, 111, 164, 0x6B, 0, 0, 0 },
    { 0x88, 0x88, 0x18, 0x1D, 63, 136, 36, 181, 0x6C, 0, 0, 0 },
    { 0x68, 0x78, 0x1E, 0x18, 69, 113, 42, 152, 0x6D, 0, 0, 0 },
    { 0x88, 0x48, 0x34, 0x39, 86, 136, 79, 189, 0x6E, 5, 0, 0 },
    { 0xC8, 0x48, 0x35, 0x38, 178, 136, 102, 189, 0x6F, 6, 0, 0 },
    { 0x60, 0x50, 0x1E, 0x22, 205, 115, 199, 144, 0x70, 0, 0, 0 },
    { 0xE0, 0x10, 0x15, 0x26, 137, 171, 131, 194, 0x89, 0, 0, 0 },
    { 0, 0x78, 0x2E, 0x2A, 157, 171, 150, 211, 0x72, 0, 0, 0 },
    { 0x38, 0x78, 0x28, 0x22, 203, 171, 198, 199, 0x73, 0, 0, 0 },
    { 0xA8, 0x88, 0x10, 0x10, 111, 59, 104, 71, 0x64, 0, 1, 1 },
    { 0, 0xA8, 0x1C, 0xA, 179, 58, 164, 63, 0x5E, 0, 0, 0 },
};

MAP_DATA Map_stage6_3[] = {
    { 0x80, 0x10, 0x36, 0x36, 130, 68, 121, 118, 0x75, 0, 0, 0 },
    { 0x50, 0x30, 0x25, 0x1A, 73, 58, 66, 81, 0x76, 0, 0, 0 },
    { 0, 0x58, 0x45, 0x42, 62, 58, 56, 119, 0x77, 0, 0, 0 },
    { 0, 0x20, 0x42, 0x2C, 78, 104, 71, 144, 0x78, 0, 0, 0 },
    { 0x50, 0x58, 0x5F, 0x47, 126, 120, 120, 186, 0x79, 7, 0, 0 },
    { 0xC0, 0x10, 0x2E, 0x3A, 191, 97, 177, 150, 0x7A, 0, 2, 2 },
    { 0xC0, 0x58, 0x17, 0x25, 132, 147, 126, 212, 0x8A, 0, 0, 0 },
};

MAP_DATA Map_stage7_0[] = {
    { 0x78, 0x50, 0x39, 0x5A, 188, 33, 133, 154, 0x7B, 0, 0, 0 },
    { 0, 0x20, 0x3A, 0x3A, 131, 101, 132, 154, 0x7C, 0, 0, 0 },
    { 0x40, 0x38, 0x2A, 0x29, 99, 138, 93, 173, 0x7D, 0, 0, 0 },
    { 0xC0, 0x58, 0x3F, 0x11, 174, 122, 166, 134, 0x7E, 0, 0, 0 },
    { 0x80, 0x10, 0x6B, 0x12, 67, 121, 61, 134, 0x7F, 0, 0, 0 },
    { 0x40, 0x20, 0x10, 0xF, 187, 95, 80, 121, 0x64, 0, 0, 0 },
};

MAP_DATA Map_stage7_1[] = {
    { 0xC0, 0x58, 0x3F, 0x12, 174, 121, 166, 134, 0x7E, 0, 0, 0 },
    { 0x80, 0x10, 0x6B, 0x12, 67, 121, 61, 134, 0x7F, 0, 0, 0 },
};

MapSheet Map_info[20] = {
    { Map_stage1_0, 8, 0, 0 },
    { Map_stage1_1, 4, 1, 1 },
    { Map_stage2_0, 0x12, 2, 4 },
    { Map_stage1_2, 0xF, 3, 2 },
    { Map_stage1_3, 3, 4, 3 },
    { Map_stage2_1, 0xB, 5, 5 },
    { Map_stage3_0, 0xB, 6, 6 },
    { Map_stage4_0, 6, 8, 7 },
    { Map_stage4_1, 0xD, 7, 8 },
    { Map_stage5_0, 4, 9, 9 },
    { Map_stage5_1, 3, 0xA, 0xA },
    { Map_stage5_2, 3, 0xB, 0xB },
    { Map_stage5_3, 2, 0xC, 0xC },
    { Map_stage6_0, 6, 0xD, 0xD },
    { Map_stage6_1, 1, 0xE, 0xE },
    { Map_stage6_4, 1, 0xF, 0xF },
    { Map_stage6_2, 0xD, 0x10, 0x10 },
    { Map_stage6_3, 7, 0x11, 0x11 },
    { Map_stage7_0, 6, 0x12, 0x12 },
    { Map_stage7_1, 2, 0x13, 0x13 },
};

EcgLine Ecg_normal_tbl[] = {
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xE, 0 }, { 0xD, 0 }, { 0xC, 0 },
    { 0xC, 0 }, { 0xD, 2 }, { 0xF, 3 }, { 0x12, 2 }, { 0x14, 0 }, { 0x10, 4 }, { 8, 8 }, { 5, 3 },
    { 4, 0 }, { 5, 3 }, { 8, 7 }, { 0xF, 4 }, { 0x13, 5 }, { 0x18, 3 }, { 0x1B, 0 }, { 0x19, 2 },
    { 0x15, 4 }, { 0x10, 5 }, { 0xE, 2 }, { 0xD, 0 }, { 0xE, 2 }, { 0x10, 3 }, { 0x13, 0 }, { 0x13, 0 },
    { 0x12, 0 }, { 0x10, 2 }, { 0xE, 2 }, { 0xD, 0 }, { 0xC, 0 }, { 0xD, 0 }, { 0xE, 1 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
};

EcgLine Ecg_caution0_tbl[] = {
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xE, 0 }, { 0xD, 0 }, { 0xC, 0 }, { 0xC, 0 },
    { 0xE, 0 }, { 0xD, 2 }, { 0xF, 3 }, { 0x12, 2 }, { 0x14, 0 }, { 0x10, 4 }, { 8, 8 }, { 6, 2 },
    { 5, 0 }, { 6, 2 }, { 8, 5 }, { 0xD, 2 }, { 0xF, 0 }, { 0x10, 4 }, { 0x14, 2 }, { 0x16, 0 },
    { 0x15, 0 }, { 0x10, 5 }, { 0xF, 0 }, { 0xE, 0 }, { 0xE, 0 }, { 0xD, 0 }, { 0xD, 0 }, { 0xE, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xE, 0 }, { 0xE, 0 }, { 0xE, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
};

EcgLine Ecg_caution1_tbl[] = {
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0x10, 0 }, { 0x10, 0 }, { 0x11, 0 }, { 0x11, 0 },
    { 0x11, 0 }, { 0x10, 0 }, { 0xF, 0 }, { 0xE, 0 }, { 0xE, 0 }, { 0xE, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xE, 0 }, { 0xB, 3 }, { 0xA, 0 }, { 9, 0 }, { 0xA, 4 }, { 0xD, 3 }, { 0x10, 3 },
    { 0x13, 0 }, { 0x14, 0 }, { 0x13, 0 }, { 0x12, 0 }, { 0x10, 2 }, { 0xE, 2 }, { 0xD, 0 }, { 0xC, 0 },
    { 0xC, 0 }, { 0xC, 0 }, { 0xD, 0 }, { 0xE, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
};

EcgLine Ecg_danger_tbl[] = {
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xE, 0 }, { 0xE, 0 }, { 0xD, 0 }, { 0xD, 0 }, { 0xE, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0x10, 0 }, { 0x11, 2 }, { 0x11, 0 }, { 0x11, 0 }, { 0xE, 3 },
    { 0xA, 4 }, { 9, 0 }, { 0xA, 2 }, { 0xC, 3 }, { 0xF, 0 }, { 0x10, 0 }, { 0x10, 0 }, { 0x10, 0 },
    { 0x10, 0 }, { 0xF, 0 }, { 0xE, 0 }, { 0xD, 0 }, { 0xD, 0 }, { 0xE, 0 }, { 0xE, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
};

EcgLine Ecg_poison_tbl[] = {
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xE, 1 }, { 0xD, 1 }, { 0xC, 1 }, { 0xC, 1 }, { 0xD, 2 }, { 0xF, 3 }, { 0x12, 2 }, { 0x14, 1 },
    { 0x10, 4 }, { 8, 8 }, { 5, 3 }, { 4, 1 }, { 5, 3 }, { 8, 7 }, { 0xF, 4 }, { 0x13, 5 },
    { 0x18, 2 }, { 0x1A, 1 }, { 0x19, 1 }, { 0xF, 0xA }, { 0xE, 1 }, { 0xF, 1 }, { 0x10, 2 }, { 0x12, 1 },
    { 0x11, 1 }, { 0xA, 7 }, { 9, 1 }, { 0xA, 2 }, { 0xC, 4 }, { 0x10, 1 }, { 0x11, 1 }, { 0x12, 1 },
    { 0x12, 1 }, { 0x12, 1 }, { 0x11, 1 }, { 0x10, 1 }, { 0xF, 1 }, { 0xF, 1 }, { 0xF, 1 }, { 0xF, 1 },
    { 0xF, 1 }, { 0xC, 3 }, { 0xA, 2 }, { 9, 1 }, { 0xA, 6 }, { 0x10, 3 }, { 0x13, 1 }, { 0x13, 1 },
    { 0x11, 2 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
    { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 }, { 0xF, 0 },
};
