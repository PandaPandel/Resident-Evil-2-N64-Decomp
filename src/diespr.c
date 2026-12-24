/* The death scene's picture: the last frame as a mesh that falls, and the blood over it. */
#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "effect.h"
#include "enemy.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "player.h"
#include "snd.h"
#include "diedemo.h"
#include "subpl_tbl.h" /* used by nothing here */

void Die_spr_move_main(void);
void Die_spr_move_hold(void);
void Die_spr_move_erase(void);
void Die_spr_move_end(void);

RCUT gDeathCamera = { 0, 0x683C, { 240, 1008, 88 }, { 240, -792, 88 }, 0 };

DIESPR *pDiespr;
TexImageHeader gDeathTex;
s32 gDeathSavedScreenMode;

/* Starts the picture: its work area in gWorkHeap, the falling mesh and the blood. */
void Die_spr_init(void) {
    *(s16 *)&G.Ctpage = 0x1F15;
    pDiespr = (DIESPR *)(gWorkHeap + 0x47A60);
    pDiespr->Rno = 0;
    pDiespr->Ctr2 = 0;
    Die_spr_move_init();
    Die_blood_move_init();
}

void Die_blood_move_main(void);

/* A frame: the list restarts at gBgDepthImage, the camera is set, the routine for Rno draws, and
   the list is ended and linked from G.pOt2. */
void Die_spr_move(void) {
    static void (*pDie_spr_tbl[])(void) = {
        Die_spr_move_main,
        Die_spr_move_hold,
        Die_spr_move_erase,
        Die_spr_move_end,
    };

    gDeathGdl = (Gfx *)gBgDepthImage;
    Set_view(gDeathCamera.View_p, gDeathCamera.View_r);
    SetGeomScreen(0xD0);
    gte_set_rot_matrix((u16 (*)[3])GsWSMATRIX.m);
    gte_set_trans_matrix(&GsWSMATRIX);
    if (G.System_flg & SYS_CRITICAL_DEATH) {
        Die_blood_move_main();
    }
    pDie_spr_tbl[pDiespr->Rno]();
    gSPEndDisplayList(gDeathGdl++);
    gSPDisplayList(G.pOt2++, gBgDepthImage);
}

/* A point of the falling mesh: the row first, by pointer, then the column. */
#define MESH(row, col) (*(pDiespr->Pos + (row)))[col]

/* Lays out the falling mesh: the polygons of both frames, and in the second pass each point's position
   and its distance from the middle. */
void Die_spr_move_init(void) {
    s16 Ctr2;
    s16 Ctr3;
    s16 Ctr1;
    s32 Tx;
    s32 Ty;
    u8 Wx;
    u8 Wy;
    s16 dx;
    s16 dz;
    POLY_GT4 *pPgt4;

    for (Ctr3 = 0; Ctr3 < 2; Ctr3++) {
        Ty = 0;
        pPgt4 = pDiespr->Pgt4[Ctr3];
        for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
            Tx = 0;
            Ctr1 = 0;
            while (Ctr1 < 17) {
                if (Ctr3 != 0) {
                    pDiespr->Pos[Ctr1][Ctr2].x = Ctr1 * 30;
                    pDiespr->Pos[Ctr1][Ctr2].z = Ctr2 * 11;
                    pDiespr->Pos[Ctr1][Ctr2].z += rcos(Ctr1 << 12) >> 9;
                    dx = 240 - Ctr1 * 30;
                    dz = 88 - pDiespr->Pos[Ctr1][Ctr2].z;
                    pDiespr->Pos[Ctr1][Ctr2].y = 530;
                    pDiespr->Dist[Ctr1][Ctr2] = SquareRoot0(dx * dx + dz * dz);
                }
                if (Ctr2 != 16 && Ctr1 != 16) {
                    pPgt4->tpage = 0xB5;
                    pPgt4->clut = 0;
                    pPgt4->tex = &gDeathTex;
                    pPgt4->col.w = 0x20202002;
                    Wx = 16;
                    if (Ctr1 == 15) {
                        Wx = 15;
                    }
                    Wy = 4;
                    if (Ctr2 == 15) {
                        Wy = 3;
                    }
                    prim_set_uv4_gt4(pPgt4, Tx, Ty, Wx + Tx, Ty, Tx, Wy + Ty, Wx + Tx, Wy + Ty);
                    pPgt4++;
                    Tx += 16;
                }
                Ctr1++;
            }
            Ty += 4;
        }
    }
    pDiespr->Ctr = 0;
    pDiespr->Free = 0;
    pDiespr->Addpos = 15;
    pDiespr->Addctr = 1;
    pDiespr->Move_start = (G.System_flg & SYS_CRITICAL_DEATH) ? 0x34 : 0x16;
}

