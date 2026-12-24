#ifndef FLAGS_H
#define FLAGS_H

/* The bits of the game's flag words. The names are ours: each says what the code that tests the bit does with it.
   A bit no code explains has no name, only a line with what is known. `canon bits` reads this file: a group's first
   line names the words it is for. */

/* ENEMY_WORK.Be_flg, PLAYER_WORK.Be_flg: characters and the room's objects */
#define EM_BE_ACTIVE             0x00000001 /* the slot is in use: its routine runs, it is drawn, moved and hit */
#define EM_BE_THROUGH_CHARACTERS 0x00000002 /* characters and it pass through each other (Oba, Oma checks); weapons
                                               still hit it */
#define EM_BE_NOT_PUSHED         0x00000004 /* other characters' boxes do not push it aside; it still pushes them
                                               (Oba_ck_hit) */
#define EM_BE_THROUGH_WALLS      0x00000008 /* the room's walls do not stop it (Sca_ck_em, Sca_ck_hit_om) */
#define EM_BE_ALWAYS_DRAWN       0x00000010 /* a room object: drawn even when it stands outside the cut's area
                                               (Om_trans) */
#define EM_BE_THROUGH_OBJECTS    0x00000040 /* the room's objects do not stop it; an object with it and another
                                               object pass each other */
#define EM_BE_PUSHABLE           0x00000080 /* a room object the player can push along (Om_move) */
#define EM_BE_CLIMBABLE          0x00000100 /* a room object the player can climb on and stand on (Oma_on_check,
                                               Oma_get_on_om) */
#define EM_BE_GIVES_WAY          0x00000200 /* a room object that moves out of the player's way and does not stop
                                               them; never set */
#define EM_BE_NO_SHADOW          0x00000400 /* its shadow is not drawn (MulKage) */
#define EM_BE_SCALED             0x00000800 /* the whole body is drawn scaled by Size (0x1000 is 1.0) */
#define EM_BE_PASS_EACH_OTHER    0x00001000 /* two characters that both have it do not collide: an attacker and the
                                               one it holds */
#define EM_BE_SE_SECOND_HALF     0x00002000 /* its sounds are the second 16 of the enemy table's 32 entries
                                               (Snd_se_enem) */
#define EM_BE_WALL_PUSHED_Z      0x00004000 /* a wall pushed it along z this frame (Sca_ck_hit sets, Sca_ck_em
                                               clears) */
#define EM_BE_NO_BOLT_BLOOD      0x00010000 /* a bowgun bolt stuck in it draws no blood (pl_bow) */
#define EM_BE_MOVED_BY_AREA      0x00020000 /* an area of kind 8 has moved it (Sce_Move); never read or cleared */
#define EM_BE_HAIR_KEEPS_M       0x00040000 /* the hair code uses M as it stands, not built again from Cdir; never
                                               set */
#define EM_BE_HIDDEN             0x00080000 /* not drawn, but for parts with PARTS_BE_OWN_AREA or _OWN_VIEW; on the
                                               player, no shadows are drawn at all */
#define EM_BE_SOFT_PUSH          0x00100000 /* it pushes others by at most 100 a step (Oba_ck_hit; along +x the cut
                                               lands on z: sic) */
#define EM_BE_OM_PASS_EACH_OTHER 0x00200000 /* two room objects that both have it do not push each other out
                                               (Oma_ck_om) */
#define EM_BE_PLACE_BY_SUPER     0x01000000 /* with EM_BE_TURN_BY_SUPER: its place too is relative to pSuper
                                               (Joint_trans2) */
#define EM_BE_TURN_BY_SUPER      0x02000000 /* its turn, and its hit boxes', is relative to pSuper's (Joint_trans2,
                                               Oba_set_ofs) */
#define EM_BE_HITTABLE_LOW       0x04000000 /* its low part can be shot (D_life_d); with all three clear Weapon_at_ck
                                               never hits it */
#define EM_BE_HITTABLE_MIDDLE    0x08000000 /* its middle part can be shot (Weapon_at_ck's zone 1, D_life_c) */
#define EM_BE_HITTABLE_HIGH      0x10000000 /* its high part can be shot (D_life_u); Pos_em_at_ck counts a high hit
                                               only with it */
#define EM_BE_HITTABLE_ALL       0x1C000000 /* low, middle and high */
#define EM_BE_BLOOD_CLUT_MASK    0x00C00000 /* >> 22: palette row, 0-3, of the blood a knife, a bolt or a lost part
                                               draws from it */
#define   EM_BE_BLOOD_CLUT_1       0x00400000
#define   EM_BE_BLOOD_CLUT_2       0x00800000
#define   EM_BE_BLOOD_CLUT_3       0x00C00000
#define EM_BE_AIM_MASK           0xE0000000 /* >> 29: which way the player's or partner's weapon points as it fires
                                               (Hand_ck) */
#define   EM_BE_AIM_DOWN           0x20000000
#define   EM_BE_AIM_LEVEL          0x40000000
#define   EM_BE_AIM_UP             0x80000000
/* 0x00000020: not used on this word: no code tests, sets or clears it, and no room script does */
/* By itself as the whole word of a room object: Obj_model_set leaves it out (item taken, or its area says so) */
#define EM_BE_OM_LEFT_OUT 0x80000000

/* PARTS_W.Be_flg: one part of a character */
#define PARTS_BE_ACTIVE        0x0001 /* in use: its matrix is built and it is drawn; without it the part is skipped */
#define PARTS_BE_BLAST         0x0008 /* thrown by a blast: Parts_bomb moves it, its vertices spread; gone after 29
                                         frames */
#define PARTS_BE_MELT          0x0010 /* acid is on it: Parts_ryu runs R_timer and may then drop it; on landing its
                                         Size.y goes to 0 */
#define PARTS_BE_FALL          0x0020 /* falls loose (Parts_down) until it lies; its child parts go when it is out of
                                         use */
#define PARTS_BE_OWN_WORKM     0x0040 /* Workm is moved by the part's own code, not composed from its parent's */
#define PARTS_BE_COLOR_CH      0x0080 /* set beside Free.color's Color1 and Color2; nothing here
                                         reads any of them */
#define PARTS_BE_OWN_M         0x0200 /* J_seq does not rebuild M from the animation's rotation */
#define PARTS_BE_SCALE         0x0400 /* drawn scaled by Size (0x1000 is 1.0) along its own axes */
#define PARTS_BE_SCALE_POS     0x0800 /* its place on the parent is scaled by the parent's Size */
#define PARTS_BE_OWN_AREA      0x1000 /* still moved, and drawn by its own place, when the object is off the cut or
                                         hidden */
#define PARTS_BE_SCALE_WORLD   0x2000 /* drawn scaled by Size along the world's axes, to lie flat on the ground */
#define PARTS_BE_NO_JOINT_DRAW 0x4000 /* ko_joint_trans2 does not draw it; Jh_sort, which draws a skinned part,
                                         ignores this */
#define PARTS_BE_OWN_VIEW      0x8000 /* as PARTS_BE_OWN_AREA; and its own place sets or clears its _NO_JOINT_DRAW
                                         for the mirror */
#define PARTS_BE_THROWN        0x004A /* a blast throws the part off: BLAST, OWN_WORKM and 2 */
#define PARTS_BE_DROPPED       0x1062 /* the part comes off and falls: FALL, OWN_WORKM, OWN_AREA and 2 */
/* 0x0002: set only in PARTS_BE_THROWN and PARTS_BE_DROPPED; never tested alone */

/* ENEMY_WORK.Status_flg, PLAYER_WORK.Status_flg: whose bits 4 to 0x100 nothing uses */
#define EM_ST_MAG_IN      0x0001 /* the gun has a magazine or a case to drop: a reload drops it once, then clears
                                    this */
#define EM_ST_SKIP_DAMAGE 0x0002 /* just out of a flinch: Sce_Damage's area skips one hit and clears it */
#define EM_ST_SEES_PLAYER 0x0800 /* no wall stands between its neck part and the player's (Root_ck keeps it) */
#define EM_ST_SPARED_ONCE 0x1000 /* a hit was once stopped at Life 0: Pl_life_down's mode 0 then lets one kill;
                                    healing clears it */
