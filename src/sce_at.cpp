#include "common.h"
#include "game.h"
#include "enemy.h"
#include "main.h"
#include "mojidisp.h"
#include "pad.h"
#include "player.h"
#include "sce.h"
#include "snd.h"
#include "status.h"

SCE_AOT *gSceAtCurrent;
u32 Old_Fatari;
u32 Old_Uatari;

/* Runs the handler of each area in use that pEm (or the point 0x26C ahead of it) stands in, among those with a bit
   of attribute in Type. auto_flg 0 takes the areas without AOT_TYPE_ACTION; AOT_TYPE_ACTION takes those with it,
   passes over kind 0 and returns the first handler's result. */
s32 Sce_at_check(ENEMY_WORK *pEm, u32 attribute, u32 auto_flg) {
    SVECTOR Svec;
    Vec3i Vec;
    s16 Work[10]; /* the origin, then the area with it added, as Hit_ck_point4 and Hit_ck_box read them */
    SCE_AOT *pAot;
    u32 D0;
    u32 seen;
    u32 i;
    u32 Hit_flg;

    Svec.x = 0x26C;
    Svec.z = 0;
    Rot_vector(pEm->Cdir.y, &Svec, &Svec);
    Vec.x = Svec.x + pEm->M.t.x;
    Vec.z = Svec.z + pEm->M.t.z;
    G.pEm = pEm;
    D0 = G.nSce_aot;
    for (i = 0, seen = 0; seen < D0;) {
        gSceAtCurrent = pAot = G.Sce_aot[i++];
        if (pAot == NULL) {
            continue;
        }
        Old_Fatari = G.F_atari;
        Old_Uatari = G.U_atari;
        seen++;
        if (!(pAot->Type & attribute)) {
            continue;
        }
        if ((pAot->Type & AOT_TYPE_ACTION) != auto_flg) {
            continue;
        }
        if (!(pAot->nFloor & AOT_FLOOR_ANY) && pEm->nFloor != pAot->nFloor) {
            continue;
        }
        if (pAot->Super & AOT_SUPER_MOVES) {
            if (pAot->Super & AOT_SUPER_ENEMY) {
                Work[0] = G.pEnemy[pAot->Super & AOT_SUPER_NO_MASK]->M.t.x;
                Work[1] = G.pEnemy[pAot->Super & AOT_SUPER_NO_MASK]->M.t.z;
            } else {
                Work[0] = G.Ob_model[pAot->Super & AOT_SUPER_NO_MASK].M.t.x;
                Work[1] = G.Ob_model[pAot->Super & AOT_SUPER_NO_MASK].M.t.z;
            }
        } else {
            *(s32 *)Work = 0;
        }
        if (pAot->Type & AOT_TYPE_QUAD) {
            Work[2] = Work[0] + pAot->v[0];
            Work[3] = Work[1] + pAot->v[1];
            Work[4] = Work[0] + pAot->v[2];
            Work[5] = Work[1] + pAot->v[3];
            Work[6] = Work[0] + pAot->v[4];
            Work[7] = Work[1] + pAot->v[5];
            Work[8] = Work[0] + pAot->v[6];
            Work[9] = Work[1] + pAot->v[7];
        } else {
            Work[2] = Work[0] + pAot->v[0];
            Work[3] = Work[1] + pAot->v[1];
            Work[4] = pAot->v[2];
            Work[5] = pAot->v[3];
        }
        if (pAot->Type & AOT_TYPE_INSIDE) {
            if (pAot->Type & AOT_TYPE_QUAD) {
                Hit_flg = Hit_ck_point4(&pEm->M.t, (VCUT *)Work);
            } else {
                Hit_flg = Hit_ck_box(&pEm->M.t, (BOX *)&Work[2]);
            }
            if (Hit_flg) {
                G.U_atari = i - 1;
                goto found;
            }
        }
        if (!(pAot->Type & AOT_TYPE_AHEAD)) {
            continue;
        }
        if (pAot->Type & AOT_TYPE_QUAD) {
            Hit_flg = Hit_ck_point4(&Vec, (VCUT *)Work);
        } else {
            Hit_flg = Hit_ck_box(&Vec, (BOX *)&Work[2]);
        }
        if (!Hit_flg) {
            continue;
        }
        G.F_atari = i - 1;
    found:
        if (auto_flg != 0) {
            if (pAot->Id == 0) {
                continue;
            }
            pEm->At_sce_no = i - 1;
            if (pAot->Type & AOT_TYPE_QUAD) {
                return Sce_at_jump_tbl[pAot->Id](&pAot->v[8]);
            }
            return Sce_at_jump_tbl[pAot->Id](&pAot->v[4]);
        }
        pEm->At_sce_no = i - 1;
        if (pAot->Type & AOT_TYPE_QUAD) {
            Sce_at_jump_tbl[pAot->Id](&pAot->v[8]);
        } else {
            Sce_at_jump_tbl[pAot->Id](&pAot->v[4]);
        }
    }
    return 0;
}

