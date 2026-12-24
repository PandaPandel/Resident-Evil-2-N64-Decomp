#ifndef EM_FLAGS_H
#define EM_FLAGS_H

/* The bits of the enemies' words: those every enemy has, then those that have a meaning of their own in one enemy's
   file. The names are ours unless a line says otherwise: each says what the code that tests the bit does with it. A
   bit no code explains has no name, only a line with what is known. `canon bits` reads this file like flags.h: a
   group's first line names the words it is for, `in FILE` when it is that file's meaning alone. */

/* ENEMY_WORK.Type, PLAYER_WORK.Type: four flags on top of a number */
#define EM_TYPE_DIE_HIDDEN    0x0400 /* hidden in the player's death scene; em2f and em33 set it with
                                        EM_TYPE_NO_TARGET; Spl: the partner */
#define EM_TYPE_GOES_STRAIGHT 0x1000 /* Root_ck gives it the goal itself, not a way round through the room's areas */
#define EM_TYPE_AIM_LAST      0x2000 /* aimed at only when no enemy without it is there; some searches skip it
                                        altogether */
#define EM_TYPE_NO_TARGET     0x4000 /* weapons, aim, the head and the partner pass it by; many wait for the script
                                        with it on */
#define EM_TYPE_STOPPED       0x8000 /* its routine is not run each frame (the room's set-up still runs it once); not
                                        aimed at or hit */
#define EM_TYPE_KIND_MASK     0x003F /* a number: which row of the enemy's EmXX_Move_type table runs it */
#define EM_TYPE_NUMBER_MASK   0x0FFF /* a number: an enemy's kind, or the weapon in the player's hand (ItemId) */
#define EM_TYPE_FLAGS_MASK    0xF000 /* the four flags above the number of the kind or of the weapon */

/* ENEMY_WORK.Type in em10.cpp */
#define EM10_TYPE_CRAWLER       0x0001 /* crawls on the floor: low hit box, half the life, the odd rows of
                                          Em10_Move_type */
#define EM10_TYPE_FALLS_SOON    0x0040 /* knocked down once Dm_cnt is 23 or less, not only at 0; Em10_dm00 does not
                                          refill it */
#define EM10_TYPE_ON_FIRE       0x0080 /* burning: walks faster, loses life with EM10_ETC_LOSES_LIFE, does not catch
                                          fire again */
/* values of EM_TYPE_KIND_MASK: */
#define   EM10_TYPE_CRAWL_WAITS 0x0001 /* a crawler that lies still (routine 2) until it sees the player ahead within
                                          1300 */
#define   EM10_TYPE_LIES        0x0002 /* lies on the floor (animation 0x16) until EM_TYPE_NO_TARGET is cleared */
#define   EM10_TYPE_CRAWL_COMES 0x0003 /* a crawler that crawls to Dest_x/z from the start (routine 0) */
#define   EM10_TYPE_LIES_2      0x0004 /* as EM10_TYPE_LIES, with animation 0x17 */
#define   EM10_TYPE_DEAD        0x0005 /* lies dead, Life -1, its head not drawn; becomes EM10_TYPE_LIES with
                                          EM_TYPE_NO_TARGET */
#define   EM10_TYPE_COMES       0x0006 /* starts in routine 1, going for the player */
#define   EM10_TYPE_DEAD_2      0x0007 /* the same as EM10_TYPE_LIES_2 */
#define   EM10_TYPE_FEEDS       0x0008 /* feeds (routine 8, blood at its head) until EM_TYPE_NO_TARGET is cleared */
#define   EM10_TYPE_SCENE_HELD  0x000A /* held in the room's animation (routine 0xF) until the script lets it go; no
                                          hit box */

/* ENEMY_WORK.Type in em20.c */
#define EM20_TYPE_KIND_MASK      0x007F /* a number: what the dog does first: row of em20_routine_tbl */
#define   EM20_TYPE_WALK         0x0000 /* starts walking (Em20_Move_walk) */
#define   EM20_TYPE_APPROACH     0x0001 /* starts by walking to a point beside the target (Em20_Move_yori) */
#define   EM20_TYPE_RUN          0x0002 /* starts running (Em20_Move_run) */
#define   EM20_TYPE_SLEEP        0x0003 /* asleep (Em20_Move_sleep); placed as 0x2003, EM_TYPE_AIM_LAST goes when it
                                           wakes */
#define   EM20_TYPE_WALK2        0x0004 /* wanders, then runs at once (routine 2) instead of approaching */
#define   EM20_TYPE_EAT          0x0005 /* eating (Em20_Move_eat) */
#define   EM20_TYPE_RUSH         0x0006 /* waits, safe from hits, until Routine_3 is set, then leaps in and runs */
#define   EM20_TYPE_HOUSE        0x0007 /* in its house (Em20_Move_house, House_flg 1) */
#define   EM20_TYPE_WALL_LEAP    0x0008 /* starts with the leap at a wall (Em20_Move_bodyatck), House_flg 1 */
#define   EM20_TYPE_WALK_OUTSIDE 0x0009 /* walks with Outside set: runs from area to area and does not bite */

/* ENEMY_WORK.Type in em21.cpp */
#define EM21_TYPE_FLIES_IN   0x0040 /* starts through walls and not hittable, flies in to the room, then loses the
                                       bit */
#define EM21_TYPE_OUTDOOR    0x0080 /* takes the outdoor pair of tables, whose rows are the same as the others' */
#define EM21_TYPE_SCENE_MASK 0x000F /* a number: placed with EM_TYPE_NO_TARGET: the scene routine it starts in (row
                                       of Em21_sce_mv) */

/* ENEMY_WORK.Type in em22.c */
#define EM22_TYPE_CLIMBS_WHEN_WEAK 0x0010 /* with Life under 50, one time in 4, goes up the nearest wall to the
                                             ceiling */
#define EM22_TYPE_KIND_MASK        0x000F /* a number: first routine: row of Normal_type_set, or with
                                             EM_TYPE_NO_TARGET of Scenario_type_set */
#define EM22_TYPE_SURFACE_MASK     0x0F00 /* >> 8: what it starts on: 0 the floor, 1-4 the four walls, 5 upside down */
#define   EM22_TYPE_UPSIDE_DOWN    0x0500 /* starts upside down (turned 0x800 about x and y) */

/* ENEMY_WORK.Type in em24.c */
#define EM24_TYPE_KIND_MASK      0x000F /* a number: first routine: row of Normal_type_set_em24 */
#define   EM24_TYPE_WAITS_SCRIPT 0x0001 /* waits until the script sets Sce_free0; 3 starts in the same waiting
                                           routine */
#define EM24_TYPE_SURFACE_MASK   0x0F00 /* >> 8: what it starts on: 0 the floor, 1-4 the four walls, 5 upside down */
#define   EM24_TYPE_UPSIDE_DOWN  0x0500 /* starts upside down (turned 0x800 about x and y) */