#define EM_ST_AIM_MASK    0xE000 /* >> 13: where the gun is or was last aimed; indexes the animation tables */
#define   EM_ST_AIM_DOWN    0x2000
#define   EM_ST_AIM_LEVEL   0x4000
#define   EM_ST_AIM_UP      0x8000
/* 0x0200: cleared with 0x400 by a new room and when on no object; never set or tested */
/* 0x0400: cleared with 0x200 by a new room and when on no object; never set or tested */

/* ENEMY_WORK.Damage_cnt, PLAYER_WORK.Damage_cnt: a count with a flag on top */
#define DAMAGE_TIMER_MASK 0x7F /* a number: frames in which no weapon hit counts, set by a hit; its frame function
                                  counts it down */
#define DAMAGE_NO_HIT     0x80 /* hit and grab tests pass it by (held, hurt or dying) until a routine clears it */

/* ENEMY_WORK.Neck_flg, PLAYER_WORK.Neck_flg: where the head turns (Rot_neck, Pl_neck) */
#define NECK_OFF       0x01 /* the head is not turned: Rot_neck, Rot_neck_em and Pl_neck do nothing */
#define NECK_AHEAD_Y   0x02 /* the heading (y) goes back to straight ahead, with no target */
#define NECK_TO_POINT  0x04 /* turns to the point in Neck_point (y 0x8000: to object number x) */
#define NECK_TO_ANGLES 0x08 /* turns to Neck_point_y (from the body's heading) and z as angles */
#define NECK_AHEAD_Z   0x10 /* the pitch (z) goes back to straight ahead, with no target */
#define NECK_NOD       0x20 /* nods up and down, Neck_point_x times, then both NECK_AHEAD bits */
#define NECK_SHAKE     0x40 /* shakes side to side for Neck_point_x swings (each side counts), then both NECK_AHEAD
                               bits */
#define NECK_SCRIPT    0x80 /* the script drives it: at Sce_add_dir_y and z, and also when it has no target of its
                               own */

/* Global.Status_flg, Global.Status_bak, SAVE_DATA.Status_bak: the game's state; the save keeps it */
#define STATUS_QUAKE_BIG      0x00000004 /* the picture shakes by quake_tbl2, up to 3 (Scr_effect; QUAKE_SMALL goes
                                            first) */
#define STATUS_QUAKE_SMALL    0x00000008 /* the picture shakes by quake_tbl1, by 1 at most (Scr_effect; tested before
                                            QUAKE_BIG) */
#define STATUS_SCENE          0x00000010 /* a scene is on: the letterbox bars come in; no pause and no status screen */
#define STATUS_VOICE          0x00000020 /* a voice line plays (Xa_play); the scripts' Wsleeping waits for its end */
#define STATUS_NO_MENU        0x00000040 /* the player may not open the status or options screen now (Game_loop) */
#define STATUS_PL_BUSY        0x00000080 /* the player aims or fires (pl_mv05) or takes an item (pl_mv06); Em23's
                                            scenes wait for it */
#define STATUS_CUT_LOCKED     0x00000100 /* the camera cut stays: Game_loop does not run Cut_check */
#define STATUS_PC_NAME_OK     0x00000200 /* computer 613 took the name; the next visit registers the fingerprint */
#define STATUS_PL_PUSHING     0x00002000 /* the player pushes an object that can move: walking turns into the push,
                                            no running */
#define STATUS_MENU_OPEN      0x00008000 /* the status screen is asked for or open; with SYS_OPTIONS, the options are
                                            asked for */
#define STATUS_MIRROR         0x00010000 /* the room shows a mirror: objects and effects in it are drawn twice
                                            (Mirror_set) */
#define STATUS_ROCKET_READY   0x00040000 /* the rocket launcher was held ready; Em12b clears it, a shot then starts
                                            its death scene */
#define STATUS_GREEN_TINT     0x00080000 /* dark green (0, 0x30, 0) at alpha 0x30 over the whole picture, by
                                            sce_update_dark_fade */
#define STATUS_CUT_CHANGED    0x00100000 /* the camera cut changed this frame: room scripts wait for it (cleared
                                            every frame) */
#define STATUS_ACTION         0x00200000 /* the action button was pressed this frame: Sce_at runs the areas that wait
                                            for it */
#define STATUS_ENDLESS_WEAPON 0x00800000 /* an endless weapon was fired, or in hand at setup (Tama_ck_i): the ending
                                            takes 50 off */
#define STATUS_FREEZE         0x01000000 /* Game_loop skips scripts, enemies, player and areas; nothing sets it */
#define STATUS_4TH_SURVIVOR   0x02000000 /* the 4th Survivor game (Hunk or Tofu); SYS_4TH_SURVIVOR as kept in the
                                            save */
#define STATUS_EASY           0x04000000 /* an easy game, as kept in the save (its line gets an E); SYS_EASY while
                                            playing */
#define STATUS_COUNTDOWN      0x08000000 /* the clock Count_down_timer runs on screen (down; up in the 4th Survivor) */
#define STATUS_PARTNER        0x10000000 /* pEnemy[1] is a partner on its own: it follows, is attacked and can die */
#define STATUS_SCENARIO_B     0x40000000 /* the second scenario (LeonB, ClaireB), else the first */
#define STATUS_CLAIRE         0x80000000 /* Claire's game, else Leon's */
#define STATUS_KEPT           0xFFF00000 /* the bits that outlast a room (Set_room clears the others) */
/* 0x00000400: only cleared, as a room starts (Sce_work_clr_set); nothing sets or reads it */
/* 0x00000800: only cleared, as a room starts (Sce_work_clr_set); nothing sets or reads it */
/* 0x00400000: set by scripts of rooms 108 and 505, cleared after a door; nothing acts on it */
/* 0x20000000: set by script 23 of room 204 (Set 1 0x02 1); nothing reads it */

/* Global.System_flg: the program's state, not saved */
#define SYS_TOFU             0x00000001 /* the 4th Survivor is played as Tofu (player kind 0xD), else as Hunk (0xC) */
#define SYS_OPENING_MOVIE    0x00000002 /* the title plays the opening movie first, then flashes in (at boot, after a
                                           demo) */
#define SYS_TIME_UP          0x00000004 /* the countdown ran out: the game stops, then the death scene, with a voice
                                           and nobody shown */
#define SYS_4TH_SURVIVOR     0x00000008 /* the extra game, the 4th Survivor; kept by Init_global */
#define SYS_EXTRA_INTRO_SEEN 0x00000010 /* the 4th Survivor's opening (room 304's event 25) was played; retries skip
                                           that part */
#define SYS_EASY             0x00000020 /* easy (Rookie) game: less life for most enemies (em23, em24, em2b: more);
                                           saved as STATUS_EASY */
#define SYS_ENGLISH          0x00000040 /* the English game: its text and its item and enemy amounts; always on here */
#define SYS_CRITICAL_DEATH   0x00000100 /* an enemy's killing move got the player: the death scene shows it close up,
                                           with blood */
#define SYS_MOVIE            0x00000200 /* a movie is asked for or playing (movie_request to movie_finish_restore) */
#define SYS_LOAD_SCREEN      0x00000400 /* Mem_card opens to load, not to save; still on after it: Load_pop did not
                                           run */
#define SYS_RESET            0x00001000 /* go back to the title: game_run_frame calls game_restart */
#define SYS_DEMO             0x00002000 /* the title's demo plays: buttons from the recording, no music, no rumble */
#define SYS_HIDE_LETTERBOX   0x00004000 /* System_trans does not draw the letterbox bars, while a door or menu goes
                                           on */
#define SYS_MOVIE_STARTED    0x00008000 /* movie_play_list has started the movie; never read */
#define SYS_DOOR_FADE        0x00010000 /* the picture fades out for a door (game_run_frame); Set_door and Door_move
                                           wait for it */
