#ifndef EVENT_FLAGS_H
#define EVENT_FLAGS_H

/* The numbers of the flags that Flg_ck, Flg_on and Flg_off take. The room scripts use the same banks (Flg_addr), and
   most of their numbers appear only there: these are the ones the C code uses. A number counts from the top bit of the
   bank's first word. The names are ours, from what the code, the rooms' scripts and the game's own messages do with the
   flag. */

/* The bit of flag n in its word. */
#define FLG_BIT(n) (0x80000000 >> ((n) & 0x1F))

/* Global.Common_flg: what has happened in the story and the rooms */
#define COMMON_FLG_HELICOPTER_FIRE_OUT      0x00 /* room 108's water tank burst over the burning helicopter; 108 and
                                                    10A show no fire */
#define COMMON_FLG_HALL_ENTERED             0x06 /* room 200, the station's hall, was entered; its opening camera
                                                    move does not play again */
#define COMMON_FLG_LEON_CLAIRE_MET          0x0F /* the scene where Leon and Claire meet in the station was played
                                                    (room 113 or 115) */
#define COMMON_FLG_LEON_SHOT                0x3E /* Leon was shot in room 404; kinds 0 and 2 wear texture row 1
                                                    (Player_set) */
#define COMMON_FLG_HALL_SIDE_DOORS_UNLOCKED 0x46 /* the hall's side doors were released with the card key at room
                                                    200's computer */
#define COMMON_FLG_FINGERPRINT_REGISTERED   0x5B /* a guest fingerprint was registered at computer 613; room 60C's
                                                    lock knows it */
#define COMMON_FLG_ROOM_60B_SHUTTER_OPEN    0x5F /* room 60B's shutter is up; the two enemies behind it (em2e) wake */
#define COMMON_FLG_TURN_TABLE_RAISED        0x62 /* scenario B: room 503's panel key brought the turn table up; its
                                                    door leads to 504 */
#define COMMON_FLG_TURN_TABLE_STARTED       0x63 /* the switch of room 504's turn table was pushed: it goes down with
                                                    the train on it */
#define COMMON_FLG_WATERFALL_STOPPED        0x76 /* both medals are in; room 407's waterfall has run dry (Esp_4b),
                                                    and so has room 405 */
#define COMMON_FLG_SINGLE_SHOT              0x7E /* the C. Hand Gun fires one shot at a time, not a burst (item menu,
                                                    pl_mv05_w4_t2) */
#define COMMON_FLG_ITEMS_SET_ASIDE          0x7F /* player kind 0xE or 0xF is played: the main player's items wait in
                                                    Bk_item_work */
#define COMMON_FLG_TRAIN_RUNNING            0x89 /* the lever in room 703 started the train; the map changes to the
                                                    running train's */
#define COMMON_FLG_ANTI_BOW_GAS             0xA4 /* the lab's Anti-B.O.W. gas was turned on: em22, em24 and em2e
                                                    start with less Life */
#define COMMON_FLG_TURN_TABLE_STOPPED       0xBE /* the turn table's ride down has stopped; room 505 is on a map of
                                                    stage 6 (the lab) */
#define COMMON_FLG_FADE_IN_AFTER_MOVIE      0xC3 /* a movie opens the room: no fade-in now; movie_finish_restore
                                                    clears this and fades in */
#define COMMON_FLG_SHERRY_WEARS_PENDANT     0xFF /* Sherry's (kinds 0xF, 0x45, 0x4F) pendant, part 15, is drawn and
                                                    swings on her chest */

/* Global.Scenario_flg: the scenes that are over; a number is another scene in the other player's game */
#define SCENARIO_FLG_LEON_G_VIRUS        0x24 /* Leon: the scene in 60C that leaves the G-virus is over (first
                                                 scenario) */
#define SCENARIO_FLG_CLAIRE_VACCINE_FILE 0x43 /* Claire: the scene in 614 that gives the file 'Vaccine synthesis' is
                                                 over */
#define SCENARIO_FLG_ADA_HAS_LOCKET      0x50 /* Leon's second scenario: Ada picked up the gold locket in 30B and
                                                 wears it */
#define SCENARIO_FLG_G_VIRUS_THROWN      0xA2 /* Leon threw the G-virus away in 611: the Lighter returns to the
                                                 special slot */

/* Global.Zapping_flg: what the first scenario leaves for the second */
#define ZAPPING_FLG_LEON_STARS_OUTFIT  0x05 /* Leon wears the locker's outfit with the STARS vest and cap (208) */
#define ZAPPING_FLG_CLAIRE_OUTFIT      0x06 /* Claire wears the other outfit from the locker of 208 */
#define ZAPPING_FLG_LEON_BLACK_OUTFIT  0x0F /* Leon wears the locker's outfit with the black trousers and white shirt
                                               (208) */