/* Area kind 0: G.F_atari and G.U_atari get their last values back, as if it had not been touched. */
s32 Nothing(void *pAot) {
    G.F_atari = Old_Fatari;
    G.U_atari = Old_Uatari;
    return 0;
}

extern void Key_lost(void);

/* Uses a door: when it is locked, tries the key; otherwise sets the door going. */
s32 Sce_Door(void *pAot) {
    Global *pG = &G;
    IN_DOOR_WORK *pDoor = (IN_DOOR_WORK *)pAot;
    u32 Key_type;
    s32 Key_work;

    if (pG->Player.pOn_om != NULL) {
        return 0;
    }
    if ((pG->Status_flg & (STATUS_PARTNER | STATUS_CLAIRE)) == (STATUS_PARTNER | STATUS_CLAIRE) &&
        (pG->pEnemy[1]->Be_flg & EM_BE_ACTIVE)
        && (pG->pEnemy[1]->Free.spl.Move_flg & SPL_MOVE_LEFT_BEHIND)) {
        Mess_set(0, MESS_ATTR_PLACE_COMMON, 8, STOP_ALL);
        return 0;
    }
    if ((pDoor->Key_id & DOOR_KEY_LOCKED) && Flg_ck(&pG->Key_flg[0], pDoor->Key_id & DOOR_KEY_FLG_MASK) == 0) {
        Key_type = pDoor->Key_type;
        if (Key_type == 0xFE) {
            Mess_set(0, MESS_ATTR_PLACE_COMMON, 0xA, STOP_ALL);
            Snd_se_stad(0x02260000, NULL);
        } else if (Key_type == 0xFF) {
            Snd_se_stad(0x02160000, NULL);
            Mess_set(0, MESS_ATTR_PLACE_COMMON, 0xB, STOP_ALL);
            return 0;
        } else {
            Key_work = Search_item_id(Key_type);
            if (Key_work < 0) {
                goto wrong_key;
            }
            Moji.Mess_item = Key_type;
            Mess_set(0, MESS_ATTR_PLACE_COMMON, 5, STOP_ALL);
            Snd_se_stad(0x02250000, NULL);
            pG->Front_func = Key_lost;
            pG->Front_func_rtn = Key_work + 1;
        }
        Flg_on(&pG->Key_flg[0], pDoor->Key_id & DOOR_KEY_FLG_MASK);
        return 0;
    wrong_key:
        Snd_se_stad(0x02160000, NULL);
        Mess_set(0, MESS_ATTR_PLACE_COMMON, Key_type - 0x4C, STOP_ALL);
        return 0;
    }
    gGameLoop.state = 1;
    G.pSce_aot_on = pAot;
    G.Stop_flg |= STOP_ALL;
    return 0;
}

/* G.Front_func after a key has opened a door (Front_func_rtn: its slot + 1): once the message is read it takes 1
   off the key. After the last it asks whether to drop it: yes empties the slot, no puts 1 back. */