/* Sets the texture and the corners of the blood's cells, 16 rows of 8, for its three splashes in both frames. */
void Die_blood_move_init(void) {
    s16 Ctr1;
    s16 Ctr2;
    s16 Ctr3;
    s16 Ctr4;
    s16 Tx;
    s16 Ty;
    u16 Wx;
    u16 Wy;
    POLY_GT4 *pBlood;

    for (Ctr1 = 0; Ctr1 < 3; Ctr1++) {
        for (Ctr2 = 0; Ctr2 < 2; Ctr2++) {
            pBlood = pDiespr->Blood[Ctr1][Ctr2];
            Ty = 0x40;
            for (Ctr3 = 0; Ctr3 < 16; Ctr3++) {
                Tx = 0;
                for (Ctr4 = 0; Ctr4 < 8; Ctr4++) {
                    pBlood->tpage = 0x95;
                    pBlood->tex = &gDeathTex;
                    pBlood->clut = 0;
                    pBlood->col.w = 2;
                    Wx = (Ctr4 == 7) ? 0x1F : 0x20;
                    Wy = (Ctr3 == 15) ? 7 : 8;
                    prim_set_uv4_gt4(pBlood, Tx, Ty, Wx + Tx, Ty, Tx, Wy + Ty, Wx + Tx, Wy + Ty);
                    pBlood++;
                    Tx += 0x20;
                }
                Ty += 8;
            }
        }
    }
}

/* The mesh falls: each point sinks by Addpos, which drops in steps, and the mesh is drawn, brighter
   toward the middle each frame. The steps of p0.z to p3.z come after the transform and change nothing. */
void Die_spr_move_main(void) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    POLY_GT4 *pPgt4;
    s16 Ctr1;
    s16 Ctr2;
    s16 dz;
    s16 r0;

    prim_reset_state_cache();
    if (++pDiespr->Ctr >= pDiespr->Move_start) {
        for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
            Ctr1 = 0;
            while (Ctr1 < 17) {
                if (pDiespr->Addpos != 0) {
                    pDiespr->Pos[Ctr1][Ctr2].y += pDiespr->Addpos;
                }
                Ctr1++;
            }
        }
        if (--pDiespr->Addctr == 0) {
            switch (pDiespr->Addpos) {
            case 4:
                pDiespr->Addctr = 3;
                break;
            case 3:
                pDiespr->Addctr = 5;
                break;
            case 2:
                pDiespr->Addctr = 8;
                break;
            default:
                pDiespr->Addctr = 1;
                break;
            }
            pDiespr->Addpos -= (pDiespr->Addpos != 0);
        }
        pPgt4 = pDiespr->Pgt4[0];
        for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
            for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
                p0 = MESH(Ctr1, Ctr2);
                p1 = MESH(Ctr1 + 1, Ctr2);
                p2 = MESH(Ctr1, Ctr2 + 1);
                p3 = MESH(Ctr1 + 1, Ctr2 + 1);
                gte_rot_trans_pers_tri(&p0, &p1, &p2);
                dz = pDiespr->Ctr - pDiespr->Move_start;
                gte_store_sxy3((s32 *)&pPgt4->x0, (s32 *)&pPgt4->x1, (s32 *)&pPgt4->x2);
                gte_rot_trans_pers(&p3);
                gte_store_sxy((s32 *)&pPgt4->x3);
                p0.z += (dz * Ctr2) >> 1;
                p1.z += (dz * Ctr2) >> 1;
                p2.z += (dz * (Ctr2 + 1)) >> 1;
                p3.z += (dz * (Ctr2 + 1)) >> 1;
                r0 = (0xFF - pDiespr->Dist[Ctr1][Ctr2]) / 28;
                r0 += pPgt4->col.c.r;
                if (r0 > 0xFA) {
                    r0 = 0xFA;
                }
                pPgt4->col.c.r = r0;
                gDeathGdl = prim_draw_poly_gt4(gDeathGdl, pPgt4++);
            }
        }
        if (pDiespr->Move_start + 0x30 < pDiespr->Ctr) {
            pDiespr->Ctr = 0;
            pDiespr->Rno++;
        }
    }
}