/* ENEMY_WORK.Type in em25.cpp */
#define EM25_TYPE_STAYS_UP   0x0001 /* off the floor, the damage that makes the others fall does not make it fall */
#define EM25_TYPE_PLACE_MASK 0x000F /* a number: where it starts: 0 floor, 2-3 ceiling, 4-11 a wall (heading (n - 4)
                                       >> 1) */
#define   EM25_TYPE_FLOOR    0x0000 /* starts on the floor */
#define   EM25_TYPE_CEILING  0x0002 /* starts on the ceiling (3 too) */
#define EM25_TYPE_CLIMB_MASK 0x00F0 /* a number: how high it climbs, >> 4: n floors (1800 each) less 1250; 0: to
                                       -3960 */

/* ENEMY_WORK.Type in em26.c */
#define EM26_TYPE_KIND_MASK 0x00FF /* a number: which of the small ones: row of routine_tbl; 0 the hidden dummy, 4-5
                                      thrown out */
#define   EM26_TYPE_DUMMY   0x0000 /* hidden, Life -1, does nothing */

/* ENEMY_WORK.Type in em27.c */
/* values of EM_TYPE_NUMBER_MASK: */
#define   EM27_TYPE_HIDDEN    0x0000 /* not drawn, not hittable, EM_TYPE_NO_TARGET on */
#define   EM27_TYPE_RIDES     0x0001 /* hidden at first; rides on enemy 2 in its scene, then drops and runs off
                                        (Em27_mv03) */
#define   EM27_TYPE_COMES_OUT 0x0002 /* comes out at enemy 2's part 4, half size, routine 6 */
#define   EM27_TYPE_CRAWLS    0x0003 /* starts at once in routine 1 with Life 2 or 3 */

/* ENEMY_WORK.Type in em28.c */
/* values of EM_TYPE_NUMBER_MASK: */
#define   EM28_TYPE_GROWN 0x0001 /* starts in routine 1 at once, not emerging; Type becomes 0 */

/* ENEMY_WORK.Type in em2a.cpp */
#define EM2A_TYPE_SCENE_MASK 0x000F /* a number: placed with EM_TYPE_NO_TARGET: row of Em2a_sce_rtn; 7 also keeps its
                                       tables unswapped */
#define EM2A_TYPE_LEVEL_MASK 0x0300 /* >> 8: level 0-3: its life and which attacks it has; the room can change it */

/* ENEMY_WORK.Type in em2d.c */
#define EM2D_TYPE_ARM_2  0x0001 /* it is the second of the model's two arms (row 1 of P_hand), else the first */
#define EM2D_TYPE_COUNTS 0x0010 /* this one counts down the two waits all the arms share */

/* ENEMY_WORK.Type in em2e.cpp */
#define EM2E_TYPE_THREE_ARMS 0x0010 /* gets three arm objects at its start, not four; cleared after */
#define EM2E_TYPE_KIND_MASK  0x000F /* a number: first routine: row of Type_rno_tbl */
/* 0x0020: only cleared at the start, with 0xF0 */

/* ENEMY_WORK.Type in em2f.c */
#define EM2F_TYPE_KIND_MASK 0x00FF /* a number: 0 the hidden one, 1-0x1F an arm on part n - 1 of the body, 0x20 up
                                      one from a hole */

/* ENEMY_WORK.Type in em30.cpp */
/* values of EM_TYPE_NUMBER_MASK: */
#define   EM30_TYPE_WALKS       0x0001 /* starts walking to Dest_x/z (routine 1, Em30_mv01) */
#define   EM30_TYPE_PART18_ONLY 0x0005 /* only part 18 is drawn; no shadow, passes through walls and characters */

/* ENEMY_WORK.Type in em31.cpp */
#define EM31_TYPE_SHAPE_2          0x0001 /* in its second shape: its life does not come back, other walk, turns
                                             slower */
/* values of EM_TYPE_NUMBER_MASK: */
#define   EM31_TYPE_ARM_FROM_ABOVE 0x0002 /* hidden above; on Sce_free0 0x10 its arm comes down, swings twice and
                                             goes back up */

/* ENEMY_WORK.Type in em33.cpp */
#define EM33_TYPE_KIND_MASK 0x00FF /* a number: what is left of Type after the entrance: 1 starts in routine 1, 2
                                      waits for the script */

/* ENEMY_WORK.Type in em34.cpp */
#define EM34_TYPE_SHAPE_2 0x0001 /* in its second shape: other head, shadow and damage routine; set in the change */

/* ENEMY_WORK.Type in em37.cpp */
/* values of EM_TYPE_NUMBER_MASK: */
#define   EM37_TYPE_BOXES 0x0008 /* the second object it makes: only places its hit boxes */

/* ENEMY_WORK.Type in em3a.cpp */
#define EM3A_TYPE_STAYS_WHEN_HURT 0x0001 /* does not fly away when its life falls under two thirds and one third */
#define EM3A_TYPE_ON_WALL         0x0010 /* starts on a wall (routine 0xA) until the script's Sce_free0 or a hit;
                                            then drops */

/* ENEMY_WORK.Type in em3b.c */
#define EM3B_TYPE_KIND_MASK 0x000F /* a number: which small one: row of init_routine_tbl; 2 the hidden one, 3-6 on a
                                      wall */

/* ENEMY_WORK.Type in spl.c, ENEMY_WORK.Type in sce2.cpp, ENEMY_WORK.Type in spl_auto.cpp:
   the partner and the others the script runs */
#define SPL_TYPE_SKIN_READY     0x0080 /* its joint skin is set up and not made again; the partner's situation update
                                          clears it */
#define SPL_TYPE_CHANGE         0x0100 /* asks once for its change of look, mostly texture row 1; cleared when done;
                                          0x48: nothing */
#define SPL_TYPE_CHANGE_2       0x0200 /* Ids 0x40, 0x44, 0x46 start changed; 0x41, 0x43 take texture row 1; 0x4A
                                          fades */
#define SPL_TYPE_PARTNER        0x0400 /* it is the partner: STATUS_PARTNER comes on and it can be hurt; else Life is
                                          -1 */
#define SPL_TYPE_SWAP_PART11    0x0800 /* part 11 takes part 15's model, one way: 15 is turned off; 0x41 and 0x43
                                          clear the bit */
#define SPL_TYPE_SITUATION_MASK 0x000F /* a number: the partner's situation 0-10, from Spl_em_pos_ck: how many
                                          enemies, where, how near */
/* On pEm, the partner, alone: in a target's Type the bit is that enemy's own. */
#define SPL_TYPE_ENEMY_NEAR 0x0001 /* an enemy is within 3000 (the odd situations) */

/* ENEMY_WORK.pNow_seq: the word of the animation's frame */
#define SEQ_STEP_FOOT_1 0x00002000 /* the step is foot 1's (part 7), else foot 0's (4); pushing: speed is taken from
                                      the foot */