void Key_lost(void) {
    Global *pG = &G;
    static s32 Key_work;
    u8 n = pG->Front_func_rtn;

    if (n == 0) {
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            if (!(Moji.Mess_flg & MESS_CHOICE_SECOND)) {
                pG->Item_work[Key_work].Id = ITEM_NONE;
                pG->Item_work[Key_work].Size = 0;
                Sort_item();
            } else {
                pG->Item_work[Key_work].Num = 1;
            }
            pG->Front_func = NULL;
        }
    } else {
        Key_work = n - 1;
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            if (--pG->Item_work[Key_work].Num == 0) {
                Mess_set(0, MESS_ATTR_PLACE_COMMON, 9, STOP_ALL);
                pG->Stop_flg |= STOP_ALL;
            } else {
                pG->Front_func = NULL;
            }
            pG->Front_func_rtn = 0;
        }
    }
}

/* An item's area (pAot its SceItemData): its id for the message and the status screen, pAot_data the area; the count
   of ITEM_INK_RIBBON is 2 under SYS_ENGLISH. With SCE_ITEM_PICKUP_ANIM the player goes through pl_mv06 first (returns
   1), else the status screen opens at once (returns 0). */
s32 Sce_Item(void *pAot) {
    SceItemData *pItem = (SceItemData *)pAot;
    u8 id = pItem->get_id;
    SCE_AOT *v = gSceAtCurrent;

    G.Get_item_id = Moji.Mess_item = id;
    G.pAot_data = v;
    if ((G.System_flg & SYS_ENGLISH) && id == ITEM_INK_RIBBON) {
        pItem->count = 2;
    }
    if (pItem->flags & SCE_ITEM_PICKUP_ANIM) {
        G.Player.Routine_1 = 6;
        G.Player.Routine_2 = 0;
        return 1;
    }
    St.St_type = 2;
    gGameLoop.state = 1;
    gGameLoop.saved_stop_flg = G.Stop_flg;
    G.Status_flg |= STATUS_MENU_OPEN;
    return 0;
}

/* Area kind 3: does nothing itself; the scripts see it in G.F_atari and G.U_atari. */
s32 Sce_Normal(void *pAot) {
    return 0;
}

/* Area kind 4: shows message pDat[0] with attributes MESS_ATTR_PLACE_ROOM + pDat[1]; pDat[2] is the high half of the
   G.Stop_flg bits set while it shows. */
s32 Sce_Message(void *pAot) {
    u16 *pDat = (u16 *)pAot;

    Mess_set(0, pDat[1] + MESS_ATTR_PLACE_ROOM, pDat[0], pDat[2] << 0x10);
    return 0;
}

/* Area kind 5: starts the room's script evt_no, unless STOP_SCRIPTS is set. */
s32 Sce_Event(void *pAot) {
    SceAtEvent *pEvent = (SceAtEvent *)pAot;

    if (!(G.Stop_flg & STOP_SCRIPTS)) {
        Event_exec(pEvent->task_level, pEvent->evt_no);
    }
    return 0;
}

/* Area kind 6: sets bit pDat[1] of flag bank pDat[0] (Flg_addr), or clears it when pDat[2] is 0. */
s32 Sce_Flg_chg(void *pAot) {
    u16 *pDat = (u16 *)pAot;
    u32 *pFlg = &Flg_addr[pDat[0]]->bits[(pDat[1] >> 5) & 7];

    if (pDat[2] != 0) {
        *pFlg |= FLG_BIT(pDat[1]);
    } else {
        *pFlg &= ~FLG_BIT(pDat[1]);
    }
    return 0;
}

/* Area kind 7: gives the object in it the water's height (Water). */
s32 Sce_Water(void *pAot) {
    G.pEm->Water = *(u16 *)pAot;
    return 0;
}

/* Area kind 8: moves the object in it by the area's three amounts. */
s32 Sce_Move(void *pAot) {
    s16 *pDat = (s16 *)pAot;
    Vec3i *pos = &G.pEm->M.t;

    pos->x += pDat[0];
    pos->y += pDat[1];
    pos->z += pDat[2];
    G.pEm->Be_flg |= EM_BE_MOVED_BY_AREA;
    return 0;
}

/* Area kind 9: stops the game for Save_entrance, which asks about saving; Save_area picks the place's name for the
   save. */