/* The mesh shimmers: a random bit moves row 15's odd columns, and the even columns from row 12
   down every other frame; then it is drawn, and after 60 frames the state moves on. */
void Die_spr_move_hold(void) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    s16 Ctr1;
    s16 Ctr2;
    s16 Ctr3;
    POLY_GT4 *pPgt4;

    prim_reset_state_cache();
    pPgt4 = pDiespr->Pgt4[0];
    for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
        Ctr1 = 0;
        while (Ctr1 < 17) {
            if (Ctr2 == 15 && (Ctr1 & 1)) {
                pDiespr->Pos[Ctr1][Ctr2].z += Rnd() & 1;
            }
            if (Ctr2 == 12 && !(Ctr1 & 1)) {
                if (pDiespr->Ctr & 1) {
                    for (Ctr3 = Ctr2; Ctr3 < 17; Ctr3++) {
                        pDiespr->Pos[Ctr1][Ctr3].z += Rnd() & 1;
                    }
                }
            }
            Ctr1++;
        }
    }
    for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
        for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
            p0 = MESH(Ctr1, Ctr2);
            p1 = MESH(Ctr1 + 1, Ctr2);
            p2 = MESH(Ctr1, Ctr2 + 1);
            p3 = MESH(Ctr1 + 1, Ctr2 + 1);
            gte_rot_trans_pers_tri(&p0, &p1, &p2);
            gte_store_sxy3((s32 *)&pPgt4->x0, (s32 *)&pPgt4->x1, (s32 *)&pPgt4->x2);
            gte_rot_trans_pers(&p3);
            gte_store_sxy((s32 *)&pPgt4->x3);
            gDeathGdl = prim_draw_poly_gt4(gDeathGdl, pPgt4++);
        }
    }
    if (++pDiespr->Ctr >= 61) {
        pDiespr->Ctr = 0;
        pDiespr->Rno++;
    }
}

/* The mesh ripples out from its middle, more each frame, and darkens; after 200 frames the state moves
   on. */
void Die_spr_move_erase(void) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    POLY_GT4 *pPgt4;
    s16 Ctr1;
    s16 Ctr2;
    s16 h;
    s32 Tvy;
    s16 r0;

    prim_reset_state_cache();
    for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
        for (Ctr1 = 0; Ctr1 < 17; Ctr1++) {
            pDiespr->Pos[Ctr1][Ctr2].y = 0;
            h = pDiespr->Dist[Ctr1][Ctr2];
            Tvy = rsin((h << 6) - (pDiespr->Ctr << 7)) >> 6;
            Tvy *= pDiespr->Ctr;
            Tvy /= h * 20 / 255 + 80;
            Tvy += 0x29F;
            pDiespr->Pos[Ctr1][Ctr2].y += Tvy;
        }
    }
    pPgt4 = pDiespr->Pgt4[0];
    for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
        for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
            p0 = MESH(Ctr1, Ctr2);
            p1 = MESH(Ctr1 + 1, Ctr2);
            p2 = MESH(Ctr1, Ctr2 + 1);
            p3 = MESH(Ctr1 + 1, Ctr2 + 1);
            gte_rot_trans_pers_tri(&p0, &p1, &p2);
            gte_store_sxy3((s32 *)&pPgt4->x0, (s32 *)&pPgt4->x1, (s32 *)&pPgt4->x2);
            gte_rot_trans_pers(&p3);
            gte_store_sxy((s32 *)&pPgt4->x3);
            r0 = pPgt4->col.c.r;
            r0 -= (0xFF - pDiespr->Dist[Ctr1][Ctr2]) >> 5;
            if (r0 < 0x28) {
                r0 = 0x28;
            }
            pPgt4->col.c.r = r0;
            gDeathGdl = prim_draw_poly_gt4(gDeathGdl, pPgt4++);
        }
    }
    if (++pDiespr->Ctr >= 201) {
        pDiespr->Ctr = 0;
        pDiespr->Rno++;
    }
}