#define SEQ_STEP        0x00004000 /* a foot lands in this frame: the step's sound plays */
#define SEQ_MARK_1      0x00010000 /* mark 1 of the frame: the routine playing the animation decides what it does */
#define SEQ_MARK_2      0x00020000 /* mark 2 of the frame: the routine playing the animation decides what it does */
#define SEQ_MARK_3      0x00040000 /* mark 3 of the frame: the routine playing the animation decides what it does */
#define SEQ_MARK_4      0x00080000 /* mark 4 of the frame: the routine playing the animation decides what it does */
#define SEQ_SE          0x08000000 /* an enemy sound plays in this frame; its number is SEQ_SE_NO_MASK */
#define SEQ_FRAME_MASK  0x00000FFF /* a number: the pose this frame shows */
#define SEQ_SE_NO_MASK  0xF0000000 /* a number: >> 28: the number of the sound SEQ_SE plays */
/* The value of SEQ_SE_NO_MASK for sound n. */
#define SEQ_SE_NO(n) ((n) << 28)

/* ENEMY_WORK.pNow_seq in pl_wep.cpp */
#define SEQ_WEP_SE       0x00100000 /* a sound of the weapon plays in this frame; its number is SEQ_WEP_SE_MASK */
#define SEQ_WEP_DROP_MAG 0x00200000 /* the empty magazine drops, once a reload (while EM_ST_MAG_IN is on) */
#define SEQ_WEP_RELOADED 0x00400000 /* the weapon is filled in this frame */
#define SEQ_WEP_SE_MASK  0x000F0000 /* a number: the sound SEQ_WEP_SE plays, in the place Snd_se_stad wants it */

/* ENEMY_WORK.pNow_seq in em25.cpp */
#define EM25_SEQ_STEP 0x00100000 /* a leg lands: Set_foot_se plays the next of three step sounds, 10 in water */

/* ENEMY_WORK.pNow_seq in em30.cpp */
#define EM30_SEQ_HIT_MASK 0x00030000 /* the hand hits in this frame; 0x10000 and 0x20000 are also read one at a time */

/* ENEMY_WORK.pNow_seq in em31.cpp */
#define EM31_SEQ_HIT_MASK 0x00030000 /* either bit: the claw can hit the player, or still holds him, in this frame */

/* ENEMY_WORK.pNow_seq in em33.cpp */
#define EM33_SEQ_BLOOD_BODY  0x00100000 /* the killing blow (Em33_Mv_critical): blood from part 6 */
#define EM33_SEQ_BLOOD_CLAWS 0x00200000 /* the killing blow: blood from the claws, parts 14 to 16 and 20 to 22 */
#define EM33_SEQ_CLAWS_RED   0x00400000 /* the killing blow: the same parts take the blood's colour */
#define EM33_SEQ_SPARK       0x01000000 /* an arm that touches a wall in this frame throws sparks and sounds */
#define EM33_SEQ_BLOW_MASK   0x00070000 /* a number: which blow lands in this frame; elsewhere in em33 the same bits
                                           are single marks */
#define EM33_SEQ_CATCH_MASK  0x00F00000 /* a number: its part that holds the player, + 1 (catch_parts_tbl); in the
                                           killing blow three marks */

/* ENEMY_WORK.pNow_seq in em3a.cpp */
#define EM3A_SEQ_FULL_SPEED 0x00010000 /* moves at full speed in this frame, else at half */

/* ENEMY_WORK.Damage_flg, PLAYER_WORK.Damage_flg: how the last hit struck */
#define DAMAGE_FLG_AREA_1        0x0001 /* in the first of the attack's three areas, or hit by a blast; never read */
#define DAMAGE_FLG_AREA_2        0x0002 /* the second of the attack's three areas hit it: Weapon_at_ck deals the second
                                           damage (it tests its own copy, Ba_at_flg; never read here) */
#define DAMAGE_FLG_AREA_3        0x0004 /* the third of the attack's three areas hit it: Weapon_at_ck deals the third
                                           damage (it tests its own copy, Ba_at_flg; never read here) */
#define DAMAGE_FLG_BEHIND        0x0020 /* hit from behind: the shot goes the way it faces, within 0x400 */
#define DAMAGE_FLG_SIDE_PART9    0x0040 /* hit across one side (shot 0x200-0x600 below its heading): em10 loses the
                                           arm at part 9 */
#define DAMAGE_FLG_SIDE_PART12   0x0080 /* hit across the other side (0x200-0x600 above): em10 loses the arm at part
                                           12 */
#define DAMAGE_FLG_ZONE_MASK     0x0018 /* height that was hit: 0 low (or a blast), 0x08 middle, 0x10 high */
#define   DAMAGE_FLG_ZONE_MIDDLE 0x0008 /* the middle part was hit */
#define   DAMAGE_FLG_ZONE_HIGH   0x0010 /* the high part was hit */
/* 0xFF00: never set or tested; the three hit checks keep them */

/* ENEMY_WORK.Sce_flg, PLAYER_WORK.Sce_flg: how a script's animation plays */
#define SCE_KEEP_FOOT_0  0x0001 /* the body moves so that foot 0 (part 4) stays where it is */
#define SCE_KEEP_FOOT_1  0x0002 /* the body moves so that foot 1 (part 7) stays where it is */
#define SCE_GO_ON        0x0004 /* at its end it goes on: the animation again, or the walk to the next point */
#define SCE_DOUBLE_SPEED 0x0008 /* plays two frames of the animation at a time */
#define SCE_HALF_SPEED   0x0010 /* the script's routine runs only every other frame */
#define SCE_ODD_FRAME    0x0020 /* flips every frame: the frame SCE_HALF_SPEED skips */
#define SCE_NO_BLEND     0x0040 /* the animation starts at once, not blended in over 7 frames */
#define SCE_BACKWARD     0x0080 /* the animation plays backward */
#define SCE_SPD_BASE     0x0100 /* moves on from the frame it starts at: Spd_get is run once before the first frame */

/* ENEMY_WORK.Model_type */
#define MODEL_TYPE_SHARES_SUB 0x80 /* takes the pSub0 and pSub1 animations of the enemy placed before it */
#define MODEL_TYPE_TEX_MASK   0x3F /* a number: texture row + 1 an Id 31 is drawn with; 0: none asked for */
/* 0x40: an Id 31 with this or 0x80 draws no random texture row; tested only so */

/* ENEMY_WORK.L_spl: the enemy and the partner */
#define L_SPL_DIST_MASK 0x3FFFFFFF /* a number: its distance to the partner */
#define L_SPL_RANK_MASK 0xC0000000 /* its place among the three enemies in sight nearest the partner; 0: not one of
                                      them */
#define   L_SPL_NEAREST 0x40000000 /* the enemy nearest the partner */
#define   L_SPL_SECOND  0x80000000 /* the second nearest */
#define   L_SPL_THIRD   0xC0000000 /* the third nearest */

/* ENEMY_WORK.Attribute */
#define EM_ATTR_OM_UNLIT      0x00000010 /* a room object drawn without lighting, in its vertices' own colours */
#define EM_ATTR_OM_STARTS_OFF 0x00000020 /* a room object set up but not switched on (EM_BE_ACTIVE off); not in the
                                            list */
/* 0x00000080: set as Em2a_612's scene starts; no C code tests it */

/* PARTS_W.Attribute */
#define PARTS_ATTR_FADE 0x00000002 /* put on where the part's Poly_rgb is changed step by step; nothing reads it */