s32 Sce_Save(void *pAot) {
    SCE_AOT *pAot2 = gSceAtCurrent;

    G.Back_func = Save_entrance;
    G.Back_func_rtn = 0;
    G.Save_area = ((u8 *)&pAot2->v[4])[1];
    gGameLoop.saved_stop_flg = G.Stop_flg;
    G.Stop_flg |= STOP_ALL;
    return 0;
}

/* Installed by Sce_Save: step 0 asks whether to save when there is an ITEM_INK_RIBBON, else only shows a
   message; step 1 waits for the answer, and a yes starts the save screen. */
void Save_entrance(void) {
    Global *pG = &G;

    switch (pG->Back_func_rtn) {
    case 0:
        if (Search_item_id(ITEM_INK_RIBBON) >= 0) {
            Mess_set(0, MESS_ATTR_PLACE_COMMON, 1, STOP_ALL);
            pG->Back_func_rtn = 1;
        } else {
            pG->Stop_flg = gGameLoop.saved_stop_flg;
            Mess_set(0, MESS_ATTR_PLACE_COMMON, 0, STOP_ALL);
            pG->Back_func = NULL;
            pG->Back_func_rtn = 0;
        }
        break;
    case 1:
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            if (!(Moji.Mess_flg & MESS_CHOICE_SECOND)) {
                gGameLoop.state = 1;
                pG->System_flg |= SYS_SAVE_SCREEN;
            } else {
                pG->Stop_flg = gGameLoop.saved_stop_flg;
            }
            pG->Back_func = NULL;
            pG->Back_func_rtn = 0;
        }
        break;
    }
}

/* Area kind 10: starts Item_box_entrance; byte 1 of the data is the object that is the box's lid. */
s32 Sce_Itembox(void *pAot) {
    G.Ibox_Futa_no = ((u8 *)&gSceAtCurrent->v[4])[1];
    St.Itembox_tpage = ((u8 *)&gSceAtCurrent->v[4])[3];
    G.Back_func = Item_box_entrance;
    G.Back_func_rtn = 0;
    return 0;
}

void Item_box_entrance(void) {
    static s16 Dir_spd; /* how far the lid turns each frame */
    static s16 Spd_add; /* its change per frame */
    static ENEMY_WORK *pOwork; /* the lid's object */
    Global *pG = &G;

    switch (pG->Back_func_rtn) {
    case 0:
        Dir_spd = 1;
        Spd_add = 3;
        gGameLoop.saved_stop_flg = pG->Stop_flg;
        pG->Stop_flg |= STOP_CONTROLS | STOP_SCRIPTS | STOP_OBJECTS | STOP_EFFECTS | STOP_ENEMIES | STOP_PARTNER |
            0x4000000;
        Snd_se_stad(0x02150000, NULL);
        pG->Back_func_rtn = 1;
        pOwork = &pG->Ob_model[pG->Ibox_Futa_no];
        /* fallthrough */
    case 1:
        pOwork->Cdir.z -= Dir_spd;
        Dir_spd += Spd_add;
        if (pOwork->Cdir.z < -0x18F) {
            pG->Back_func_rtn = 2;
            Spd_add *= -1;
        }
        break;
    case 2:
        pOwork->Cdir.z -= Dir_spd;
        Dir_spd += Spd_add;
        if (Dir_spd > 0) {
            break;
        }
        St.St_type = 1;
        gGameLoop.state = 1;
        Dir_spd = 0;
        pG->Back_func_rtn = 3;
        pG->Status_flg |= STATUS_MENU_OPEN;
        /* fallthrough */
    case 3:
        Dir_spd++;
        if (Dir_spd >= 7) {
            pOwork->Cdir.z = 0;
            pG->Back_func_rtn = 0;
            pG->Back_func = NULL;
        }
        break;
    }
}

/* Hurts G.pEm unless Damage_cnt has DAMAGE_NO_HIT: the record's second halfword off its Life, then its
   death below 0, else damage routine pAot[1], a push of 200 away from the area's middle and the
   rumble. */
