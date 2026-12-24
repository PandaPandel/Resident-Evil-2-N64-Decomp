#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "model.h"
#include "player.h"
#include "snd.h"
#include "spl.h"
#include "subpl_tbl.h"

void Spl_sce00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce11(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce12(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce13(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce14(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce15(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Spl_sce[] = {
    Spl_sce00,
    Spl_sce01,
    Spl_sce02,
    Spl_sce03,
    Spl_sce04,
    Spl_sce05,
    Spl_sce06,
    Spl_sce07,
    Spl_sce08,
    Spl_sce09,
    Spl_sce0a,
    Spl_sce0b,
    Spl_sce0c,
    Spl_sce0d,
    Spl_sce0e,
    Spl_sce0f,
    Spl_sce10,
    Spl_sce11,
    Spl_sce12,
    Spl_sce13,
    Spl_sce14,
    Spl_sce15,
    Aida_mv08,
    Aida_mv09,
    Aida_mv08,
    Aida_mv09,
    Aida_mv07,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    Spl_sce20,
    NULL,
    NULL,
    NULL,
};

/* The scripted routine of a character: Spl_sce by Routine_1, every other frame with SCE_HALF_SPEED; SCE_KEEP_FOOT_0
   and _1 move it so that a foot stays in place (Foot_set_pl). The call is written out twice (once for both tests: 24
   instructions differ). */
void Spl_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Vec3i Tv0;

    if (pEm->Id < 0x10) {
        if (!(pEm->Type & EM_TYPE_NO_TARGET)) {
            pEm->Type |= EM_TYPE_GOES_STRAIGHT | EM_TYPE_NO_TARGET;
        }
        if (!(pEm->Type & EM_TYPE_GOES_STRAIGHT)) {
            Tv0.x = pEm->Sce_free2;
            Tv0.z = pEm->Sce_free3;
            Tv0.y = 0;
            Root_ck(pEm, &Tv0, 0, 0);
        }
    }
    if (pEm->Id >= 0x10 && pEm->Id < 0x20) {
        Kan = pEm->pKan_t_ptr;
        Seq = pEm->pSeq_t_ptr;
    }
    if (!(pEm->Sce_flg & SCE_HALF_SPEED)) {
        Spl_sce[pEm->Routine_1](pEm, Kan, Seq);
    } else if (!(pEm->Sce_flg & SCE_ODD_FRAME)) {
        Spl_sce[pEm->Routine_1](pEm, Kan, Seq);
    }
    pEm->Sce_flg ^= SCE_ODD_FRAME;
    if (pEm->Sce_flg & SCE_KEEP_FOOT_0) {
        Foot_set_pl(pEm, 0, 0);
    }
    if (pEm->Sce_flg & SCE_KEEP_FOOT_1) {
        Foot_set_pl(pEm, 0, 1);
    }
}

/* The script plays an animation of the room's table on the spot (Spl_sce_mv00). */
void Spl_sce00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv00(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr);
}

/* The script plays an animation of the character's own table on the spot (Spl_sce_mv00). */
void Spl_sce01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv00(pEm, Kan, Seq);
}

/* The script plays an animation of the first extra table, pSub0's, on the spot (Spl_sce_mv00). */
void Spl_sce02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv00(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);
}

/* The script plays an animation of the second extra table, pSub1's, on the spot (Spl_sce_mv00). */
void Spl_sce03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv00(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr);
}

/* Walks to (Dest_x, Dest_z): turns to it, then goes at Subpl_walk's speed, over ledges too. There it sets the room
   flag Set_flg_no and stands (routine 6), or with Sce_flg's 4 walks on to the next point. */