/* Global.Room_enemy_flg in em10.cpp */
/* 0x0100: set while Hanare_cnt runs, which nothing starts; never read; cleared each frame */

/* Global.Room_enemy_flg in em20.c */
#define EM20_ROOM_ATTACK   0x0020 /* a dog has leapt to attack: the others wake, close in or run; off on a change of
                                     floor */
#define EM20_ROOM_PL_DIED  0x0040 /* a dog's killing hold is on: the other dogs go to Em20_Move_died (Ck_Died) */
#define EM20_ROOM_FIRST_UP 0x0080 /* the first sleeping or eating dog got up at the noise: the others wait at random */

/* Global.Room_enemy_flg in em21.cpp */
#define EM21_ROOM_ATTACK_TAKEN 0x0001 /* one has the turn to attack: no other starts one of its own (Em21_attack_ck) */

/* Global.Room_enemy_flg in em25.cpp */
#define EM25_ROOM_WAY_TAKEN 0x0020 /* one goes between ceiling and wall: another waits on the wall or does not start
                                      down */

/* Global.Room_enemy_flg in em27.c */
#define EM27_ROOM_DROP_OFF 0x0001 /* one on the player drops off: so do all the others on them (Em27_mv04) */

/* Global.Room_enemy_flg in em2e.cpp, Global.Room_enemy_flg in em2f.c: one word for both */
#define EM2F_ROOM_BURN      0x0010 /* a hole's arm burns: all the others burn as well (Em2f_move_hole) */
#define EM2E_ROOM_PL_LIFE_0 0x0020 /* a hit left the player with Life 0 (a hit on the partner sets it too): the kill
                                      is next */
#define EM2E_ROOM_STRIKING  0x0040 /* one strikes or holds to kill: no other starts a strike (Em2e_atck_ck) */
#define EM2E_ROOM_HOLDING   0x0080 /* one holds the player: no other attacks, nor do its arms (Em2e_atck_ck,
                                      Hand_atck_ck) */

/* Global.Room_enemy_flg in em3a.cpp */
#define EM3A_ROOM_HOLDING 0x0020 /* one seized the player from its walk (Em3a_Move_walk2): No_catch stays at 60 for
                                    all */

/* Global.Room_enemy_flg in em3b.c */
#define EM3B_ROOM_ATTACK_TAKEN 0x0010 /* one attacked in the last 90 frames: no other starts an attack
                                         (Em3b_mv_move00) */

/* EM10_FREE.Ude_flg: the arm it leaves on the player */
#define EM10_UDE_SAME_WAY 0x01 /* it and the player faced the same way (Cdir_ck) */
#define EM10_UDE_ARM_12   0x02 /* the arm is parts 12 to 14, else 9 to 11; sic: Em10_mv03 then marks the other one as
                                  lost (EM10_ETC_NO_ARM_9 with this bit, _12 without) */

/* EM10_FREE.Etc_flg */
#define EM10_ETC_CUT_IN_HALF  0x0001 /* cut in two: the lower half walks on by itself (Em10_Kahannsin_walk) */
#define EM10_ETC_DOWN         0x0002 /* it is down: a hit makes it get up, a killing one ends it there; shots hit it
                                        low */
#define EM10_ETC_ON_BACK      0x0004 /* it falls or lies on its back (animations 2, 0x16, 9); clear: on its front */
#define EM10_ETC_KNOCKED      0x0008 /* the player, or one thrown off them, knocked it away (Em10_mv0b): not knocked
                                        again meanwhile */
#define EM10_ETC_GETTING_UP   0x0010 /* it gets up: a hit then runs Em10_dm07, its death Em10_die05 */
#define EM10_ETC_NO_ARM_9     0x0020 /* the arm of parts 9 to 11 is lost, all or below part 9: no grab on the side of
                                        Cdir.y + 0x100 */
#define EM10_ETC_NO_ARM_12    0x0040 /* the arm of parts 12 to 14 is lost, all or below part 12: no grab on the side
                                        of Cdir.y - 0x100 */
#define EM10_ETC_HEAD_LAUNCH  0x0080 /* the head is to fly off: Em10_Kubigoro launches it and sets HEAD_FLYING
                                        instead */
#define EM10_ETC_HEAD_FLYING  0x0100 /* the head (part 8) flies and bounces by itself (Em10_Kubigoro) */
#define EM10_ETC_NECK_AHEAD   0x0200 /* as it falls and lies: Em110 keeps NECK_AHEAD_Y on, the head straight ahead */
#define EM10_ETC_WANDERS      0x0400 /* it walks about at random (Em10_mv00); never read */
#define EM10_ETC_LOSES_LIFE   0x0800 /* on fire or in acid it loses 1 Life every 8th frame it walks (Em10_mv01,
                                        _mv02) */
#define EM10_ETC_ACID         0x1000 /* acid hit it: it reels as it walks, and acid takes no arm any more */
#define EM10_ETC_FALL_FORWARD 0x2000 /* fire or acid killed it as it walked: Em10_die00 makes it fall on its front */
#define EM10_ETC_COUNTED      0x4000 /* its death is counted in G.Zonbi_cnt (Em10_Die), once */
#define EM10_ETC_FAST_WALK    0x8000 /* walks faster: the walking animation skips every third frame (Em10_mv01,
                                        _mv02) */

/* EM20_FREE.Combo_flg */
#define EM20_COMBO_HIT_LYING  0x40 /* hit as it lay: the lying animation and its cry are not started again */
#define EM20_COMBO_AGAIN      0x80 /* hit again before it was up: Em20_Damage runs Em20_Dmg_combo */
#define EM20_COMBO_STATE_MASK 0x3F /* how a hit has it: 0 up, 1 thrown (flying or sliding), 2 lying until it is up
                                      again */
#define   EM20_COMBO_THROWN   0x01 /* a hit threw it: it flies or slides (Em20_Dmg_nml00) */
#define   EM20_COMBO_LYING    0x02 /* it lies, or gets up: the thrown animation is over (Em20_Dmg_nml20, _combo20) */

/* EM22_FREE.Attribute: em24.c's too */
#define EM22_ATTR_JUST_HIT     0x0001 /* just hit: a search finds the player at any distance; the next choice clears
                                         it */
#define EM22_ATTR_LOW          0x0002 /* in its low stance, also on a wall or the ceiling; clear: risen. mv01, 08,
                                         09, 0a change it first */
#define EM22_ATTR_NO_SEQ_SOUND 0x0004 /* the animation's own sounds are not played (Em122, Em124: Em_seq_sound) */
#define EM22_ATTR_TURN_NO_XZ   0x0010 /* turning onto a wall: no (more) move along x and z to Dest
                                         (Wall_turning_em22, _em24) */
#define EM22_ATTR_TURN_NO_Y    0x0020 /* turning onto a wall along x and z: no move along y to Dest_y
                                         (Wall_turning_em22, _em24) */
#define EM22_ATTR_CLIMBING     0x0040 /* climbs from the floor onto a wall: no hit stops it, its death is
                                         Em22_die_climb */
