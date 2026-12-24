#include "common.h"
#include "game.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "pad.h"
#include "player.h"
#include "sce.h"
#include "snd.h"

void effect_copy_swapped_record(void *dst_rec, void *src_rec) {
    MSEQUENCE *dst = dst_rec;
    MSEQUENCE *src = src_rec;

    *(s32 *)&dst->Routine0 = *(s32 *)&src->Routine0;
    dst->Transx = byteswap16(src->Transx);
    dst->Transy = byteswap16(src->Transy);
    *(s32 *)&dst->Add_x = *(s32 *)&src->Add_x;
    dst->Speed_x = byteswap16(src->Speed_x);
    dst->Speed_y = byteswap16(src->Speed_y);
    dst->Speed_z = byteswap16(src->Speed_z);
    dst->Free3 = byteswap16(src->Free3);
    dst->Free4 = byteswap16(src->Free4);
    dst->Free5 = byteswap16(src->Free5);
}

void effect_set_point_light(s32 r, s32 g, s32 b) {
    gGameLoop.flash_x = gCurEffect->Pos[0];
    gGameLoop.flash_y = gCurEffect->Pos[1];
    gGameLoop.flash_z = gCurEffect->Pos[2];
    gGameLoop.flash_r = r;
    gGameLoop.flash_g = g;
    gGameLoop.flash_b = b;
    gGameLoop.flash_frame = 0;
    gGameLoop.flash_flags = FLASH_ON | FLASH_OWN_LIGHT;
}

/* Entry 0 of Esp_tblj, for an effect with no routine. */
void dummy(void) {
}

void Esp_01(void) {
    SSEQUENCE *pAnm;

    gCurEffect->Be_flg = gCurEffect->Free3;
    gCurEffect->Tpage |= gCurEffect->Free4;
    gCurEffect->Anm_cnt = gCurEffect->Free0;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    gCurEffect->Mov_cnt += gCurEffect->Free2;
    effect_copy_swapped_record(gCurEffect, &gCurEffect->pMoveseq[gCurEffect->Mov_cnt]);
}

/* Esp_01 that starts at a random one of the Free5 + 1 animation entries from Free0 on. */
void Esp_02(void) {
    SSEQUENCE *pAnm;

    gCurEffect->Be_flg = gCurEffect->Free3;
    gCurEffect->Tpage |= gCurEffect->Free4;
    gCurEffect->Anm_cnt = gCurEffect->Free0 + Rnd() % (gCurEffect->Free5 + 1);
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    gCurEffect->Mov_cnt += gCurEffect->Free2;
    effect_copy_swapped_record(gCurEffect, &gCurEffect->pMoveseq[gCurEffect->Mov_cnt]);
}

/* After Free1 frames goes on to a later record of pMoveseq (Mov_cnt + Free2). */
void Esp_03(void) {
    if (gCurEffect->Free1 != 0) {
        gCurEffect->Free1--;
        return;
    }
    gCurEffect->Mov_cnt += gCurEffect->Free2;
    effect_copy_swapped_record(gCurEffect, &gCurEffect->pMoveseq[gCurEffect->Mov_cnt]);
}

/* After Free1 frames starts as Esp_01. */
void Esp_04(void) {
    if (gCurEffect->Free1 != 0) {
        gCurEffect->Free1--;
        return;
    }
    Esp_01();
}

/* In flight: under water it ends as a splash (effect 0x1A), and Id 0x1D runs handler Free0 too. Coming down on a
   floor or an object runs handler Free0, going into a wall's side Free1 (the floor is still the last frame's,
   Free4). */
void Esp_05(void) {
    Vec3i tvec;
    s32 ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        Esp_call3(gCurEffect->Mag | 0x1A010000, 0, &gIdentityMatrix, gCurEffect->Pos);
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        if (gCurEffect->Id == 0x1D) {
            Esp_tblj[gCurEffect->Free0]();
        }
        return;
    }
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    if (ground < tvec.y) {
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    if (Ground_in_flg != 0) {
        if (ground != *(s32 *)&gCurEffect->Free4) {
            Esp_tblj[gCurEffect->Free0]();
        } else {
            Esp_tblj[gCurEffect->Free1]();
        }
        return;
    }
    *(s32 *)&gCurEffect->Free4 = ground;
}

/* Ends the effect after Free0 frames. */
void Esp_06(void) {
    if (gCurEffect->Free0 != 0) {
        gCurEffect->Free0--;
    } else {
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
    }
}

/* Adds Free1 to Type and plays the sound Free5 at the effect's position (0x31F0001 when Padd0 is
   set), then starts as Esp_01. */
void Esp_07(void) {
    Vec3i vec;
    u32 bits;

    gCurEffect->Type += gCurEffect->Free1;
    bits = gCurEffect->Free5;
    vec.x = gCurEffect->Pos[0];
    vec.y = gCurEffect->Pos[1];
    vec.z = gCurEffect->Pos[2];
    bits = (bits << 16) + 1;
    if (gCurEffect->Padd0 != 0) {
        Snd_se_stad(0x31F0001, &vec);
    } else {
        Snd_se_stad(bits, &vec);
        gGameLoop.flash_flags = FLASH_ON;
    }
    Esp_01();
}

void Esp_08(void) {
    SSEQUENCE *pAnm;

    Esp_01();
    gCurEffect->Transx += (Rnd() % 5) << 9;
    gCurEffect->Anm_cnt += Rnd() & 1;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    gCurEffect->Hot_x += (s8) gCurEffect->Free0;
    gCurEffect->Hot_y += (s8) gCurEffect->Free1;
    gCurEffect->Hot_z += (s8) gCurEffect->Free2;
    gCurEffect->Cdir_x = gCurEffect->Free3 + (Rnd() % 5) * 3;
    gCurEffect->Cdir_y = gCurEffect->Free4 + (Rnd() % 5) * 3;
}

/* Widens by 0x100 a frame, and ends as in Esp_14. */
void Esp_09(void) {
    gCurEffect->Transx += 0x100;
    Esp_14();
}

/* Sets animation entry Free3 without drawing the effect yet (no ESP_BE_DRAW); but for Type 6 with a random Speed_z
   and up to 20 off Speed_y. */
void Esp_0a(void) {
    SSEQUENCE *pAnm;

    gCurEffect->Be_flg = ESP_BE_ANIM | ESP_BE_MOVE | ESP_BE_ACTIVE;
    gCurEffect->Anm_cnt = gCurEffect->Free3;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    if (gCurEffect->Type != 6) {
        gCurEffect->Speed_z = (Rnd() & 3) * 5;
        gCurEffect->Speed_y -= (Rnd() % 3) * 10;
    }
}

/* Esp_01, then Add and Speed scaled by Mag / 3000. */
void Esp_0b(void) {
    Esp_01();
    gCurEffect->Add_x = gCurEffect->Add_x * gCurEffect->Mag / 3000;
    gCurEffect->Add_y = gCurEffect->Add_y * gCurEffect->Mag / 3000;
    gCurEffect->Add_z = gCurEffect->Add_z * gCurEffect->Mag / 3000;
    gCurEffect->Speed_x = gCurEffect->Speed_x * gCurEffect->Mag / 3000;
    gCurEffect->Speed_y = gCurEffect->Speed_y * gCurEffect->Mag / 3000;
    gCurEffect->Speed_z = gCurEffect->Speed_z * gCurEffect->Mag / 3000;
}

/* At frame Free0 of its animation the effect starts a copy of itself. With Free2 set Padd0 counts the
   copies: ten at most, from the sixth each smaller than the last; from frame 19 the effect shrinks and
   its rise stops (Add_y, then Speed_y). The game writes the start in each arm (once after them: 3 instructions
   differ). */
void Esp_0c(void) {
    ESP_WORK *pEsp;
    u8 slot;

    if (gCurEffect->Free2 != 0) {
        if (gCurEffect->Padd0 < 10 && gCurEffect->Anm_cnt == gCurEffect->Free0) {
            gCurEffect->Padd0++;
            if (gCurEffect->Padd0 >= 6) {
                slot = Esp_call3((gCurEffect->Id << 24) | (gCurEffect->Type << 16) | (gCurEffect->Mag * 800 / 1000),
                                 gCurEffect->DirY, gCurEffect->pMat, &gCurEffect->Hot_x);
                if (slot < 0xFF) {
                    pEsp = &gEffectSlots[slot];
                    pEsp->Id2 = gCurEffect->Id2;
                    pEsp->Padd0 = gCurEffect->Padd0;
                }
            } else {
                slot = Esp_call3((gCurEffect->Id << 24) | (gCurEffect->Type << 16) | gCurEffect->Mag,
                                 gCurEffect->DirY, gCurEffect->pMat, &gCurEffect->Hot_x);
                if (slot < 0xFF) {
                    pEsp = &gEffectSlots[slot];
                    pEsp->Id2 = gCurEffect->Id2;
                    pEsp->Padd0 = gCurEffect->Padd0;
                }
            }
        }
        if (gCurEffect->Anm_cnt >= 19) {
            gCurEffect->Mag = gCurEffect->Mag * 980 / 1000;
            gCurEffect->Add_y = 0;
        }
        if (gCurEffect->Anm_cnt >= 21) {
            gCurEffect->Speed_y = 0;
        }
        return;
    }
    if (gCurEffect->Anm_cnt == gCurEffect->Free0) {
        slot = Esp_call3((gCurEffect->Id << 24) | (gCurEffect->Type << 16) | gCurEffect->Mag,
                         gCurEffect->DirY, gCurEffect->pMat, &gCurEffect->Hot_x);
        if (slot < 0xFF) {
            pEsp = &gEffectSlots[slot];
            pEsp->Id2 = gCurEffect->Id2;
            pEsp->Padd0 = gCurEffect->Padd0;
        }
    }
}

/* Turns the effect on (ESP_BE_START) and its Routine0 off. */
void Esp_0d(void) {
    gCurEffect->Be_flg = ESP_BE_START;
    gCurEffect->Routine0 = 0;
}

/* A bolt to the player's target: the first step hits it and lays a row of effects 432 units apart from here
   to it; the next ones flash the screen. */