#define SYS_NEW_GAME         0x00020000 /* a new game: the start values are loaded, not a save (Title_game_init) */
#define SYS_SAVE_SCREEN      0x00040000 /* open the save screen: Game_loop's state 2 starts Mem_card */
#define SYS_HIDE_PR2         0x00100000 /* the room's front pictures (PR2) are not drawn, in the death scene */
#define SYS_ENDING           0x00200000 /* the game is won: Game_loop goes on to the ending; saves get a play time of
                                           0 */
#define SYS_DOOR_SCENE       0x02000000 /* the door scene runs on task 1 (Door_init to Door_exit) */
#define SYS_PL_DEAD          0x04000000 /* the player or the partner died: Game_loop starts the death scene and
                                           clears it */
#define SYS_OPTIONS          0x08000000 /* the options screen is asked for; still on inside it only when the title
                                           opened it */
#define SYS_KEEP_BG          0x20000000 /* the next cut change keeps the background picture, once; nothing sets it */
#define SYS_IN_GAME          0x40000000 /* Game_loop runs while it is set; the end of the death scene clears it */
#define SYS_KEY_REPEAT       0x80000000 /* held buttons count this frame, on the press and at Pad_rep_set's times */
#define SYS_KEPT             0x000000D9 /* the bits Init_global keeps */
/* 0x00000080: set as Game_loop ends a new first scenario never saved, Common_flg 6 off; read only there */

/* Global.Stop_flg, MOJIDISP.Stop_keep, GameLoopState.saved_stop_flg: what stands still */
#define STOP_CONTROLS 0x01000000 /* Pad_set zeroes the stick and keeps only Key's choices, OK and cancel; no pause,
                                    no status screen */
#define STOP_SCRIPTS  0x02000000 /* Sce_scheduler runs no room script, and Sce_Event starts none */
#define STOP_OBJECTS  0x08000000 /* Om_move does nothing: the room's objects are not moved or pushed */
#define STOP_EFFECTS  0x10000000 /* Esp_move runs only effects 0x15, 0x16, 0x1A, 0x1C and 0x28 */
#define STOP_ENEMIES  0x20000000 /* the enemies' routines are not run (Em12c does not test it), nor Spl's but the
                                    partner's */
#define STOP_PARTNER  0x40000000 /* Spl returns early for G.pEnemy[1], the partner */
#define STOP_PLAYER   0x80000000 /* Player_move does nothing: no routine, no damage timer, no poison */
#define STOP_ALL      0xFF000000 /* all eight: the game behind a door, a fade, a menu or a message */
#define STOP_WORLD    0xFC000000 /* all but the scripts and the controls */
/* 0x04000000: set and flipped with the others only, never tested by the C code */

/* Global.Room_player_flg: what the player did this frame, for the enemies */
#define ROOM_PL_SHOT       0x01 /* a weapon fired this frame, but not the knife or the bow gun (which takes it back) */
#define ROOM_PL_QUIET_STEP 0x02 /* a quiet step this frame: walk, back-step, turn on the spot, a scene's walk */
#define ROOM_PL_LOUD_STEP  0x04 /* a loud step this frame: run, stairs, climb, landing, push; the partner's climbs
                                   too */
#define ROOM_PL_AIM        0x08 /* the aim began or changed height this frame, any weapon; never read */
#define ROOM_PL_AIM_GUN    0x10 /* the aim began or changed height this frame, any weapon but the knife */
#define ROOM_PL_ALL        0x1F /* all five; Player_move clears them every frame */

/* Global.Key, Global.Key_trg, Global.Key_old: the pad by what a button does (Key_type) */
#define KEY_FORWARD      0x0001 /* Up: walks forward. In play only demos set it: the pad's up goes to the stick
                                   (pad.cpp) */
#define KEY_RIGHT        0x0002 /* Right: turns right. In play only demos set it: the pad's goes to the stick
                                   (pad.cpp) */
#define KEY_BACK         0x0004 /* Down: steps back. In play only demos set it: the pad's goes to the stick (pad.cpp) */
#define KEY_LEFT         0x0008 /* Left: turns left. In play only demos set it: the pad's goes to the stick (pad.cpp) */
#define KEY_AIM_UP       0x0010 /* Up: aims up; also goes on pushing */
#define KEY_AIM_DOWN     0x0020 /* Down: aims down */
#define KEY_FIRE         0x0040 /* A or Z: fires, or strikes with the knife, while aiming */
#define KEY_ACTION       0x0080 /* A or Z: uses what is in front (doors, items, stairs, climbing) */
#define KEY_AIM          0x0100 /* R: holds the weapon up */
#define KEY_RUN          0x0200 /* B: runs, with KEY_FORWARD */
#define KEY_CHOICE_LEFT  0x0400 /* Left: a message's choice before this one */
#define KEY_CHOICE_RIGHT 0x0800 /* Right: a message's next choice */
#define KEY_OK           0x1000 /* A or Z: takes a choice, turns a message's page */
#define KEY_CANCEL       0x2000 /* B: goes back or closes the screen */
#define KEY_STATUS       0x4000 /* Start: opens the status screen, and leaves it */
#define KEY_STRUGGLE     0x034F /* any of these, newly pressed, works against an enemy's hold */
#define KEY_ALL          0xFFFF /* every bit; set as a message ends, so that nothing held counts as newly pressed */
/* 0x8000: no button makes it: Key_type's last entry is 0; only set by Key = 0xFFFF, never read */

/* Global.Padd1, Global.Padd1_trg: controller 1's buttons (pad_map_controllers; Padd2 is mapped otherwise) */
#define PADD_L        0x0001 /* L; tested only among other buttons */
#define PADD_C_LEFT   0x0002 /* C-left: opens the status screen at the map */
#define PADD_C_DOWN   0x0004 /* C-down: the item box moves up by 5 */
#define PADD_R        0x0008 /* R: the item box moves down by 5; makes KEY_AIM */
#define PADD_B_CANCEL 0x0010 /* B, the half that makes KEY_CANCEL (B sets PADD_B_RUN too) */
#define PADD_START    0x0020 /* Start: skips a picture scene after 400 frames, ends a demo; makes KEY_STATUS */
#define PADD_A_Z      0x0040 /* A or Z; makes KEY_FIRE, KEY_ACTION and KEY_OK */
#define PADD_B_RUN    0x0080 /* B, the half that makes KEY_RUN (B sets PADD_B_CANCEL too) */
#define PADD_C_UP     0x0100 /* C-up: opens the options screen, and leaves it */
#define PADD_UP       0x1000 /* D-pad or stick up: from the pad on screens and choices only, in play from a demo */
#define PADD_RIGHT    0x2000 /* D-pad or stick right: from the pad on screens and choices only, in play from a demo */
#define PADD_DOWN     0x4000 /* D-pad or stick down: from the pad on screens and choices only, in play from a demo */
#define PADD_LEFT     0x8000 /* D-pad or stick left: from the pad on screens and choices only, in play from a demo */
#define PADD_ANY      0x09FF /* any button but the directions */
#define PADD_PS_START 0x0800 /* the PlayStation pad's Start; this pad never sets it (pad 2's Start does, PADD2_START),
                                so the title's, the memory card screens' and the ending's tests of it never pass */

/* ESP_WORK.Be_flg: effects */
#define ESP_BE_ANIM        0x0001 /* it animates: Anm_time counts down and Anm_cnt steps on (effect_step) */
#define ESP_BE_MOVE        0x0002 /* it moves: Speed goes into Mov and Add into Speed each frame (effect_step) */
#define ESP_BE_SMALL_BLAST 0x0080 /* asks Esp_30 and Esp_31 for the half-size blast; both overwrite it first, so it
                                     never acts */
#define ESP_BE_3D          0x0200 /* drawn in its own plane, turned by Cdir (Esp_trans_3d), not facing the camera */
#define ESP_BE_LOCAL_MOVE  0x0400 /* its motion is in the matrix's own frame, not turned by DirY (Esp_pos) */
#define ESP_BE_FOLLOW      0x0800 /* takes its matrix from pMat again each frame, so it follows that object (Esp_pos) */
#define ESP_BE_SEMITRANS   0x1000 /* asks for primitive code 0x2E, not 0x2C (translucent); the code is not used in
                                     the end */