/* Entry 3 of pDie_spr_tbl: draws nothing for 181 frames, then goes back to entry 0. */
void Die_spr_move_end(void) {
    if (++pDiespr->Ctr >= 181) {
        pDiespr->Ctr = 0;
        pDiespr->Rno = 0;
    }
}

/* The blood: three splashes that start at frames 0, 4 and 9, run down in waves from frame 21, and fade
   over the last 40 of 100 frames. */
void Die_blood_move_main(void) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    POLY_GT4 *pBlood;
    s16 Ctr;
    s16 Ctr1;
    s16 Ctr2;
    s16 Ctr3;
    s16 y;
    s16 h;
    s32 Mul;

    prim_reset_state_cache();
    Ctr = 100 - pDiespr->Ctr2;
    if (Ctr == 100) {
        Snd_se_stad(0x01000000, NULL);
    }
    if (Ctr >= 0) {
        for (Ctr3 = 0; Ctr3 < 3; Ctr3++) {
            pBlood = pDiespr->Blood[Ctr3][0];
            for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
                for (Ctr1 = 0; Ctr1 < 16; Ctr1 += 2) {
                    p0 = MESH(Ctr1, Ctr2);
                    p1 = MESH(Ctr1 + 2, Ctr2);
                    p2 = MESH(Ctr1, Ctr2 + 1);
                    p3 = MESH(Ctr1 + 2, Ctr2 + 1);
                    switch (Ctr3) {
                        case 0:
                            h = pDiespr->Ctr2;
                            if (h < 5) {
                                pBlood->col.c.r = h * 40;
                                y = pDiespr->Ctr2 * pDiespr->Ctr2 * 14 + 360;
                            } else {
                                pBlood->col.c.r = 200;
                                y = 600;
                            }
                            p0.x += 90;
                            p1.x += 90;
                            p2.x += 90;
                            p3.x += 90;
                            break;
                        case 1:
                            h = pDiespr->Ctr2 - 4;
                            if (h >= 0) {
                                if (h < 5) {
                                    pBlood->col.c.r = h * 40;
                                    y = h * h * 14 + 200;
                                } else {
                                    pBlood->col.c.r = 200;
                                    y = 440;
                                }
                                p0.x += 260;
                                p1.x += 260;
                                p2.x += 260;
                                p3.x += 260;
                                p0.z -= 112;
                                p1.z -= 112;
                                p2.z -= 112;
                                p3.z -= 112;
                            }
                            break;
                        case 2:
                            h = pDiespr->Ctr2 - 9;
                            if (h >= 0) {
                                if (h < 3) {
                                    pBlood->col.c.r = h * 40;
                                    y = h * h * 10 + 160;
                                } else {
                                    pBlood->col.c.r = 200;
                                    y = 320;
                                }
                                p0.x -= 270;
                                p1.x -= 270;
                                p2.x -= 270;
                                p3.x -= 270;
                                p0.z -= 84;
                                p1.z -= 84;
                                p2.z -= 84;
                                p3.z -= 84;
                            }
                            break;
                    }
                    if (pBlood->col.c.r != 0) {
                        p0.y = y;
                        p1.y = y;
                        p2.y = y;
                        p3.y = y;
                        p0.z *= 2;
                        p1.z *= 2;
                        p2.z *= 2;
                        p3.z *= 2;
                        if (pDiespr->Ctr2 >= 21) {
                            Mul = 0x1000 + rcos((Ctr3 << 16) + (Ctr1 << 6)) + rcos((Ctr3 * 7 + Ctr1) << 8);
                            Mul /= 320;
                            Mul *= pDiespr->Ctr2 - 20;
                            switch ((Ctr1 >> 1) & 3) {
                                case 3:
                                case 0:
                                    p0.z += Mul * (Ctr2 + 1) / 40 >> 4;
                                    p1.z += Mul * (Ctr2 + 1) / 40 >> 4;
                                    p2.z += Mul * (Ctr2 + 2) / 40 >> 4;
                                    p3.z += Mul * (Ctr2 + 2) / 40 >> 4;
                                    break;
                                case 1:
                                    p0.z += Mul * (Ctr2 + 1) / 40 >> 4;
                                    p1.z += Mul * (Ctr2 + 1) / 40 >> 3;
                                    p2.z += Mul * (Ctr2 + 2) / 40 >> 4;
                                    p3.z += Mul * (Ctr2 + 2) / 40 >> 3;
                                    break;
                                case 2:
                                    p0.z += Mul * (Ctr2 + 1) / 40 >> 3;
                                    p1.z += Mul * (Ctr2 + 1) / 40 >> 4;
                                    p2.z += Mul * (Ctr2 + 2) / 40 >> 3;
                                    p3.z += Mul * (Ctr2 + 2) / 40 >> 4;
                                    break;
                            }
                            if (Ctr2 == 15) {
                                p2.z += Mul >> 4;
                                p3.z += Mul >> 4;
                            }
                        }
                        gte_rot_trans_pers_tri(&p0, &p1, &p2);
                        gte_store_sxy3((s32 *)&pBlood->x0, (s32 *)&pBlood->x1, (s32 *)&pBlood->x2);
                        gte_rot_trans_pers(&p3);
                        if (Ctr < 41) {
                            pBlood->col.c.r = Ctr * 6;
                            if (Ctr < 20) {
                                pDiespr->Free = 1;
                                pBlood->tpage = 0xB5;
                                pBlood->col.c.r = Ctr * 3;
                            }
                        }
                        gte_store_sxy((s32 *)&pBlood->x3);
                        gDeathGdl = prim_draw_poly_gt4(gDeathGdl, pBlood);
                    }
                    pBlood++;
                }
            }
        }
        pDiespr->Ctr2++;
    }
}