void Esp_0e(void) {
    SVECTOR tsvec;
    Vec3i tvec;
    ATTACK_WORK Aw = { -200, 0, 100, 50 };

    switch (gCurEffect->Free0) {
    case 0: {
        ENEMY_WORK *pEnem;
        ESP_WORK *pEsp;
        u32 dirud;
        u32 kyori; /* the distance */
        s32 ax;
        s32 ay;
        s32 az;
        u32 kosuu; /* how many: one for every 432 units */
        s32 pos_y; /* how far one step rises */
        u32 dir_y;
        u8 slot;

        gCurEffect->Be_flg = gCurEffect->Free3;
        gGameLoop.flash_flags = FLASH_ON;
        tvec.x = gCurEffect->Pos[0];
        tvec.y = gCurEffect->Pos[1];
        tvec.z = gCurEffect->Pos[2];
        Snd_se_stad(0x01100001, &tvec);
        pEnem = *(ENEMY_WORK **)&G.Player.Sce_free2;
        Pos_em_at_ck((Vec3i *)pEnem->Atd, gCurEffect->DirY, &Aw, POS_AT_ALL | POS_AT_BY_HEIGHT | 0xE);
        dirud = 0;
        if (pEnem->Atd[0].Y > tvec.y) {
            dirud = (pEnem->Atd[0].Y - tvec.y) / 5;
        } else if (pEnem->Atd[0].Y < tvec.y) {
            dirud = (tvec.y - pEnem->Atd[0].Y) / 5;
        }
        ax = pEnem->Atd[0].X - gCurEffect->Pos[0];
        if (ax < 0) {
            ax = -ax;
        }
        tvec.x = ax;
        ay = pEnem->Atd[0].Y - gCurEffect->Pos[1];
        if (ay < 0) {
            ay = -ay;
        }
        tvec.y = ay;
        az = pEnem->Atd[0].Z - gCurEffect->Pos[2];
        if (az < 0) {
            az = -az;
        }
        tvec.z = az;
        kyori = SquareRoot0(tvec.y * tvec.y + SquareRoot0(tvec.x * tvec.x + tvec.z * tvec.z) *
                                              SquareRoot0(tvec.x * tvec.x + tvec.z * tvec.z));
        dir_y = Snd_se_dir_ck(gCurEffect->Pos[0], gCurEffect->Pos[2], pEnem->Atd[0].X, pEnem->Atd[0].Z) -
                gCurEffect->DirY;
        tsvec.x = gCurEffect->Hot_x;
        tsvec.y = gCurEffect->Hot_y;
        tsvec.z = gCurEffect->Hot_z;
        kosuu = kyori / 432;
        if (kosuu == 0) {
            kosuu = 1;
        }
        pos_y = (pEnem->Atd[0].Y - gCurEffect->Pos[1]) / kosuu;
        do {
            kosuu--;
            slot = Esp_call3(0x06012600, dir_y, gCurEffect->m, &tsvec);
            if (slot < 0xFF) {
                s32 a;
                s32 b;

                pEsp = &gEffectSlots[slot];
                pEsp->Cdir_x = (Rnd() % 30) * 10 - 150;
                pEsp->Cdir_y = (Rnd() % 50) * 40 - 1000;
                a = (Rnd() % 20) * 30 + 0x338;
                if (Rnd() & 2) {
                    s32 up = dirud + 0x800;

                    b = a + up;
                } else {
                    b = a + dirud;
                }
                pEsp->Cdir_z = b;
            } else {
                kosuu = 0;
            }
            tsvec.y += 0x1B0;
            tsvec.x -= pos_y;
        } while (kosuu != 0);
        Fade_set(FADE_COLOR, 0, FADE_ALL, 1);
        Fade_adjust(0, 0x2000, 0x8421, NULL);
        break;
    }
    case 1:
        Fade_adjust(0, 0x1800, 0x8421, NULL);
        break;
    case 2:
        Fade_adjust(0, 0x1600, 0x8421, NULL);
        break;
    case 3:
        Fade_off(0);
        break;
    case 4:
        Fade_set(FADE_COLOR, 0, FADE_ALL, 1);
        Fade_adjust(0, 0x1400, 0x8421, NULL);
        break;
    case 5:
        Fade_adjust(0, 0x1200, 0x8421, NULL);
        break;
    case 6:
        Fade_off(0);
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        break;
    case 7:
        break;
    }
    gCurEffect->Free0++;
}

/* A shot of weapon Padd0 + 9 in flight, with a light: water ends it in a splash and handler Free0 + Padd0; an enemy
   in reach or the end of Free2 frames runs the same handler. In a wall it goes back a step and a third first and
   runs Free1 + Padd0. */
void Esp_0f(void) {
    Vec3i tvec;
    ATTACK_WORK Aw = { -1400, 0, 350, 250 };
    s32 ground;
    s32 attack;

    ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        gCurEffect->Pos[1] += 500;
        Esp_call3(0x1A051C00, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        Esp_tblj[gCurEffect->Free0 + gCurEffect->Padd0]();
        return;
    }
    gCurEffect->Free2--;
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    effect_set_point_light(160, 130, 60);
    ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    *(s32 *)&gCurEffect->Free4 = ground - 10;
    tvec.y += 1000;
    attack = (s32) Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw,
                                gCurEffect->Padd0 + (POS_AT_ALL | POS_AT_BY_HEIGHT | 9));
    tvec.y -= 2000;
    attack += (s32) Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw,
                                 gCurEffect->Padd0 + (POS_AT_ALL | POS_AT_BY_HEIGHT | 9));
    if (attack != 0 || gCurEffect->Free2 == 0) {
        gCurEffect->Be_flg |= ESP_BE_SMALL_BLAST;
        G.Wep_hit_pos.x = gCurEffect->Pos[0];
        G.Wep_hit_pos.y = gCurEffect->Pos[1];
        G.Wep_hit_pos.z = gCurEffect->Pos[2];
        Esp_tblj[gCurEffect->Free0 + gCurEffect->Padd0]();
    } else if (Ground_in_flg != 0) {
        gCurEffect->Speed_x -= gCurEffect->Add_x;
        gCurEffect->Speed_y -= gCurEffect->Add_y;
        gCurEffect->Speed_z -= gCurEffect->Add_z;
        gCurEffect->Mov_x -= gCurEffect->Speed_x;
        gCurEffect->Mov_y -= gCurEffect->Speed_y;
        gCurEffect->Mov_z -= gCurEffect->Speed_z;
        gCurEffect->Speed_x -= gCurEffect->Add_x;
        gCurEffect->Speed_y -= gCurEffect->Add_y;
        gCurEffect->Speed_z -= gCurEffect->Add_z;
        gCurEffect->Mov_x -= gCurEffect->Speed_x / 3;
        gCurEffect->Mov_y -= gCurEffect->Speed_y / 3;
        gCurEffect->Mov_z -= gCurEffect->Speed_z / 3;
        Esp_pos();
        Esp_tblj[gCurEffect->Free1 + gCurEffect->Padd0]();
    }
}

/* Keeps the floor's height in Free4, then flies on as Esp_05 with handler Free2 as its Routine0. */
void Esp_10(void) {
    Vec3i tvec;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    *(s32 *)&gCurEffect->Free4 = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    gCurEffect->Routine0 = gCurEffect->Free2;
    gCurEffect->Routine1 = 5;
}

/* A shot leaves the player's weapon (effect 0x16, step 0xF); weapon 9's lasts 10 to 12 frames, the others' 15. */
void Esp_11(void) {
    Vec3i tvec;
    SVECTOR size;
    SSEQUENCE *pAnm;

    gCurEffect->Padd0 = G.Player.Type - 9;
    gCurEffect->Routine0 = 0x16;
    gCurEffect->Routine1 = 0xF;
    gCurEffect->Be_flg = ESP_BE_START | ESP_BE_LOCAL_MOVE | ESP_BE_SEMITRANS;
    gCurEffect->Tpage |= 0x20;
    gCurEffect->Anm_cnt = 0x12;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    /* FAKE: never true (a byte) and no code is left of it: a stand-in, the original's words are unknown. G's address
       outlives the block above, which fits a dead block here. Without it 5 instructions differ, and gcc drops a test
       with an empty body. */
    if ((u8) G.Player.Type & 0x100) {
        pAnm = (SSEQUENCE *) (s32) G.Player.Type;
    }
    if ((G.Player.Type & 0x1F) == ITEM_G_LAUNCHER_GRENADE) {
        gCurEffect->Free2 = Rnd() % 3 + 10;
    } else {
        gCurEffect->Free2 = 15;
    }
    Esp_0f();
}

/* Widens the sprite by 0x100 a frame. */
void Esp_12(void) {
    gCurEffect->Transx += 0x100;
}

/* The size of an effect, by Padd0, each stage Padd1 frames long: 3 waits, 2 grows, 1 shrinks, 0 ends it. With Padd2
   set, from frame 16 on and while wider than 0x1000, it also hurts an enemy in reach (Esp_28). */
void Esp_13(void) {
    if (gCurEffect->Padd2 != 0) {
        if (gCurEffect->Free5 >= 16 && gCurEffect->Transx > 0x1000) {
            Esp_28();
        }
        gCurEffect->Free5++;
    }
    switch (gCurEffect->Padd0) {
    case 0:
        gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
        break;
    case 1:
        if (gCurEffect->Padd1 != 0) {
            gCurEffect->Padd1--;
            gCurEffect->Transx = gCurEffect->Transx * 990 / 1000;
            gCurEffect->Transy = gCurEffect->Transy * 980 / 1000;
        } else {
            gCurEffect->Padd0 = 0;
        }
        break;
    case 2:
        if (gCurEffect->Padd1 != 0) {
            gCurEffect->Padd1--;
            gCurEffect->Transx = gCurEffect->Transx * 1009 / 1000;
            gCurEffect->Transy = gCurEffect->Transy * 1002 / 1000;
        } else {
            gCurEffect->Padd0 = 1;
            gCurEffect->Padd1 = Rnd() % 11 + 90;
        }
        break;
    case 3:
        if (gCurEffect->Padd1 != 0) {
            gCurEffect->Padd1--;
        } else {
            gCurEffect->Padd0 = 2;
            gCurEffect->Padd1 = (Rnd() & 7) + 30;
        }
        break;
    }
}