#define ESP_BE_DRAW        0x2000 /* the effect is drawn (with ESP_BE_ACTIVE); without it, it runs unseen */
#define ESP_BE_NEW         0x4000 /* just made by Esp_call3: Esp_move's second pass starts it */
#define ESP_BE_ACTIVE      0x8000 /* the effect is live: Esp_move runs its Routine0 and moves it each frame */
#define ESP_BE_START       0xA003 /* what most effects start with: live, drawn, moving and animated */

/* KAGE_WORK.Be_flg: shadows */
#define KAGE_BE_USED   0x01 /* this shadow is taken from the pool (only Pl_init tests the bit; the pool tests the
                               byte) */
#define KAGE_BE_DRAW   0x04 /* the shadow is drawn this frame; MulKage sets or clears it */
#define KAGE_BE_HIDDEN 0x08 /* the shadow is never drawn, whatever MulKage sets */
/* 0x02: written once, in Em34_mv0d (7); never read */

/* CNF_SPR.Be_flg: a row of the options screen */
#define CNF_BE_SHOWN     0x01 /* the row is drawn */
#define CNF_BE_PALE_BLUE 0x04 /* drawn in pale blue, a choice at rest; the cursor's and the setting's colours win
                                 over it */
#define CNF_BE_CURSOR    0x20 /* the cursor is on this row: drawn in the pulsing colour B_rgb */
#define CNF_BE_SETTING   0x40 /* a setting's value (type A to D, stereo, mono), in bright blue; SHOWN marks the one
                                 in use */
/* 0x02: set with CNF_BE_CURSOR on the cursor's row each frame; never read */

/* VCUT.Be_flg: an area that changes the camera */
#define VCUT_BE_ON 0x01 /* the area is on: Cut_check goes to its camera when the player is inside, on its floor */

/* The rest of the game: options, messages, effects, walls, areas, items, pictures, movies. */

/* Global.options, SAVE_DATA.options: the player's choices on the options screen */
#define OPTION_BLOOD_COLOR_MASK  0x03 /* the colour of blood, 0-2 (indexes gTitleBloodColors); SAVE_DATA.options is
                                         the same byte */
#define   OPTION_BLOOD_BLUE      0x00 /* red and blue swapped in the blood's palettes */
#define   OPTION_BLOOD_GREEN     0x01 /* the blood's red is moved to green, and no red is left (not a clean swap) */
#define   OPTION_BLOOD_RED       0x02 /* the blood's own colour */
#define OPTION_VIOLENCE_MASK     0x0C /* >> 2: the violence setting, 0 low, 1 medium, 2 high */
#define   OPTION_VIOLENCE_LOW    0x00 /* effects 0, 8, 9, 0x1F, 0x26 (blood) are not started; a body's pool is still
                                         drawn */
#define   OPTION_VIOLENCE_MEDIUM 0x04 /* blood, but no parts come off and no close-up death scene */
#define   OPTION_VIOLENCE_HIGH   0x08 /* parts come off and the close-up death scenes play; tested alone as & 8 */
#define OPTION_ITEM_SEED_MASK    0xF0 /* a number: >> 4: the item randomizer's seed, 1-15 (gRandomItemSeeds); 0:
                                         items as placed */

/* Global.partner_flags */
#define PARTNER_POISONED 0x01 /* a poison effect hit the partner: it stands and moves as if hurt (D_life_u 1) */

/* SPL_FREE.Move_flg: how the partner follows */
#define SPL_MOVE_AVOID_WALL    0x1000 /* 60 frames against a wall: it turns aside until Sake_timer runs out */
#define SPL_MOVE_LEFT_BEHIND   0x2000 /* Sherry got 8000 from her point: she stays behind, and doors do not open */
#define SPL_MOVE_SHOT_HIT      0x4000 /* the last shot hit something (also set as the gun is raised); clear: the gun
                                         goes down */
#define SPL_MOVE_NEW_SITUATION 0x8000 /* the last check found another situation (Type's low bits): Aida_mv00_br sets
                                         off at once */
#define SPL_MOVE_POINT_MASK    0x0003 /* a number: which point beside the player the partner walks to
                                         (Spl_Root_ck_sys) */
#define   SPL_MOVE_POINT_FAR   0x0000 /* the farther point, Spl_r_pos[k][0..2] */
#define   SPL_MOVE_POINT_LAST  0x0001 /* the point it already has, Dest_x and Dest_z; no table gives it */
#define   SPL_MOVE_POINT_NEAR  0x0002 /* the nearer point, Spl_r_pos[k][3..5] */

/* MOJIDISP.Mess_flg: the message on the screen; the room scripts read and write it too */
#define MESS_CHOICE_SECOND 0x01 /* bit 0 of MESS_CHOICE_MASK: of two answers the second, the one that declines, was
                                   chosen */
#define MESS_TEXT_BEGUN    0x40 /* the first character was reached: from here each one takes its time */
#define MESS_ACTIVE        0x80 /* a message is up: Mess_disp runs it, Mess_set refuses another, callers wait for its
                                   end */
#define MESS_CHOICE_MASK   0x0F /* a number: the answer chosen, 0 the first */
/* 0x10: no code sets or tests it; Branch_disp's & 0xF0 only keeps it */
/* 0x20: no code sets or tests it; Branch_disp's & 0xF0 only keeps it */

/* ESP_WORK.Type: two numbers; the other tests of it compare the whole */
#define ESP_TYPE_MOVE_MASK 0x07 /* a number: which motion list of the effect's file it runs */
#define ESP_TYPE_CLUT_MASK 0xF8 /* a number: >> 3: the palette row, counted from the effect file's own */

/* ESP_WORK.Type in esp_r.c */
#define ESP_TYPE_POISON 0x08 /* Esp_20 and Esp_38 only: whom it hits is poisoned (any odd palette row) */

/* DM_ESP2.Next_flg: a table of sparks */
#define SPARK_MORE 0x0001 /* the next entry starts in the same frame, else the frame's work ends here */
#define SPARK_NONE 0x0002 /* the entry starts no spark: a frame without one */

/* SCA_DATA.Type: a wall, slope or stairs of the room */
#define SCA_TYPE_RISE_TO_MINUS  0x0010 /* bit 0 of SCA_TYPE_RISE_MASK: the high end is the one with the smaller x or
                                          z */
#define SCA_TYPE_RISE_ALONG_Z   0x0020 /* bit 1 of SCA_TYPE_RISE_MASK: it rises along z, else along x */
#define SCA_TYPE_QUARTERS_MASK  0x000F /* the quarters of the room the wall lies in, one bit each (Sca_get_area's 1,
                                          2, 4, 8) */
#define SCA_TYPE_RISE_MASK      0x0030 /* >> 4: where a slope or stairs rise toward: 0 +x, 1 -x, 2 +z, 3 -z */
#define   SCA_TYPE_RISE_PLUS_X  0x0000 /* it rises toward +x */
#define   SCA_TYPE_RISE_MINUS_X 0x0010 /* it rises toward -x */
#define   SCA_TYPE_RISE_PLUS_Z  0x0020 /* it rises toward +z */
#define   SCA_TYPE_RISE_MINUS_Z 0x0030 /* it rises toward -z */
#define SCA_TYPE_TOP_FLOOR_MASK 0x07C0 /* a number: >> 6: the floor its top is on, 1800 high each */
#define SCA_TYPE_TOP_EXTRA_MASK 0xF800 /* a number: >> 11: how far its top stands above that floor, 100 each */

