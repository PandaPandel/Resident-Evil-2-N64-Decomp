#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "mojidisp.h"
#include "monitor.h"
#include "player.h"
#include "room.h"
#include "sce.h"
#include "snd.h"
#include "tm_rt.h"

static DoorScene *gDoorScene;

u8 gDoorCaptionText[] = _(
    "Please wait a minute.{END 0}",
    "The side pack is being{END 0}",
    "equipped.{END 0}"
);

u16 gDoorCaptionOffsets[] = { _offsets(gDoorCaptionText) };

/* No code reads these. */
u16 gUnreadDoorHalfwords[] = {
    0x3070, 0x60E0, 0xC374, 0xC0B8, 0xDCD8, 0xA114, 0x36B0, 0x68B0, 0x12C0, 0, 0, 0, 0, 0, 0, 0,
};

MATRIX D_COLORMATRIX = { { { 1600, 1600, 1600 }, { 1600, 1600, 1600 }, { 1600, 1600, 1600 } }, { 0, 0, 0 } };

s32 gDoorKindOverride = -1;

u16 gDoorScdFiles[] = {
    0x759, 0x75A, 0x75B, 0x75C, 0x75D, 0x75E, 0x75F, 0x760, 0x761, 0x762, 0x763, 0x764,
    0x765, 0x766, 0x787, 0x787, 0x767, 0x768, 0x787, 0x769, 0x76A, 0x76B, 0x786, 0x76C,
    0x76D, 0x76E, 0x76F, 0x770, 0x771, 0x772, 0x773, 0x774, 0x789, 0x789, 0x775, 0x776,
    0x777, 0x778, 0x779, 0x77A, 0x77B, 0x77C, 0x77D, 0x77E, 0x77F, 0x780, 0x781, 0x782,
    0x783, 0x779, 0x788, 0x784, 0x788, 0x785, 0x78A, 0,
};

u16 gDoorModelFiles[] = {
    0x78B, 0x78C, 0x78D, 0x78E, 0x78F, 0x790, 0x791, 0x792, 0x793, 0x794, 0x795, 0x796,
    0x797, 0x798, 0x799, 0x79A, 0x79B, 0x79C, 0x79D, 0x79E, 0x79F, 0x7A0, 0x7A1, 0x7A2,
    0x7A3, 0x7A4, 0x7A5, 0x7A6, 0x7A7, 0x7A8, 0x7A9, 0x7AA, 0x78B, 0x78B, 0x7AB, 0x7AC,
    0x7AD, 0x7AE, 0x7AF, 0x7B0, 0x7B1, 0x7B2, 0x7B3, 0x7B4, 0x7B5, 0x7B6, 0x7B7, 0x7B8,
    0x7B9, 0x7BA, 0x78B, 0x7A9, 0x78B, 0x7A9, 0x78B, 0,
};

u16 gDoorTexFiles[] = {
    0x7D0, 0x7D6, 0x7DC, 0x7E2, 0x7E8, 0x7EE, 0x7F4, 0x7FA, 0x801, 0x807, 0x80D, 0x813,
    0x819, 0x820, 0x854, 0x859, 0x85D, 0x860, 0x866, 0x826, 0x86A, 0x86F, 0x876, 0x879,
    0x87F, 0x885, 0x88B, 0x892, 0x899, 0x8A0, 0x82D, 0x8A7, 0x7D0, 0x7D0, 0x832, 0x8AD,
    0x8B4, 0x837, 0x8BA, 0x8C3, 0x8CB, 0x8CF, 0x83C, 0x8D6, 0x8DA, 0x8E2, 0x8EE, 0x841,
    0x847, 0x84B, 0x7D0, 0x82D, 0x7D0, 0x82D, 0x7D0, 0,
};

s32 gDoorHeapStart = 0;

s32 gDoorHeapPtr = 0;

u8 *gDoorTexHeapStart = NULL;

u8 *gDoorTexHeapEnd = NULL;

s32 gDoorUnused = 0;

s32 gDoorSchedulerEnabled = 1;

volatile s32 gIsDoorSceneActive;
s32 gDoorHeapPeak;
ENEMY_WORK *pDwork[10];

/* The door scene's task, from start to end. */
void Door_main(void) {
    Door_init();
    Door_move();
    Door_exit();
}

#define DOOR_KIND() (gDoorKindOverride != -1 ? gDoorKindOverride : G.pSce_aot_on->Dtex_type)