/* Ends the effect once it is in a wall or under the floor. */
void Esp_14(void) {
    Vec3i tvec;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    if (Ground_in_flg != 0) {
        gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
    }
}

void Esp_15(void) {
    if (gCurEffect->Free0 != 0) {
        if (!(gCurEffect->Free0 & 1)) {
            if (gCurEffect->Pos[0] + gCurEffect->Pos[1] + gCurEffect->Pos[2] != 0) {
                Esp_call3((gCurEffect->Mag + 0xB00) | 0x03090000, 0, &gIdentityMatrix, gCurEffect->Pos);
            }
        }
        gCurEffect->Free0--;
    }
}

/* Each frame starts effect 3, type 0xB, at its place, half as large again. */
void Esp_16(void) {
    Esp_call3(((gCurEffect->Mag * 0x96) / 100) | 0x030B0000, 0, &gIdentityMatrix, gCurEffect->Pos);
}

/* Each frame starts effect 3, type 0xA, at its place. */
void Esp_17(void) {
    Esp_call3(0x030A1800, 0, &gIdentityMatrix, gCurEffect->Pos);
}

/* A shot in flight, with a light (attack 0x11): it ends past 32000 on either axis; an enemy in reach, at its height
   or at the floor under it, runs handler Free0; in a wall it goes back a step and a third and runs Free1. */
void Esp_18(void) {
    Vec3i tvec;
    ATTACK_WORK Aw = { -800, 0, 400, 200 };

    if (gCurEffect->Pos[0] > 32000 || gCurEffect->Pos[2] > 32000) {
        gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
    }
    if (gCurEffect->Pos[0] < -32000 || gCurEffect->Pos[2] < -32000) {
        gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
    }
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    effect_set_point_light(160, 130, 60);
    if (Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw, POS_AT_ALL | POS_AT_BY_HEIGHT | 0x11) != 0) {
        G.Wep_hit_pos.x = gCurEffect->Pos[0];
        G.Wep_hit_pos.y = gCurEffect->Pos[1];
        G.Wep_hit_pos.z = gCurEffect->Pos[2];
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    tvec.y = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    *(s32 *)&gCurEffect->Free4 = tvec.y - 10;
    if (Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw, POS_AT_BY_HEIGHT | 0x11) != 0) {
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    if (Ground_in_flg != 0) {
        gCurEffect->Speed_x -= gCurEffect->Add_x;
        gCurEffect->Speed_y -= gCurEffect->Add_y;
        gCurEffect->Speed_z -= gCurEffect->Add_z;
        gCurEffect->Mov_x -= gCurEffect->Speed_x;
        gCurEffect->Mov_y -= gCurEffect->Speed_y;
        gCurEffect->Mov_z -= gCurEffect->Speed_z;
        gCurEffect->Speed_x -= gCurEffect->Add_x;
        gCurEffect->Speed_y -= gCurEffect->Add_y;
        gCurEffect->Speed_z -= gCurEffect->Add_z;
        gCurEffect->Mov_x -= gCurEffect->Speed_x / 3;
        gCurEffect->Mov_y -= gCurEffect->Speed_y / 3;
        gCurEffect->Mov_z -= gCurEffect->Speed_z / 3;
        Esp_pos();
        Esp_tblj[gCurEffect->Free1]();
    }
}

/* Ends the effect once it is under water. */
void Esp_19(void) {
    s32 ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);

    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
    }
}

/* Adds Free3 to the width and Free4 to the height each frame. */
void Esp_1a(void) {
    gCurEffect->Transx += gCurEffect->Free3;
    gCurEffect->Transy += gCurEffect->Free4;
}

/* Starts at one of the first three animation entries, keeps the floor's height in Free4 and goes on with handlers
   0x3A (it grows for 8 to 10 frames, then shrinks) and 0x1C. */
void Esp_1b(void) {
    Vec3i tvec;
    SSEQUENCE *pAnm;

    gCurEffect->Be_flg = ESP_BE_START | ESP_BE_SEMITRANS;
    gCurEffect->Tpage |= 0x20;
    gCurEffect->Anm_cnt = Rnd() % 3;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    /* the floor's height, over both halves */
    *(s32 *)&gCurEffect->Free4 = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    gCurEffect->Routine0 = 0x3A;
    gCurEffect->Routine1 = 0x1C;
    gCurEffect->Padd0 = 2;
    gCurEffect->Padd1 = Rnd() % 3 + 8;
}

/* Ends it under water and stops it once Speed_x is below 0. The floor is looked for from 900 above: one higher than
   the effect, or another than the last frame's, runs handler Free0, a wall's side Free1 (as in Esp_05). */
void Esp_1c(void) {
    Vec3i tvec;
    s32 ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
    }
    if (gCurEffect->Speed_x < 0) {
        gCurEffect->Speed_x = gCurEffect->Add_x = 0;
    }
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1] - 900;
    tvec.z = gCurEffect->Pos[2];
    ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    tvec.y += 900;
    if (ground < tvec.y) {
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    if (Ground_in_flg != 0) {
        if (ground != *(s32 *)&gCurEffect->Free4) {
            Esp_tblj[gCurEffect->Free0]();
        } else {
            Esp_tblj[gCurEffect->Free1]();
        }
    }
    *(s32 *)&gCurEffect->Free4 = ground;
}

void Esp_1d(void) {
    Vec3i tvec;
    u8 slot;

    if (gCurEffect->Speed_x <= 0) {
        gCurEffect->Speed_x = gCurEffect->Add_x = 0;
    } else if (gCurEffect->Speed_x >= 61 && gCurEffect->Free0 % 15 == 0) {
        slot = Esp_call3((gCurEffect->Mag * 4 / 5) | 0x05040000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        if (slot < 0xFF) {
            gEffectSlots[slot].Padd2 = 1;
        }
    }
    gCurEffect->Free0++;
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1] - 100;
    tvec.z = gCurEffect->Pos[2];
    Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    if (Ground_in_flg != 0) {
        Esp_tblj[gCurEffect->Free1]();
    }
}

void Esp_1e(void) {
    Esp_02();
    if (gCurEffect->Type == 4) {
        gCurEffect->Padd0 = 2;
        gCurEffect->Padd1 = (Rnd() & 7) + 2;
    } else {
        gCurEffect->Padd0 = 3;
        gCurEffect->Padd1 = Rnd() % 6 * 50 + 700;
    }
}

void Esp_1f(void) {
    u8 slot;

    if (gCurEffect->Padd1 >= 4) {
        if (gCurEffect->Padd0 != 0) {
            if (gCurEffect->Padd0 < 3) {
                slot = Esp_call3(gCurEffect->Mag | 0x0A000000, gCurEffect->DirY, gCurEffect->pMat, &gCurEffect->Hot_x);
                if (slot < 0xFF) {
                    gEffectSlots[slot].Padd0 = gCurEffect->Padd0 + 1;
                }
            }
        } else {
            slot = Esp_call3(gCurEffect->Mag | 0x0A000000, gCurEffect->DirY, gCurEffect->pMat, &gCurEffect->Hot_x);
            if (slot < 0xFF) {
                gEffectSlots[slot].Padd0 = 1;
                gEffectSlots[slot].Padd1 = 1;
            }
        }
        Esp_10();
        gCurEffect->Routine1 = 0x35;
    } else {
        gCurEffect->Padd1++;
    }
}

/* Hurts the player or the partner within 800, with damage 20 and, with ESP_TYPE_POISON, poison; then runs handler
   Free0. Until then it grows: 3.8% wider a frame for 20 frames, 0.5% higher all the while. */
void Esp_20(void) {
    Vec3i tvec;
    ENEMY_WORK *pAem;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    pAem = Pos_pl_at_ck(&tvec, 800, 20);
    if (pAem != NULL) {
        if (pAem->Id < 16) {
            if (gCurEffect->Type & ESP_TYPE_POISON) {
                G.Player.Poison_timer = 5400;
                G.Player.Poison_down = 30;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            }
            rumble_add_motor0(8, 0);
            rumble_add_motor1_ramp(14, 180, 60, 0);
        } else if (gCurEffect->Type & ESP_TYPE_POISON) {
            G.partner_flags |= PARTNER_POISONED;
        }
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    if (gCurEffect->Padd0 < 20) {
        gCurEffect->Transx += gCurEffect->Transx * 38 / 1000;
        gCurEffect->Padd0++;
    } else {
        gCurEffect->Transx = gCurEffect->Transx;
    }
    gCurEffect->Transy += gCurEffect->Transy * 5 / 1000;
}

void Esp_21(void) {
    SSEQUENCE *pAnm;

    if (gCurEffect->Free1 != 0) {
        gCurEffect->Free1--;
        if (gCurEffect->Anm_cnt == 0x12) {
            gCurEffect->Be_flg = ESP_BE_ACTIVE;
            gCurEffect->Anm_cnt = 0xB;
            pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
            gCurEffect->Anm_time = pAnm->Time;
        }
    } else {
        gCurEffect->Be_flg = ESP_BE_START | ESP_BE_FOLLOW | ESP_BE_SEMITRANS;
        gCurEffect->Free1 = Rnd() % 30 + 60;
    }
}

/* Bounce: the low byte of Padd1 is a sign, flipped each time. */
void Esp_22(void) {
    if (gCurEffect->Free3 != 0) {
        if (gCurEffect->Speed_y < gCurEffect->Padd2) {
            gCurEffect->Speed_x = (s8) gCurEffect->Padd1 * (Rnd() % 70 + 50);
            gCurEffect->Speed_z = (s8) gCurEffect->Padd1 * (Rnd() % 50);
            gCurEffect->Speed_y = Rnd() % 20 + 40;
            gCurEffect->Padd2 = -(gCurEffect->Speed_y * 3) / 10;
            gCurEffect->Padd1 = (s8) ((s8) gCurEffect->Padd1 * -1);
            gCurEffect->Free3 = 0;
        }
    } else if (gCurEffect->Speed_y <= 0) {
        gCurEffect->Free3 = 1;
    }
}

/* Ends the effect. */
void Esp_23(void) {
    gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
}

/* Starts a new swing of the fall of Esp_22: down and to the side Padd1 says, at random speeds, the side changing
   over each time; Padd2 is the rise at which the next one starts. Puts it back at its last place. */
void Esp_24(void) {
    gCurEffect->Speed_x = (s8) gCurEffect->Padd1 * (Rnd() % 70 + 50);
    gCurEffect->Speed_z = (s8) gCurEffect->Padd1 * (Rnd() % 50);
    gCurEffect->Speed_y = Rnd() % 20 + 40;
    gCurEffect->Padd2 = -(gCurEffect->Speed_y * 3) / 10;
    gCurEffect->Padd1 = (s8) ((s8) gCurEffect->Padd1 * -1);
    *(s32 *) &gCurEffect->Pos[0] = *(s32 *) &gCurEffect->Old_x; /* x and y copied as one word */
    gCurEffect->Pos[2] = gCurEffect->Old_z;
}

/* Stops the effect at animation entry 6, both its routines off. */
void Esp_25(void) {
    SSEQUENCE *pAnm;

    *(s32 *) &gCurEffect->Routine0 = 0; /* Routine0 to Free1 in one store */
    gCurEffect->Add_x = gCurEffect->Add_y = 0;
    gCurEffect->Speed_x = gCurEffect->Speed_y = 0;
    gCurEffect->Anm_cnt = 6;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    gCurEffect->Be_flg &= ESP_BE_ANIM | ESP_BE_DRAW | ESP_BE_ACTIVE;
}

/* Stops it along x and takes away handler Free1. */
void Esp_26(void) {
    gCurEffect->Free1 = gCurEffect->Speed_x = gCurEffect->Add_x = 0;
}

void Esp_27(void) {
    gCurEffect->Routine0 = 0x54;
    gCurEffect->Routine1 = 0;
    Esp_call3(gCurEffect->Mag | 0x14000000, 0, &gIdentityMatrix, gCurEffect->Pos);
}

void Esp_28(void) {
    Vec3i tvec;
    ATTACK_WORK Aw = { -600, 0, 300, 150 };

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1] - 100;
    tvec.z = gCurEffect->Pos[2];
    if (Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw, POS_AT_BY_HEIGHT | POS_AT_POWER(2) | 0xA) != 0) {
        Esp_32();
    }
}

