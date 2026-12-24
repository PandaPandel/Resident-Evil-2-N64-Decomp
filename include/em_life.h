#ifndef EM_LIFE_H
#define EM_LIFE_H

/* The life the enemy types start with, in the order of their numbers. Every enemy's file has these tables at the
   start of its data, read or not (27 copies in the game: 26 overlays and one in the main program), so they are static
   here. The types with a table of 16 draw one of its values at random; those tables are only in that type's own file,
   which names itself in EM_LIFE_TYPE before the #include. "easy" is the title screen's Rookie setting (SYS_EASY); em23,
   em24 and em2b take the two the other way round, the plain one with Rookie set. */

#if EM_LIFE_TYPE == 0x10
static u16 Em10_life[16] = {
    80, 94, 128, 75, 60, 95, 58, 75,
    50, 83, 79, 66, 80, 65, 82, 65,
};
static u16 Em10_life_easy[16] = {
    54, 28, 54, 54, 70, 40, 54, 100,
    40, 54, 70, 54, 54, 70, 54, 40,
};
#endif
#if EM_LIFE_TYPE == 0x20
static u16 Em20_life[16] = {
    129, 95, 95, 95, 129, 80, 95, 95,
    80, 95, 69, 80, 69, 95, 69, 80,
};
static u16 Em20_life_easy[16] = {
    67, 67, 92, 75, 92, 75, 67, 69,
    75, 67, 40, 67, 40, 67, 40, 79,
};
#endif
#if EM_LIFE_TYPE == 0x22
static u16 Em22_life[16] = {
    97, 111, 91, 85, 120, 125, 109, 111,
    111, 109, 91, 111, 125, 120, 97, 111,
};
static u16 Em22_life_easy[16] = {
    75, 75, 80, 80, 85, 79, 72, 100,
    90, 85, 92, 107, 99, 111, 100, 110,
};
#endif

/* 25000 is added. */
static s16 Em23_life = 240;
static s16 Em23_life_easy = 240;

#if EM_LIFE_TYPE == 0x24
static s16 Em24_life[16] = {
    140, 100, 106, 126, 135, 112, 124, 126,
    126, 124, 106, 126, 112, 135, 140, 100,
};
static s16 Em24_life_easy[16] = {
    90, 90, 95, 95, 100, 94, 87, 115,
    105, 100, 107, 122, 114, 126, 115, 125,
};
#endif
#if EM_LIFE_TYPE == 0x25
static s16 Em25_life[16] = {
    109, 109, 109, 109, 129, 109, 109, 129,
    109, 109, 109, 129, 109, 99, 109, 109,
};
static s16 Em25_life_easy[16] = {
    79, 89, 99, 79, 49, 89, 79, 69,
    89, 69, 89, 89, 99, 69, 49, 79,
};
#endif

/* By em2a's ten kinds; 20000 is added. */
static u16 Em2a_life[10] = { 250, 450, 300, 300, 220, 300, 400, 300, 400, 350 };
static u16 Em2a_life_easy[10] = { 180, 340, 220, 240, 175, 240, 310, 240, 310, 300 };

/* 20000 is added. */
static u16 Em2b_life = 250;
static u16 Em2b_life_easy = 200;

#if EM_LIFE_TYPE == 0x2E
static u16 Em2e_life[16] = {
    107, 100, 107, 129, 107, 100, 129, 100,
    129, 100, 99, 129, 79, 100, 99, 129,
};
static u16 Em2e_life_easy[16] = {
    99, 79, 99, 89, 109, 79, 89, 109,
    109, 69, 109, 79, 69, 69, 69, 79,
};
#endif

#endif