/* Sets up the door scene: its memory at gWorkHeap + 0x40800, the ten models cleared, the
   door's model and script read in, event scripts 10 to 13 reset, the camera. */
void Door_init(void) {
    s32 Ctr = 0;
    RCUT Camera = { 0, 0x642D, { 10000, 0, 0 }, { 0, 0, 0 }, 0 };
    s16 *p;
    u16 anim;
    SCE_TASK *pSce;

    gDoorHeapPtr = ((s32) gWorkHeap + 0x40807) & ~7;
    G.System_flg |= SYS_DOOR_SCENE;
    gDoorScene = (DoorScene *) gDoorHeapPtr;
    gDoorHeapPtr += sizeof(DoorScene);
    for (; Ctr < 10; Ctr++) {
        pDwork[Ctr] = (ENEMY_WORK *) gDoorHeapPtr;
        gDoorHeapPtr += 0x1E8;
    }
    for (p = (s16 *) pDwork[0]; p <= (s16 *) ((u8 *) pDwork[9] + 0x1E2); p++) {
        *p = 0;
    }
    gDoorScene->block.model = (ModelHeader *) gDoorHeapPtr;
    gDoorHeapPtr += Cd_read(gDoorModelFiles[DOOR_KIND()], gDoorScene->block.model, 0, "DOOR_MDL");
    Mapping_tmd(gDoorScene->block.model);
    anim = gDoorTexFiles[DOOR_KIND()];
    model_drop_tex_refs_past_grid(&gDoorScene->block, anim);
    gDoorTexHeapStart = (u8 *) gDoorHeapPtr;
    gDoorHeapPtr = load_texture_grid(gDoorHeapPtr, &gDoorScene->block.tex_files, &gDoorScene->block.tex_handles,
                                             anim, &gDoorScene->block);
    gDoorTexHeapEnd = (u8 *) gDoorHeapPtr;
    gDoorScene->ndiv = 3;
    gDoorScene->pih = 0x140;
    gDoorScene->piv = 0xF0;
    gDoorScene->frames = 0;
    for (Ctr = 10; Ctr < 14; Ctr++) {
        pSce = &Sce.Sce_task[Ctr];
        pSce->Task_level = Ctr;
        pSce->Status = 0;
        pSce->Sub_ctr = 0;
        pSce->Ifel_ctr[0] = -1;
        pSce->Loop_ctr[0] = -1;
    }
    Sce.pCScd = (u8 *)(gWorkHeap + 0x3B800);
    Cd_read(gDoorScdFiles[DOOR_KIND()], Sce.pCScd, 0, "DOOR_SCD");
    Event_init(&Sce.Sce_task[10], 0);
    SetGeomScreen(0x122);
    Set_view(Camera.View_p, Camera.View_r);
    gDoorScene->block.prim_color = -1;
    Bg_set_mode(4, 1);
    select_video_mode(0xC);
    Task_sleep(1);
    G.DSce_work[0] = G.pSce_aot_on->Door_type & 0xFF7F;
    G.DSce_work[1] = 0;
    G.DSce_work[2] = G.pSce_aot_on->Door_type & 0x80;
    G.DSce_work[3] = gDoorKindOverride == -1 ? G.pSce_aot_on->Dtex_type : (u16) gDoorKindOverride;
    gDoorScene->exit_sound = 0;
}

void Door_scheduler_main(void);
void Door_Trans(void);

/* The door scene: waits for SYS_DOOR_FADE to clear, then runs frames while event script 10 is busy:
   the door scheduler (twice: DOOR_MODEL_ONE_STEP of the first model is looked at before a script can have set it),
   the scene, and for frames 0x29..0x103 the captions of door kinds 0x32 and 0x34. */
