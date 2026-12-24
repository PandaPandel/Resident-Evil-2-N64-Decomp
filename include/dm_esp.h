#ifndef DM_ESP_H
#define DM_ESP_H

#include "common.h"
#include "game.h"

/* The records of the damage effects, shared by the enemies: four types. */

/* Where blood comes from: an offset from a part (Blood_point_tbl). */
typedef struct BLOOD_DATA {
    /* 0x0 */ Vec3s pos;
    /* 0x6 */ s16 Parts_no;
} BLOOD_DATA; /* size = 0x8 */

/* A weapon's blood (Wep_blood_tbl): how many spots, where in Blood_point_tbl they start (from the front, from
   behind), the random spread mask + 1, and the effect. */
typedef struct WEP_BLOOD {
    /* 0x0 */ u8 Num;
    /* 0x1 */ u8 Ofs_f;
    /* 0x2 */ u8 Ofs_b;
    /* 0x3 */ u8 Range;
    /* 0x4 */ u8 Id;
    /* 0x5 */ u8 Type;
    /* 0x6 */ u16 Zoom;
} WEP_BLOOD; /* size = 0x8 */

/* A spark (Spark_tbl): Next_flg's bits are SPARK_MORE and SPARK_NONE. */
typedef struct DM_ESP2 {
    /* 0x0 */ Vec3s pos;
    /* 0x6 */ s16 Dir_y;
    /* 0x8 */ u16 Parts;
    /* 0xA */ u16 Next_flg;
} DM_ESP2; /* size = 0xC */

/* A flame or a splash of blood (Flame_tbl, Blood_tbl), handed whole to Esp_call. */
typedef struct DM_ESP {
    /* 0x0 */ Vec3s pos;
    /* 0x6 */ s16 Dir_y;
    /* 0x8 */ s32 Parts;
} DM_ESP; /* size = 0xC */

#endif