s32 Sce_Damage(void *pAot) {
    Global *pG = &G;
    u16 *pDat = (u16 *)pAot; /* the damage number, the damage */
    s32 dir;

    if (!(pG->pEm->Damage_cnt & DAMAGE_NO_HIT)) {
        if (pG->pEm->Status_flg & EM_ST_SKIP_DAMAGE) {
            pG->pEm->Status_flg &= ~EM_ST_SKIP_DAMAGE;
        } else {
            pG->pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pG->pEm->Life -= pDat[1];
            if (pG->pEm->Life < 0) {
                if (pG->pEm->Routine_0 != 3) {
                    pG->pEm->Routine_0 = 3;
                    pG->pEm->Routine_1 = 0;
                    pG->pEm->Routine_2 = 0;
                    pG->pEm->Routine_3 = 0;
                }
            } else {
                pG->pEm->Routine_0 = 2;
                pG->pEm->Routine_1 = pDat[0];
                pG->pEm->Routine_2 = 0;
                pG->pEm->Routine_3 = 0;
                dir = Direction_ck(gSceAtCurrent->v[0] + (gSceAtCurrent->v[2] >> 1),
                                   gSceAtCurrent->v[1] + (gSceAtCurrent->v[3] >> 1), pG->pEm->M.t.x, pG->pEm->M.t.z);
                dir -= pG->pEm->Cdir.y;
                pG->pEm->Spd.v.x = 200;
                Add_speedXZ(pG->pEm, dir);
                rumble_add_motor0(4, 0);
                rumble_add_motor1(10, 150, 0);
            }
        }
    }
    return 1;
}

/* Area kind 12: opens the status screen (St_type 0) and stops the game. */
s32 Sce_Status(void *pAot) {
    St.St_type = 0;
    gGameLoop.state = 1;
    gGameLoop.saved_stop_flg = G.Stop_flg;
    G.Status_flg |= STATUS_MENU_OPEN;
    return 0;
}

void Hikidashi_entrance(void);

/* Area kind 13, a drawer. Its item taken: message 4. Locked (Key_flg): asks to use ITEM_SMALL_KEY or ITEM_LOCKPICK,
   message 2 without one. Unlocked: shows the item with the drawer's own camera and stops the game, then the status
   screen (Hikidashi_entrance). */
s32 Sce_Hikidashi(void *pAot) {
    Global *pG = &G;
    u16 *pDat = (u16 *)pAot;

    if (pG->Front_func == NULL && pG->Player.Damage_cnt == 0 && !(pG->Status_flg & (STATUS_NO_MENU |
        STATUS_MENU_OPEN))) {
        if (Flg_ck(pG->Stage_no >= 4 ? &pG->Item_flg2[0] : &pG->Item_flg[0],
                                 AOT_ITEM(pG->Sce_aot[pDat[1]])->taken_flag)
            == 0) {
            if (Flg_ck(&pG->Key_flg[0], pDat[0]) == 0) {
                if (Search_item_id(ITEM_SMALL_KEY) >= 0 || pG->Item_work[0xA].Id == ITEM_LOCKPICK) {
                    pG->pAot_data = gSceAtCurrent;
                    pG->Front_func_rtn = 1;
                    pG->Front_func = Hikidashi_entrance;
                } else {
                    Mess_set(0, MESS_ATTR_PLACE_COMMON, 2, STOP_ALL);
                }
            } else {
                pG->pAot_data = gSceAtCurrent;
                Snd_se_stad(0x02280000, NULL);
                pG->Ob_model[AOT_ITEM(pG->Sce_aot[pDat[1]])->model_no].Be_flg |= EM_BE_ACTIVE | EM_BE_ALWAYS_DRAWN;
                Cut_change(pDat[2]);
                gGameLoop.saved_stop_flg = G.Stop_flg;
                G.Stop_flg |= STOP_ALL;
                G.Status_flg |= STATUS_NO_MENU;
                pG->Cccut_next->Xz[0][0] = -0x7FBC;
                pG->Cccut_next->Xz[1][0] = -0x7FBC;
                pG->Cccut_next->Xz[2][0] = -0x7F58;
                pG->Cccut_next->Xz[3][0] = -0x7F58;
                pG->Cccut_next->Xz[0][1] = -0x7FBC;
                pG->Cccut_next->Xz[1][1] = -0x7F58;
                pG->Cccut_next->Xz[2][1] = -0x7F58;
                pG->Cccut_next->Xz[3][1] = -0x7FBC;
                pG->Front_func_rtn = 0x23;
                pG->Front_func = Hikidashi_entrance;
            }
        } else {
            Mess_set(0, MESS_ATTR_PLACE_COMMON, 4, STOP_ALL);
        }
    }
    return 0;
}