void Esp_29(void) {
    Esp_call3((gCurEffect->Free0 << 0x10) | 0x09000800, Rnd() * 0x10, gCurEffect->pMat, &gCurEffect->Hot_x);
    Esp_call3(((gCurEffect->Free0 + 1) << 0x10) | 0x09001000, Rnd() * 0x10, gCurEffect->pMat, &gCurEffect->Hot_x);
    Esp_call3(((gCurEffect->Free0 + 2) << 0x10) | 0x09000C00, Rnd() * 0x10, gCurEffect->pMat, &gCurEffect->Hot_x);
    gCurEffect->Routine0 = 0x2A;
}

void Esp_2a(void) {
    Esp_call3(((gCurEffect->Free0 + 3) << 0x10) | 0x09000C00, Rnd() * 0x10, gCurEffect->pMat, &gCurEffect->Hot_x);
    Esp_call3(((gCurEffect->Free0 + 4) << 0x10) | 0x09000A00, Rnd() * 0x10, gCurEffect->pMat, &gCurEffect->Hot_x);
    gCurEffect->Routine0 = 0;
}

/* Lies down on the floor (height Free5) with animation entry 0x1E, both its routines off and moving no more. */
void Esp_2b(void) {
    SSEQUENCE *pAnm;

    gCurEffect->Routine0 = 0;
    gCurEffect->Routine1 = 0;
    gCurEffect->Pos[1] = gCurEffect->Free5;
    gCurEffect->Anm_cnt = 0x1E;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    gCurEffect->Be_flg &= ~ESP_BE_MOVE;
}

void Esp_2c(void) {
    Vec3i vec;
    u32 bits;

    gCurEffect->Free0 = 0x23;
    gCurEffect->Speed_x = gCurEffect->Speed_x * 60 / 100;
    gCurEffect->Speed_y = -(gCurEffect->Speed_y * 40) / 100;
    gCurEffect->Speed_z = (Rnd() & 3) * 3;
    bits = (gCurEffect->Free3 << 16) | 1;
    vec.x = gCurEffect->Pos[0];
    vec.y = gCurEffect->Pos[1];
    vec.z = gCurEffect->Pos[2];
    Snd_se_stad(bits, &vec);
}

/* Bounces off a wall: Speed_x turned round, a little random Speed_z and the sound Free3. The next wall ends it
   (Free1 is 0x23). */
void Esp_2d(void) {
    Vec3i vec;
    u32 bits;

    gCurEffect->Free1 = 0x23;
    gCurEffect->Speed_x *= -1;
    gCurEffect->Speed_z = (Rnd() & 3) * 3;
    bits = (gCurEffect->Free3 << 16) | 1;
    vec.x = gCurEffect->Pos[0];
    vec.y = gCurEffect->Pos[1];
    vec.z = gCurEffect->Pos[2];
    Snd_se_stad(bits, &vec);
}

void Esp_2e(void) {
    gCurEffect->Speed_y = gCurEffect->Free0 = gCurEffect->Add_y = 0;
    gCurEffect->Routine0 = 0x13;
    gCurEffect->Routine1 = 0x1D;
    gCurEffect->Speed_x = 180;
    gCurEffect->Add_x = 0xF6 - Rnd() % 11;
    gCurEffect->Padd1 = (Rnd() & 7) + 0x26;
    gCurEffect->Free3 &= 0xFFFE;
}

/* A blast, a step a frame by Free3: first the sound, for Type 12 the damage (attack 9, twice, the second 900 lower)
   and three effects; in step 4 a last effect and the end. With Free2 0xFF the effects start higher up. */
void Esp_2f(void) {
    Vec3i tvec;
    ATTACK_WORK Aw[2] = { { -2000, 0, 1000, 500 }, { -1000, 0, 500, 250 } };

    switch (gCurEffect->Free3) {
    case 0: {
        u16 size = (gCurEffect->Type - 12) * 0xA00;

        tvec.x = gCurEffect->Pos[0];
        tvec.y = gCurEffect->Pos[1];
        tvec.z = gCurEffect->Pos[2];
        gCurEffect->Be_flg = ESP_BE_LOCAL_MOVE | ESP_BE_ACTIVE;
        gCurEffect->Routine0 = 0;
        gCurEffect->Routine1 = 0x2F;
        if (gCurEffect->Type == 12) {
            Snd_se_stad(0x01110001, &tvec);
            Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw[gCurEffect->Type - 12], POS_AT_BY_HEIGHT | POS_AT_POWER(1) | 9);
            tvec.y += 900;
            Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw[gCurEffect->Type - 12], POS_AT_BY_HEIGHT | POS_AT_POWER(1) | 9);
        } else {
            Snd_se_stad(0x01140001, &tvec);
        }
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 470;
        }
        Esp_call3((size + 0x1700) | 0x031F0000, 0, &gIdentityMatrix, gCurEffect->Pos);
        Esp_call3((size + 0x1F00) | 0x040C0000, 0, &gIdentityMatrix, gCurEffect->Pos);
        Esp_call3((size + 0x1700) | 0x041D0000, 0, &gIdentityMatrix, gCurEffect->Pos);
        gCurEffect->Free3 = 1;
        break;
    }
    case 1:
        gCurEffect->Free3 = 2;
        break;
    case 2:
        gCurEffect->Free3 = 3;
        break;
    case 3:
        gCurEffect->Free3 = 4;
        break;
    case 4:
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 600;
        }
        Esp_call3(0x04152700, 0, &gIdentityMatrix, gCurEffect->Pos);
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        break;
    }
}

/* A blast of two frames: the sound, the damage (attack 10, twice), two effects, and three more thrown ahead and to
   each side, whose Padd2 makes them hurt enemies too (Esp_13). */
void Esp_30(void) {
    Vec3i tvec;
    ATTACK_WORK Aw[2] = { { -1200, 0, 600, 300 }, { -600, 0, 300, 150 } };
    u8 slot;

    switch (gCurEffect->Free3) {
    case 0:
        tvec.x = gCurEffect->t[0];
        tvec.y = gCurEffect->t[1];
        tvec.z = gCurEffect->t[2];
        gCurEffect->Free3 = 1;
        gCurEffect->Be_flg = ESP_BE_ACTIVE;
        gCurEffect->t[0] = gCurEffect->Pos[0];
        gCurEffect->t[1] = gCurEffect->Pos[1];
        gCurEffect->t[2] = gCurEffect->Pos[2];
        gCurEffect->Routine0 = 0;
        gCurEffect->Routine1 = 0x30;
        Snd_se_stad(0x01120001, (Vec3i *) gCurEffect->t);
        if (!(gCurEffect->Be_flg & ESP_BE_SMALL_BLAST)) {
            Pos_em_at_ck((Vec3i *) gCurEffect->t, gCurEffect->DirY, &Aw[0], POS_AT_BY_HEIGHT | 0xA);
            tvec.y += 1800;
            Pos_em_at_ck((Vec3i *) gCurEffect->t, gCurEffect->DirY, &Aw[0], POS_AT_BY_HEIGHT | 0xA);
            tvec.y += 1800;
            Esp_call3(0x040C2800, 0, gCurEffect->m, NULL);
            Esp_call3(0x041D2700, 0, gCurEffect->m, NULL);
            slot = Esp_call3(((Rnd() & 7) * 0x300 + 0x1C00) | 0x05050000, gCurEffect->DirY + (Rnd() % 40),
                             gCurEffect->m, NULL);
            if (slot < 0xFF) {
                gEffectSlots[slot].Speed_x += Rnd() % 25;
                gEffectSlots[slot].Add_y += Rnd() & 7;
                gEffectSlots[slot].Padd2 = 1;
            }
            slot = Esp_call3(((Rnd() & 7) * 0x300 + 0x1C00) | 0x05050000, gCurEffect->DirY + (Rnd() % 80) + 400,
                             gCurEffect->m, NULL);
            if (slot < 0xFF) {
                gEffectSlots[slot].Speed_x += Rnd() % 25;
                gEffectSlots[slot].Add_y += Rnd() & 7;
                gEffectSlots[slot].Padd2 = 1;
            }
            slot = Esp_call3(((Rnd() & 7) * 0x300 + 0x1C00) | 0x05050000, gCurEffect->DirY + (Rnd() % 80) - 400,
                             gCurEffect->m, NULL);
            if (slot < 0xFF) {
                gEffectSlots[slot].Speed_x += Rnd() % 25;
                gEffectSlots[slot].Add_y += Rnd() & 7;
                gEffectSlots[slot].Padd2 = 1;
            }
        } else {
            Pos_em_at_ck((Vec3i *) gCurEffect->t, gCurEffect->DirY, &Aw[1], POS_AT_BY_HEIGHT | 0xA);
            tvec.y -= 1800;
            Pos_em_at_ck((Vec3i *) gCurEffect->t, gCurEffect->DirY, &Aw[1], POS_AT_BY_HEIGHT | 0xA);
            tvec.y += 1800;
            Esp_call3(0x040C2800, 0, gCurEffect->m, NULL);
            Esp_call3(0x041D2700, 0, gCurEffect->m, NULL);
        }
        gCurEffect->t[0] = tvec.x;
        gCurEffect->t[1] = tvec.y;
        gCurEffect->t[2] = tvec.z;
        break;
    case 1:
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        break;
    }
}