/* SCE_AOT.Type: an area of the room */
#define AOT_TYPE_PLAYER  0x01 /* the area acts on the player */
#define AOT_TYPE_ENEMIES 0x02 /* the area acts on the enemies (pEnemy[2] on) */
#define AOT_TYPE_OBJECTS 0x04 /* the area acts on the room's objects */
#define AOT_TYPE_PARTNER 0x08 /* the area acts on pEnemy[1], the partner */
#define AOT_TYPE_ACTION  0x10 /* runs only as the player presses action (never for the others), else just by being
                                 there */
#define AOT_TYPE_AHEAD   0x20 /* set off by the point 0x26C ahead of the character (F_atari) */
#define AOT_TYPE_INSIDE  0x40 /* set off by the character's own place (U_atari); tested before AOT_TYPE_AHEAD */
#define AOT_TYPE_QUAD    0x80 /* v holds four corners, not a rectangle: the area's own data starts at v[8], not v[4] */

/* SceItemData.flags: an item lying in the room */
#define SCE_ITEM_PICKUP_ANIM       0x01 /* the player reaches for it first (pl_mv06), else the item screen opens at
                                           once */
#define SCE_ITEM_NO_OBJECT         0x02 /* the room object that shows it is left out (EM_BE_OM_LEFT_OUT) */
#define SCE_ITEM_SPARKLE           0x80 /* a sparkle (effect 5) is on its object: taking the item ends it */
#define SCE_ITEM_SPARKLE_CLUT_MASK 0x60 /* a number: >> 5: the sparkle's palette row, 1-3; 0 counts as 1 (not in
                                           St_get_file) */

/* MapMarker.flags */
#define MARKER_LEON_B_ONLY 0x40 /* shown only in Leon's second scenario */
#define MARKER_NOT_IN_B    0x80 /* not shown in the second scenario */
#define MARKER_ICON_MASK   0x03 /* a number: which of the four 8-pixel icons in the row half icon_set picks */

/* PictureTile.draw_flags */
#define TILE_SHOWN    0x01 /* the tile is drawn, if kind >> 4 is 2; no other kind is */
#define TILE_FADE_IN  0x04 /* it grows brighter up to 0x606060, then the bit clears */
#define TILE_FADE_OUT 0x08 /* it grows darker down to 0, then the bit clears; TILE_SHOWN stays */
#define TILE_GROW     0x20 /* it gets wider and higher as the zoom steps */
#define TILE_SHRINK   0x40 /* it gets narrower and lower as the zoom steps */
/* 0x02: given by the scripts, cleared with TILE_FADE_IN when that ends; never tested */
/* 0x10: given with 0x02 (0x12) by two of picture_scene_set_tiles's calls; never tested */
/* 0x80: no code sets or tests it; the clears only keep it */

/* PictureTile.kind: a number in >> 4: 2 is a tile that is drawn */
#define TILE_KIND_OFF 0x10 /* the tile's draw_flags are cleared each time: it is never drawn */

/* EndingTextSlot.flags */
#define ENDING_TEXT_SHOWN    0x01 /* the line is drawn; on slot 13 the ending's time digits too */
#define ENDING_TEXT_FADE_IN  0x04 /* it brightens by gEndingTextFadeStep a frame; clears at full colour */
#define ENDING_TEXT_FADE_OUT 0x08 /* it darkens by gEndingTextFadeStep a frame, past 0 the slot is off; nothing sets
                                     it */

/* DrawNode.flags: gDrawQueueFlags holds the same bits */
#define NODE_MIRROR       0x01 /* drawn as in a mirror: the camera's turned matrix, front faces culled */
#define NODE_WRAP         0x02 /* its texture repeats, else clamps (a texture's first node decides for all); drawn
                                  unlit */
#define NODE_UNLIT        0x04 /* drawn without light */
#define NODE_POINT_FILTER 0x08 /* its texture is not smoothed (G_TF_POINT); a texture's first node decides for all */
#define NODE_PRIM_COLOR   0x10 /* drawn with its transform block's own prim_color, and without light */

/* MovieEntry.flags: a row of the table of movies */
#define MOVIE_THEN_PICTURE   0x0001 /* after it frames start from the background picture; entries here also have
                                       0x40, which wins */
#define MOVIE_SKIP_WITH_LAST 0x0020 /* it is not started when the movie before it was skipped */
#define MOVIE_THEN_BLACK     0x0040 /* after it each frame is cleared to black */
#define MOVIE_THEN_WHITE     0x0080 /* after it each frame is cleared to white */
#define MOVIE_LEON           0x1000 /* the entry is for Leon's game */
#define MOVIE_CLAIRE         0x2000 /* the entry is for Claire's game */
#define MOVIE_NO_SKIP        0x8000 /* START does not end it while it plays; the picture held at its end can still be
                                       skipped */
/* 0x0004: only in the two entries of movie 0xD; no code tests it */
/* 0x0008: in every entry without 0x1, 0x40 or 0x80, so the frame's mode stays; no code tests it */

/* what Pl_life_down returns when the damage takes the player's life under 0 (else 0) */
#define PL_LIFE_SPARED 1 /* this once life stays at 0: EM_ST_SPARED_ONCE is set */
#define PL_LIFE_DEAD   2 /* the player is dead: SYS_PL_DEAD is set */

/* HeapBlock.state */
#define HEAP_FREE 0x01 /* the block is free */
#define HEAP_USED 0x02 /* the block is in use */
#define HEAP_END  0x08 /* the mark after the last block */

/* The smaller words: what a check answers, the endings, the display, the pads, the messages. */

/* ENEMY_WORK.Sca_info.w, ENEMY_WORK.Sca_info.uh, PLAYER_WORK.Sca_info.w, PLAYER_WORK.Sca_info.uh: Sca_ck_hit's answer,
   and Sca_ck_hit_om's */
#define SCA_HIT_WALL       0x01 /* a wall touches it; from Sca_ck_em: a wall, slope or curved floor moved it */
#define SCA_HIT_CLIMB_UP   0x02 /* a wall to climb onto (kind 9); SCA_HIT_WALL is always set with it */
#define SCA_HIT_CLIMB_DOWN 0x04 /* an edge (kind 10): climbed down, or a pushed object falls there */
#define SCA_HIT_SLOPE      0x08 /* a slope (kind 11) touches it; never tested alone, only in a whole result != 0 */
#define SCA_HIT_STAIRS     0x10 /* stairs (kind 12), kept in pStairs; the action button takes them */

/* SCA_DATA.Id: a wall of the room: its kind, and what it stops. Sca_ck_em, Sca_ck_hit, Sca_get_ground, Sca_ck_line
   and Sca_search are given some of these bits and look only at the walls that have one of them; shifted up by 16,
   Sca_ck_hit leaves the walls out that have one. Sca_ck_hit_om looks at SCA_ID_STOPS_OBJECTS whatever its Att is, and
   leaves out the walls that have a bit of its Flg */
#define SCA_ID_STOPS_SHOTS   0x0080 /* shots and aim do not go through it (Sca_ck_line with 0x80) */
#define SCA_ID_NO_PUSH       0x0100 /* pushes no character out (Sca_ck_em leaves it out); it still stops a pushed
                                       object */
#define SCA_ID_CRAWLABLE     0x0200 /* em22 crawls along it (em24's copy is never called); it also stops em25, em34's
                                       charge */
#define SCA_ID_STOPS_ENEMIES 0x0400 /* enemies are pushed out of it (Sca_ck_em with 0x400) */
#define SCA_ID_STOPS_SHERRY  0x0800 /* characters 0x45 and 0x4F (Sherry; Id 0xF climbing) are pushed out of it */
#define SCA_ID_STOPS_PARTNER 0x1000 /* the other characters of Id 0x40 on, the partner too, are pushed out of it
                                       (Spl) */