/* A drawer's area: its data. */
typedef struct DrawerAotData {
    /* 0x0 */ u16 unlock_flag; /* a bit of Key_flg: it has been unlocked */
    /* 0x2 */ u16 item_at; /* the area of the item inside, an index of Sce_aot */
    /* 0x4 */ u16 cut; /* the camera shown while it is open */
} DrawerAotData;

/* G.Front_func of a drawer, by Front_func_rtn: 1 asks to use ITEM_SMALL_KEY or ITEM_LOCKPICK, 2 waits for the answer
   (yes unlocks it and uses up one ITEM_SMALL_KEY); from 0x23 it counts down to 5, which opens the status screen for
   the item inside, and 4 puts the camera back after that. */
void Hikidashi_entrance(void) {
    static s32 Key_work;
    static SceItemData *pItem_dat;
    static SCE_AOT *pAot;
    Global *pG = &G;
    DrawerAotData *pDat = (DrawerAotData *) &pG->pAot_data->v[4];

    switch (pG->Front_func_rtn) {
    case 0:
        break;
    case 1:
        if (pG->Item_work[0xA].Id == ITEM_LOCKPICK) {
            Moji.Mess_item = pG->Item_work[0xA].Id;
        } else {
            Key_work = Search_item_id(ITEM_SMALL_KEY);
            Moji.Mess_item = ITEM_SMALL_KEY;
        }
        Mess_set(0, MESS_ATTR_PLACE_COMMON, 3, STOP_ALL);
        pG->Front_func_rtn = 2;
        return;
    case 2:
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            if (!(Moji.Mess_flg & MESS_CHOICE_SECOND)) {
                Flg_on(&pG->Key_flg[0], pDat->unlock_flag);
                Snd_se_stad(0x02270000, NULL);
                if (pG->Item_work[0xA].Id == ITEM_LOCKPICK) {
                    Moji.Mess_item = pG->Item_work[0xA].Id;
                } else {
                    Moji.Mess_item = ITEM_SMALL_KEY;
                    pG->Item_work[Key_work].Num--;
                    if (pG->Item_work[Key_work].Num == 0) {
                        pG->Item_work[Key_work].Size = 0;
                        pG->Item_work[Key_work].Id = ITEM_NONE;
                    }
                    Sort_item();
                }
                Mess_set(0, MESS_ATTR_PLACE_COMMON, 5, STOP_ALL);
            }
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        return;
    case 4:
        if (!(G.Status_flg & STATUS_MENU_OPEN)) {
            Cut_change(pG->Cut_no_old);
            G.Status_flg &= ~STATUS_CUT_LOCKED;
            pG->Ob_model[pItem_dat->model_no].Be_flg &= ~(EM_BE_ACTIVE | EM_BE_ALWAYS_DRAWN);
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        return;
    case 5:
        pAot = pG->pAot_data;
        pItem_dat = AOT_ITEM(pG->Sce_aot[pDat->item_at]);
        pG->pAot_data = pG->Sce_aot[pDat->item_at];
        St.St_type = 2;
        G.Status_flg = (G.Status_flg & ~STATUS_NO_MENU) | STATUS_MENU_OPEN;
        gGameLoop.state = 1;
        G.Status_flg |= STATUS_CUT_LOCKED;
        pG->Get_item_id = Moji.Mess_item = pItem_dat->get_id;
        pG->Front_func_rtn--;
        return;
    case 3:
    default:
        pG->Front_func_rtn--;
        return;
    }
}

/* Area kind 14: starts the computer screen (gGameLoop.state 7) numbered by bytes 1 and 3. */
s32 Sce_Windows(void *pAot) {
    s32 hi = ((u8 *)pAot)[3];
    s32 lo = ((u8 *)pAot)[1];

    gGameLoop.state = 7;
    G.Window_no = lo + hi * 16;
    return 0;
}

/* Runs the areas for the player (first those that wait for the action button, when it is pressed),
   the enemies, the room's objects and pEnemy[1], each one's Water cleared before. */
void Sce_at(void) {
    Global *pG = &G;
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pEw;
    ENEMY_WORK *pEw2;

    if (pG->Player.Life >= 0) {
        pG->Player.Water = 0;
        if (pG->Status_flg & STATUS_ACTION) {
            Sce_at_check((ENEMY_WORK *)&G.Player, AOT_TYPE_PLAYER, AOT_TYPE_ACTION);
        }
        Sce_at_check((ENEMY_WORK *)&G.Player, AOT_TYPE_PLAYER, 0);
        for (ppEm = &G.pEnemy[2]; ppEm != pG->ppEnemy_end; ppEm++) {
            pEw = *ppEm;
            if (pEw->Be_flg & EM_BE_ACTIVE) {
                pEw->Water = 0;
                Sce_at_check(pEw, AOT_TYPE_ENEMIES, 0);
            }
        }
        for (pEw = G.Ob_model, pEw2 = &pEw[G.pRoom->nOmodel]; pEw < pEw2; pEw++) {
            if (pEw->Be_flg & EM_BE_ACTIVE) {
                pEw->Water = 0;
                Sce_at_check(pEw, AOT_TYPE_OBJECTS, 0);
            }
        }
        if (G.pEnemy[1]->Be_flg & EM_BE_ACTIVE) {
            G.pEnemy[1]->Water = 0;
            Sce_at_check(G.pEnemy[1], AOT_TYPE_PARTNER, 0);
        }
    }
}

s32 Water_ck(s32 Pos_x, s32 Pos_z) {
    Vec3i Vec;
    s16 Work[10]; /* as a VCUT: the area from [2] on */
    u32 D0 = G.nSce_aot;
    u32 i;
    SCE_AOT *pAot;
    u32 j;

    Vec.x = Pos_x;
    Vec.y = 0;
    Vec.z = Pos_z;
    for (i = 0, j = 0; i < D0;) {
        pAot = G.Sce_aot[j++];
        if (pAot != NULL) {
            i++;
            if (pAot->Id == 7) {
                if (pAot->Type & AOT_TYPE_QUAD) {
                    Work[2] = pAot->v[0];
                    Work[3] = pAot->v[1];
                    Work[4] = pAot->v[2];
                    Work[5] = pAot->v[3];
                    Work[6] = pAot->v[4];
                    Work[7] = pAot->v[5];
                    Work[8] = pAot->v[6];
                    Work[9] = pAot->v[7];
                    if (Hit_ck_point4(&Vec, (VCUT *)Work)) {
                        return (s16)pAot->v[8];
                    }
                } else if (Hit_ck_box(&Vec, (BOX *)pAot->v)) {
                    return (s16)pAot->v[4];
                }
            }
        }
    }
    return 0;
}

/* The surface of the last zone of floor `nfloor` holding (x, z), else 0x1D. */
u8 Floor_check(s32 check_x, s32 check_z, u32 nfloor) {
    Vec3i Vec;
    s16 *A0 = (s16 *)G.pRoom->pFloor; /* the count, then six halfwords for each zone */
    u32 D0 = *A0++;
    u32 D1;

    A0 += D0 * 6;
    Vec.x = check_x;
    Vec.z = check_z;
    while (D0--) {
        A0 -= 6;
        D1 = A0[5];
        if (!(D1 & FLOOR_ZONE_OFF) && nfloor == (D1 & FLOOR_ZONE_NO_MASK) && Hit_ck_box(&Vec, (BOX *)A0) != 0) {
            return (u8)A0[4];
        }
    }
    return 0x1D;
}

s32 (*Sce_at_jump_tbl[])(void *pAot) = {
    Nothing,
    Sce_Door,
    Sce_Item,
    Sce_Normal,
    Sce_Message,
    Sce_Event,
    Sce_Flg_chg,
    Sce_Water,
    Sce_Move,
    Sce_Save,
    Sce_Itembox,
    Sce_Damage,
    Sce_Status,
    Sce_Hikidashi,
    Sce_Windows,
};