#define EM22_ATTR_GOING_UP     0x0080 /* goes up a wall to the ceiling: a hit drops it by Em22_dm_fall_v */
#define EM22_ATTR_NO_WALL_CK   0x0100 /* no wall check this frame, after an inner corner (Em22_mv07); Em122 clears it */
#define EM22_ATTR_LEAPING      0x0200 /* in the air of its leap (Em22_mv0a_em22, _em24): a hit or its
                                         death drops it from there */

/* EM23_FREE.Attribute */
#define EM23_ATTR_NO_STUMBLE  0x0002 /* Em123 leaves out Player_stumble_ck, which knocks down and kills a player
                                        within 5200 */
#define EM23_ATTR_HEAD_TURNS  0x0004 /* Em123 turns its head to the player, or to Neck_point (Rot_neck) */
#define EM23_ATTR_LAST_CHARGE 0x0010 /* the last charge: in cut 8 a hit with Life under 25000 kills it or drives it
                                        off */
#define EM23_ATTR_WEAK        0x0020 /* hit down to Life under 25000: its bite takes 30, not 60 (Pl_bite_dm) */
#define EM23_ATTR_CUT_BACK    0x0040 /* at the explosion's end the cut goes back and the player is shown again */
/* 0x0008: set when the fleeing scene's run has played 4 times (Em23_dm_escape); never read */

/* EM27_FREE.Etc_flg */
#define EM27_ETC_DIES_LANDING 0x0001 /* the bite took its last life: it drops off the player and dies as it lands */

/* EM28_FREE.Etc_flg */
#define EM28_ETC_ARM_COMES_OFF  0x0001 /* its arm comes off now: Em28_ude starts its fall and sets ARM_CAME_OFF
                                          instead */
#define EM28_ETC_ARM_CAME_OFF   0x0002 /* Em28_ude runs the arm that came off; still set when it has grown anew */
#define EM28_ETC_BODY_GROWN     0x0008 /* Em28_mv08: the body (part 1) has its full shape */
#define EM28_ETC_GROWN_16_Y     0x0010 /* Em28_mv08: parts 16 and 17 have their full height (Size.y) */
#define EM28_ETC_GROWN_16_XZ    0x0020 /* Em28_mv08: parts 16 and 17 have their full width (Size.x, z) */
#define EM28_ETC_GROWN_18_Y     0x0040 /* Em28_mv08: parts 18 to 22 have their full height (Size.y) */
#define EM28_ETC_GROWN_18_XZ    0x0080 /* Em28_mv08: parts 18 to 22 have their full width (Size.x, z) */
#define EM28_ETC_BREATHES       0x0100 /* the body (part 1) swells and sinks by Em28_iki, 64 frames a breath (Em128) */
#define EM28_ETC_WRITHING       0x0200 /* it lost its arm and writhes (Em28_dm00): its death then starts at frame 50 */
#define EM28_ETC_ENEMY3_REMOVED 0x0400 /* its first spawning (Em28_mv06) took G.pEnemy[3] out of the room; done once */
#define EM28_ETC_KEEPS_ARM      0x1000 /* hit again as it flinches (Em28_dm01, _dm02) it does not lose its arm */
#define EM28_ETC_NO_DEATH       0x2000 /* a killing hit leaves it at Life 0 and it goes on; set as it turns round
                                          (Em28_mv02) */
#define EM28_ETC_NO_NECK_TURN   0x4000 /* it dies: Em128 no longer turns parts 2 to 4 toward the player */

/* EM28_FREE.Dm_cnt */
#define EM28_DM_NO_STOP    0x80 /* no hit stops it until the routine that set it clears it */
#define EM28_DM_TIMER_MASK 0x7F /* a number: frames in which a hit does not stop it; Em128 counts them down */

/* EM29_FREE.Attribute */
#define EM29_ATTR_LEAPT      0x0001 /* from its leap until it is back on wall or ground: Critical_flg starts no other */
#define EM29_ATTR_HELD       0x0002 /* it has held the player: its next leap does not home in and ends at the wall */
#define EM29_ATTR_STEPPED_ON 0x0004 /* a walking player's foot killed it: Em29_die_ck picks death 1 */
#define EM29_ATTR_ROAMING    0x0008 /* not on the player (waits, crawls, leaps): kept between the tunnel's ends, can
                                       be stepped on */

/* EM2A_FREE.Attribute */
#define EM2A_ATTR_NO_SEQ_SOUND 0x80 /* the animation's own sounds are not played (Em12a); nothing sets it */
/* 0x7F: 0x01 to 0x10 are set by the level in Em2a_Init, 0x20 as a swing starts or hits, and level 2 (0x40) may clear
   0x20: none is read elsewhere */

/* EM2B_FREE.Attribute */
#define EM2B_ATTR_NO_FLINCH    0x01 /* in its dash no hit stops it (Em2b_damage_ck: Damage_no 0) */
#define EM2B_ATTR_ROCKET_KILLS 0x02 /* a loaded rocket launcher fired toward it starts its death (Em12b); always set */
#define EM2B_ATTR_CHEST_STILL  0x04 /* Em12b does not run Breast_move: part 5's shape stays; set by the death scene */
#define EM2B_ATTR_PL_KILLED    0x08 /* its double swipe killed the player: the swipes after it lead to Em2b_pl_die */

/* EM30_FREE.Etc_flg */
#define EM30_ETC_ANGRY        0x0001 /* angry (ikari): another walk, shorter swings; hits add nothing to Dm_cnt
                                        (Em30_Damage) */
#define EM30_ETC_DM_DECAY     0x0002 /* Dm_cnt holds hits and goes down by 1 every 16 frames (Em130); off when it is
                                        0 */
#define EM30_ETC_LOW_LIFE     0x0004 /* Life has been under 200: Em130 sets ANGRY every frame; set with one sure
                                        flinch */
#define EM30_ETC_FLEEING      0x0008 /* it leaves: its way goes to a point of Em30_dest (Nige), not to the player
                                        (Em130) */
#define EM30_ETC_LIFE_OUT     0x0010 /* its Life ran out once: a hit now plays its effects and lets it go on
                                        (Em30_Die) */
#define EM30_ETC_HIT_WALL     0x0020 /* its blow hit a wall (mv06): the next swing is the second kind, Routine_1 7
                                        (mv01_br) */
#define EM30_ETC_NO_SEQ_SOUND 0x0040 /* the animation's sounds are not played (Em130): the last part of its change,
                                        mv09 */
#define EM30_ETC_FLINCHING    0x0080 /* a stagger (Em30_dm00) is on: a hit lets it go on and adds nothing to Dm_cnt */

/* EM31_FREE.Etc_flg */
#define EM31_ETC_DM_NOT_COUNTED 0x0001 /* hits add nothing to Dm_cnt: from hiding (mv08) until a swing or grab lands,
                                          and in death */
#define EM31_ETC_DM_DECAY       0x0002 /* Dm_cnt holds hits and goes down by 1 every 16 frames (Em131); off when it
                                          is 0 */