/* A blast, a step a frame by Free3: first the sound, the damage (attack 11, twice, the second 1800 lower) and three
   effects, then one more each step; the last ends it. With Free2 0xFF each starts higher up. */
void Esp_31(void) {
    Vec3i tvec;
    ATTACK_WORK Aw[2] = { { -1200, 0, 600, 300 }, { -600, 0, 300, 150 } };

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    switch (gCurEffect->Free3) {
    case 0:
        gCurEffect->Free3 = 1;
        gCurEffect->Be_flg = ESP_BE_ANIM | ESP_BE_MOVE | ESP_BE_LOCAL_MOVE | ESP_BE_ACTIVE;
        gCurEffect->Routine0 = 0;
        gCurEffect->Routine1 = 0x31;
        Snd_se_stad(0x01130001, &tvec);
        if (!(gCurEffect->Be_flg & ESP_BE_SMALL_BLAST)) {
            Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw[0], POS_AT_BY_HEIGHT | POS_AT_POWER(1) | 0xB);
            tvec.y += 1800;
            Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw[0], POS_AT_BY_HEIGHT | POS_AT_POWER(1) | 0xB);
        } else {
            Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw[1], POS_AT_BY_HEIGHT | POS_AT_POWER(1) | 0xB);
            tvec.y += 1800;
            Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw[1], POS_AT_BY_HEIGHT | POS_AT_POWER(1) | 0xB);
        }
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 470;
            gCurEffect->Speed_y = 240;
            gCurEffect->Speed_x = gCurEffect->Add_x = 0;
            gCurEffect->Add_y = 0;
        } else {
            gCurEffect->Speed_x = 0;
            gCurEffect->Speed_y = 240;
            gCurEffect->Add_x = -23;
            gCurEffect->Add_y = 0;
        }
        Esp_call3(0x030F2000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        Esp_call3(0x040C2000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        Esp_call3(0x041D1800, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        break;
    case 1:
        gCurEffect->Free3 = 2;
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 600;
        }
        Esp_call3(0x031F2000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 470;
        }
        break;
    case 2:
        gCurEffect->Free3 = 3;
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 600;
        }
        Esp_call3(0x03142000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        break;
    case 3:
        gCurEffect->Free3 = 4;
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 600;
        }
        Esp_call3(0x040D2800, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        break;
    case 4:
        if (gCurEffect->Free2 == 0xFF) {
            gCurEffect->Pos[1] -= 600;
        }
        Esp_call3(0x030F2000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        break;
    }
}

void Esp_32(void) {
    gCurEffect->Free0 = 0x40;
    gCurEffect->Speed_x = gCurEffect->Free1 = gCurEffect->Add_x = 0;
    gCurEffect->Free3 &= ~2;
}

/* Stops where it hit: a sound, effect 3, type 0xF, and both its routines off. */
void Esp_33(void) {
    Vec3i tvec;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    Snd_se_stad(0x03060001, &tvec);
    Esp_call3(0x030F1400, 0, &gIdentityMatrix, gCurEffect->Pos);
    gCurEffect->Add_x = gCurEffect->Add_y = 0;
    gCurEffect->Speed_x = gCurEffect->Speed_y = 0;
    *(s32 *) &gCurEffect->Routine0 = 0; /* Routine0 to Free1 in one store */
}

void Esp_34(void) {
    Vec3i tvec;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    Snd_se_stad(0x03040001, &tvec);
    gCurEffect->Anm_cnt = 0xD;
    gCurEffect->Anm_time = 2;
    Esp_call3(0x030F2800, 0, &gIdentityMatrix, gCurEffect->Pos);
    gCurEffect->Add_x = gCurEffect->Add_y = 0;
    gCurEffect->Speed_x = gCurEffect->Speed_y = 0;
    gCurEffect->Be_flg = ESP_BE_ANIM | ESP_BE_SEMITRANS | ESP_BE_DRAW | ESP_BE_ACTIVE;
    *(s32 *) &gCurEffect->Routine0 = 0; /* Routine0 to Free1 in one store */
}

/* In flight: hurts the player or the partner within 500, with damage 5 and a sound, and goes on. Water or coming
   down on a floor or an object runs handler Free0, a wall's side Free1 (as in Esp_05). */
void Esp_35(void) {
    Vec3i tvec;
    s32 ground;
    ENEMY_WORK *pAem;
    s32 bits;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    pAem = Pos_pl_at_ck(&tvec, 500, 5);
    if (pAem != NULL) {
        bits = (pAem->Be_flg & EM_BE_SE_SECOND_HALF) ? 0x03160000 : 0x03060000;
        Snd_se_stad(bits | 1, &tvec);
        if (pAem->Id < 16) {
            rumble_add_motor0(8, 0);
            rumble_add_motor1_ramp(14, 180, 60, 0);
        }
        return;
    }
    if (ground < tvec.y) {
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    if (Ground_in_flg != 0) {
        if (ground != *(s32 *)&gCurEffect->Free4) {
            Esp_tblj[gCurEffect->Free0]();
        } else {
            Esp_tblj[gCurEffect->Free1]();
        }
    }
    *(s32 *)&gCurEffect->Free4 = ground;
}

void Esp_36(void) {
    Esp_10();
    gCurEffect->Routine1 = 0x38;
    gCurEffect->Cdir_y = gCurEffect->Free3;
}

/* Makes the sprite narrower and higher: by 5% and 9% a frame for 20 frames, then by 0.5% and 1%. */
void Esp_37(void) {
    if (gCurEffect->Padd0 < 20) {
        gCurEffect->Transx -= gCurEffect->Transx * 50 / 1000;
        gCurEffect->Transy += gCurEffect->Transy * 90 / 1000;
        gCurEffect->Padd0++;
    } else {
        gCurEffect->Transx -= gCurEffect->Transx * 5 / 1000;
        gCurEffect->Transy += gCurEffect->Transy * 10 / 1000;
    }
}

/* In flight: hurts the player or the partner within 600 as Esp_20 does and runs handler Free0. Water, or the lowest
   floor or an object 700 below it, starts effect 3, type 0xF, and does the same; a wall's side runs Free1. */
void Esp_38(void) {
    Vec3i tvec;
    ENEMY_WORK *pAem;
    s32 ground;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    pAem = Pos_pl_at_ck(&tvec, 600, 20);
    if (pAem != NULL) {
        if (pAem->Id < 16) {
            if (gCurEffect->Type & ESP_TYPE_POISON) {
                G.Player.Poison_timer = 5400;
                G.Player.Poison_down = 30;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            }
            rumble_add_motor0(8, 0);
            rumble_add_motor1_ramp(14, 180, 60, 0);
        } else if (gCurEffect->Type & ESP_TYPE_POISON) {
            G.partner_flags |= PARTNER_POISONED;
        }
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        Esp_call3(0x030F2800, 0, &gIdentityMatrix, gCurEffect->Pos);
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1] + 700;
    tvec.z = gCurEffect->Pos[2];
    ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0);
    if (ground < tvec.y) {
        Esp_call3(0x030F2800, 0, &gIdentityMatrix, gCurEffect->Pos);
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    if (Ground_in_flg != 0) {
        if (ground != *(s32 *)&gCurEffect->Free4) {
            Esp_tblj[gCurEffect->Free0]();
        } else {
            Esp_tblj[gCurEffect->Free1]();
        }
    }
    *(s32 *)&gCurEffect->Free4 = ground;
}

void Esp_39(void) {
    Vec3i tvec;
    s32 ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        gCurEffect->Add_y = 0;
        gCurEffect->Speed_y = 0;
        gCurEffect->Pos[1] = ground;
    }
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    if (Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0) < tvec.y) {
        gCurEffect->Add_y = 0;
        gCurEffect->Speed_y = 0;
    }
    if (gCurEffect->Transy > 0x1000) {
        gCurEffect->Routine0 = 0;
        gCurEffect->Routine1 = 0x39;
        gCurEffect->Transx += gCurEffect->Transx * 100 / 1000;
        gCurEffect->Transy -= gCurEffect->Transy * 300 / 1000;
    } else {
        gCurEffect->Transx = 0x1100;
        gCurEffect->Transy = 0xA00;
        gCurEffect->Mag += gCurEffect->Mag * 30 / 100;
        Esp_34();
    }
}

/* The size of an effect, by Padd0, each stage Padd1 frames long: 2 grows by 1% a frame, 1 shrinks fast (12% and
   20%), 0 ends it. */