#define SCA_ID_STOPS_EFFECTS 0x2000 /* stops effects, loose parts and bolts, and the enemies' sight */
#define SCA_ID_STOPS_OBJECTS 0x4000 /* stops the room's objects as they are pushed */
#define SCA_ID_STOPS_PLAYER  0x8000 /* the player is pushed out of it */
#define SCA_ID_KIND_MASK     0x000F /* a number: the wall's kind, the row of Sca_rtn_tbl */
#define   SCA_ID_BOX         0x0000 /* a box (Sca_hit_box) */
#define   SCA_ID_CORNER_A    0x0001 /* half a box cut corner to corner (Sca_ck_naname_a) */
#define   SCA_ID_CORNER_B    0x0002 /* half a box cut corner to corner (Sca_ck_naname_b) */
#define   SCA_ID_CORNER_C    0x0003 /* half a box cut corner to corner (Sca_ck_naname_c) */
#define   SCA_ID_CORNER_D    0x0004 /* half a box cut corner to corner (Sca_ck_naname_d) */
#define   SCA_ID_DIAMOND     0x0005 /* a diamond (Sca_ck_hishi) */
#define   SCA_ID_CIRCLE      0x0006 /* a circle W across (Sca_hit_circle) */
#define   SCA_ID_CAPSULE_X   0x0007 /* a box with round ends along x (Sca_hit_koban_x) */
#define   SCA_ID_CAPSULE_Z   0x0008 /* a box with round ends along z (Sca_hit_koban_z) */
#define   SCA_ID_CLIMB_UP    0x0009 /* a wall to climb onto (gives SCA_HIT_CLIMB_UP) */
#define   SCA_ID_CLIMB_DOWN  0x000A /* an edge to climb down; a pushed object falls there (gives SCA_HIT_CLIMB_DOWN) */
#define   SCA_ID_SLOPE       0x000B /* a slope (Sca_hit_slope) */
#define   SCA_ID_STAIRS      0x000C /* stairs, taken with the action button (pStairs) */
#define   SCA_ID_CURVE       0x000D /* the curved floor (Sca_rtn_tbl's row 13) */
/* 0x0070: no room's wall has them and nothing tests them; Sca_id_set keeps them */

/* Ground_in_flg: where Sca_get_ground's point was */
#define GROUND_IN_SOLID        0x01 /* the point is inside a wall or a room object, or below y 0 */
#define GROUND_IN_TOUCHES_WALL 0x02 /* in a wall or exactly on its top; tested only with bit 0, as != 0 */

/* SCE_AOT.Super: an area that moves along with something */
#define AOT_SUPER_ENEMY   0x40 /* with 0x80: it moves with pEnemy[], not Ob_model[] */
#define AOT_SUPER_MOVES   0x80 /* the area moves with an object or an enemy */
#define AOT_SUPER_NO_MASK 0x3F /* a number: the slot in pEnemy[] or Ob_model[] */

/* SCE_AOT.nFloor */
#define AOT_FLOOR_ANY 0x80 /* the area acts on every floor */

/* FloorZone.floor_no */
#define FLOOR_ZONE_OFF     0x80 /* the zone is switched off (Flr_set): Floor_check passes it over */
#define FLOOR_ZONE_NO_MASK 0x7F /* a number: the floor the zone is on */

/* IN_DOOR_WORK.Key_id */
#define DOOR_KEY_LOCKED   0x80 /* the door is locked until its bit in Key_flg is on */
#define DOOR_KEY_FLG_MASK 0x3F /* a number: the door's bit in Key_flg */

/* the script's Super byte: what a script hangs an object or an enemy from (sce1.cpp) */
#define SUPER_NO_MASK   0x3F /* a number: the slot in pEnemy[] or Ob_model[] */
#define SUPER_KIND_MASK 0xC0 /* what it hangs from: the world, the player, an enemy or an object */
#define   SUPER_WORLD   0x00 /* hangs from nothing: the identity matrix */
#define   SUPER_PLAYER  0x40 /* hangs from the player */
#define   SUPER_ENEMY   0x80 /* hangs from pEnemy[SUPER_NO_MASK] */
#define   SUPER_OBJECT  0xC0 /* hangs from Ob_model[SUPER_NO_MASK] */

/* the script's part byte: which part of it (Super_set, Super_on) */
#define SUPER_PART         0x80 /* it hangs from a part, not from the body */
#define SUPER_PART_NO_MASK 0x7F /* a number: the part */

/* Get_matrix's Work_kind: whose matrix. Without WORK_KIND_PART: 0 none, 1 pEnemy[0], 2 pEnemy[1], 3 pEnemy[Work_no +
   2], 4 Ob_model[Work_no] */
#define WORK_KIND_PART         0x80 /* the matrix of a part; without it a number 0-4 names what */
#define WORK_KIND_PART_NO_MASK 0x1F /* a number: the part */
#define WORK_KIND_WHO_MASK     0x60 /* >> 5: whose part: 0 the player, 1 pEnemy[1], 2 pEnemy[Work_no + 2] */

/* Weapon_at_ck's W_no: a shot */
#define WEAPON_AT_FIND_ONLY 0x00008000 /* returns the enemy it would hit and does it no damage */
#define WEAPON_AT_AIM_MASK  0x00000007 /* callers give where the gun points (Be_flg >> 29); not read */
#define WEAPON_AT_ROW_MASK  0xFFFF0000 /* >> 16: the weapon's number less 1, its row in the damage tables */

/* Pos_em_at_ck's W_no: a blow at a place: the knife, a bolt, fire, acid, a blast */
#define POS_AT_ALL        0x00010000 /* hits every enemy in reach, not only the first */
#define POS_AT_BY_HEIGHT  0x00020000 /* the height struck picks a low, middle or high hit, else middle */
#define POS_AT_LOW        0x00040000 /* an enemy on the attacker's floor is hit low (the knife aimed down) */
#define POS_AT_KIND_MASK  0x0000FFFF /* a number: the attack; the damage row + 1 and the victim's Routine_1 */
#define POS_AT_POWER_MASK 0xF0000000 /* >> 28: which of the row's three damages, 10 bits each */
#define POS_AT_POWER(n)    ((n) << 28)

/* Late_flg: the last argument of Joint_move, Joint_move2 and Joint_move_p */
#define LATE_STEP_MASK     0x0000FFFF /* a number: the old pose's weight, per blend frame left (Joint_move_p: as is);
                                         0x1000 all */
#define LATE_BACKWARD_MASK 0xFFFF0000 /* any: the animation plays backward; callers set 0x10000 */
#define   LATE_BACKWARD    0x00010000 /* the one value callers set: the animation plays backward */

/* CC_PARTS_WORK.Cc_ctr: how an object's texture moves */
#define CC_CTR_TEX_CHG   0x40 /* runs Tex_chg, which is empty; no room sets it */
#define CC_CTR_COL_CHG   0x80 /* steps through a strip of cels (Col_chg) */
#define CC_CTR_MODE_MASK 0x3F /* a number: how Col_chg steps the cels, 0-4 */
#define   CC_CTR_STILL   0x00 /* shows cel Cc_num and does not step */
#define   CC_CTR_ONCE    0x01 /* runs once and stays on the last cel */
#define   CC_CTR_LOOP    0x02 /* runs round and round */
#define   CC_CTR_FORTH   0x03 /* runs to the last cel, then turns to 4 */
#define   CC_CTR_BACK    0x04 /* runs back to the first cel, then turns to 3 */
#define CC_CTR_KIND_MASK 0xC0 /* any: the object's texture is animated */

/* ENEMY_WORK.Free.spl.tex_scroll[1]: an object whose texture slides; the second halfword there */
#define TEX_SCROLL_V         0x01 /* the texture moves along v, else along u */
#define TEX_SCROLL_BACK      0x02 /* the texture moves the other way */
#define TEX_SCROLL_HIDE_REST 0x04 /* this object is hidden, unless it is the room's object 0 */

/* SceOpDoorModel.flags: a model of the door scene, kept in its Spd.uh[0] */
#define DOOR_MODEL_HAS_PARENT  0x0010 /* the model hangs on another door model, else on none */
#define DOOR_MODEL_EXIT_SOUND  0x0800 /* the door scene ends with a sound (gDoorScene->exit_sound) */
#define DOOR_MODEL_ONE_STEP    0x8000 /* on model 0, meant to run the door's scripts once a frame, not twice;
                                         Door_move reads it before a script has set it, so they always run twice */