#define EM31_ETC_LOW_LIFE       0x0004 /* Life has been under 200: the hit that did it filled Dm_cnt for a flinch,
                                          once only */
#define EM31_ETC_LIFE_OUT       0x0010 /* set as it dies (Em31_die00); never read */
#define EM31_ETC_BREATHING      0x0020 /* parts 1 and 2 breathe and the eye darts about (Em131): second shape, until
                                          it has died */
#define EM31_ETC_CLAWS_COLORED  0x0040 /* the claws have the blood's colour already (Em31_Tume_color does it once) */
#define EM31_ETC_NO_FLINCH      0x0080 /* a hit does not make it flinch (Em31_Damage): in its attacks and change of
                                          shape */
#define EM31_ETC_SHAPE_CHANGED  0x0100 /* the change to the second shape is done: before it, it cannot die
                                          (Em31_die00) */
#define EM31_ETC_FLINCHING      0x0200 /* a stagger (Em31_dm00) is on: a hit lets it go on and adds nothing to Dm_cnt */

/* EM34_FREE.Etc_flg */
#define EM34_ETC_DM_DECAY       0x0001 /* Dm_cnt holds hits and goes down by 1 every 16 frames (Em134); off when it
                                          is 0 */
#define EM34_ETC_HIT_PLAYER     0x0002 /* a swipe, charge or leap hit the player; mv0e tests it but neither sets nor
                                          clears it */
#define EM34_ETC_NO_JUMP_ON_HIT 0x0004 /* a hit does not make it jump (Em34_Damage_34); set as a leap starts, off as
                                          it lands */
#define EM34_ETC_WALL_JUMPED    0x0008 /* it jumped off a wall in this leap: not again until it lands (Em34_mv05) */
#define EM34_ETC_FALLING        0x0010 /* past the top of its leap: turns faster to the player and can hit them
                                          (Em34_mv05) */
#define EM34_ETC_ON_HIGH_FLOOR  0x0020 /* it landed on the high floor (y -3600): its moves and jump places are picked
                                          by it */
#define EM34_ETC_MORE_WALLS     0x0040 /* this frame walls with Id bit 0x200 stop it too, not only those with 0x400
                                          (Em134) */
#define EM34_ETC_IN_AIR         0x0080 /* off the ground in a leap: a death waits until it lands (Em34_die00,
                                          Em34_Move) */
#define EM34_ETC_DIE_ON_LANDING 0x0100 /* killed in the air: Em34_Move starts its death once EM34_ETC_IN_AIR is off */
#define EM34_ETC_HIT_NOW        0x0200 /* hit this frame, while Em34_Damage_34 runs Em34_Move: a charge (mv04) breaks
                                          off */
#define EM34_ETC_FLINCHING      0x0400 /* a flinch (Em34_dm00) is on: a hit lets it go on and adds nothing to Dm_cnt */
#define EM34_ETC_NO_RANDOM_LOOK 0x0800 /* the three eyes get no new random places to look (Em134); set late in its
                                          death */
#define EM34_ETC_BOX_NO_GROW    0x1000 /* its hit box does not grow by 10 a frame to 1400 (Em134): first shape, its
                                          change, death */

/* EM36_FREE.Etc_flg */
#define EM36_ETC_DM_DECAY       0x0001 /* Dm_cnt holds hits and goes down by 1 every 16 frames (Em136); off when it
                                          is 0 */
#define EM36_ETC_NO_INTERRUPT   0x0002 /* in a move (mv01, mv03) or a flinch: a hit lets it go on, a death waits for
                                          its end */
#define EM36_ETC_DIE_AFTER_MOVE 0x0004 /* killed in a move or flinch: death starts once NO_INTERRUPT is off
                                          (Em36_Move_type00) */
#define EM36_ETC_NO_RANDOM_LOOK 0x0008 /* the two eyes get no new random places to look (Em136); set late in its
                                          death */

/* EM37_FREE.etc_flg */
#define EM37_ETC_PARTS_KEEP_SIZE 0x0001 /* parts 1 to 3 keep their Size.x, not copied from part 0's (Em137); in mv0b,
                                           steps 6-9 */
#define EM37_ETC_TOUCH           0x0002 /* a box of its Type 8 object touched the player (Em37_ob_at1); its own boxes
                                           never set it */
#define EM37_ETC_TOUCH_OUTER     0x0004 /* set with EM37_ETC_TOUCH by its Type 8 object's boxes on parts 1 to 3
                                           (Em37_ob_at1) */

/* EM3A_FREE.Wing_flg */
#define EM3A_WING_ON     0x01 /* it still has its wings; without them (burnt off) it only crawls (Em3a_Move_select) */
#define EM3A_WING_MOVING 0x80 /* the wings are moved by wing_move_tbl (Em3a_Wing); entries 0 and 2 clear it when done */

/* Sce_free0 and Sce_free1: a room's script and an enemy signal each other through them. Then each enemy's own words. */

/* ENEMY_WORK.Sce_free0 in em10.cpp */
#define EM10_SCE_START       0x0001 /* the one held in the room's animation plays it on and gets up (Em10_mv11) */
#define EM10_SCE_BEAT_WALL_2 0x4000 /* at a wall it beats on it, with one of the room's animations 2 to 5 (Em10_mv0c) */
#define EM10_SCE_BEAT_WALL   0x8000 /* at a wall it beats on it, with the room's animation 0 or 1 (Em10_mv0c) */
#define EM10_SCE_DIR_MASK    0x0FFF /* a number: the heading it turns to before it beats on the wall (Em10_mv0c) */
#define EM10_SCE_BEAT_MASK   0xC000 /* either bit: it beats on the wall it walks into (Em10_mv01_br, _mv02_br) */

/* ENEMY_WORK.Sce_free1 in em10.cpp */
#define EM10_SCE1_BEATING 0x4000 /* it beats on the wall (Em10_mv0c); without it the room's script stops watching */
#define EM10_SCE1_BLOW    0x8000 /* a blow lands in this frame: the room's script plays its sound (102, 103, 11D) */

/* ENEMY_WORK.Sce_free0 in em20.c */
#define EM20_SCE_HIT_WALL 0x01 /* its leap hit the wall: room 21A's script answers with a sound and moves an object */

/* ENEMY_WORK.Sce_free0 in em21.cpp */
#define EM21_SCE_TAKE_OFF 0x01 /* the one waiting takes off (Em21_sce_wait) */
#define EM21_SCE_RUSH     0x02 /* it flies toward two fixed points, then freely (Em21_sce_rush); no room places one
                                  so */
#define EM21_SCE_CRASH    0x04 /* it comes into sight and flies in through the wall (Em21_sce_crash) */

/* ENEMY_WORK.Sce_free0 in em22.c */
#define EM22_SCE_GO 0x01 /* it drops, comes out or goes on to the next step; tested as a whole word */

/* ENEMY_WORK.Sce_free0 in em23.c */
#define EM23_SCE_START 0x01 /* its entrance starts (Em23_ent); tested as a whole word */

/* ENEMY_WORK.Sce_free0 in em24.c */
#define EM24_SCE_DROP 0x01 /* the one on the ceiling lets go and falls; tested as a whole word */