void Esp_3a(void) {
    switch (gCurEffect->Padd0) {
    case 0:
        gCurEffect->Be_flg = gCurEffect->Routine0 = 0;
        break;
    case 1:
        if (gCurEffect->Padd1 != 0) {
            gCurEffect->Padd1--;
            gCurEffect->Transx = gCurEffect->Transx * 880 / 1000;
            gCurEffect->Transy = gCurEffect->Transy * 800 / 1000;
        } else {
            gCurEffect->Padd0 = 0;
        }
        break;
    case 2:
        if (gCurEffect->Padd1 != 0) {
            gCurEffect->Padd1--;
            gCurEffect->Transx = gCurEffect->Transx * 1010 / 1000;
            gCurEffect->Transy = gCurEffect->Transy * 1007 / 1000;
        } else {
            gCurEffect->Padd0 = 1;
            gCurEffect->Padd1 = (Rnd() & 1) + 2;
        }
        break;
    }
}

/* Esp_02, and 10 to 13 frames of growing for Esp_13 or Esp_3a (Padd0 2). */
void Esp_3b(void) {
    Esp_02();
    gCurEffect->Padd0 = 2;
    gCurEffect->Padd1 = (Rnd() & 3) + 0xA;
}

/* Grows by 0x87 a frame. */
void Esp_3c(void) {
    gCurEffect->Mag += 0x87;
}

void Esp_3d(void) {
    Vec3i tvec;
    ATTACK_WORK Aw = { -800, 0, 400, 200 };
    ENEMY_WORK *pAem;

    if (gCurEffect->Anm_cnt >= 6) {
        tvec.x = gCurEffect->Pos[0];
        tvec.y = gCurEffect->Pos[1];
        tvec.z = gCurEffect->Pos[2];
        pAem = Pos_pl_at_ck(&tvec, 500, 5);
        if (pAem != NULL) {
            Snd_se_stad(0x031D0001, &tvec);
            Esp_call3(0x030F2000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
            if (pAem->Id < 16) {
                rumble_add_motor0(8, 0);
                rumble_add_motor1_ramp(14, 180, 60, 0);
            }
        }
    }
}

/* Lays 19 effects (6, type 4) in a row along the matrix's y, 432 apart, each turned at random; then ends. */
void Esp_3e(void) {
    SVECTOR tsvec;
    VECTOR tvec; // never used
    ESP_WORK *pEsp;
    u32 kosuu; /* how many are left */
    u8 slot;

    gGameLoop.flash_flags = FLASH_ON;
    tsvec.x = gCurEffect->Hot_x;
    tsvec.y = gCurEffect->Hot_y;
    tsvec.z = gCurEffect->Hot_z;
    kosuu = 19;
    do {
        kosuu--;
        slot = Esp_call3(0x06042000, gCurEffect->DirY, gCurEffect->m, &tsvec);
        if (slot < 0xFF) {
            pEsp = &gEffectSlots[slot];
            pEsp->Cdir_y = (Rnd() % 50) * 40 - 1000;
            pEsp->Cdir_z = (Rnd() & 2) ? 0x400 : 0xC00;
        } else {
            kosuu = 0;
        }
        tsvec.y += 0x1B0;
    } while (kosuu != 0);
    gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
}

/* Hides the effect (ESP_BE_DRAW off) once it is in a wall that stops shots (SCA_ID_STOPS_SHOTS) or under the floor. */
void Esp_3f(void) {
    Vec3i tvec;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    Sca_get_ground(&tvec, 2, SCA_ID_STOPS_SHOTS, 1);
    if (Ground_in_flg != 0) {
        gCurEffect->Be_flg &= ~ESP_BE_DRAW;
    }
}

/* Comes down on the floor (height Free5): it falls no more and its Routine1 is off, but Speed_x stays. */
void Esp_40(void) {
    gCurEffect->Pos[1] = gCurEffect->Free5;
    gCurEffect->Speed_y = gCurEffect->Free0 = gCurEffect->Add_y = 0;
    gCurEffect->Routine1 = 0;
    gCurEffect->Free3 &= ~1;
}

void Esp_41(void) {
    SSEQUENCE *pAnm;

    if (gCurEffect->Free1 != 0) {
        gCurEffect->Free1--;
        if (gCurEffect->Free1 == 0) {
            gCurEffect->Be_flg |= ESP_BE_ANIM | ESP_BE_MOVE | ESP_BE_DRAW;
            gCurEffect->Transx = gCurEffect->Transy = gCurEffect->Mag - (Rnd() % 10) * 10;
        }
    } else if (gCurEffect->Anm_cnt == gCurEffect->Free0) {
        gCurEffect->Anm_cnt = gCurEffect->Free2;
        pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
        gCurEffect->Anm_time = pAnm->Time;
        gCurEffect->Be_flg &= ~(ESP_BE_ANIM | ESP_BE_MOVE | ESP_BE_DRAW);
        gCurEffect->Free1 = Rnd() % 50 + 50;
    }
}

/* Grows as in Esp_20 until it is lower than 1000 above the middle of the player's hit box, then runs handler Free0. */
void Esp_42(void) {
    if (G.Player.M.t.y + G.Player.Atd[0].Ofs_y - 1000 < gCurEffect->Pos[1]) {
        Esp_tblj[gCurEffect->Free0]();
        return;
    }
    if (gCurEffect->Padd0 < 20) {
        gCurEffect->Transx += gCurEffect->Transx * 38 / 1000;
        gCurEffect->Padd0++;
    } else {
        gCurEffect->Transx = gCurEffect->Transx;
    }
    gCurEffect->Transy += gCurEffect->Transy * 5 / 1000;
}

void Esp_43(void) {
    s32 ground;
    s32 slot;

    ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (gCurEffect->Pos[1] < ground) {
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        slot = (u8) Esp_call3((gCurEffect->Mag * 140 / 100) | 0x0F010000, gCurEffect->DirY, &gIdentityMatrix,
                              gCurEffect->Pos);
        if (slot < 0xFF) {
            gEffectSlots[slot].Free0 = 3;
        }
    }
}

/* Falls, stretching, until it meets an object (it splashes), the water or the floor. The test ground == 2 reads
   ground before anything sets it, as the game does. */
void Esp_44(void) {
    Vec3i tvec;
    s32 ground;
    SSEQUENCE *pAnm;

    if (gCurEffect->Anm_cnt == 10) {
        gCurEffect->Anm_cnt = 6;
        pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
        gCurEffect->Anm_time = pAnm->Time;
    }
    if (is_cylinder_touching_obj((SVECTOR *) gCurEffect->Pos, 150, 1 << (gCurEffect->Pos[1] / -1800)) != 0) {
        if (ground == 2) {
            rumble_add_motor1_ramp(4, 120, 20, 0);
        }
        gCurEffect->Anm_cnt = 11;
        pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
        gCurEffect->Anm_time = pAnm->Time;
        gCurEffect->Transy = 0x1000;
        gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        gCurEffect->Add_y = gCurEffect->Speed_y = 0;
        Esp_call3((gCurEffect->Mag + (Rnd() & 7) * 128) | 0x1A000000,
                  gCurEffect->DirY - (s16) ((Rnd() % 10) * 12 - 0x270), &gIdentityMatrix, gCurEffect->Pos);
        Esp_call3((gCurEffect->Mag + (Rnd() & 7) * 128) | 0x1A000000,
                  gCurEffect->DirY + (s16) ((Rnd() % 10) * 12 + 0xD90), &gIdentityMatrix, gCurEffect->Pos);
        return;
    }
    gCurEffect->Transy += 120;
    ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        gCurEffect->Anm_cnt = 11;
        pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
        gCurEffect->Anm_time = pAnm->Time;
        gCurEffect->Transy = 0x1000;
        gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        gCurEffect->Add_y = gCurEffect->Speed_y = 0;
    }
    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 1);
    if (ground < gCurEffect->Pos[1]) {
        gCurEffect->Anm_cnt = 8;
        pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
        gCurEffect->Anm_time = pAnm->Time;
        gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        gCurEffect->Speed_y = gCurEffect->Add_y = 0;
        gCurEffect->Pos[1] = ground;
    }
}