void Door_move(void) {
    s32 twice;
    s32 bit;

    while (G.System_flg & SYS_DOOR_FADE) {
        Task_sleep(1);
    }
    snd_load_door_sounds();
    gIsDoorSceneActive = 1;
    bit = pDwork[0]->Spd.uh[0] & DOOR_MODEL_ONE_STEP;
    twice = bit == 0;
    for (;;) {
        u8 busy = Sce.Sce_task[10].Status;

        if (busy == 0) {
            break;
        }
        if (gDoorSchedulerEnabled != 0) {
            Door_scheduler_main();
            if (twice) {
                Door_scheduler_main();
            }
        }
        cam_write_view_dl(NULL);
        gDPSetColorDither(G.task1_gdl++, G_CD_MAGICSQ);
        gDPSetAlphaDither(G.task1_gdl++, G_AD_NOTPATTERN);
        Door_Trans();
        if ((u16)(gDoorScene->frames - 0x29) < 0xDB) {
            if (G.DSce_work[3] == 0x32) {
                Mess_print(0x20, 0xC8, &gDoorCaptionText[gDoorCaptionOffsets[0]], MESS_ATTR_PROPORTIONAL);
            }
            if (G.DSce_work[3] == 0x34) {
                Mess_print(0x20, 0xB8, &gDoorCaptionText[gDoorCaptionOffsets[1]], MESS_ATTR_PROPORTIONAL);
                Mess_print(0x20, 0xC8, &gDoorCaptionText[gDoorCaptionOffsets[2]], MESS_ATTR_PROPORTIONAL);
            }
        }
        cam_draw_render_queue();
        gDoorScene->frames++;
        Task_sleep(1);
    }
    gIsDoorSceneActive = 0;
}

/* runs event scripts 10 to 13 as Sce_scheduler_main runs the first ten */
void Door_scheduler_main(void) {
    u32 Level;
    SCE_TASK *pSce;
    u32 D0;

    Sce.Type = 1;
    Sce.pCScd = (u8 *)(gWorkHeap + 0x3B800);
    for (Level = 10; Level < 14; Level++) {
        pSce = &Sce.Sce_task[Level];
        if (pSce->Status != 0) {
            for (;;) {
                do {
                    D0 = Sce_jmp_tbl[*pSce->Data](pSce);
                } while (D0 == 1);
                if (D0 == 2 || pSce->Ifel_ctr[pSce->Sub_ctr] < 0) {
                    break;
                }
                pSce->Data = *--pSce->pS_SP;
                pSce->Ifel_ctr[pSce->Sub_ctr]--;
            }
        }
    }
}

/* Ends the door scene: waits for fade 0, sets it up again, plays a sound when exit_sound asks,
   frees the door's textures and clears SYS_DOOR_SCENE. */
void Door_exit(void) {
    while (!Fade_status(0)) {
        Task_sleep(1);
    }
    Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
    Fade_adjust(0, 0x7FFF, 0xFFFF, 0);
    if (gDoorScene->exit_sound != 0) {
        Snd_se_stad(0x10000, &G.Player.M.t);
    }
    tex_entries_free_range(gDoorTexHeapStart, gDoorTexHeapEnd, "Door");
    G.System_flg &= ~SYS_DOOR_SCENE;
    Task_exit();
}

/* A door model as Door_Trans draws it: an ENEMY_WORK of pDwork, cut to 0x1E8 bytes. */
typedef struct DOOR_WORK {
    /* 0x000 */ s32 Be_flg;
    /* 0x004 */ u8 pad4[0x10];
    /* 0x014 */ MATRIX M;
    /* 0x034 */ u8 pad34[0x10];
    /* 0x044 */ MATRIX Workm;
    /* 0x064 */ SVECTOR Cdir;
    /* 0x06C */ u8 pad6C[4];
    /* 0x070 */ MATRIX *pSuper;
    /* 0x074 */ u8 pad74[4];
    /* 0x078 */ DrawBlock block;
    /* 0x120 */ u8 pad120[0xC8];
} DOOR_WORK; /* size = 0x1E8 */

/* Draws the door's ten models, those with any Be_flg set, after noting the heap's highest use; with
   gIsDebugInfoShown it prints the loader's counters too. */
void Door_Trans(void) {
    MATRIX Temp_matrix; // never used
    SVECTOR unused; // FAKE: the game's frame has 8 bytes more before buf (without it 13 instructions differ)
    DOOR_WORK *pCdwork = (DOOR_WORK *)pDwork[0];
    s32 elapsed;
    s32 Ctr;

    elapsed = gDoorHeapPtr - gDoorHeapStart;
    if (gDoorHeapPeak < elapsed) {
        gDoorHeapPeak = elapsed;
    }
    if (gIsDebugInfoShown != 0) {
        char buf[0x98];

        sprintf(buf, "%d: %d %d %d %d %d", gDmaInFlightMax, gLoadTraceSteps[0], gLoadTraceSteps[1],
                gLoadTraceSteps[2], gLoadTraceSteps[3], gLoadTraceSteps[4]);
        Print8(0x32, 0x23, 0, 0, buf);
    }
    draw_queue_set_unused2(6);
    Ctr = 0;
    while (Ctr < 10) {
        if (pCdwork->Be_flg != 0) {
            RotMatrix(&pCdwork->Cdir, &pCdwork->M);
            CompM(pCdwork->pSuper, &pCdwork->M, &pCdwork->Workm);
            matrix_to_n64_mtx(&pCdwork->Workm, &pCdwork->block.mtx);
            draw_queue_block(&pCdwork->block);
        }
        Ctr++;
        pCdwork++;
    }
}