/* Sets DIEDEMO_PARTNER_DIED when the partner is the one in routine 3, then loads the picture and the death sound. */
void Die_spr_load(void) {
    if (!(G.System_flg & SYS_CRITICAL_DEATH) && (G.Status_flg & STATUS_PARTNER) &&
        G.pEnemy[1]->Routine_0 == 3) {
        Diedemo.Free2 = DIEDEMO_PARTNER_DIED;
    }
    tim_load((s32)(gWorkHeap + 0x3B800), &gDeathTex, 0x14CF, 0);
    copy_colors_swap_channels((u16 *) (gDeathTex.palettes + 0x200), (u16 *) (gDeathTex.palettes + 0x200), 0x100);
    Die_snd_trans(0xC68);
}

/* Loads the player's death sound by character kind (G.Player.Id): its sound group
   (snd_push_group), its ids (gDeathSfxIds) and its file into gWorkHeap + 0x3100. */
void Die_snd_trans(u32 Size) {
    s32 file;

    switch (G.Player.Id) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
            snd_push_group(0x19D, 8, 1);
            gSndBankSfxIds[1] = gDeathSfxIds[1];
            file = 0x658;
            break;
        case 14:
            snd_push_group(0x19E, 8, 1);
            gSndBankSfxIds[1] = gDeathSfxIds[4];
            file = 0x65B;
            break;
        case 15:
            snd_push_group(0x19F, 8, 1);
            gSndBankSfxIds[1] = gDeathSfxIds[5];
            file = 0x65C;
            break;
        case 12:
            snd_push_group(0x1A0, 8, 1);
            gSndBankSfxIds[1] = gDeathSfxIds[2];
            file = 0x659;
            break;
        case 13:
            snd_push_group(0x1A1, 8, 1);
            gSndBankSfxIds[1] = gDeathSfxIds[3];
            file = 0x65A;
            break;
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 11:
        default:
            snd_push_group(0x19C, 8, 1);
            gSndBankSfxIds[1] = gDeathSfxIds[0];
            file = 0x657;
            break;
    }
    Cd_read(file, gWorkHeap + 0x3100, 1, "DIE EDH");
}