#define DOOR_MODEL_PARENT_MASK 0x000F /* a number: the door model it hangs on, with DOOR_MODEL_HAS_PARENT */
/* 0x77E0: nine bits (0x0020-0x0400, 0x1000-0x4000) in the scripts' data; no C code tests them */

/* Pr2Record.flag_no, Pr2PackedRecord.flag_no: a picture laid over the background */
#define PR2_PLAIN_PIXELS 0x8000 /* its pixels follow, a byte each, and are drawn; else run lengths, put in the depth
                                   only */
#define PR2_FLAG_NO_MASK 0x7FFF /* a number: the bit of the cut's Pri_be_flg that turns the record on */

/* a run's byte in a PR2 picture (room_pr2.cpp) */
#define PR2_RUN_SKIPPED     0x80 /* these pixels are passed over: nothing goes in the depth */
#define PR2_RUN_LENGTH_MASK 0x7F /* a number: the pixels of the run */

/* MAP_DATA.Pl0_flg, MAP_DATA.Pl1_flg: a room on the map screen */
#define MAP_PL_HIDDEN_A 0x01 /* an unvisited room is left off the map in the first scenario */
#define MAP_PL_HIDDEN_B 0x02 /* an unvisited room is left off the map in the second scenario */

/* ITEM_DATA.Item_num_col: how print_num draws the count */
#define ITEM_NUM_ENDLESS  0x10 /* the weapon never runs out: an infinity sign, in two halves, is drawn in place of
                                  the count */
#define ITEM_NUM_PERCENT  0x80 /* a percent sign follows the count (print_num's glyph 10) */
#define ITEM_NUM_COL_MASK 0x0F /* a number: the colour of the count, the palette row less 2 */
#define   ITEM_NUM_NONE   0x04 /* no count is drawn (print_num compares the word without ITEM_NUM_PERCENT) */

/* MOJIDISP.Mess_attr: a message. Mess_set, Name_disp, Mess_print, Print8 and Print14 are given the same word */
#define MESS_ATTR_ROOM_PROPORTIONAL 0x0001 /* a room's message takes proportional letters (in English all do); read
                                              only with place 0x300 */
#define MESS_ATTR_CHOICE_SOUND      0x2000 /* taking an answer makes a sound (Branch_disp) */
#define MESS_ATTR_PROPORTIONAL      0x4000 /* the letters take their own widths (Prop_tbl), else all the same */
#define MESS_ATTR_HURRY             0x8000 /* with place 0x000: OK or cancel, held, speeds the text up (Mess_type);
                                              at the fixed places they always do */
#define MESS_ATTR_CLUT_MASK         0x00F0 /* a number: >> 4 is the letters' palette row; Name_disp takes 0x30 only,
                                              in half rows */
#define MESS_ATTR_PLACE_MASK        0x0300 /* where the message stands and whose it is (MESS_ATTR_PLACE_*) */
#define   MESS_ATTR_PLACE_GIVEN     0x0000 /* at Pos_xy, and the table bits hold */
#define   MESS_ATTR_PLACE_COMMON    0x0100 /* a common message at its fixed place (0x22, 0xB9), with
                                              MESS_ATTR_CHOICE_SOUND */
#define   MESS_ATTR_PLACE_SUB       0x0200 /* a status screen's message at its fixed place (y 0xBA); no caller uses
                                              it */
#define   MESS_ATTR_PLACE_ROOM      0x0300 /* the room's message at its fixed place (y 0xB9) */
#define MESS_ATTR_TABLE_MASK        0x0C00 /* which table of texts Mess_no counts in (MESS_ATTR_TABLE_*) */
#define   MESS_ATTR_TABLE_COMMON    0x0000 /* the common messages */
#define   MESS_ATTR_TABLE_SUB       0x0400 /* the status screen's messages; Mess_disp tests this bit alone, to place
                                              its page mark */
#define   MESS_ATTR_TABLE_ROOM      0x0800 /* the room's messages */
#define   MESS_ATTR_TABLE_NONE      0x0C00 /* no table: Mess_no is the text's own address */
/* 0x1000: no code sets or tests it */
/* 0x0003: 3 in Mess_attr for a fixed place, else the caller's own two bits (0 in 0xE400); no code reads it in Mess_attr
   */

/* a text command's flags (MOJIDISP.Moji_buff) */
#define MOJI_CLUT_HALF 0x0100 /* the letters take the second half of the palette row; no printer sets it */
#define MOJI_FONT_14   0x0200 /* the text is in the 14-high font (moji_trans_14), else in the 8x8 one */

/* Branch_disp's Flg: a question: the byte after the CHOICE code of its text */
#define CHOICE_FIRST_SILENT 0x20 /* taking an answer makes a sound, but not the first answer */
#define CHOICE_SOUND        0x40 /* taking an answer makes a sound */
#define CHOICE_AT_TEXT      0x80 /* the answers stand where the text ended, else at the table's x, 16 below the
                                    message's top */
#define CHOICE_TABLE_MASK   0x0F /* a number: the row of Branch_tbl or Branch_u_tbl */

/* Fade_set's A0: what kind of fade, and in the low byte which of the four */
#define FADE_COLOR 0x100 /* the picture fades to or from the colours of Mask, white for FADE_ALL */
#define FADE_BLACK 0x200 /* it fades to or from black; Mask is not looked at */

/* Fade_set's Mask: the colours of a FADE_COLOR fade */
#define FADE_BLUE  0x1 /* blue takes part in a coloured fade */
#define FADE_GREEN 0x2 /* green takes part in a coloured fade */
#define FADE_RED   0x4 /* red takes part in a coloured fade */
#define FADE_ALL   0x7 /* all three */

/* PrimColor.c.code: how prim_draw.cpp draws it. A shadow's (KAGE_WORK.Prim) is not this: there any number but 0 only
   means that the colour is darkened */
#define PRIM_PALETTE           0x10 /* the texels go through the palette even when the texture's format is not 0 */
#define PRIM_INTENSITY         0x20 /* the texels are intensities of one colour: no palette is loaded */
#define PRIM_BLEND_MASK        0x0F /* how the primitive is blended (PRIM_BLEND_*) */
#define   PRIM_BLEND_NONE      0x00 /* not semi-transparent (prim_set_semitrans_* off): tinted in SPRT and POLY_FT4,
                                       as it is in POLY_GT4 and tex rects */
#define   PRIM_BLEND_DARK      0x01 /* darkens what is behind (the effects', by gEspBlendModes) */
#define   PRIM_BLEND_SEMITRANS 0x02 /* semi-transparent (prim_set_semitrans_*); a value the drawer does not know is
                                       drawn so too, but not in LINE_F2 */
#define   PRIM_BLEND_OPAQUE    0x03 /* opaque; SPRT only */
#define   PRIM_BLEND_ALPHA     0x04 /* the alpha comes from the colour (POLY_FT4: its blue byte; LINE_F2: its
                                       brightness) */

/* GameLoopState.flash_flags: a shot's flash */
#define FLASH_ON        0x01 /* the frame is drawn with a flash (Gun_light_set) */
#define FLASH_OWN_LIGHT 0x10 /* the flash keeps the place and colour it was given, else the player's front */

/* Cnf_status in config.cpp: the options screen */
#define CNF_ST_HIDE_COMMON_ROWS 0x01 /* the rows common to all pages are not drawn: page 1 or 3 is up */
#define CNF_ST_HIDE_PAGE_ROWS   0x02 /* the current page's own rows are not drawn; nothing sets it */
#define CNF_ST_LEAVING          0x04 /* the options screen is being left: its pages take no input */
#define CNF_ST_NEXT_PAGE        0x08 /* another page follows the fade out, else the screen ends; no input meanwhile */
#define CNF_ST_RESET            0x10 /* "exit the game" was chosen: Config_exit asks for the title (SYS_RESET) */

/* Cnf_debug in config.cpp */
#define CNF_DEBUG_LOAD_FAILED 0x01 /* the page's last file load returned -1; never read */