#define ZAPPING_FLG_40A_COLLAPSED      0x10 /* 40A's passage caved in as the enemy fled: the cuts with rubble replace
                                               the others */
#define ZAPPING_FLG_SPECIAL_KEY_MISSED 0x12 /* the first scenario ended without the Special Key taken */
#define ZAPPING_FLG_4TH_SURVIVOR_GIVEN 0x13 /* a second scenario ended with rank A: the 4th Survivor game was given */
#define ZAPPING_FLG_TOFU_GIVEN         0x14 /* Tofu's game was given: after the 4th Survivor's, with clear_count 2 or
                                               more */

/* Global.Item_flg: the items taken in rooms 1xx to 4xx (Stage_no 0 to 3) */
#define ITEM_FLG_SIDE_PACK   0x3F /* the side pack is equipped (room 214): ten item slots instead of eight */
#define ITEM_FLG_SPECIAL_KEY 0x9C /* the Special Key was taken in 103 (it opens the outfit locker of 208) */

/* Global.Item_flg2: the items taken in rooms 5xx and on (Stage_no 4 up) */
#define ITEM_FLG2_ROOM_615_KEY 0x2B /* 615's key was taken: Lab Card Key, or Power Room Key in the second scenario */

/* Global.Key_flg: the locks that are open */
#define KEY_FLG_DOOR_200_20A 0x11 /* the door between 200 and 20A is unlocked */

/* Global.Map_flg: the rooms that were entered */
#define MAP_FLG_ROOM_20E 0x2C /* room 20E was entered */
#define MAP_FLG_ROOM_302 0x3C /* room 302 was entered */
#define MAP_FLG_ROOM_306 0x40 /* room 306 was entered */
#define MAP_FLG_ROOM_407 0x4F /* room 407 was entered */
#define MAP_FLG_ROOM_501 0x5A /* room 501 was entered */
#define MAP_FLG_ROOM_606 0x69 /* 606 was entered; 505's scene also sets it */

/* Global.Map_c_flg: how the map draws some rooms */
#define MAP_C_FLG_30B_WHOLE            0x04 /* the map shows all of 30B, the part past the shutter too, not only the
                                               near part */
#define MAP_C_FLG_20E_ON_MIRROR_SIDE   0x08 /* in 20E, the player came in on the side where the glass is a mirror
                                               (cut 3) */
#define MAP_C_FLG_20E_ON_WINDOW_SIDE   0x09 /* in 20E, the player came in on the side that sees through the glass
                                               (cut 0) */
#define MAP_C_FLG_20E_MIRROR_SIDE_SEEN 0x0B /* 20E was entered on its mirror side (cut 3); the map's drawing of 20E
                                               reads it */
#define MAP_C_FLG_20E_WINDOW_SIDE_SEEN 0x0C /* 20E was entered on its see-through side (not cut 3); the map's drawing
                                               of 20E reads it */

/* Global.Weapon_mugen: the weapons that never run out, by ItemId, and one number more */
#define WEAPON_MUGEN_NO_AUTO_AIM 0x1F /* control types 0 and 2: aiming does not turn the player to the enemy; not an
                                         item's bit */

/* Global.Status_flg by number; flags.h has the same bit as STATUS_4TH_SURVIVOR */
#define STATUS_FLG_4TH_SURVIVOR 0x06 /* the number of STATUS_4TH_SURVIVOR (0x02000000): the 4th Survivor game, or
                                        Tofu's */

/* Global.Room_flg, cleared with each room, in em23.c's room, 40A */
#define EM23_ROOM_FLG_CYLINDER_DOWN     0x00 /* the gas cylinder lies on the floor, where the enemy can take it */
#define EM23_ROOM_FLG_CYLINDER_RELEASED 0x01 /* the gas cylinder was let go; the enemy turns its head to it */
#define EM23_ROOM_FLG_CYLINDER_TAKEN    0x1D /* set as the enemy starts to take the gas cylinder; nothing found reads
                                                it */
#define EM23_ROOM_FLG_CYLINDER_EXPLODED 0x1E /* the cylinder blew up in the enemy's jaws and that scene is over */

/* Global.Room_flg in em2f.c's room, 60A */
#define EM2F_ROOM_FLG_STILL_UNHARMED 0x14 /* the arms were beaten the fifth time; the room says it is still unharmed */

/* Global.Room_flg in em3b.c's rooms */
#define EM3B_ROOM_FLG_FREEZE 0x1F /* stops this enemy crawling, attacking and falling; never set in its rooms (613,
                                     614) */

#endif /* EVENT_FLAGS_H */