/* Three effects of its own kind a frame, each turned at random, for 0x5A frames. */
void Esp_45(void) {
    u8 type = gCurEffect->Type & ESP_TYPE_CLUT_MASK;

    switch (gCurEffect->Free0) {
    case 0:
        gCurEffect->Be_flg = ESP_BE_MOVE | ESP_BE_ACTIVE;
        gCurEffect->Free0 = 1;
        gCurEffect->Free1 = 0x5A;
            /* fallthrough */
    case 1:
        if (gCurEffect->Free1 != 0) {
            Esp_call3(((Rnd() % 3 + type) << 16) | 0x26000000 | gCurEffect->Mag,
                      gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
            Esp_call3(((Rnd() % 3 + type) << 16) | 0x26000000 | gCurEffect->Mag,
                      gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
            Esp_call3(((Rnd() % 3 + type) << 16) | 0x26000000 | gCurEffect->Mag,
                      gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
            if (gCurEffect->Free1 <= 64) {
                gCurEffect->Mag = gCurEffect->Mag * 955 / 1000;
            }
            gCurEffect->Free1--;
        } else {
            gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        }
        break;
    }
}

/* A shot in flight (Free1 0) stops where it meets the water, an enemy, a wall or the floor and bursts three
   steps later (Free1 1). That later step reads ck, which nothing has set in this call, and Water_ck gets x
   for z: the game does both. */
void Esp_46(void) {
    Vec3i tvec;
    ATTACK_WORK Aw = { -1400, 0, 400, 200 };
    s32 ground;
    s32 ck; /* what it met: 1 a wall or the floor, 2 an enemy, 3 the water */
    SSEQUENCE *pAnm;

    gGameLoop.flash_flags = FLASH_ON;
    gCurEffect->Free0--;
    if (gCurEffect->Free0 == 0) {
        gCurEffect->Add_y = -10;
    }
    if (gCurEffect->Free1 != 0) {
        if (gCurEffect->Free0 == 3) {
            Esp_call3(0x040C2000, 0, &gIdentityMatrix, gCurEffect->Pos);
            if (ck == 2) {
                Esp_call3(((Rnd() % 5) * 100 + 0x2100) | 0x05060000, 0, &gIdentityMatrix,
                          gCurEffect->Pos);
            }
        }
    } else {
        tvec.x = gCurEffect->Pos[0];
        tvec.y = gCurEffect->Pos[1];
        tvec.z = gCurEffect->Pos[2];
        ck = 0;
        ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[0]);
        if (ground != 0 && ground < gCurEffect->Pos[1]) {
            gCurEffect->Mag = gCurEffect->Mag * 65 / 100;
            Esp_call3(0x030F2000, 0, &gIdentityMatrix, gCurEffect->Pos);
            ck = 3;
        }
        if (Pos_em_at_ck(&tvec, gCurEffect->DirY, &Aw, POS_AT_BY_HEIGHT | 0x10) != 0) {
            G.Wep_hit_pos.x = gCurEffect->Pos[0];
            G.Wep_hit_pos.y = gCurEffect->Pos[1];
            G.Wep_hit_pos.z = gCurEffect->Pos[2];
            ck = 2;
        }
        if (Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 0) < tvec.y) {
            ck = 1;
        }
        if (Ground_in_flg != 0) {
            ck = 1;
            gCurEffect->Mag = gCurEffect->Mag * 70 / 100;
        }
        if (ck != 0) {
            gCurEffect->Speed_x = gCurEffect->Add_x = 0;
            gCurEffect->Add_y = 0;
            gCurEffect->Anm_cnt = 12;
            pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
            gCurEffect->Anm_time = pAnm->Time;
            gCurEffect->Speed_y = 20;
            gCurEffect->Free0 = 6;
            gCurEffect->Free1 = 1;
        }
    }
}

/* Starts a row of falling effects: every fourth flg starts one and moves it on flg steps at once, until one is
   under the water or the floor. The game writes the stop in both arms (once for both: 44 instructions differ). */
void Esp_47(void) {
    Vec3i tvec;
    ESP_WORK *pEsp;
    s32 flg;
    s32 cnt0;
    s32 water;
    s32 ground;
    u8 slot;

    Esp_01();
    pEsp = gCurEffect;
    flg = 1;
    do {
        flg++;
        if ((flg & 3) == 0) {
            slot = Esp_call3(pEsp->Mag | 0x1C020000, pEsp->DirY, &gIdentityMatrix, &pEsp->Hot_x);
            if (slot < 0xFF) {
                gCurEffect = &gEffectSlots[slot];
                cnt0 = flg;
                do {
                    effect_step(1);
                    cnt0--;
                    gCurEffect->Free3 = 0;
                } while (cnt0 != 0);
                gCurEffect->Be_flg = ESP_BE_START | ESP_BE_SEMITRANS;
                gCurEffect->Free3 = 6;
                gCurEffect->Routine0 = 0;
                gCurEffect->Routine1 = 0x44;
                tvec.x = gCurEffect->Pos[0];
                tvec.y = gCurEffect->Pos[1];
                tvec.z = gCurEffect->Pos[2];
                water = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
                ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 1);
                if (water != 0) {
                    if (water < gCurEffect->Pos[1]) {
                        gCurEffect->Anm_cnt = 10;
                        gCurEffect->Transy = 0x1000;
                        gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
                        gCurEffect->Add_y = gCurEffect->Speed_y = 0;
                        flg = 0;
                    }
                } else {
                    if (ground < gCurEffect->Pos[1]) {
                        gCurEffect->Anm_cnt = 10;
                        gCurEffect->Transy = 0x1000;
                        gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
                        gCurEffect->Add_y = gCurEffect->Speed_y = 0;
                        flg = 0;
                    }
                }
            } else {
                flg = 0;
            }
        }
    } while (flg != 0);
    gCurEffect = pEsp;
    gCurEffect->Be_flg = ESP_BE_ACTIVE;
    gCurEffect->Routine0 = 0x55;
    gCurEffect->Routine1 = 0;
}

void Esp_48(void) {
    SSEQUENCE *pAnm;

    Esp_01();
    gCurEffect->Transx += (Rnd() % 5) << 9;
    gCurEffect->Anm_cnt += Rnd() & 1;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    gCurEffect->Cdir_x = gCurEffect->Free3 + (Rnd() % 5) * 3;
    gCurEffect->Cdir_y = gCurEffect->Free4 + (Rnd() % 5) * 3;
    gCurEffect->Free0 = 4;
}

/* At animation entry Free0 it starts to rise and slows down (half Speed_x), its Routine0 off. */
void Esp_49(void) {
    if (gCurEffect->Anm_cnt == gCurEffect->Free0) {
        gCurEffect->Add_y = -1;
        gCurEffect->Add_x = -3;
        gCurEffect->Speed_x /= 2;
        gCurEffect->Routine0 = 0;
    }
}

void Esp_4a(void) {
    u8 type = gCurEffect->Type & ESP_TYPE_CLUT_MASK;
    u32 cnt0 = 10;

    do {
        cnt0--;
        Esp_call3((type << 16) | 0x1A000000 | gCurEffect->Mag, gCurEffect->DirY + (Rnd() % 30) * 400,
                  gCurEffect->pMat, &gCurEffect->Hot_x);
    } while (cnt0 != 0);
    gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
}

/* Every fifth frame starts a copy of itself, of type 1, that follows the matrix. Once COMMON_FLG_WATERFALL_STOPPED
   is set the copies get narrower, and after 90 frames it ends. */
void Esp_4b(void) {
    ESP_WORK *pEsp;
    u8 slot;

    if (Flg_ck(G.Common_flg, COMMON_FLG_WATERFALL_STOPPED) != 0) {
        if (++gCurEffect->Free4 > 90) {
            gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        } else if (gCurEffect->Free3 % 5 == 0) {
            gCurEffect->Transx = gCurEffect->Transx * 80 / 100;
            slot = Esp_call3((gCurEffect->Id << 24) | 0x10000 | gCurEffect->Mag, gCurEffect->DirY, gCurEffect->pMat,
                             &gCurEffect->Hot_x);
            if (slot < 0xFF) {
                pEsp = &gEffectSlots[slot];
                pEsp->Be_flg = ESP_BE_START | ESP_BE_FOLLOW | ESP_BE_SEMITRANS;
                pEsp->Transx = gCurEffect->Transx;
            }
        }
    } else {
        gCurEffect->Be_flg = ESP_BE_ACTIVE;
        if (gCurEffect->Free3 % 5 == 0) {
            slot = Esp_call3((gCurEffect->Id << 24) | 0x10000 | gCurEffect->Mag, gCurEffect->DirY, gCurEffect->pMat,
                             &gCurEffect->Hot_x);
            if (slot < 0xFF) {
                pEsp = &gEffectSlots[slot];
                pEsp->Be_flg = ESP_BE_START | ESP_BE_FOLLOW | ESP_BE_SEMITRANS;
            }
        }
    }
    gCurEffect->Free3++;
}