/* ENEMY_WORK.Sce_free0 in em27.c */
#define EM27_SCE_START 0x01 /* it starts to ride on enemy 2 (Em27_mv03); set by the odd x of its goal */

/* ENEMY_WORK.Sce_free0 in em28.c */
#define EM28_SCE_START 0x01 /* it starts to emerge and grow (Em28_mv08) */

/* ENEMY_WORK.Sce_free0 in Em2a_30a and Em2a_507 (em2a.cpp) */
#define EM2A_SCE_START  0x01 /* it starts to walk (Em2a_30a, _507) */
#define EM2A_SCE_STOP   0x02 /* it stops walking: 30a plays the room's animation 0, 507 holds its blow's first frames */
#define EM2A_SCE_GO_ON  0x04 /* it goes on: 30a walks again, 507 plays its blow (animation 0x0C) */
#define EM2A_SCE_LET_GO 0x08 /* Em2a_507 ends: it walks and fights (routine 1); set first, it skips the scene */

/* ENEMY_WORK.Sce_free1 in em2a.cpp */
#define EM2A_SCE1_GO_ON 0x01 /* the scene goes on: 117 tells the script its climb is over, 602's script lets it walk */

/* ENEMY_WORK.Sce_free0 in em2c.c */
#define EM2C_SCE_START 0x01 /* it plays its animation, once (Em2c_Move); tested as a whole word */

/* ENEMY_WORK.Sce_free0 in em2e.cpp */
#define EM2E_SCE_WAKE 0x01 /* one that waits for the script wakes (kinds 2, 7) or drops (kind 5); tested as a word */

/* ENEMY_WORK.Sce_free0 in em2f.c */
#define EM2F_SCE_BURN 0x01 /* the hole's arm burns and dies (Em2f_move_hole); tested as == 1 */

/* ENEMY_WORK.Sce_free0 in em30.cpp */
#define EM30_SCE_START         0x0001 /* its scene starts (Em30_mv09, _mv0a, _mv0b, _mv0c) */
#define EM30_SCE_CUE_2         0x0002 /* mv0a: the eye opens; mv0b, mv0c: the walk gives way to the room's animation
                                         0 */
#define EM30_SCE_WALK          0x0004 /* it walks, or walks on (Em30_mv0a, _mv0b, _mv0c) */
#define EM30_SCE_EYE_OPENS     0x0008 /* the eye opens (Em30_mv0c) */
#define EM30_SCE_STAND         0x0010 /* it stops walking and stands (Em30_mv0c) */
#define EM30_SCE_EYE_TO_SIDE_1 0x0020 /* the eye turns to one side (Em30_me_yoko_d 14) */
#define EM30_SCE_EYE_TO_SIDE_2 0x0040 /* the eye turns to the other side (Em30_me_yoko_d -14) */
#define EM30_SCE_EYE_STRAIGHT  0x0080 /* the eye looks straight ahead (Em30_mv0a, _mv0c) */
#define EM30_SCE_EYE_SHUTS     0x0100 /* the eye shuts (Em30_mv0a, _mv0c) */

/* ENEMY_WORK.Sce_free0 in em31.cpp */
#define EM31_SCE_START       0x01 /* its scene starts: it changes shape (Em31_mv0a) or its arm comes out (Em31_mv0c) */
#define EM31_SCE_CHANGED     0x02 /* the change of shape is done: room 509's script goes on */
#define EM31_SCE_JUMP_DOWN   0x04 /* after the change it jumps down and fights (Em31_mv0a) */
#define EM31_SCE_ATTACK      0x10 /* out of hiding: it attacks at the point EM31_SCE_POINT_MASK gives (Em31_mv08_br) */
#define EM31_SCE_LAST_ATTACK 0x20 /* this attack is the last: it goes up slowly and is then dead (Em31_mv09) */
#define EM31_SCE_POINT_MASK  0x0F /* a number, 0 to 5: the row of Em31_mv08_pod it attacks from */

/* ENEMY_WORK.Sce_free1 in em33.cpp */
#define EM33_SCE1_DONE 0x01 /* its entrance or scene is over: room 509's script goes on */

/* ENEMY_WORK.Sce_free0 in em34.cpp */
#define EM34_SCE_START   0x01 /* its entrance: it falls to the ground and fights (Em34_mv0d) */
#define EM34_SCE_CHANGE  0x02 /* it starts to change shape: room 617's script plays the scene */
#define EM34_SCE_DYING   0x04 /* its death starts: room 617's script plays the scene */
#define EM34_SCE_CHANGED 0x08 /* the change of shape is done: room 617's script goes on */
#define EM34_SCE_FIGHT   0x10 /* after the change it can be hit and chases the player (Em34_mv00) */

/* ENEMY_WORK.Sce_free0 in em36.c */
#define EM36_SCE_START 0x01 /* its entrance starts (Em36_mv02) */
#define EM36_SCE_DYING 0x02 /* its death starts: room 704's script plays the scene */

/* ENEMY_WORK.Sce_free0 in em37.cpp */
#define EM37_SCE_START 0x01 /* it plays animation 0x0D, then goes to its routine 8 (em37_wait_trigger) */

/* ENEMY_WORK.Sce_free0 in em3a.cpp */
#define EM3A_SCE_DROP 0x01 /* it lets go of the wall and drops (Em3a_Mv_wallset10); tested as a whole word */

/* ENEMY_WORK.Sce_free0 in em3b.c */
#define EM3B_SCE_BREED 0x01 /* young ones are to come: type 2 counts down to them, type 7 asks at once and clears it */

/* ENEMY_WORK.Sce_free0 in em3f.c */
#define EM3F_SCE_SKIP_TO_END 0x01 /* it takes its last pose (em3f_update_skip_to_end); tested as == 1, then cleared */

/* EM21F.flags.h.lo: what one crow keeps to itself */
#define EM21_ST_WAIT_TIMED     0x01 /* its wait ends when Timer0 is out too, not only when the player is near or
                                       noisy */
#define EM21_ST_SEES_PLAYER    0x02 /* no wall is on the line to the player; set or cleared each frame (Em121) */
#define EM21_ST_HAS_TURN       0x04 /* it holds the room's turn to attack, EM21_ROOM_ATTACK_TAKEN (Em21_lock_off_ck) */
#define EM21_ST_JOIN_PECK      0x08 /* another one pecks the player: if it sees them it flies to peck too
                                       (Em21_attack_ck) */
#define EM21_ST_PECK_OVER      0x10 /* the one pecking has let go: this one flies off to a random area
                                       (Em21_run_away_ck) */
#define EM21_ST_QUIET          0x20 /* no sound 6 in its waits (Em21_mv_wait_i); set as it starts to wait for the
                                       script */
#define EM21_ST_NO_WANDER      0x40 /* while another one pecks: its way goes to the player, not to a random area */
#define EM21_ST_PL_PECKED_DEAD 0x80 /* another one pecked the player to death: Pl_dead_cnt becomes 120
                                       (Em21_lock_off_ck) */