void Spl_sce04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Pl_walk_mot[3] = { 0, 3, 6 };

    switch (pEm->Routine_2) {
        case 0:
            if (pEm->Id < 0x10) {
                pEm->Spd.v.x = Subpl_walk[pEm->Id + 0x10][0];
            } else {
                pEm->Spd.v.x = Subpl_walk[pEm->Id - 0x40][0];
            }
            pEm->Spd.v.z = 0;
            pEm->anim.w = (Pl_walk_mot[0] << 24) + 0x700;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            if (Spl_sce_mv01(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            Oma_Spl_updown_ck(pEm);
            if (Spl_sce_mv02(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                Flg_on(G.Room_flg, pEm->Set_flg_no);
                pEm->Routine_1 = 6;
                pEm->Routine_2 = 0;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_1 = 4;
                    pEm->Routine_2 = 2;
                }
            }
            break;
    }
}

/* Runs to (Dest_x, Dest_z) at Subpl_run's speed, as Spl_sce04 walks. */
void Spl_sce05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Pl_walk_mot[3] = { 0, 3, 6 };
    u8 Pl_run_mot[3] = { 1, 4, 7 };

    switch (pEm->Routine_2) {
        case 0:
            if (pEm->Id < 0x10) {
                pEm->Spd.v.x = Subpl_run[pEm->Id + 0x10][0];
            } else {
                pEm->Spd.v.x = Subpl_run[pEm->Id - 0x40][0];
            }
            pEm->Spd.v.z = 0;
            pEm->anim.w = (Pl_walk_mot[0] << 24) + 0x700;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            if (Spl_sce_mv01(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                pEm->anim.w = (Pl_run_mot[0] << 24) + 0x700;
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            Oma_Spl_updown_ck(pEm);
            if (Spl_sce_mv02(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                Flg_on(G.Room_flg, pEm->Set_flg_no);
                pEm->Routine_1 = 6;
                pEm->Routine_2 = 0;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_1 = 5;
                    pEm->Routine_2 = 2;
                }
            }
            break;
    }
}

void Spl_sce06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u16 Pl_taiki_mot[3] = { 2, 5, 8 };

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Pl_taiki_mot[0] << 24) + 0x700;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
            break;
    }
}

/* Walks backward to (Dest_x, Dest_z) at Subpl_back's speed, its back to it; ends as Spl_sce04. */
void Spl_sce07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            if (pEm->Id < 0x10) {
                pEm->Spd.v.x = -Subpl_back[pEm->Id + 0x10][0];
            } else {
                pEm->Spd.v.x = -Subpl_back[pEm->Id - 0x40][0];
            }
            pEm->anim.w = 0x700;
            pEm->Spd.v.z = 0;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            if (Spl_sce_mv02(pEm, Kan, Seq)) {
                Flg_on(G.Room_flg, pEm->Set_flg_no);
                pEm->Routine_1 = 6;
                pEm->Routine_2 = 0;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_1 = 7;
                    pEm->Routine_2 = 2;
                }
            }
            break;
    }
}

/* Spl_sce07 with animation 1 and Subpl_ato's speeds. */
void Spl_sce08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            if (pEm->Id < 0x10) {
                pEm->Spd.v.x = -Subpl_ato[pEm->Id + 0x10][0];
                pEm->Spd.v.y = -Subpl_ato[pEm->Id + 0x10][0] >> 16;
            } else {
                pEm->Spd.v.x = -Subpl_ato[pEm->Id - 0x40][0];
                pEm->Spd.v.y = -Subpl_ato[pEm->Id - 0x40][0] >> 16;
            }
            pEm->anim.w = 0x01000700;
            pEm->Spd.v.z = 0;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            if (Spl_sce_mv02(pEm, Kan, Seq)) {
                Flg_on(G.Room_flg, pEm->Set_flg_no);
                pEm->Routine_1 = 6;
                pEm->Routine_2 = 0;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_1 = 8;
                    pEm->Routine_2 = 2;
                }
            }
            break;
    }
}

void Spl_sce09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Pl_walk_mot[3] = { 0, 3, 6 };

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Pl_walk_mot[0] << 24) + 0x700;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            if (Spl_sce_mv01(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                Flg_on(G.Room_flg, pEm->Set_flg_no);
                pEm->Routine_1 = 6;
                pEm->Routine_2 = 0;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_1 = 9;
                    pEm->Routine_2 = 2;
                }
            }
            break;
    }
}

/* The script plays an animation of the room's table, moving as it does (Spl_sce_mv04). */
void Spl_sce0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv04(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr);
}

/* The script plays an animation of the character's own table, moving as it does (Spl_sce_mv04). */
void Spl_sce0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv04(pEm, Kan, Seq);
}

/* The script plays an animation of the first extra table, pSub0's, moving as it does (Spl_sce_mv04). */
void Spl_sce0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv04(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);
}

/* The script plays an animation of the second extra table, pSub1's, moving as it does (Spl_sce_mv04). */
void Spl_sce0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_sce_mv04(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr);
}

void Spl_sce0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

void Spl_sce0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

void Spl_sce10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