/* Each frame hurts and poisons the player or the partner within 300, with damage 5, effect 3, type 0xF, and rumble. */
void Esp_4c(void) {
    Vec3i tvec;
    ENEMY_WORK *pAem;

    tvec.x = gCurEffect->Pos[0];
    tvec.y = gCurEffect->Pos[1];
    tvec.z = gCurEffect->Pos[2];
    pAem = Pos_pl_at_ck(&tvec, 300, 5);
    if (pAem != NULL) {
        if (pAem->Id < 16) {
            G.Player.Poison_timer = 5400;
            G.Player.Poison_down = 30;
            rumble_add_motor0(8, 0);
            rumble_add_motor1_ramp(14, 180, 60, 0);
        } else {
            G.partner_flags |= PARTNER_POISONED;
        }
        Esp_call3(0x030F2000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
    }
}

/* Starts six effects 0x1A, two to each side of its heading three times, larger each time and further along the
   matrix's y; then ends. */
void Esp_4d(void) {
    SVECTOR svec;
    u8 type = gCurEffect->Type & ESP_TYPE_CLUT_MASK;

    svec.x = gCurEffect->Hot_x;
    svec.y = gCurEffect->Hot_y;
    svec.z = gCurEffect->Hot_z;
    Esp_call3((type << 16) | 0x1A000000 | (gCurEffect->Mag * 60 / 100 + (Rnd() & 7) * 128),
              gCurEffect->DirY - (s16)((Rnd() % 10) * 12 - 0x270), gCurEffect->pMat, &svec);
    Esp_call3((type << 16) | 0x1A000000 | (gCurEffect->Mag * 60 / 100 + (Rnd() & 7) * 128),
              gCurEffect->DirY + (s16)((Rnd() % 10) * 12 + 0xD90), gCurEffect->pMat, &svec);
    {
        s32 size = gCurEffect->Mag;

        svec.y += size / 15;
    }
    Esp_call3((type << 16) | 0x1A000000 | (gCurEffect->Mag * 80 / 100 + (Rnd() & 7) * 128),
              gCurEffect->DirY - (s16)((Rnd() % 10) * 12 - 0x270), gCurEffect->pMat, &svec);
    Esp_call3((type << 16) | 0x1A000000 | (gCurEffect->Mag * 80 / 100 + (Rnd() & 7) * 128),
              gCurEffect->DirY + (s16)((Rnd() % 10) * 12 + 0xD90), gCurEffect->pMat, &svec);
    {
        s32 size = gCurEffect->Mag;

        svec.y += size / 15;
    }
    Esp_call3((type << 16) | 0x1A000000 | (gCurEffect->Mag + (Rnd() & 7) * 128),
              gCurEffect->DirY - (s16)((Rnd() % 10) * 12 - 0x270), gCurEffect->pMat, &svec);
    Esp_call3((type << 16) | 0x1A000000 | (gCurEffect->Mag + (Rnd() & 7) * 128),
              gCurEffect->DirY + (s16)((Rnd() % 10) * 12 + 0xD90), gCurEffect->pMat, &svec);
    gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
}

/* Esp_02, then Esp_0b's scaling. */
void Esp_4e(void) {
    Esp_02();
    gCurEffect->Add_x = gCurEffect->Add_x * gCurEffect->Mag / 3000;
    gCurEffect->Add_y = gCurEffect->Add_y * gCurEffect->Mag / 3000;
    gCurEffect->Add_z = gCurEffect->Add_z * gCurEffect->Mag / 3000;
    gCurEffect->Speed_x = gCurEffect->Speed_x * gCurEffect->Mag / 3000;
    gCurEffect->Speed_y = gCurEffect->Speed_y * gCurEffect->Mag / 3000;
    gCurEffect->Speed_z = gCurEffect->Speed_z * gCurEffect->Mag / 3000;
}

/* One of Esp_51's three: 3% wider a frame, it hurts the player or the partner within 600 of its last place, with
   damage 5, and ends; the first (Padd0 0) also with a sound and an effect on the one hit. With Padd0 3 it only
   shrinks. */
void Esp_4f(void) {
    Vec3i tvec;
    SVECTOR tsvec;
    ENEMY_WORK *pAem;

    if (gCurEffect->Padd0 == 3) {
        gCurEffect->Transx = gCurEffect->Transx * 93 / 100;
        gCurEffect->Transy = gCurEffect->Transy * 98 / 100;
        return;
    }
    gCurEffect->Transx = gCurEffect->Transx * 103 / 100;
    tvec.x = gCurEffect->Old_x;
    tvec.y = gCurEffect->Old_y;
    tvec.z = gCurEffect->Old_z;
    pAem = Pos_pl_at_ck(&tvec, 600, 5);
    if (pAem != NULL) {
        if (gCurEffect->Padd0 == 0) {
            gCurEffect->Padd0 |= 0x80;
            tvec.x = gCurEffect->Pos[0];
            tvec.y = gCurEffect->Pos[1];
            tvec.z = gCurEffect->Pos[2];
            Snd_se_stad(0x031D0001, &tvec);
            tsvec.x = tvec.x - pAem->M.t.x;
            tsvec.y = tvec.y - pAem->M.t.y;
            tsvec.z = tvec.z - pAem->M.t.z;
            Esp_call3(0x030F1000, 0, &pAem->M, &tsvec);
        }
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        if (pAem->Id < 16) {
            rumble_add_motor0(8, 0);
            rumble_add_motor1_ramp(14, 180, 60, 0);
        }
    }
}

void Esp_50(void) {
    Vec3i tvec;
    Vec3i tsvec; // filled and never read
    SSEQUENCE *pAnm;

    gCurEffect->Transy = gCurEffect->Transx = 0x1000;
    gCurEffect->Anm_cnt = 10;
    pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
    gCurEffect->Anm_time = pAnm->Time;
    gCurEffect->Speed_x = gCurEffect->Add_x = 0;
    gCurEffect->Speed_y = gCurEffect->Add_y = 0;
    gCurEffect->Routine1 = 0;
    switch (gCurEffect->Padd0 & 0x7F) {
    case 0:
        gCurEffect->Padd0 = 3;
        gCurEffect->Cdir_z = 0;
        if (!(gCurEffect->Padd0 & 0x80)) {
            tvec.x = gCurEffect->Pos[0];
            tvec.y = gCurEffect->Pos[1];
            tvec.z = gCurEffect->Pos[2];
            tsvec.x = gCurEffect->Mov_x;
            tsvec.y = gCurEffect->Mov_y;
            tsvec.z = gCurEffect->Mov_z;
            Snd_se_stad(0x031D0001, &tvec);
            Esp_call3(0x04091800, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
        }
        break;
    case 1:
        gCurEffect->Padd0 = 3;
        gCurEffect->Cdir_x = 0x400;
        gCurEffect->Cdir_y = 0x800;
        gCurEffect->Cdir_z = 0;
        break;
    case 2:
        gCurEffect->Padd0 = 3;
        gCurEffect->Cdir_x = 0xC00;
        gCurEffect->Cdir_y = 0x800;
        gCurEffect->Cdir_z = 0;
        break;
    }
}

void Esp_51(void) {
    ESP_WORK *pEsp;
    u8 slot;

    Esp_01();
    gCurEffect->Cdir_y = 0x800;
    gCurEffect->Cdir_z = 0x82;
    slot = Esp_call3((gCurEffect->Id << 24) | (gCurEffect->Type << 16) | gCurEffect->Mag, gCurEffect->DirY,
                     gCurEffect->pMat, &gCurEffect->Hot_x);
    if (slot < 0xFF) {
        pEsp = &gEffectSlots[slot];
        pEsp->Routine0 = 1;
        pEsp->Padd0 = 1;
        pEsp->Cdir_x = 0x400;
        pEsp->Cdir_y = 0x768;
        pEsp->Cdir_z = 0xFC4;
    }
    slot = Esp_call3((gCurEffect->Id << 24) | (gCurEffect->Type << 16) | gCurEffect->Mag, gCurEffect->DirY,
                     gCurEffect->pMat, &gCurEffect->Hot_x);
    if (slot < 0xFF) {
        pEsp = &gEffectSlots[slot];
        pEsp->Routine0 = 1;
        pEsp->Padd0 = 2;
        pEsp->Cdir_x = 0xC00;
        pEsp->Cdir_y = 0x898;
        pEsp->Cdir_z = 0xFC4;
    }
}

/* Twelve effects 0x1A over five frames, each with a random heading: up along the matrix's y, smaller each time,
   then down again and larger, the last of type + 4; then ends. */
void Esp_52(void) {
    u8 type = gCurEffect->Type & ESP_TYPE_CLUT_MASK;

    switch (gCurEffect->Free0) {
    case 0:
        gCurEffect->Be_flg = ESP_BE_MOVE | ESP_BE_ACTIVE;
        gCurEffect->Free0 = 1;
        gCurEffect->Free3 = gCurEffect->Hot_y;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 180 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        gCurEffect->Hot_y -= gCurEffect->Mag * 300 / 4096;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 150 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        gCurEffect->Hot_y -= gCurEffect->Mag * 290 / 4096;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 120 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        break;
    case 1:
        gCurEffect->Free0 = 2;
        gCurEffect->Hot_y -= gCurEffect->Mag * 260 / 4096;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 115 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        gCurEffect->Hot_y -= gCurEffect->Mag * 230 / 4096;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | gCurEffect->Mag,
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        break;
    case 2:
        gCurEffect->Free0 = 3;
        gCurEffect->Hot_y -= gCurEffect->Mag * 190 / 4096;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 90 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        break;
    case 3:
        gCurEffect->Free0 = 4;
        gCurEffect->Hot_y += gCurEffect->Mag * 190 / 4096;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 90 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        gCurEffect->Hot_y += gCurEffect->Mag * 230 / 4096;
        Esp_call3(((type | 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 105 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        break;
    case 4:
        gCurEffect->Hot_y += gCurEffect->Mag * 260 / 4096;
        Esp_call3(((type + 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 110 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        gCurEffect->Hot_y += gCurEffect->Mag * 290 / 4096;
        Esp_call3(((type + 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 140 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        gCurEffect->Hot_y += gCurEffect->Mag * 300 / 4096;
        Esp_call3(((type + 1) << 16) | 0x1A000000 | (gCurEffect->Mag * 170 / 100),
                  gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat, &gCurEffect->Hot_x);
        Esp_call3(((type + 4) << 16) | 0x1A000000 | gCurEffect->Mag,
                  gCurEffect->DirY, gCurEffect->pMat, &gCurEffect->Hot_x);
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        break;
    }
}

void Esp_53(void) {
    s32 ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        Esp_call3(gCurEffect->Mag | 0x1A050000, gCurEffect->DirY, &gIdentityMatrix, gCurEffect->Pos);
    }
    gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
}

void Esp_54(void) {
    gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
    Esp_call3(gCurEffect->Mag | 0x14000000, 0, &gIdentityMatrix, gCurEffect->Pos);
}

/* Every fourth frame starts effect 0x1C, type 2, at its own offset. */
void Esp_55(void) {
    if (!(gCurEffect->Free3 & 3)) {
        Esp_call3(gCurEffect->Mag | 0x1C020000, gCurEffect->DirY, &gIdentityMatrix, &gCurEffect->Hot_x);
    }
    gCurEffect->Free3++;
}

/* Starts effect 2, type 6, with a random heading: one in the first frame, two in the second and in the fourth, one
   in the seventh; then ends. */
void Esp_56(void) {
    switch (gCurEffect->Free0) {
    case 0:
        Esp_call3(gCurEffect->Mag | 0x02060000, gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat,
                  &gCurEffect->Hot_x);
        break;
    case 1:
    case 3:
        Esp_call3(gCurEffect->Mag | 0x02060000, gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat,
                  &gCurEffect->Hot_x);
        Esp_call3(gCurEffect->Mag | 0x02060000, gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat,
                  &gCurEffect->Hot_x);
        break;
    case 2:
    case 4:
    case 5:
        break;
    case 6:
        Esp_call3(gCurEffect->Mag | 0x02060000, gCurEffect->DirY + (Rnd() % 30) * 400, gCurEffect->pMat,
                  &gCurEffect->Hot_x);
        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        break;
    }
    gCurEffect->Free0++;
}

/* Once below the water, or else the floor, the effect stops on it (frame 8). The game writes the stop in both
   arms (once for both: 31 instructions differ). */
void Esp_57(void) {
    Vec3i tvec;
    SSEQUENCE *pAnm;
    s32 ground;

    ground = Water_ck(gCurEffect->Pos[0], gCurEffect->Pos[2]);
    if (ground != 0 && ground < gCurEffect->Pos[1]) {
        gCurEffect->Anm_cnt = 8;
        pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
        gCurEffect->Anm_time = pAnm->Time;
        gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
        gCurEffect->Speed_y = gCurEffect->Add_y = 0;
        gCurEffect->Pos[1] = ground;
    } else {
        tvec.x = gCurEffect->Pos[0];
        tvec.y = gCurEffect->Pos[1];
        tvec.z = gCurEffect->Pos[2];
        ground = Sca_get_ground(&tvec, 2, SCA_ID_STOPS_EFFECTS, 1);
        if (ground < gCurEffect->Pos[1]) {
            gCurEffect->Anm_cnt = 8;
            pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
            gCurEffect->Anm_time = pAnm->Time;
            gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
            gCurEffect->Speed_y = gCurEffect->Add_y = 0;
            gCurEffect->Pos[1] = ground;
        }
    }
}

void Esp_58(void) {
}

void Esp_59(void) {
}

void Esp_5a(void) {
}

void Esp_5b(void) {
}

void Esp_5c(void) {
}

void Esp_5d(void) {
}

void Esp_5e(void) {
}

void Esp_5f(void) {
}