/* Em22_wall_hosei_em22's result: how its way along the wall goes on (em24.c's copy too) */
#define EM22_WALL_BLOCKED 0x20000000 /* a wall it cannot crawl on is ahead: it leaves the wall */
#define EM22_WALL_ENDS    0x40000000 /* no wall to crawl on ahead: it goes round the outer corner */
#define EM22_WALL_GOES_ON 0x80000000 /* no new side ahead: goes on along this wall, unless BLOCKED too; else ENDS or
                                        a side 0-3 */

/* ENEMY_WORK.Timer3 in em27.c */
#define EM27_TIMER3_COUNTS     0x80 /* Em27_mv04 step 5 only: the player is held, the low bits count down to step 6 */
#define EM27_TIMER3_COUNT_MASK 0x7F /* a number, with 0x80: frames left before Routine_2 goes to 6 */

/* EM2E_FREE.Die_cnt */
#define EM2E_DIE_DARKENS 0x0001 /* it dies by fire or spark: its arms' colours darken with it */
#define EM2E_DIE_BURN    0x8000 /* it is to burn to death; no holds, no spit, its own blows cannot kill; never set */

/* EM2E_FREE.Hand_req: the body's order to its arms, em2f */
#define EM2E_HAND_REQ_DAMAGE     0x40 /* the order less 1, & 0xF, is a damage routine, not a move */
#define EM2E_HAND_REQ_ONE_ARM    0x80 /* for the arm whose Hand_no is Req_att, not for the sides */
#define EM2E_HAND_REQ_ORDER_MASK 0x7F /* a number: the order to the arms plus 1; 0 none; cleared each frame */
#define   EM2E_HAND_REQ_SWAY     0x01 /* Em2f_move_taiki, 0 */
#define   EM2E_HAND_REQ_SWAY_2   0x03 /* Em2f_move_taiki, 2 */
#define   EM2E_HAND_REQ_STRIKE   0x04 /* Em2f_move_atck */
#define   EM2E_HAND_REQ_RAISE    0x05 /* Em2f_move_neck: raised while the body holds the player */
#define   EM2E_HAND_REQ_RECOIL   0x06 /* Em2f_move_dmg: the body is hit, or falls dying */
#define   EM2E_HAND_REQ_COLOR    0x07 /* Em2f_move_color: the body dies by fire or spark */
#define   EM2E_HAND_REQ_IVYFALL  0x08 /* Em2f_move_ivyfall */
#define   EM2E_HAND_REQ_GAS      0x09 /* Em2f_move_gas */
#define   EM2E_HAND_REQ_DOWN     0x41 /* Em2f_dmg_down */
#define   EM2E_HAND_REQ_FALL     0x42 /* Em2f_dmg_fall: the arm comes off; only as 0xC2, from Cut_hand, called by
                                         nothing */
#define   EM2E_HAND_REQ_OKI      0x44 /* Em2f_dmg_oki: the arm comes back from a quarter turn as the body gets up */
#define   EM2E_HAND_REQ_H2SO4    0x45 /* Em2f_dmg_H2SO4; 0xC5 for one arm */
#define   EM2E_HAND_REQ_BURST    0x46 /* em2f_damage_burst */

/* EM2E_FREE.Req_att, EM2F_FREE.Att: which arms an order is for, and which side an arm is on */
#define EM2E_SIDE_LEFT  0x01 /* the arms on its left; such an arm swings by -0x400 */
#define EM2E_SIDE_RIGHT 0x02 /* the arms on its right; such an arm swings by +0x400 */
/* 0x80: set with Hand_req 0x46 and in Em2e_Mv_neck00's 0xFF; no test tells it from the others */

/* ENEMY_WORK.Timer2 in Em34_mv04 (em34.cpp) */
#define EM34_TIMER2_HIT        0x40 /* it was hit: it slows to a third and does not hurt the player */
#define EM34_TIMER2_ENDS       0x80 /* the charge ends with the animation, once the count is 0 */
#define EM34_TIMER2_COUNT_MASK 0x0F /* a number: ends of the animation left before the charge ends */

/* EM36_FREE.Syoku_flg */
#define EM36_SYOKU_OUT_OF_USE_MASK 0x0F /* 1 << arm: that arm is not sent out nor waited for; nothing sets one */
#define EM36_SYOKU_OUT_MASK        0xF0 /* 0x10 << arm (em37's No): that arm is out */

/* EM36_FREE.Q0_t: who asks for the screen's small quake */
#define EM36_Q0_BODY      0x01 /* the body asks for the small quake of the screen */
#define EM36_Q0_ARMS_MASK 0x1E /* 2 << arm (em37's No): that arm asks for the small quake */

/* EM36_FREE.Q1_t: who asks for its big one */
#define EM36_Q1_BODY 0x01 /* the body asks for the big quake of the screen (its speed is over 120) */

/* Dm_eff_blood_em2a's Flg, and Dm_eff_blood_em2b's: which rows of the blood table it takes, and how the effect hangs */
#define DM_BLOOD_BY_DAMAGE 1 /* the six rows of Damage_no % 3 */
#define DM_BLOOD_BY_SIDE   2 /* the half for the side the player is on, else all 36 */
#define DM_BLOOD_ON_PART   4 /* on the part's own matrix (Set_esp_s), else in the world */

/* EM20_BLOOD_TBL.Id, EM25_BLOOD_TBL.Id, EM2E_BLOOD_TBL.Id, EM33_BLOOD_TBL.Id, EM3A_BLOOD_TBL.Id */
#define BLOOD_ON_PART     0x80 /* the effect stays on the part's matrix, else it starts at its place */
#define BLOOD_ESP_NO_MASK 0x7F /* a number: the effect, Esp_call's top byte */

/* the type given to Set_blood_em25 and Set_blood_em26 */
#define BLOOD_AT_WATER 0x80 /* the effect is at the water's height */
#define BLOOD_ROW_MASK 0x7F /* a number: the row of blood_id_tbl_em25 or _em26 */

/* ENEMY_WORK.At_em_flg, PLAYER_WORK.At_em_flg: 0x8000 >> n: it touches pEnemy[n] */
#define AT_EM_PLAYER 0x8000 /* touches pEnemy[0], the player; but only the player's own word is ever written */

/* ENEMY_WORK.Root_ck_cnt */
#define ROOT_CK_OFF        0x80 /* looks neither for the player nor for a path; nothing sets it */
#define ROOT_CK_COUNT_MASK 0x7F /* a number: calls of Root_ck left until it looks for a path again */

/* SPL_FREE.pl_touch_count */
#define SPL_TOUCH_LONG       0x80 /* touched for more than 60 frames (the count wraps at 128); nothing reads it */
#define SPL_TOUCH_COUNT_MASK 0x7F /* a number: frames in a row the player touches the partner */

/* The Id of the player and of the enemies: a number, whose lowest bit is looked at alone */
#define PL_ID_CLAIRE 0x01 /* an odd Id under 12 is one of Claire's, an even one Leon's; 0xD, 0xF and 0x41 are odd too */

#endif /* EM_FLAGS_H */