void Spl_sce11(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

/* Spl_sce04 that takes the stairs it touches (Sca_hit_stairs) instead of ledges. */
void Spl_sce12(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Pl_walk_mot[3] = { 0, 3, 6 };

    switch (pEm->Routine_2) {
        case 0:
            if (pEm->Id < 0x10) {
                pEm->Spd.v.x = Subpl_walk[pEm->Id + 0x10][0];
            } else {
                pEm->Spd.v.x = Subpl_walk[pEm->Id - 0x40][0];
            }
            pEm->Spd.v.z = 0;
            pEm->anim.w = (Pl_walk_mot[0] << 24) + 0x700;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            if (Spl_sce_mv01(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            if (pEm->Sca_info.uh[0] & SCA_HIT_STAIRS) {
                if (Sca_hit_stairs(pEm, 450, pStairs)) {
                    break;
                }
            }
            if (Spl_sce_mv02(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                Flg_on(G.Room_flg, pEm->Set_flg_no);
                pEm->Routine_1 = 6;
                pEm->Routine_2 = 0;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_1 = 18;
                    pEm->Routine_2 = 2;
                }
            }
            break;
    }
}

void Spl_sce13(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

void Spl_sce14(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

void Spl_sce15(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Pl_walk_mot[3] = { 0, 3, 6 };

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Pl_walk_mot[0] << 24) + 0x700;
            pEm->Routine_2 = 1;
            /* fallthrough */
        case 1:
            if (Spl_sce_mv03(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr)) {
                Flg_on(G.Room_flg, pEm->Set_flg_no);
                pEm->Routine_1 = 6;
                pEm->Routine_2 = 0;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_1 = 21;
                    pEm->Routine_2 = 2;
                }
            }
            break;
    }
}

/* Empty; nothing calls it. */
void Spl_sce16(void) {
}

/* Empty; nothing calls it. */
void Spl_sce17(void) {
}

/* Empty; nothing calls it. */
void Spl_sce18(void) {
}

/* Plays animation 0x0D of pSub1_kan_t_ptr, moved by it as if turned round and 300 lower for a moment, with blood at
   part 8: every other frame from 41 to 98, more from 100 to 104, when parts 0 and 8 change colour. Then stays as it
   is. */
void Spl_sce20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    u8 Em10_pldie00_mot[2] = { 15, 17 };

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x0D000F00;
            pEm->Timer0 = 0x800;
            pEm->Routine_2 = 1;
            pEm->Timer2 = 6;
            pEm->Timer3 = 6;
            pEm->Neck_flg |= NECK_OFF;
            /* fallthrough */
        case 1:
            if (pEm->Timer2 != 0) {
                pEm->Timer2--;
                pEm->M.t.y += 50;
            }
            if (pEm->Timer2 == 0 && pEm->Timer3 != 0) {
                pEm->Timer3--;
                pEm->M.t.y -= 50;
            }
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0);
            pEm->Cdir.y -= pEm->Timer0;
            pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x100);
            if (pEm->anim.b[1] >= 41 && pEm->anim.b[1] < 99 && !(pEm->anim.b[1] & 1)) {
                PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(Rnd() * 8 + 0x400, Rnd() * 16, &pP_ptr[8].Workm, &Sv);
            }
            if (pEm->anim.b[1] >= 100 && pEm->anim.b[1] < 105) {
                PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
                PARTS_W *pO_ptr;

                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x1000, Rnd() * 16, &pP_ptr[8].Workm, &Sv);
                pP_ptr = pEm->pSin_parts_ptr;
                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x1400, Rnd() * 16, &pP_ptr[8].Workm, &Sv);
                pO_ptr = &pEm->pSin_parts_ptr[8];
                pO_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pO_ptr->Free.color.Color1 = 0x40;
                pO_ptr->Free.color.Color2 = 0x202030;
                pO_ptr = pEm->pSin_parts_ptr;
                pO_ptr->Free.color.Color1 = 0x80;
                pO_ptr->Free.color.Color2 = 0x101030;
                pO_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            }
            break;
        case 2:
            break;
    }
}

/* Plays the script's animation, turning by Sce_free0 a frame and Sce_free1 at the end. Sce_flg: SCE_GO_ON plays it
   again and again, SCE_DOUBLE_SPEED two frames at a time, SCE_NO_BLEND not blended in, SCE_BACKWARD backward. */