/* gPictureSceneFadeFlags */
#define PICTURE_FADE_IN        0x01 /* the fade in is under way: picture_scene_fade_in waits for its end */
#define PICTURE_FADE_OUT       0x02 /* a fade out was started; it stays set after the fade ends, until the scene's
                                       script clears it */
#define PICTURE_FADE_THEN_EXIT 0x04 /* after the fade out the picture scene ends (state 3); nothing sets it */
#define PICTURE_FADE_THEN_IDLE 0x08 /* after the fade out nothing fades (state 1), else a fade in follows (state 0) */

/* gEndingFlags: the ending */
#define ENDING_FADING_IN          0x0001 /* the fade in is under way: ending_fade_in waits for its end */
#define ENDING_FADING_OUT         0x0002 /* the fade out is under way: ending_fade_out waits for its end */
#define ENDING_THEN_EXIT          0x0004 /* after the fade out handler 3 runs (back to the title); nothing sets it */
#define ENDING_THEN_UPDATE        0x0008 /* after the fade out ending_update goes on (handler 1), else a fade in
                                            follows */
#define ENDING_S_MACHINE_GUN      0x0010 /* the next game's item box gets the endless sub machine gun */
#define ENDING_R_LAUNCHER         0x0020 /* the next game's item box gets the endless rocket launcher */
#define ENDING_GATLING_GUN        0x0040 /* the next game's item box gets the endless gatling gun */
#define ENDING_NEW_WEAPON         0x0080 /* one of the three weapons was won now: its reward page is shown */
#define ENDING_NEW_4TH_SURVIVOR   0x0100 /* the 4th Survivor game was won now: its picture and save follow */
#define ENDING_NEW_TOFU           0x0200 /* Tofu's game was won now: its picture and save follow */
#define ENDING_SPECIAL_KEY_MISSED 0x0400 /* the Special Key was missed in both games: picture 3 and its text are
                                            shown */
#define ENDING_SHOW_PICTURE       0x0800 /* the next fade in shows the background picture, else a plain colour */
#define ENDING_SHOW_TEXT          0x1000 /* the next fade in shows the text slots of gEndingPendingSlotMask */
#define ENDING_HIDE_TEXT          0x2000 /* the end of the fade out turns every text slot off */

/* gEndingPictureFlags */
#define ENDING_PICTURE_FAILED 0x01 /* meant for a failed picture load, but the result it tests is never set; never
                                      read */

/* EndingTextSlot.Id */
#define ENDING_SLOT_OFF 0x20 /* the slot is never shown: its flags are cleared each frame */

/* Global.Padd2: controller 2, whose buttons stand where the PlayStation's pad has them */
#define PADD2_R       0x0008 /* pad 2, R; never read */
#define PADD2_C_UP    0x0010 /* pad 2, C-up; never read */
#define PADD2_C_RIGHT 0x0020 /* pad 2, C-right; never read */
#define PADD2_C_DOWN  0x0040 /* pad 2, C-down; never read */
#define PADD2_C_LEFT  0x0080 /* pad 2, C-left; never read */
#define PADD2_B       0x0100 /* pad 2, B; never read */
#define PADD2_START   0x0800 /* pad 2, Start; never read */
#define PADD2_UP      0x1000 /* pad 2, stick up; never read */
#define PADD2_RIGHT   0x2000 /* pad 2, stick right; never read */
#define PADD2_DOWN    0x4000 /* pad 2, stick down; never read */
#define PADD2_LEFT    0x8000 /* pad 2, stick left; never read */

/* TASK.Tcb_status */
#define TASK_SUSPENDED 0x40 /* held by Task_suspend: Scheduler's switch has no case for it */
#define TASK_NONE      0x00 /* no task; Task_status's callers test only for this */
#define TASK_SLEEPS    0x01 /* asleep until its frames are over */
#define TASK_STARTS    0x02 /* Scheduler makes its thread and starts it */
#define TASK_RUNS      0x7F /* it is the one running; a whole value, though 0x40 is in it */

/* gSchedFlags: the scheduler's own notes */
#define SCHED_START_DELAY_OVER  0x001 /* set as the start-task timer ends or when it is off; never read */
#define SCHED_SLOT4_FREE_AT_END 0x002 /* a tick found slot 4 not COMPLETE (late, or not started): as its task ends it
                                         is free (0), not COMPLETE (8) */
#define SCHED_SLOT3_RSP_DONE    0x004 /* set as slot 3's RSP task ends, cleared as slot 4's ends; never read */
#define SCHED_SLOT4_FIRST       0x008 /* slot 4's thread goes before the game loop's (gSchedSlot4AlwaysFirst 0 only) */
#define SCHED_SWAP_CUTOFF       0x080 /* the cut-off timer since the last retrace has run out: a swap made now is
                                         reported a retrace later */
#define SCHED_SWAP_LATE         0x100 /* a swap was made after the cut-off: the next retrace only marks slot 1 as
                                         waiting (3), the one after reports it */
/* 0x010: only cleared at the start; nothing sets or tests it */
/* 0x020: tested with 0x40 by sched_test_flags_60, which no C code calls; nothing sets it */
/* 0x040: tested with 0x20 by sched_test_flags_60, which no C code calls; nothing sets it */

/* gViFeatureFlags */
#define VI_FEATURE_GAMMA         0x01 /* turns the video's gamma on, else off; nothing sets it */
#define VI_FEATURE_GAMMA_DITHER  0x02 /* turns the gamma dither on, else off; nothing sets it */
#define VI_FEATURE_DIVOT         0x04 /* turns the divot filter on, else off; nothing sets it */
#define VI_FEATURE_DITHER_FILTER 0x08 /* turns the dither filter on, else off; nothing sets it, the start clears it */

/* SramHeader.flags: kept in the cartridge's SRAM beside the saves */
#define SRAM_SCENARIO_B_DONE 0x01 /* a second scenario has been finished: the title offers the item randomizer's page */

/* PARTS_RYU_FREE_WORK.R_timer: a part that melts (Parts_ryu) */
#define RYU_DROPS      0x8000 /* the part comes off when the count is over */
#define RYU_COUNT_MASK 0x7FFF /* a number: frames left */

/* ENEMY_WORK.Routine_2 in the climb (pl_mv08, pl_mv09, Aida_mv08, Aida_mv09) */
#define CLIMB_DOWN 0x02 /* the way down: once square to the edge it goes on to routine 9, the jump */
/* 0x08: the last animation is 7, not 9 (tested as (& 0xC) >= 5); no C code sets it */

/* Pl_weapon_kyan's bytes: after which frame of the shot the player may aim lower ([0]), higher ([1]) or let go ([2]) */
#define KYAN_FRAME_MASK 0x7F /* a number: the frame */
#define KYAN_FOOT_1     0x80 /* in [0] for Leon, [1] for Claire: the foot that stays in place (Foot_set_pl) is 1, part 7;
                                else 0, part 4 */

/* PL_MAG_TBL.Flg, kept in the magazine's Timer3 (Mag_down) */
#define MAG_TURNS_IN_AIR 0x01 /* it turns and moves aside before its last bounce too; no row has it */
#define MAG_BOUNCES_BACK 0x02 /* a bounce turns it back the way it came, one time in two */

/* ATTACK_WORK3.Ck: the height an area hits, by the lowest bit that is on (Set_MinMax): bits 0 to 2 low, 3 middle, 4 to 6
   high */
#define ATTACK_CK_MIDDLE 0x08 /* the middle height, looked for alone: it takes the second row of W_at_ck */

/* DIEDEMO.Free2 */
#define DIEDEMO_PARTNER_DIED 0x01 /* the one who died is the partner, pEnemy[1], not the player; death_state_flash
                                     first counts its frames in this byte */

/* St_init_disp_menu1's ctype */
#define MENU1_WEAPON      0x01 /* the menu is a weapon's */
#define MENU1_SINGLE_SHOT 0x02 /* the custom hand gun is set to single shots (COMMON_FLG_SINGLE_SHOT) */

/* end of the flags */

#endif