/* pTmpDwork takes gDoorScene's model fields, part Model_no, and its three lights: colours from D_COLORMATRIX,
   directions from LIGHTMATRIX (model_disp's loop). */
void Door_model_init(ENEMY_WORK *pTmpDwork, u32 Model_no) {
    GbiLights *lights;
    s32 i;
    s32 j;

    pTmpDwork->block.tex_files = gDoorScene->block.tex_files;
    pTmpDwork->block.tex_handles = gDoorScene->block.tex_handles;
    pTmpDwork->block.vtx_buf = gDoorScene->block.vtx_buf;
    pTmpDwork->block.model = gDoorScene->block.model;
    pTmpDwork->block.tex_cols = gDoorScene->block.tex_cols;
    pTmpDwork->block.tex_rows = gDoorScene->block.tex_rows;
    pTmpDwork->block.prim_color = gDoorScene->block.prim_color;
    pTmpDwork->block.mesh = gDoorScene->block.mesh;
    pTmpDwork->block.mesh = &gDoorScene->block.model->parts[Model_no];
    pTmpDwork->block.prim_color = -1;
    lights = &pTmpDwork->block.lights;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            lights->l[i].col[j] = D_COLORMATRIX.m[j][i] >> 4;
            lights->l[i].colc[j] = D_COLORMATRIX.m[j][i] >> 4;
        }
        light_set_dir(lights, i, LIGHTMATRIX.m[0][i], LIGHTMATRIX.m[1][i], LIGHTMATRIX.m[2][i]);
        lights->col[i] = 0x7D;
        lights->colc[i] = 0x7D;
    }
    lights->count = 3;
}

/* The model-setup opcode's record (0x16 bytes). */
typedef struct SceOpDoorModel {
    /* 0x00 */ u8 op;
    /* 0x01 */ u8 id;
    /* 0x02 */ u8 kind;
    /* 0x03 */ u8 type;
    /* 0x04 */ u8 be_flags;
    /* 0x05 */ u8 part_no;
    /* 0x06 */ u16 flags;
    /* 0x08 */ s16 attribute;
    /* 0x0A */ s16 x;
    /* 0x0C */ s16 y;
    /* 0x0E */ s16 z;
    /* 0x10 */ s16 rx;
    /* 0x12 */ s16 ry;
    /* 0x14 */ s16 rz;
} SceOpDoorModel;

/* Script command: sets up door model id from its record: flags, place, turn, its parent (DOOR_MODEL_HAS_PARENT)
   and its part of the door's file. */
s32 Door_model_set(SCE_TASK *pSce) {
    SceOpDoorModel *rec;
    ENEMY_WORK *obj;
    s32 flags;

    rec = (SceOpDoorModel *)pSce->Data;
    obj = pDwork[rec->id];
    obj->Id = rec->kind;
    obj->Type = rec->type;
    obj->Be_flg = rec->be_flags;
    obj->Spd.uh[1] = rec->part_no;
    flags = obj->Spd.uh[0] = rec->flags;
    obj->Attribute = rec->attribute;
    obj->M.t.x = rec->x;
    obj->M.t.y = rec->y;
    obj->M.t.z = rec->z;
    obj->Cdir.x = rec->rx;
    obj->Cdir.y = rec->ry;
    obj->Cdir.z = rec->rz;
    if (flags & DOOR_MODEL_HAS_PARENT) {
        obj->pSuper = &pDwork[flags & DOOR_MODEL_PARENT_MASK]->Workm;
    } else {
        obj->pSuper = &gIdentityMatrix;
    }
    if (flags & DOOR_MODEL_EXIT_SOUND) {
        gDoorScene->exit_sound = 1;
    }
    pSce->Data = (u8 *)(rec + 1);
    Door_model_init(obj, obj->Spd.uh[1]);
    return 1;
}