void Spl_sce_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.b[2] = 7;
            if (pEm->Sce_flg & SCE_NO_BLEND) {
                pEm->anim.b[2] = 0;
            }
            /* fallthrough */
        case 1:
            if (Joint_move(pEm, Kan, Seq, (((pEm->Sce_flg & SCE_BACKWARD) >> 7) << 16) | 0x200)) {
                pEm->Routine_2 = 2;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_2 = 1;
                }
                pEm->Cdir.y += pEm->Sce_free1;
            } else {
                if (pEm->Sce_flg & SCE_DOUBLE_SPEED) {
                    if (Joint_move(pEm, Kan, Seq, (((pEm->Sce_flg & SCE_BACKWARD) >> 7) << 16) | 0x200)) {
                        pEm->Routine_2 = 2;
                        if (pEm->Sce_flg & SCE_GO_ON) {
                            pEm->Routine_2 = 1;
                        }
                        pEm->Cdir.y += pEm->Sce_free1;
                    }
                }
                pEm->Cdir.y += pEm->Sce_free0;
            }
            break;
        case 2:
            break;
    }
}

/* Turns toward (Dest_x, Dest_z) by Sce_free0, playing the animation and its step sounds. TRUE once the
   heading is within 350 of it. */
u8 Spl_sce_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 350) == 0) {
        return 1;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, pEm->Sce_free0);
    if (*pEm->pNow_seq & SEQ_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_QUIET_STEP;
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    return 0;
}

/* Moves by its speed, turning toward (Dest_x, Dest_z) by Sce_free0 (negated while Spd.uh[0]'s top bit
   is set, going backwards); the run (Routine_1 5) passes 1 to Snd_se_walk and sets ROOM_PL_LOUD_STEP, the rest
   pass 0 and set ROOM_PL_QUIET_STEP. TRUE within 100 of the point. */
u8 Spl_sce_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 dx;
    s32 dz;

    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, (1 - (pEm->Spd.uh[0] >> 15) * 2) * pEm->Sce_free0);
    Add_speedXZ(pEm, 0);
    if (*pEm->pNow_seq & SEQ_STEP) {
        if (pEm->Routine_1 == 5) {
            Snd_se_walk(1, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= ROOM_PL_LOUD_STEP;
        } else {
            Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= ROOM_PL_QUIET_STEP;
        }
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    dx = pEm->M.t.x - pEm->Dest_x;
    dz = pEm->M.t.z - pEm->Dest_z;
    return SquareRoot0(dx * dx + dz * dz) < 100;
}

u8 Spl_sce_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Goto01_ck(pEm, pEm->Dest_x, 0x80) == 0) {
        return 1;
    }
    Goto01(pEm, pEm->Dest_x, pEm->Dest_z);
    if (*pEm->pNow_seq & SEQ_STEP) {
        Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_QUIET_STEP;
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    return 0;
}

/* Spl_sce_mv00 that also moves the character as the animation does, with step sounds. */
void Spl_sce_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.b[2] = 7;
            if (pEm->Sce_flg & SCE_NO_BLEND) {
                pEm->anim.b[2] = 0;
            }
            if (pEm->Sce_flg & SCE_SPD_BASE) {
                Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & SCE_BACKWARD) >> 7);
            }
            /* fallthrough */
        case 1:
            if (*pEm->pNow_seq & SEQ_STEP) {
                Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
                G.Room_player_flg |= ROOM_PL_QUIET_STEP;
            }
            Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & SCE_BACKWARD) >> 7);
            if (Joint_move(pEm, Kan, Seq, (((pEm->Sce_flg & SCE_BACKWARD) >> 7) << 16) | 0x200)) {
                pEm->Routine_2 = 2;
                if (pEm->Sce_flg & SCE_GO_ON) {
                    pEm->Routine_2 = 1;
                }
                pEm->Cdir.y += pEm->Sce_free1;
                Add_speedXYZ(pEm, 0, 0);
                return;
            }
            Add_speedXYZ(pEm, 0, 0);
            if (pEm->Sce_flg & SCE_DOUBLE_SPEED) {
                if (Joint_move(pEm, Kan, Seq, (((pEm->Sce_flg & SCE_BACKWARD) >> 7) << 16) | 0x200)) {
                    pEm->Routine_2 = 2;
                    if (pEm->Sce_flg & SCE_GO_ON) {
                        pEm->Routine_2 = 1;
                    }
                    pEm->Cdir.y += pEm->Sce_free1;
                }
                Add_speedXYZ(pEm, 0, 0);
            }
            pEm->Cdir.y += pEm->Sce_free0;
            break;
        case 2:
            break;
    }
}
