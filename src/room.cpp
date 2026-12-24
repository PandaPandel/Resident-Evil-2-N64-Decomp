#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "effect.h"
#include "enemy.h"
#include "gfx.h"
#include "main.h"
#include "model.h"
#include "monitor.h"
#include "player.h"
#include "room.h"
#include "sce.h"
#include "snd.h"
#include "title.h"
#include "status.h"
#include "tm_rt.h"

u8 gCommonEspIds[] = {
    3, 5, 0, 1, 2, 6, 7, 4, 0x30, 0, 0, 0,
};

u8 gRoomEspIds_Room100[] = {
    0xD, 9, 0xE, 8, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room101[] = {
    9, 8, 0x11, 0x12, 0x13, 0x14, 0xA, 0x18, 0xB, 0, 0, 0,
};

u8 gRoomEspIds_Room102[] = {
    0xD, 9, 0xE, 8, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room103[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room104[] = {
    0xD, 9, 0xE, 8, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room105[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room106[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room107[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room108[] = {
    0x1A, 0xD, 0xE, 0x23, 0x24, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room109[] = {
    0x29, 0x10, 0x11, 0x12, 0x13, 0x14, 0xC, 0x19, 0xC, 0, 0, 0,
};

u8 gRoomEspIds_Room10A[] = {
    0xD, 9, 0xE, 8, 0xA, 0x19, 0xB, 0xFF,
};

u8 gRoomEspIds_Room10B[] = {
    0x10, 0x11, 0x12, 0x13, 0x14, 0xB, 0xFF, 0,
};

u8 gRoomEspIds_Room10F[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room110[] = {
    8, 9, 0xA, 0xB, 0x1D, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room111[] = {
    0x19, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room112[] = {
    0x16, 0x19, 0x18, 9, 0xB, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room113[] = {
    0x15, 8, 9, 0xA, 0xB, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room114[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room115[] = {
    0x16, 0x18, 0xFF, 0,
};

u8 gRoomEspIds_Room116[] = {
    9, 0xB, 0xFF, 0,
};

u8 gRoomEspIds_Room117[] = {
    0xB, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room118[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room119[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room11A[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room11B[] = {
    0xD, 9, 0xE, 8, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room11C[] = {
    0x27, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room200[] = {
    0x15, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room201[] = {
    8, 9, 0xA, 0xB, 0x1D, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room202[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room204[] = {
    0xB, 0x19, 0x18, 8, 9, 0xA, 0x16, 0xFF,
};

u8 gRoomEspIds_Room205[] = {
    0x15, 8, 9, 0xA, 0x1D, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room206[] = {
    0x17, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room207[] = {
    0x15, 8, 9, 0xA, 0x1D, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room208[] = {
    9, 0xB, 0xFF, 0,
};

u8 gRoomEspIds_Room209[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room20A[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room20B[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room20C[] = {
    0x2F, 0x19, 0xA, 8, 9, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room20D[] = {
    0x2A, 0xB, 0x1E, 0x19, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room20E[] = {
    0x10, 0x11, 0x12, 0x13, 0x14, 0xB, 0xFF, 0,
};

u8 gRoomEspIds_Room20F[] = {
    8, 9, 0xA, 0xB, 0x16, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room210[] = {
    8, 9, 0xA, 0xB, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room211[] = {
    8, 9, 0xA, 0xB, 0x16, 0xC, 0xFF, 0,
};

u8 gRoomEspIds_Room212[] = {
    9, 0xB, 0x22, 0xFF,
};

u8 gRoomEspIds_Room213[] = {
    0x16, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room215[] = {
    8, 9, 0xA, 0xB, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room216[] = {
    0x18, 9, 0xB, 0xFF,
};

u8 gRoomEspIds_Room219[] = {
    8, 9, 0xA, 0xB, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room21A[] = {
    9, 0xB, 0xFF, 0,
};

u8 gRoomEspIds_Room302[] = {
    0x1A, 0x1C, 9, 0xA, 0x1D, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room303[] = {
    0x1F, 0x16, 8, 9, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room304[] = {
    0x1A, 0x1C, 0x19, 0xFF,
};

u8 gRoomEspIds_Room305[] = {
    0x1A, 0x1C, 8, 9, 0xA, 0xB, 0xFF, 0,
};

u8 gRoomEspIds_Room306[] = {
    0x16, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room309[] = {
    0x1F, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room30A[] = {
    0x1A, 0x1C, 0x19, 0xFF,
};

u8 gRoomEspIds_Room30B[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room400[] = {
    0x1A, 0x1C, 8, 9, 0xA, 0x22, 0xFF, 0,
};

u8 gRoomEspIds_Room401[] = {
    0x16, 0x18, 8, 9, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room402[] = {
    0x1A, 0x1C, 8, 9, 0xA, 0x22, 0xFF, 0,
};

u8 gRoomEspIds_Room403[] = {
    0x16, 0x1E, 8, 9, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room404[] = {
    0x18, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room405[] = {
    0x1D, 9, 0x1A, 0x1C, 8, 0xA, 0xFF, 0,
};

u8 gRoomEspIds_Room407[] = {
    0x28, 0x1D, 9, 0x1A, 0x16, 8, 0xA, 0xFF,
};

u8 gRoomEspIds_Room408[] = {
    0x1A, 0x1C, 0x16, 0xFF,
};

u8 gRoomEspIds_Room409[] = {
    0x1A, 0x1C, 0x16, 0x18, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room40A[] = {
    0x16, 0x19, 8, 9, 0x26, 0x1A, 0x18, 0xFF,
};

u8 gRoomEspIds_Room40C[] = {
    0x16, 0x1A, 0x1C, 0xFF,
};

u8 gRoomEspIds_Room40D[] = {
    0x19, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room40E[] = {
    0x15, 0x16, 0xFF, 0,
};

u8 gRoomEspIds_Room410[] = {
    0x1A, 0x1C, 8, 9, 0xA, 0x19, 0xFF, 0,
};

u8 gRoomEspIds_Room500[] = {
    0x16, 0x19, 0x18, 0xFF,
};

u8 gRoomEspIds_Room501[] = {
    0x27, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room502[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room503[] = {
    0x15, 0x16, 0xFF, 0,
};

u8 gRoomEspIds_Room504[] = {
    0x16, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room505[] = {
    0x16, 0x19, 0xFF, 0,
};

u8 gRoomEspIds_Room507[] = {
    0x15, 0x16, 0xFF, 0,
};

u8 gRoomEspIds_Room508[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room601[] = {
    0x15, 0x16, 0x2C, 0x2D, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room602[] = {
    0x18, 0x19, 0xFF, 0,
};

u8 gRoomEspIds_Room603[] = {
    0xF, 0x16, 0xFF, 0,
};

u8 gRoomEspIds_Room604[] = {
    0x18, 0xF, 0x1A, 0x19, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room605[] = {
    0x16, 0xF, 0xB, 0xFF,
};

u8 gRoomEspIds_Room606[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room609[] = {
    0xB, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room60A[] = {
    0xD, 0xE, 8, 9, 0xA, 0x15, 0x16, 0xFF,
};

u8 gRoomEspIds_Room60B[] = {
    0x1D, 0x16, 8, 9, 0xA, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room60C[] = {
    0x1D, 0x16, 0x19, 0xFF,
};

u8 gRoomEspIds_Room60D[] = {
    0x16, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room60E[] = {
    0x1D, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room60F[] = {
    8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room610[] = {
    0x1D, 8, 9, 0xA, 0x16, 0x15, 0xFF, 0,
};

u8 gRoomEspIds_Room611[] = {
    0x1D, 0x16, 0xFF, 0,
};

u8 gRoomEspIds_Room612[] = {
    0x16, 0x30, 0xFF, 0,
};

u8 gRoomEspIds_Room613[] = {
    0x15, 0x20, 0x21, 0x2B, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room614[] = {
    0x20, 0x21, 0x2B, 0xFF,
};

u8 gRoomEspIds_Room615[] = {
    0x16, 8, 9, 0xA, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room616[] = {
    0x17, 0x16, 0x15, 0xB, 8, 9, 0xA, 0xFF,
};

u8 gRoomEspIds_Room617[] = {
    0x16, 0x19, 0xFF, 0,
};

u8 gRoomEspIds_Room700[] = {
    0x16, 8, 9, 0xA, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room701[] = {
    0x16, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room702[] = {
    0x16, 0x27, 0x15, 0x1A, 0xFF, 0, 0, 0,
};

u8 gRoomEspIds_Room703[] = {
    0x16, 0xFF, 0, 0,
};

u8 gRoomEspIds_Room704[] = {
    0x19, 0xFF, 0, 0,
};

u8 *gRoomEspIds_Stage1[] = {
    gRoomEspIds_Room100,
    gRoomEspIds_Room101,
    gRoomEspIds_Room102,
    gRoomEspIds_Room103,
    gRoomEspIds_Room104,
    gRoomEspIds_Room105,
    gRoomEspIds_Room106,
    gRoomEspIds_Room107,
    gRoomEspIds_Room108,
    gRoomEspIds_Room109,
    gRoomEspIds_Room10A,
    gRoomEspIds_Room10B,
    NULL,
    NULL,
    NULL,
    gRoomEspIds_Room10F,
    gRoomEspIds_Room110,
    gRoomEspIds_Room111,
    gRoomEspIds_Room112,
    gRoomEspIds_Room113,
    gRoomEspIds_Room114,
    gRoomEspIds_Room115,
    gRoomEspIds_Room116,
    gRoomEspIds_Room117,
    gRoomEspIds_Room118,
    gRoomEspIds_Room119,
    gRoomEspIds_Room11A,
    gRoomEspIds_Room11B,
    gRoomEspIds_Room11C,
    NULL,
};

u8 *gRoomEspIds_Stage2[] = {
    gRoomEspIds_Room200,
    gRoomEspIds_Room201,
    gRoomEspIds_Room202,
    NULL,
    gRoomEspIds_Room204,
    gRoomEspIds_Room205,
    gRoomEspIds_Room206,
    gRoomEspIds_Room207,
    gRoomEspIds_Room208,
    gRoomEspIds_Room209,
    gRoomEspIds_Room20A,
    gRoomEspIds_Room20B,
    gRoomEspIds_Room20C,
    gRoomEspIds_Room20D,
    gRoomEspIds_Room20E,
    gRoomEspIds_Room20F,
    gRoomEspIds_Room210,
    gRoomEspIds_Room211,
    gRoomEspIds_Room212,
    gRoomEspIds_Room213,
    NULL,
    gRoomEspIds_Room215,
    gRoomEspIds_Room216,
    NULL,
    NULL,
    gRoomEspIds_Room219,
    gRoomEspIds_Room21A,
    NULL,
};

u8 *gRoomEspIds_Stage3[] = {
    NULL,
    NULL,
    gRoomEspIds_Room302,
    gRoomEspIds_Room303,
    gRoomEspIds_Room304,
    gRoomEspIds_Room305,
    gRoomEspIds_Room306,
    NULL,
    NULL,
    gRoomEspIds_Room309,
    gRoomEspIds_Room30A,
    gRoomEspIds_Room30B,
    NULL,
    NULL,
    NULL,
    NULL,
};

u8 *gRoomEspIds_Stage4[] = {
    gRoomEspIds_Room400,
    gRoomEspIds_Room401,
    gRoomEspIds_Room402,
    gRoomEspIds_Room403,
    gRoomEspIds_Room404,
    gRoomEspIds_Room405,
    NULL,
    gRoomEspIds_Room407,
    gRoomEspIds_Room408,
    gRoomEspIds_Room409,
    gRoomEspIds_Room40A,
    NULL,
    gRoomEspIds_Room40C,
    gRoomEspIds_Room40D,
    gRoomEspIds_Room40E,
    NULL,
    gRoomEspIds_Room410,
    NULL,
    NULL,
    NULL,
};

u8 *gRoomEspIds_Stage5[] = {
    gRoomEspIds_Room500,
    gRoomEspIds_Room501,
    gRoomEspIds_Room502,
    gRoomEspIds_Room503,
    gRoomEspIds_Room504,
    gRoomEspIds_Room505,
    NULL,
    gRoomEspIds_Room507,
    gRoomEspIds_Room508,
    NULL,
    NULL,
    NULL,
};

u8 *gRoomEspIds_Stage6[] = {
    NULL,
    gRoomEspIds_Room601,
    gRoomEspIds_Room602,
    gRoomEspIds_Room603,
    gRoomEspIds_Room604,
    gRoomEspIds_Room605,
    gRoomEspIds_Room606,
    NULL,
    NULL,
    gRoomEspIds_Room609,
    gRoomEspIds_Room60A,
    gRoomEspIds_Room60B,
    gRoomEspIds_Room60C,
    gRoomEspIds_Room60D,
    gRoomEspIds_Room60E,
    gRoomEspIds_Room60F,
    gRoomEspIds_Room610,
    gRoomEspIds_Room611,
    gRoomEspIds_Room612,
    gRoomEspIds_Room613,
    gRoomEspIds_Room614,
    gRoomEspIds_Room615,
    gRoomEspIds_Room616,
    gRoomEspIds_Room617,
};

u8 *gRoomEspIds_Stage7[] = {
    gRoomEspIds_Room700,
    gRoomEspIds_Room701,
    gRoomEspIds_Room702,
    gRoomEspIds_Room703,
    gRoomEspIds_Room704,
    NULL,
    NULL,
    NULL,
};

u8 **gRoomEspIds[] = {
    gRoomEspIds_Stage1,
    gRoomEspIds_Stage2,
    gRoomEspIds_Stage3,
    gRoomEspIds_Stage4,
    gRoomEspIds_Stage5,
    gRoomEspIds_Stage6,
    gRoomEspIds_Stage7,
};

u16 gRoomPr2Files_Room100[] = {
    0x1B40, 0x1B41, 0x1B42, 0x1B43, 0x1B44, 0x1B45, 0x1B46, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room101[] = {
    0x1B47, 0x1B48, 0x1B49, 0x1B4A, 0x1B4B, 0xFFFF, 0xFFFF, 0x1B4C, 0x1B4D, 0xFFFF, 0xFFFF, 0x1B4E,
    0xFFFF, 0,
};

u16 gRoomPr2Files_Room102[] = {
    0x1B4F, 0x1B50, 0x1B51, 0x1B52, 0x1B53, 0xFFFF, 0x1B54, 0x1B55,
};

u16 gRoomPr2Files_Room103[] = {
    0x1B56, 0x1B57, 0x1B58, 0x1B59, 0x1B5A, 0xFFFF, 0x1B5B, 0x1B5C, 0x1B5D, 0x1B5E, 0x1B5F, 0x1B60,
    0x1B61, 0x1B62, 0x1B63, 0x1B64,
};

u16 gRoomPr2Files_Room104[] = {
    0x1B65, 0x1B66, 0x1B67, 0x1B68, 0x1B69, 0x1B6A, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room105[] = {
    0x1B6B, 0x1B6C, 0x1B6D, 0x1B6E, 0x1B6F, 0xFFFF, 0x1B70, 0,
};

u16 gRoomPr2Files_Room106[] = {
    0x1B71, 0x1B72, 0x1B73, 0x1B74, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room107[] = {
    0xFFFF, 0x1B75, 0x1B76, 0x1B77, 0xFFFF, 0xFFFF, 0xFFFF, 0x1B78,
};

u16 gRoomPr2Files_Room108[] = {
    0x1B79, 0x1B7A, 0x1B7B, 0x1B7C, 0x1B7D, 0x1B7E, 0xFFFF, 0xFFFF, 0x1B7F, 0x1B80, 0x1B81, 0x1B82,
    0x1B83, 0x1B84, 0x1B85, 0xFFFF,
};

u16 gRoomPr2Files_Room109[] = {
    0x1B86, 0x1B87, 0x1B88, 0x1B89, 0x1B8A, 0x1B8B, 0x1B8C, 0x1B8D, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0x1B86, 0xFFFF, 0x1B86, 0xFFFF,
};

u16 gRoomPr2Files_Room10A[] = {
    0x1B8E, 0x1B8F, 0x1B90, 0x1B91, 0xFFFF, 0xFFFF, 0x1B92, 0x1B93, 0x1B94, 0x1B95, 0x1B96, 0x1B97,
    0x1B98, 0x1B99, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room10B[] = {
    0xFFFF, 0x1B9A, 0x1B9B, 0x1B9C, 0x1B9D, 0x1B9B, 0xFFFF, 0x1B9A, 0xFFFF, 0xFFFF, 0xFFFF, 0x1B9E,
    0x1B9B, 0x1B9C, 0x1B9D, 0x1B9B,
};

u16 gRoomPr2Files_Room10C[] = {
    0x1B9F, 0x1BA0, 0x1BA1, 0x1BA2, 0xFFFF, 0x1BA3, 0x1BA4, 0x1BA5, 0x1BA6, 0xFFFF,
};

u16 gRoomPr2Files_Room10D[] = {
    0x1BA7, 0x1BA8, 0x1BA9, 0x1BAA, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room10E[] = {
    0x1BAB, 0x1BAC, 0x1BAD, 0x1BAE, 0x1BAF, 0x1BB0, 0xFFFF, 0xFFFF, 0x1BB1, 0x1BB2, 0x1BB3, 0xFFFF,
    0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room10F[] = {
    0x1BB4, 0x1BB5, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room110[] = {
    0xFFFF, 0x1BB6, 0x1BB7, 0x1BB8, 0x1BB9, 0x1BBA, 0x1BBB, 0x1BBC, 0x1BBD, 0x1BBE, 0x1BBF, 0x1BC0,
    0x1BC1, 0x1BC2, 0x1BC3, 0,
};

u16 gRoomPr2Files_Room111[] = {
    0x1BC4, 0x1BC5, 0xFFFF, 0x1BC6, 0x1BC7, 0x1BC8, 0x1BC9, 0x1BCA, 0xFFFF, 0x1BCB, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room112[] = {
    0x1BCC, 0x1BCD, 0x1BCE, 0x1BCF, 0x1BD0, 0x1BD1, 0x1BD2, 0x1BD3, 0x1BD4, 0x1BD5, 0x1BD6, 0x1BD7,
    0x1BD8, 0x1BD9, 0x1BDA, 0x1BDB,
};

u16 gRoomPr2Files_Room113[] = {
    0x1BDC, 0x1BDD, 0x1BDE, 0x1BDF, 0xFFFF, 0x1BE0, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room114[] = {
    0xFFFF, 0x1BE1, 0x1BE2, 0x1BE3, 0x1BE4, 0x1BE5, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room115[] = {
    0x1BE6, 0x1BE7, 0x1BE8, 0x1BE9, 0x1BEA, 0x1BEB, 0xFFFF, 0x1BEC, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room116[] = {
    0x1BED, 0x1BEE, 0x1BEF, 0,
};

u16 gRoomPr2Files_Room117[] = {
    0x1BF0, 0x1BF1, 0x1BF2, 0x1BF3, 0x1BF4, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room118[] = {
    0x1BF5, 0x1BF6, 0x1BF7, 0x1BF8, 0x1BF9, 0x1BFA, 0xFFFF, 0x1BFB, 0x1BFC, 0x1BFD, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room119[] = {
    0x1BFE, 0x1BFF, 0x1C00, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room11A[] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0x1C01,
};

u16 gRoomPr2Files_Room11B[] = {
    0x1C02, 0x1C03, 0x1C04, 0x1C05, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room11C[] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1C06, 0xFFFF, 0x1C07, 0xFFFF, 0xFFFF,
    0xFFFF, 0,
};

u16 gRoomPr2Files_Room11D[] = {
    0x1C08, 0x1C09, 0x1C0A, 0x1C0B, 0x1C0C, 0x1C0D, 0x1C0E, 0x1C0F, 0x1C10, 0x1C11, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room200[] = {
    0x1C12, 0x1C13, 0x1C14, 0x1C15, 0x1C16, 0x1C17, 0x1C18, 0x1C19, 0x1C1A, 0x1C1B, 0x1C1C, 0xFFFF,
    0xFFFF, 0xFFFF, 0x1C1D, 0xFFFF,
};

u16 gRoomPr2Files_Room201[] = {
    0x1C1E, 0x1C1F, 0x1C20, 0xFFFF, 0x1C21, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room202[] = {
    0x1C22, 0x1C23, 0x1C24, 0x1C25, 0x1C26, 0x1C27, 0x1C28, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room203[] = {
    0x1C29, 0x1C2A, 0x1C2B, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room204[] = {
    0xFFFF, 0x1C2C, 0x1C2D, 0x1C2E, 0x1C2F, 0x1C30, 0x1C31, 0xFFFF, 0x1C32, 0x1C33,
};

u16 gRoomPr2Files_Room205[] = {
    0x1C34, 0x1C35, 0x1C36, 0x1C37, 0x1C38, 0x1C39, 0x1C3A, 0x1C3B, 0xFFFF, 0x1C3C, 0x1C3D, 0,
};

u16 gRoomPr2Files_Room206[] = {
    0x1C3E, 0x1C3F, 0x1C40, 0x1C41, 0x1C42, 0x1C43, 0x1C44, 0xFFFF, 0xFFFF, 0x1C45, 0x1C46, 0x1C47,
    0xFFFF, 0,
};

u16 gRoomPr2Files_Room207[] = {
    0x1C48, 0x1C49, 0x1C4A, 0x1C4B, 0x1C4C, 0xFFFF,
};

u16 gRoomPr2Files_Room208[] = {
    0x1C4D, 0x1C4E, 0x1C4F, 0x1C50, 0x1C51, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room209[] = {
    0x1C52, 0x1C53, 0xFFFF, 0x1C54, 0xFFFF, 0xFFFF, 0xFFFF, 0x1C55,
};

u16 gRoomPr2Files_Room20A[] = {
    0xFFFF, 0x1C56, 0x1C57, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room20B[] = {
    0x1C58, 0x1C59, 0xFFFF, 0x1C5A, 0x1C5B, 0x1C5C, 0x1C5D, 0x1C5E, 0x1C5F, 0xFFFF, 0x1C60, 0x1C61,
    0x1C62, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room20C[] = {
    0xFFFF, 0xFFFF, 0x1C63, 0x1C64, 0x1C65, 0x1C66, 0x1C67, 0xFFFF, 0x1C68, 0x1C69, 0x1C6A, 0xFFFF,
};

u16 gRoomPr2Files_Room20D[] = {
    0x1C6B, 0x1C6C, 0x1C6D, 0xFFFF, 0x1C6E, 0x1C6D, 0x1C6F, 0x1C70,
};

u16 gRoomPr2Files_Room20E[] = {
    0x1C71, 0x1C72, 0x1C73, 0x1C74, 0x1C75, 0x1C76, 0x1C77, 0,
};

u16 gRoomPr2Files_Room20F[] = {
    0x1C78, 0x1C79, 0x1C7A, 0x1C7B, 0x1C7C, 0x1C7D, 0x1C7E, 0x1C7F, 0x1C80, 0,
};

u16 gRoomPr2Files_Room210[] = {
    0x1C81, 0x1C82, 0x1C83, 0x1C84, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room211[] = {
    0xFFFF, 0x1C85, 0x1C86, 0x1C87, 0x1C88, 0x1C89, 0x1C8A, 0x1C8B, 0x1C8C, 0x1C8D, 0x1C8E, 0xFFFF,
    0xFFFF, 0,
};

u16 gRoomPr2Files_Room212[] = {
    0xFFFF, 0x1C8F, 0x1C90, 0x1C91, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room213[] = {
    0x1C92, 0x1C93, 0x1C94, 0x1C95, 0x1C96, 0x1C97, 0xFFFF, 0x1C98, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room214[] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room215[] = {
    0x1C99, 0x1C9A, 0x1C9B, 0xFFFF, 0x1C9C, 0x1C9D, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room216[] = {
    0xFFFF, 0x1C9E, 0x1C9F, 0x1CA0, 0x1CA1, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room219[] = {
    0xFFFF, 0x1CA2, 0x1CA3, 0x1CA4, 0x1CA5, 0x1CA6, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room21A[] = {
    0x1CA7, 0x1CA8, 0x1CA9, 0x1CAA, 0x1CAB, 0x1CAC, 0x1CAD, 0x1CAE,
};

u16 gRoomPr2Files_Room21B[] = {
    0x1CAF, 0x1CB0, 0x1CB1, 0x1CB2, 0x1CB3, 0x1CB4, 0xFFFF, 0x1CB5, 0x1CB6, 0x1CB7, 0x1CB8, 0x1CB9,
    0xFFFF, 0x1CBA, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room300[] = {
    0x1CBB, 0x1CBC, 0x1CBD, 0x1CBE, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1CBF, 0x1CC0, 0x1CC1,
};

u16 gRoomPr2Files_Room301[] = {
    0x1CC2, 0x1CC3, 0x1CC4, 0x1CC5, 0x1CC6, 0x1CC7, 0x1CC8, 0x1CC9, 0x1CCA, 0x1CCB, 0xFFFF, 0x1CCC,
    0x1CCD, 0xFFFF, 0x1CCE, 0,
};

u16 gRoomPr2Files_Room302[] = {
    0xFFFF, 0x1CCF, 0x1CD0, 0x1CD1, 0x1CD2, 0x1CD3,
};

u16 gRoomPr2Files_Room303[] = {
    0x1CD4, 0x1CD5, 0x1CD6, 0x1CD7, 0x1CD8, 0x1CD9, 0x1CDA, 0x1CDB, 0x1CDC, 0xFFFF,
};

u16 gRoomPr2Files_Room304[] = {
    0x1CDD, 0x1CDE, 0x1CDF, 0xFFFF, 0xFFFF, 0x1CE0, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room305[] = {
    0x1CE1, 0x1CE2, 0x1CE3, 0x1CE4, 0x1CE5, 0x1CE6,
};

u16 gRoomPr2Files_Room306[] = {
    0x1CE7, 0x1CE8, 0x1CE9, 0x1CEA, 0xFFFF, 0x1CEB, 0x1CEC, 0x1CED, 0x1CEE, 0x1CEF,
};

u16 gRoomPr2Files_Room307[] = {
    0xFFFF, 0x1CF0, 0x1CF1, 0x1CF2, 0x1CF3, 0x1CF4, 0x1CF5, 0xFFFF, 0x1CF6, 0x1CF7,
};

u16 gRoomPr2Files_Room308[] = {
    0xFFFF, 0x1CF8, 0x1CF9, 0x1CFA, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room309[] = {
    0x1CFB, 0x1CFC, 0x1CFD, 0x1CFE, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room30A[] = {
    0x1CFF, 0xFFFF, 0x1D00, 0x1D01, 0x1D02, 0x1D03, 0x1D04, 0x1D05,
};

u16 gRoomPr2Files_Room30B[] = {
    0x1D06, 0xFFFF, 0x1D07, 0x1D08, 0xFFFF, 0x1D09, 0x1D0A, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room30C[] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room30D[] = {
    0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room400[] = {
    0x1D0B, 0x1D0C, 0x1D0D, 0x1D0E, 0xFFFF, 0x1D0F, 0xFFFF, 0x1D10, 0xFFFF, 0xFFFF, 0x1D11, 0,
};

u16 gRoomPr2Files_Room401[] = {
    0x1D12, 0x1D13, 0x1D14, 0x1D15, 0x1D16, 0x1D17, 0x1D18, 0x1D19, 0x1D1A, 0x1D1B, 0x1D1C, 0,
};

u16 gRoomPr2Files_Room402[] = {
    0xFFFF, 0x1D1D, 0x1D1E, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room403[] = {
    0x1D1F, 0x1D20, 0x1D21, 0x1D22, 0x1D23, 0x1D24, 0x1D25, 0x1D26, 0x1D27, 0x1D28, 0x1D29, 0x1D2A,
    0xFFFF, 0x1D2B, 0x1D2C, 0,
};

u16 gRoomPr2Files_Room404[] = {
    0xFFFF, 0x1D2D, 0xFFFF, 0xFFFF, 0x1D2E, 0xFFFF, 0xFFFF, 0xFFFF, 0x1D2F, 0x1D30, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room405[] = {
    0xFFFF, 0xFFFF, 0x1D31, 0xFFFF, 0x1D32, 0x1D33, 0xFFFF, 0x1D34, 0xFFFF, 0x1D35,
};

u16 gRoomPr2Files_Room407[] = {
    0x1D36, 0x1D37, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1D38, 0,
};

u16 gRoomPr2Files_Room408[] = {
    0x1D39, 0x1D3A, 0x1D3B, 0x1D3C, 0x1D3D, 0x1D3E, 0x1D3F, 0x1D40, 0x1D41, 0x1D42, 0x1D43, 0x1D44,
    0xFFFF, 0x1D45, 0x1D46, 0x1D47,
};

u16 gRoomPr2Files_Room409[] = {
    0x1D48, 0x1D49, 0x1D4A, 0x1D4B, 0x1D4C, 0x1D4D, 0xFFFF, 0x1D4E, 0x1D4F, 0xFFFF, 0x1D50, 0xFFFF,
    0xFFFF, 0x1D51, 0x1D52, 0xFFFF,
};

u16 gRoomPr2Files_Room40A[] = {
    0x1D53, 0x1D54, 0x1D55, 0x1D56, 0x1D57, 0x1D58, 0x1D59, 0x1D5A, 0xFFFF, 0x1D5B, 0x1D5C, 0x1D5D,
    0xFFFF, 0x1D59, 0x1D5A, 0,
};

u16 gRoomPr2Files_Room40B[] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room40C[] = {
    0x1D5E, 0x1D5F, 0x1D60, 0x1D61,
};

u16 gRoomPr2Files_Room40D[] = {
    0x1D62, 0x1D63, 0x1D64, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room40E[] = {
    0x1D65, 0x1D66, 0x1D67, 0x1D6A, 0x1D68, 0x1D69, 0x1D66, 0x1D67, 0x1D6A, 0x1D68, 0x1D69, 0x1D6B,
    0x1D68, 0x1D6C, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room40F[] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room410[] = {
    0x1D6D, 0x1D6E, 0x1D6F, 0x1D70, 0x1D71, 0x1D72, 0x1D73, 0xFFFF,
};

u16 gRoomPr2Files_Room500[] = {
    0x1D74, 0x1D75, 0x1D76, 0x1D76, 0x1D76, 0x1D76, 0x1D77, 0x1D78, 0xFFFF, 0x1D6B,
};

u16 gRoomPr2Files_Room501[] = {
    0x1D79, 0x1D7A, 0x1D7B, 0xFFFF, 0x1D7C, 0x1D7D, 0x1D7B, 0xFFFF, 0x1D7E, 0xFFFF, 0xFFFF, 0x1D7F,
    0x1D7F, 0,
};

u16 gRoomPr2Files_Room502[] = {
    0xFFFF, 0x1D80, 0x1D81, 0x1D82, 0x1D83, 0xFFFF, 0x1D84, 0xFFFF, 0xFFFF, 0x1D80, 0x1D81, 0xFFFF,
    0x1D82, 0,
};

u16 gRoomPr2Files_Room503[] = {
    0x1D85, 0x1D86, 0x1D87, 0,
};

u16 gRoomPr2Files_Room504[] = {
    0x1D88, 0x1D89, 0x1D8A, 0x1D8B, 0x1D8C, 0x1D8D, 0x1D8E, 0x1D8F, 0xFFFF, 0x1D90,
};

u16 gRoomPr2Files_Room505[] = {
    0x1D91, 0x1D92, 0xFFFF, 0x1D93, 0x1D94, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1D95,
    0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room506[] = {
    0xFFFF, 0x1D96, 0x1D97, 0x1D98, 0x1D99, 0x1D9A, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room507[] = {
    0x1D9B, 0x1D9C, 0x1D9D, 0x1D9E, 0x1D9F, 0x1DA0, 0x1DA1, 0x1DA2, 0x1DA3, 0,
};

u16 gRoomPr2Files_Room508[] = {
    0xFFFF, 0x1DA4, 0x1DA5, 0x1DA6, 0x1DA7, 0xFFFF, 0xFFFF, 0x1DA8, 0xFFFF, 0xFFFF, 0x1DA5, 0x1DA6,
    0xFFFF, 0,
};

u16 gRoomPr2Files_Room509[] = {
    0x1DA9, 0x1DAA, 0x1DAB, 0x1DAC, 0x1DAD, 0x1D8F, 0x1DAE, 0xFFFF, 0x1DAF, 0,
};

u16 gRoomPr2Files_Room600[] = {
    0x1DB0, 0x1DB1, 0x1DB2, 0x1DB3, 0x1DB4, 0x1D8F, 0x1DB5, 0x1DB6, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room601[] = {
    0x1DB7, 0x1DB8, 0x1DB9, 0x1DBA, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room602[] = {
    0xFFFF, 0xFFFF, 0x1DBB, 0x1DBC, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room603[] = {
    0xFFFF, 0x1DBD, 0x1DBE, 0x1DBF, 0x1DC0, 0x1DC1, 0x1DC2, 0x1DC3, 0x1DC4, 0x1DC5, 0x1DC6, 0x1DC7,
    0xFFFF, 0xFFFF, 0xFFFF, 0x1DC8,
};

u16 gRoomPr2Files_Room604[] = {
    0x1DC9, 0x1DCA, 0x1DCB, 0x1DCC, 0x1DCD, 0xFFFF, 0x1DCE, 0x1DCF, 0xFFFF, 0xFFFF, 0x1DD0, 0x1DD1,
    0x1DD2, 0x1DD3, 0x1DD4, 0x1DD5,
};

u16 gRoomPr2Files_Room605[] = {
    0x1DD6, 0x1DD7, 0x1DD8, 0x1DD9, 0x1DDA, 0x1DDB, 0x1DDC, 0x1DDD, 0x1DD5, 0x1DDE,
};

u16 gRoomPr2Files_Room606[] = {
    0x1DDF, 0x1DE0, 0x1DE1, 0x1DE2, 0xFFFF, 0x1DE3, 0xFFFF, 0xFFFF, 0x1DE4, 0xFFFF,
};

u16 gRoomPr2Files_Room607[] = {
    0x1DE5, 0x1DE6, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1DE7, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room608[] = {
    0x1DE8, 0x1DE9, 0x1DEA, 0xFFFF, 0x1DE9, 0x1DEA, 0xFFFF, 0x1DEB, 0x1DEC, 0x1DED, 0x1DEE, 0x1DEF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room609[] = {
    0x1DF0, 0x1DF1, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room60A[] = {
    0x1DF2, 0x1DF3, 0x1DF4, 0,
};

u16 gRoomPr2Files_Room60B[] = {
    0xFFFF, 0x1DF5, 0x1DF6, 0xFFFF, 0xFFFF, 0x1DF7, 0xFFFF, 0x1DF7, 0x1DF8, 0,
};

u16 gRoomPr2Files_Room60C[] = {
    0xFFFF, 0x1DF9, 0x1DFA, 0x1DFB, 0xFFFF, 0x1DFC, 0xFFFF, 0x1DFC, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room60D[] = {
    0xFFFF, 0x1DFD, 0x1DFE, 0x1DFF, 0x1E00, 0xFFFF,
};

u16 gRoomPr2Files_Room60E[] = {
    0x1E01, 0x1E02,
};

u16 gRoomPr2Files_Room60F[] = {
    0xFFFF, 0xFFFF, 0x1E03, 0x1E04, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room610[] = {
    0xFFFF, 0x1E05, 0x1E06, 0xFFFF, 0xFFFF, 0xFFFF, 0x1E05, 0x1E06, 0xFFFF, 0x1E05, 0x1E06, 0,
};

u16 gRoomPr2Files_Room611[] = {
    0x1E07, 0x1DE9, 0x1DEA, 0x1E08, 0x1DE9, 0x1DEA, 0x1E09, 0x1DEB, 0x1DEC, 0x1DED, 0x1DEE, 0x1DEF,
    0xFFFF, 0xFFFF, 0x1E0A, 0xFFFF,
};

u16 gRoomPr2Files_Room612[] = {
    0x1E0B, 0x1E0C, 0x1E0D, 0x1E0E, 0x1E0F, 0x1E10, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x1E11, 0x1E11,
};

u16 gRoomPr2Files_Room613[] = {
    0x1E12, 0x1E13, 0x1E14, 0x1E15, 0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 gRoomPr2Files_Room614[] = {
    0xFFFF, 0xFFFF, 0x1E16, 0x1E17, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room615[] = {
    0x1E18, 0x1E19, 0x1E1A, 0x1E1B, 0x1E1C, 0x1E1D, 0x1E1E, 0x1E1F, 0x1E20, 0x1E21, 0x1E22, 0x1E23,
    0x1E24, 0xFFFF,
};

u16 gRoomPr2Files_Room616[] = {
    0xFFFF, 0x1E25, 0x1E26, 0x1E27, 0x1E28, 0xFFFF, 0xFFFF, 0x1E29, 0x1E2A, 0xFFFF, 0xFFFF, 0x1E2B,
};

u16 gRoomPr2Files_Room617[] = {
    0x1E2C, 0x1E2D, 0x1E2E, 0x1E2F, 0x1E30, 0x1E31, 0x1E32, 0x1E33, 0x1E34, 0x1E35, 0x1E36, 0x1E37,
    0xFFFF, 0x1E38, 0x1E39, 0x1E3A,
};

u16 gRoomPr2Files_Room700[] = {
    0x1E3B, 0x1E3C, 0x1E3D, 0x1E3E, 0xFFFF, 0xFFFF, 0x1E3F, 0x1E40, 0x1E41, 0xFFFF,
};

u16 gRoomPr2Files_Room701[] = {
    0x1E42, 0x1E43, 0x1E44, 0x1E45, 0x1E46, 0x1E47, 0x1E48, 0x1E49, 0x1E4A, 0x1E4B, 0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room702[] = {
    0xFFFF, 0x1E4C, 0x1E4D, 0x1E4E, 0x1E4F, 0x1E50, 0xFFFF, 0x1E51, 0xFFFF, 0xFFFF, 0xFFFF, 0x1E52,
    0xFFFF, 0x1E53, 0x1E54, 0xFFFF,
};

u16 gRoomPr2Files_Room703[] = {
    0xFFFF, 0x1E55, 0x1E56, 0x1E57, 0x1E58, 0x1E59, 0x1E5A, 0x1E5A, 0x1E5B, 0xFFFF, 0x1E5C, 0x1E5D,
    0xFFFF, 0xFFFF,
};

u16 gRoomPr2Files_Room704[] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0x1E5E, 0x1E5F, 0x1E60, 0x1E61, 0xFFFF, 0x1E62, 0x1E63, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0,
};

u16 *gRoomPr2Files_Stage1[] = {
    gRoomPr2Files_Room100,
    gRoomPr2Files_Room101,
    gRoomPr2Files_Room102,
    gRoomPr2Files_Room103,
    gRoomPr2Files_Room104,
    gRoomPr2Files_Room105,
    gRoomPr2Files_Room106,
    gRoomPr2Files_Room107,
    gRoomPr2Files_Room108,
    gRoomPr2Files_Room109,
    gRoomPr2Files_Room10A,
    gRoomPr2Files_Room10B,
    gRoomPr2Files_Room10C,
    gRoomPr2Files_Room10D,
    gRoomPr2Files_Room10E,
    gRoomPr2Files_Room10F,
    gRoomPr2Files_Room110,
    gRoomPr2Files_Room111,
    gRoomPr2Files_Room112,
    gRoomPr2Files_Room113,
    gRoomPr2Files_Room114,
    gRoomPr2Files_Room115,
    gRoomPr2Files_Room116,
    gRoomPr2Files_Room117,
    gRoomPr2Files_Room118,
    gRoomPr2Files_Room119,
    gRoomPr2Files_Room11A,
    gRoomPr2Files_Room11B,
    gRoomPr2Files_Room11C,
    gRoomPr2Files_Room11D,
};

u16 *gRoomPr2Files_Stage2[] = {
    gRoomPr2Files_Room200,
    gRoomPr2Files_Room201,
    gRoomPr2Files_Room202,
    gRoomPr2Files_Room203,
    gRoomPr2Files_Room204,
    gRoomPr2Files_Room205,
    gRoomPr2Files_Room206,
    gRoomPr2Files_Room207,
    gRoomPr2Files_Room208,
    gRoomPr2Files_Room209,
    gRoomPr2Files_Room20A,
    gRoomPr2Files_Room20B,
    gRoomPr2Files_Room20C,
    gRoomPr2Files_Room20D,
    gRoomPr2Files_Room20E,
    gRoomPr2Files_Room20F,
    gRoomPr2Files_Room210,
    gRoomPr2Files_Room211,
    gRoomPr2Files_Room212,
    gRoomPr2Files_Room213,
    gRoomPr2Files_Room214,
    gRoomPr2Files_Room215,
    gRoomPr2Files_Room216,
    (void *) -1,
    (void *) -1,
    gRoomPr2Files_Room219,
    gRoomPr2Files_Room21A,
    gRoomPr2Files_Room21B,
};

u16 *gRoomPr2Files_Stage3[] = {
    gRoomPr2Files_Room300,
    gRoomPr2Files_Room301,
    gRoomPr2Files_Room302,
    gRoomPr2Files_Room303,
    gRoomPr2Files_Room304,
    gRoomPr2Files_Room305,
    gRoomPr2Files_Room306,
    gRoomPr2Files_Room307,
    gRoomPr2Files_Room308,
    gRoomPr2Files_Room309,
    gRoomPr2Files_Room30A,
    gRoomPr2Files_Room30B,
    gRoomPr2Files_Room30C,
    gRoomPr2Files_Room30D,
    (void *) -1,
    (void *) -1,
};

u16 *gRoomPr2Files_Stage4[] = {
    gRoomPr2Files_Room400,
    gRoomPr2Files_Room401,
    gRoomPr2Files_Room402,
    gRoomPr2Files_Room403,
    gRoomPr2Files_Room404,
    gRoomPr2Files_Room405,
    (void *) -1,
    gRoomPr2Files_Room407,
    gRoomPr2Files_Room408,
    gRoomPr2Files_Room409,
    gRoomPr2Files_Room40A,
    gRoomPr2Files_Room40B,
    gRoomPr2Files_Room40C,
    gRoomPr2Files_Room40D,
    gRoomPr2Files_Room40E,
    gRoomPr2Files_Room40F,
    gRoomPr2Files_Room410,
    (void *) -1,
    (void *) -1,
    (void *) -1,
};

u16 *gRoomPr2Files_Stage5[] = {
    gRoomPr2Files_Room500,
    gRoomPr2Files_Room501,
    gRoomPr2Files_Room502,
    gRoomPr2Files_Room503,
    gRoomPr2Files_Room504,
    gRoomPr2Files_Room505,
    gRoomPr2Files_Room506,
    gRoomPr2Files_Room507,
    gRoomPr2Files_Room508,
    gRoomPr2Files_Room509,
    (void *) -1,
    (void *) -1,
};

u16 *gRoomPr2Files_Stage6[] = {
    gRoomPr2Files_Room600,
    gRoomPr2Files_Room601,
    gRoomPr2Files_Room602,
    gRoomPr2Files_Room603,
    gRoomPr2Files_Room604,
    gRoomPr2Files_Room605,
    gRoomPr2Files_Room606,
    gRoomPr2Files_Room607,
    gRoomPr2Files_Room608,
    gRoomPr2Files_Room609,
    gRoomPr2Files_Room60A,
    gRoomPr2Files_Room60B,
    gRoomPr2Files_Room60C,
    gRoomPr2Files_Room60D,
    gRoomPr2Files_Room60E,
    gRoomPr2Files_Room60F,
    gRoomPr2Files_Room610,
    gRoomPr2Files_Room611,
    gRoomPr2Files_Room612,
    gRoomPr2Files_Room613,
    gRoomPr2Files_Room614,
    gRoomPr2Files_Room615,
    gRoomPr2Files_Room616,
    gRoomPr2Files_Room617,
};

u16 *gRoomPr2Files_Stage7[] = {
    gRoomPr2Files_Room700,
    gRoomPr2Files_Room701,
    gRoomPr2Files_Room702,
    gRoomPr2Files_Room703,
    gRoomPr2Files_Room704,
    (void *) -1,
    (void *) -1,
    (void *) -1,
};

u16 **gRoomPr2Files[] = {
    gRoomPr2Files_Stage1,
    gRoomPr2Files_Stage2,
    gRoomPr2Files_Stage3,
    gRoomPr2Files_Stage4,
    gRoomPr2Files_Stage5,
    gRoomPr2Files_Stage6,
    gRoomPr2Files_Stage7,
};

u16 gRoomEdtFiles_Stage1[] = {
    0x6DC, 0x6DD, 0x6DE, 0x6DF, 0x6E0, 0x6E1, 0x6E2, 0x6E3, 0x6E4, 0x6E5, 0x6E6, 0x6E7,
    0x6E8, 0x6E9, 0x6EA, 0x6EB, 0x6EC, 0x6ED, 0x6EE, 0x6EF, 0x6F0, 0x6F1, 0x6F2, 0x6F3,
    0x6F4, 0x6F5, 0x6F6, 0x6F7, 0x6F8, 0,
};

u16 gRoomEdtFiles_Stage2[] = {
    0x6F9, 0x6FA, 0x6FB, 0x6FC, 0x6FD, 0x6FE, 0x6FF, 0x700, 0x701, 0x702, 0x703, 0x704,
    0x705, 0x706, 0x707, 0x708, 0x709, 0x70A, 0x70B, 0x70C, 0x70D, 0x70E, 0x70F, 0x70F,
    0x70F, 0x710, 0x711, 0x712,
};

u16 gRoomEdtFiles_Stage3[] = {
    0x713, 0x714, 0x715, 0x716, 0x717, 0x718, 0x719, 0x71A, 0x71B, 0x71C, 0x71D, 0x71E,
    0x71F, 0x720,
};

u16 gRoomEdtFiles_Stage4[] = {
    0x721, 0x722, 0x723, 0x724, 0x725, 0x726, 0x726, 0x727, 0x728, 0x729, 0x72A, 0x72B,
    0x72C, 0x72D, 0x72E, 0x72F, 0x730, 0,
};

u16 gRoomEdtFiles_Stage5[] = {
    0x731, 0x732, 0x733, 0x734, 0x735, 0x736, 0x737, 0x738, 0x739, 0x73A,
};

u16 gRoomEdtFiles_Stage6[] = {
    0x73B, 0x73C, 0x73D, 0x73E, 0x73F, 0x740, 0x741, 0x742, 0x743, 0x744, 0x745, 0x746,
    0x747, 0x748, 0x749, 0x74A, 0x74B, 0x74C, 0x74D, 0x74E, 0x74F, 0x750, 0x751, 0x752,
};

u16 gRoomEdtFiles_Stage7[] = {
    0x753, 0x754, 0x755, 0x756, 0x757, 0,
};

u16 gRoomEdtFiles_Stage8[] = {
    0x758, 0,
};

u16 *gRoomEdtFiles[] = {
    gRoomEdtFiles_Stage1,
    gRoomEdtFiles_Stage2,
    gRoomEdtFiles_Stage3,
    gRoomEdtFiles_Stage4,
    gRoomEdtFiles_Stage5,
    gRoomEdtFiles_Stage6,
    gRoomEdtFiles_Stage7,
    gRoomEdtFiles_Stage8,
};

u8 gRoomReverbs_Stage1[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
};

u8 gRoomReverbs_Stage2[] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u8 gRoomReverbs_Stage3[] = {
    0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
};

u8 gRoomReverbs_Stage4[] = {
    1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1,
    1, 0, 0, 0,
};

u8 gRoomReverbs_Stage5[12] = { 0 };

u8 gRoomReverbs_Stage6[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

u8 gRoomReverbs_Stage7[8] = { 0 };

u8 *gRoomReverbs[] = {
    gRoomReverbs_Stage1,
    gRoomReverbs_Stage2,
    gRoomReverbs_Stage3,
    gRoomReverbs_Stage4,
    gRoomReverbs_Stage5,
    gRoomReverbs_Stage6,
    gRoomReverbs_Stage7,
};

s32 gRoomHeapLeft = 0;

u16 gEspTexFiles[] = {
    0x1E67, 0x1E68, 0x1E69, 0x1E6A, 0x1E6A, 0x1E6B, 0x1E6C, 0x1E6D, 0x1E6E, 0x1E6F, 0x1E70, 0x1E71,
    0x1E72, 0x1E73, 0x1E74, 0x1E75, 0x1E76, 0x1E77, 0x1E78, 0x1E79, 0x1E7A, 0x1E7B, 0x1E7C, 0x1E7D,
    0x1E7E, 0x1E7F, 0x1E80, 0xFFFF, 0x1E81, 0x1E82, 0x1E83, 0x1E84, 0x1E85, 0x1E86, 0x1E87, 0x1E88,
    0x1E89, 0xFFFF, 0x1E8A, 0x1E8B, 0x1E8C, 0x1E8D, 0x1E8E, 0x1E8F, 0x1E90, 0x1E91, 0xFFFF, 0x1E92,
    0x1E93, 0,
};

s32 gRoomHeapLeftMin = 2147483647;

u8 gLoadTraceSteps[25];
u8 gLoadTraceDepth;

/* Loads the room: the player's change of character, then each of the room's files in turn, each with a
   default when the file is missing. gLoadTraceSteps counts the steps, one level per nested load.
   Size is the file's number for three of them (in the call itself: 180 instructions differ), then the size
   read. Each model loop keeps the last model id and reuses that model; it keeps a last anim id too but never
   updates it, so that test never holds and every texture grid loads again. */
void Set_room(void) {
    Global *pG = &G;
    ENEMY_WORK *pEm = (ENEMY_WORK *)&pG->Player;
    u8 *pos;
    u32 i;
    s32 j;
    s32 c;
    s32 Size;
    s32 left;
    VCUT *vcut;
    RCUT *rec;
    ENEMY_WORK **ppEm;
    u32 kind;
    s32 *last_files;
    s32 *last_handles;
    u16 last_id;
    u16 last_anim;
    ModelHeader *last_model;
    u16 *ids;

    gLoadTraceDepth = 0;
    gLoadTraceSteps[0] = 0;
    gLoadTraceSteps[1] = 0;
    gLoadTraceSteps[2] = 0;
    gLoadTraceSteps[3] = 0;
    gLoadTraceSteps[4] = 0;
    gLoadTraceSteps[5] = 0;
    gLoadTraceSteps[0] = 1;
    pG->Rbj_set_flg = 0;
    pEm->pOn_om = NULL;
    gLoadTraceSteps[0] = 2;
    pG->Status_flg &= STATUS_KEPT;
    pEm->Status_flg &= 0xF9FF;
    tex_entries_free_range((u8 *)gRoomHeap, (u8 *)(gRoomHeap + 0xAF800), "room");
    gTexColourChangeFrame = 0;
    pG->pFree_work = pG->pFree_work_head;
    pG->pRoom = (ROOM_WORK *)pG->pFree_work_head;
    gLoadTraceSteps[gLoadTraceDepth]++;
    gLoadTraceDepth++;
    if (pG->System_flg & SYS_DOOR_SCENE) {
        while (gDoorSoundsLoaded == 0) {
            Task_sleep(1);
        }
    }
    Snd_bgm_set();
    gLoadTraceDepth--;
    gLoadTraceSteps[gLoadTraceDepth]++;
    pG->ppEnemy_end = &pG->pEnemy[2];
    pG->Enemy_num = 0;
    for (i = 0x21, ppEm = &pG->pEnemy[1]; i != 0; i--) {
        *ppEm++ = (ENEMY_WORK *)pG->Em_default;
    }
    pG->Em_bin_info[0].Use = 0;
    pG->Em_bin_info[1].Use = 0;
    pG->pObj_work_end = pG->Ob_model;
    for (i = 0; i < 0x20; i++) {
        pG->Ob_model[i].Be_flg = 0;
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (pEm->Id != pG->Change_player) {
        if (pG->Change_player < 0xC) {
            if (pG->Change_player & PL_ID_CLAIRE) {
                if (Flg_ck(&pG->Zapping_flg[0], ZAPPING_FLG_CLAIRE_OUTFIT) != 0) {
                    pG->Change_player = 9;
                }
            } else {
                if (Flg_ck(&pG->Zapping_flg[0], ZAPPING_FLG_LEON_STARS_OUTFIT) != 0) {
                    pG->Change_player = 8;
                }
                if (Flg_ck(&pG->Zapping_flg[0], ZAPPING_FLG_LEON_BLACK_OUTFIT) != 0) {
                    pG->Change_player = 0xA;
                }
            }
        }
        kind = pEm->Id;
        pEm->Id = pG->Change_player;
        St_chenge_pl(pG->Change_player);
        Player_set(pEm);
        *(s32 *)&pEm->Routine_0 = 0;
        if (pG->Change_player == 0xE || pG->Change_player == 0xF) {
            pG->Pl_life = pG->Player.Life;
            pG->Pl_poison_down = pG->Player.Poison_down;
            pG->Pl_poison_timer = pG->Player.Poison_timer;
            pG->Player.Poison_down = 0;
            pG->Player.Poison_timer = 0;
            pG->Player.Life = pG->Player.Max_life;
        } else if (kind >= 0xC) {
            pG->Player.Life = pG->Pl_life;
            pG->Player.Poison_down = pG->Pl_poison_down;
            pG->Player.Poison_timer = pG->Pl_poison_timer;
        }
        St.Pl_chenge_flg = 1;
        Snd_sys_core_set(pG->Change_player, 1);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    gGameLoop.load_busy = 0;
    Task_sleep(1);
    /* both arms are alike in the game */
    if (G.System_flg & SYS_DOOR_FADE) {
        *(s16 *)&G.Ctpage = 0xD05;
    } else {
        *(s16 *)&G.Ctpage = 0xD05;
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    pos = (u8 *)pG->pFree_work;
    Memclr((s32 *)pG->pRoom, 0x19);
    pG->pRoom->pRcut = pG->pRoom->Cut;
    for (i = 0; i < 0x1E; i++) {
    }
    pG->pRoom->pRcut[i].end_flg = 0;
    gLoadTraceSteps[gLoadTraceDepth]++;
    Size = Cd_read(gRoomRidFiles[pG->Stage_no][pG->Room_no], (u8 *)pG->pRoom + 0x68, 1, "RID");
    if (Size <= 0) {
        rec = pG->pRoom->Cut;
        Memclr((s32 *)pos, 0x19);
        pG->pRoom->nCut = 0;
        Size = (s32)pos; /* the made-up room's address (a pointer of its own: 3 instructions differ) */
        while (pG->pRoom->nCut < 0x10 && ((u16 (*)[16])pG->pFree)[pG->Room_no][pG->pRoom->nCut] != 8) {
            pG->pRoom->nCut++;
        }
        ((u8 *)Size)[1] = pG->pRoom->nCut;
        for (i = 0; i < pG->pRoom->nCut; i++) {
            rec->end_flg = 0;
            rec->ViewR = 0x683C;
            for (c = 0; c < 3; c++) {
                rec->View_p[c] = 1000;
                rec->View_r[c] = 100;
            }
            rec++;
        }
        rec[-1].end_flg = 1;
        pos += (((u8 *)Size)[1] << 5) + 0x64;
    } else {
        pos += Size + 0x60;
        pG->pRoom->nCut = ((u8 *)pG->pRoom)[Size + 0x67];
    }
    for (i = 0; pG->pRoom->pRcut[i].end_flg != 1; i++) {
    }
    if (i != pG->pRoom->nCut - 1) {
        return;
    }
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    Size = Cd_read(gRoomFlrFiles[pG->Stage_no][pG->Room_no], pos, 1, "FLR");
    pG->pRoom->pFloor = (RoomFloors *)pos;
    if (Size >= 0) {
        pos += Size;
    }
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    Size = Cd_read(gRoomScaFiles[pG->Stage_no][pG->Room_no], pos, 1, "SCA");
    pG->pRoom->pSca = (SCA_DATA *)pos;
    if (Size > 0) {
        pos += Size;
    } else {
        pos += 4;
        *(s32 *)pos = 1;
        pos += 0xC;
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    Size = Cd_read(gRoomRvdFiles[pG->Stage_no][pG->Room_no], pos, 1, "RVD");
    pG->pRoom->pVcut = (VCUT *)pos;
    if (Size <= 0) {
        Size = 0;
        vcut = pG->pRoom->pVcut;
        for (i = 0; i < pG->pRoom->nCut; i++) {
            u32 b;

            for (b = 0; b < 2; b++) {
                vcut->Be_flg = VCUT_BE_ON;
                vcut->nFloor = 0xFF;
                vcut->Fcut = i;
                vcut->Tcut = b;
                vcut->Xz[0][0] = -25000;
                vcut->Xz[0][1] = -25000;
                vcut->Xz[1][0] = -25000;
                vcut->Xz[1][1] = -21000;
                vcut->Xz[2][0] = -21000;
                vcut->Xz[2][1] = -21000;
                vcut->Xz[3][0] = -21000;
                vcut->Xz[3][1] = -25000;
                vcut++;
                Size += 0x14;
            }
        }
        *(s32 *)vcut = -1;
        Size += 4;
    }
    pos += Size;
    pG->pRoom->pLight = (LIGHT_CUT_DATA *)pos;
    gLoadTraceSteps[gLoadTraceDepth]++;
    Size = gRoomLitFiles[pG->Stage_no][pG->Room_no];
    Size = Cd_read(Size, pos, 1, "LIT");
    if (Size <= 0) {
        pG->pRoom->pLight = (LIGHT_CUT_DATA *)pos;
        for (i = 0; i < pG->pRoom->nCut; i++) {
            u32 c;

            pG->pRoom->pLight[i].Mag = 1;
            for (c = 0; c < 3; c++) {
                pG->pRoom->pLight[i].Mode[c] = 1;
                pG->pRoom->pLight[i].Col[c][0] = 0x80;
                pG->pRoom->pLight[i].Col[c][1] = 0x80;
                pG->pRoom->pLight[i].Col[c][2] = 0x80;
                pG->pRoom->pLight[i].Pos[c][0] = 0x5DC;
                pG->pRoom->pLight[i].Pos[c][1] = 0x5DC;
                pG->pRoom->pLight[i].Pos[c][2] = 0x5DC;
                pG->pRoom->pLight[i].Ambient[c] = 0x3F;
                pG->pRoom->pLight[i].L[c] = 0x7D0;
            }
            pos += 0x28;
        }
    } else {
        pos += Size;
    }
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    pG->pRoom->pScdx = (s16 *)pos;
    gLoadTraceSteps[gLoadTraceDepth]++;
    Size = gRoomScdxFiles[pG->Stage_no][pG->Room_no];
    Size = Cd_read(Size, pos, 1, "SCD (X)");
    if (Size > 0) {
        pos += Size;
    } else {
        ((s32 *)pos)[0] = 0x60004;
        ((s32 *)pos)[1] = 0x10001;
        pos += 8;
    }
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    pG->pRoom->pScd = (s16 *)pos;
    Size = Cd_read(!(G.Status_flg & STATUS_CLAIRE) ? gRoomScdFiles_Leon[pG->Stage_no][pG->Room_no]
                                     : gRoomScdFiles_Claire[pG->Stage_no][pG->Room_no], pos, 1, "SCD");
    if (Size > 0) {
        pos += Size;
    } else {
        ((s32 *)pos)[0] = 0x60004;
        ((s32 *)pos)[1] = 0x10001;
        pos += 8;
    }
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    for (i = 0; i < pG->pRoom->nCut; i++) {
        s32 size;

        if (gRoomPr2Files[pG->Stage_no][pG->Room_no][i] != 0xFFFF) {
            size = Cd_read(gRoomPr2Files[pG->Stage_no][pG->Room_no][i], pos, 0x80000000, "PR2");
            pG->pRoom->pRcut[i].pSp = (s32)pos;
            Size = room_unpack_pr2(pos, size);
            pos = (u8 *)((s32)(pos + (Size + 7)) & ~7);
        } else {
            pG->pRoom->pRcut[i].pSp = -1;
        }
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    Size = gRoomBlkFiles[pG->Stage_no][pG->Room_no];
    Size = Cd_read(Size, pos, 1, "BLK");
    gLoadTraceSteps[gLoadTraceDepth]++;
    pG->pRoom->pBlock = (u16 *)pos;
    if (Size > 0) {
        pos += Size;
    }
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    if (gRoomEspIds[pG->Stage_no][pG->Room_no] != NULL) {
        pG->pRoom->pEsp_hed = (s32 *)gRoomEspIds[pG->Stage_no][pG->Room_no];
    } else {
        *(s32 *)pos = -1;
        pG->pRoom->pEsp_hed = (s32 *)pos;
        pos += 8;
    }
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    i = 0;
    while (i < 8) {
        u32 size0;
        s32 size1;
        u8 *src;
        u8 *out;
        u8 *pal;
        s32 k;

        if (gEspTexFiles[i] != 0xFFFF) {
            Size = Cd_read(gEspTexFiles[i], pos, 0x80000000, "E64");
            gEspTextures[i] = *(TexImageHeader *)pos;
            src = pos + 0x14;
            out = (u8 *)((s32)(pos + 0x1B) & ~7);
            size0 = (gEspTextures[i].width * gEspTextures[i].height) >> 1;
            gEspTextures[i].texels = out;
            size1 = gEspTextures[i].num_colors * gEspTextures[i].num_palettes * 2;
            if (src != out) {
                k = size0 + size1;
                while (k--) {
                    out[k] = src[k];
                }
            }
            pal = gEspTextures[i].texels + size0;
            out = (u8 *)((s32)(pal + 7) & ~7);
            gEspTextures[i].palettes = out;
            effect_copy_texels((u16 *)out, (u16 *)pal, gEspTextures[i].num_colors * 2, size1, i);
            pos = gEspTextures[i].palettes + size1;
        }
        if ((s32)pos & 7) {
            pos = (u8 *)((s32)(pos + 7) & ~7);
        }
        i++;
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (gRoomEspIds[pG->Stage_no][pG->Room_no] != NULL) {
        for (j = 0; j < 8; j++) {
            u32 size0;
            s32 size1;
            u8 *src;
            u8 *out;
            u8 *pal;
            s32 k;

            i = gRoomEspIds[pG->Stage_no][pG->Room_no][j];
            if (i == 0xFF) {
                break;
            }
            Size = Cd_read(gEspTexFiles[i], pos, 0x80000000, "E64");
            if (Size >= 0) {
                gEspTextures[i] = *(TexImageHeader *)pos;
                out = (u8 *)((s32)(pos + 0x1B) & ~7);
                gEspTextures[i].texels = out;
                src = pos + 0x14;
                size0 = (gEspTextures[i].width * gEspTextures[i].height) >> 1;
                size1 = gEspTextures[i].num_colors * gEspTextures[i].num_palettes * 2;
                if (src != out) {
                    k = size0 + size1;
                    while (k--) {
                        out[k] = src[k];
                    }
                }
                pal = gEspTextures[i].texels + size0;
                out = (u8 *)((s32)(pal + 7) & ~7);
                gEspTextures[i].palettes = out;
                effect_copy_texels((u16 *)out, (u16 *)pal, gEspTextures[i].num_colors * 2, size1, i);
                pos = gEspTextures[i].palettes + size1;
            }
            if ((s32)pos & 7) {
                pos = (u8 *)((s32)(pos + 7) & ~7);
            }
        }
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (gRoomMsgFiles[pG->Stage_no][pG->Room_no] != 0xFFFF) {
        Size = Cd_read(gRoomMsgFiles[pG->Stage_no][pG->Room_no], pos, 1, "MSG");
        pG->pRoom->pMessage = pos;
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (Size >= 0) {
        pos += Size;
    }
    ids = gRoomOmodelIds[(G.Status_flg >> 31) != 0][pG->Stage_no][pG->Room_no];
    pG->pRoom->nOmodel = *ids++;
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (pG->pRoom->nOmodel != 0) {
        RoomOmodel *o = (RoomOmodel *)pos;

        last_files = NULL;
        last_handles = NULL;
        last_id = 0xFFFF;
        last_anim = 0xFFFF;
        last_model = NULL;
        pG->pRoom->pOmodel = o;
        pos += pG->pRoom->nOmodel * sizeof(RoomOmodel);
        for (i = 0; i < pG->pRoom->nOmodel; i++) {
            u16 id = *ids++;
            u16 anim = *ids++;

            if (id <= 0xFFEF) {
                if (id == last_id) {
                    o->block.model = last_model;
                } else {
                    pos = (u8 *)((s32)(pos + 7) & ~7);
                    o->block.model = (ModelHeader *)pos;
                    Size = Cd_read(id, pos, 1, "OMD");
                    if (Size > 0) {
                        Mapping_tmd(o->block.model);
                        pos += Size;
                        last_id = id;
                        last_model = o->block.model;
                    } else {
                        o->block.model = NULL;
                    }
                }
            } else {
                o->block.model = NULL;
            }
            if (anim <= 0xFFEF) {
                if (anim == last_anim) {
                    o->block.tex_files = last_files;
                    o->block.tex_handles = last_handles;
                } else {
                    if (o->block.model != NULL) {
                        model_drop_tex_refs_past_grid(&o->block, anim);
                    }
                    pos = (u8 *)load_texture_grid((s32)pos, &o->block.tex_files, &o->block.tex_handles, anim,
                                                  &o->block);
                    last_files = o->block.tex_files;
                    last_handles = o->block.tex_handles;
                }
            } else {
                o->block.tex_files = NULL;
                o->block.tex_handles = NULL;
            }
            o->unused0 = 0;
            o->block.prim_color = -1;
            o++;
        }
    } else {
        pG->pRoom->pOmodel = NULL;
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    {
        u8 count;
        s32 *last_files;
        s32 *last_handles;
        u16 last_id;
        u16 last_anim;
        ModelHeader *last_model;

        ids = gRandomItemOmodelIds;
        count = *ids++;
        if (count != 0) {
            RoomOmodel *o;

            gRandomItemModels = (RoomOmodel *)pos;
            o = (RoomOmodel *)pos;
            pos += count * sizeof(RoomOmodel);
            last_files = NULL;
            last_handles = NULL;
            last_id = 0xFFFF;
            last_anim = 0xFFFF;
            last_model = NULL;
            for (i = 0; i < count; o++, i++) {
                u16 id = *ids++;
                u16 anim = *ids++;

                o->block.prim_color = -1;
                if (id <= 0xFFEF) {
                    if (id == last_id) {
                        o->block.model = last_model;
                    } else {
                        pos = (u8 *)((s32)(pos + 7) & ~7);
                        o->block.model = (ModelHeader *)pos;
                        Size = Cd_read(id, pos, 1, "OMD");
                        if (Size > 0) {
                            Mapping_tmd(o->block.model);
                            pos += Size;
                            last_id = id;
                            last_model = o->block.model;
                        } else {
                            o->block.model = NULL;
                        }
                    }
                } else {
                    o->block.model = NULL;
                }
                if (anim <= 0xFFEF) {
                    if (anim == last_anim) {
                        o->block.tex_files = last_files;
                        o->block.tex_handles = last_handles;
                    } else {
                        if (o->block.model != NULL) {
                            model_drop_tex_refs_past_grid(&o->block, anim);
                        }
                        pos = (u8 *)load_texture_grid((s32)pos, &o->block.tex_files, &o->block.tex_handles, anim,
                                                      &o->block);
                        last_files = o->block.tex_files;
                        last_handles = o->block.tex_handles;
                    }
                } else {
                    o->block.tex_files = NULL;
                    o->block.tex_handles = NULL;
                }
                o->unused0 = 0;
            }
        } else {
            gRandomItemModels = NULL;
        }
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    if ((s32)pos & 7) {
        pos = (u8 *)((s32)(pos + 7) & ~7);
    }
    pG->pRoom->pEdt0 = (u32 *)pos;
    Size = Cd_read(gRoomEdtFiles[pG->Stage_no][pG->Room_no], pos, 1, "EDT");
    pos += Size;
    pG->pFree_work = (s32)pos;
    gLoadTraceSteps[gLoadTraceDepth]++;
    room_load_anim_file();
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (!(G.System_flg & SYS_DOOR_SCENE)) {
        Cut_change(pG->Cut_no);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    Esp_init_R();
    gLoadTraceSteps[gLoadTraceDepth]++;
    pG->pRoom->Reverb_lv = gRoomReverbs[pG->Stage_no][pG->Room_no];
    Snd_sys_room_set();
    gLoadTraceSteps[gLoadTraceDepth]++;
    Sce_model_init();
    gLoadTraceSteps[gLoadTraceDepth]++;
    gLoadTraceSteps[gLoadTraceDepth]++;
    Snd_bgm_play_ck();
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (pG->pRoom->pVb0 != 0) {
        pG->pFree_work = pG->pRoom->pVb0;
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    pG->pEm = (ENEMY_WORK *)&pG->Player;
    *(s32 *)&pG->Player.Routine_0 = 0;
    Player_move((ENEMY_WORK *)&pG->Player);
    gLoadTraceSteps[gLoadTraceDepth]++;
    Sce_scheduler_set();
    gLoadTraceSteps[gLoadTraceDepth]++;
    Snd_sys_enem_set();
    gLoadTraceSteps[gLoadTraceDepth]++;
    Rbj_set();
    gLoadTraceSteps[gLoadTraceDepth]++;
    Em_set();
    gLoadTraceSteps[gLoadTraceDepth]++;
    Em_init_move();
    gLoadTraceSteps[gLoadTraceDepth]++;
    while (gGameLoop.load_busy != 0) {
        Task_sleep(1);
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    St_room_set();
    gLoadTraceSteps[gLoadTraceDepth]++;
    if (G.options & OPTION_ITEM_SEED_MASK) {
        item_randomize_room_items();
    }
    gLoadTraceSteps[gLoadTraceDepth]++;
    gRoomHeapLeft = left = gRoomHeap + 0xAF800 - pG->pFree_work;
    if (left > 0) {
        if (left < gRoomHeapLeftMin) {
            gRoomHeapLeftMin = left;
        }
    } else {
        gRoomHeapLeftMin = left;
    }
}

/* Starts a new stage: the rooms' memory begins at gRoomHeap again. */
void Set_stage(void) {
    clear_free_ptr_and_checksum();
    G.pFree_work_head = gRoomHeap;
    Task_sleep(1);
}

/* A word of record n of the room's animation file: at 0 where its data starts, at 4 where its sequences do. */
#define RBJ_WORD(n, ofs) (*(s32 *)((n) * 8 + (s32)pG->pRoom->pRbj + (ofs) + pG->pRoom->pRbj[0]))

/* Compacts the room's animation file (ROOM_WORK.pRbj): [0] is the offset of its table of 8-byte records, [1]
   their count. The records whose bit in Rbj_set_flg is set, from the top bit down, are dropped, the rest and
   their data move down. */
void Replace_rdt(void) {
    Global *pG = &G;
    u32 i;
    u32 nRbj_old;
    u32 Now_head;
    u32 Move_size;
    u32 Move_ofs;
    u32 nRbj;

    i = 0;
    if (pG->pRoom->pRbj != 0) {
        nRbj = 0;
        nRbj_old = pG->pRoom->pRbj[1];
        Now_head = *(s32 *)((s32)pG->pRoom->pRbj + pG->pRoom->pRbj[0]);
        for (; i < nRbj_old; i++) {
            s32 *pOfs_tbl;
            u32 Ofs;

            Move_size = pG->pRoom->pRbj[0];
            pOfs_tbl = (s32 *)(i * 8 + (s32)pG->pRoom->pRbj + Move_size);
            Ofs = pOfs_tbl[0];
            if (pG->Rbj_set_flg >= 0) {
                if (Now_head != Ofs) {
                    if (i == nRbj_old - 1) {
                        Move_size -= Ofs;
                    } else {
                        Move_size = pOfs_tbl[3] - Ofs;
                    }
                    Memcpy((u8 *)pG->pRoom->pRbj + Now_head, (u8 *)pG->pRoom->pRbj + Ofs, Move_size);
                    Move_ofs = Ofs - Now_head;
                    RBJ_WORD(nRbj, 0) = RBJ_WORD(i, 0) - Move_ofs;
                    RBJ_WORD(nRbj, 4) = RBJ_WORD(i, 4) - Move_ofs;
                }
                if (i != nRbj_old - 1) {
                    Now_head += RBJ_WORD(i + 1, 0) - Ofs;
                } else {
                    Now_head += pG->pRoom->pRbj[0] - Ofs;
                }
                nRbj++;
            }
            pG->Rbj_set_flg <<= 1;
        }
        Memcpy((u8 *)pG->pRoom->pRbj + Now_head, (u8 *)pG->pRoom->pRbj + pG->pRoom->pRbj[0], nRbj * 8);
        pG->pRoom->pRbj[0] = Now_head;
        pG->pRoom->pRbj[1] = nRbj;
        Snd_sys_pset();
    }
}

/* Runs every live object's routine, with EM_TYPE_STOPPED taken off for the call and put back after it, and a second
   time, with the routine and the animation Timer0 names, when that is set. */
void Em_init_move(void) {
    u32 D2;
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pEm;
    u32 D1;
    u32 D0;

    if (G.Stop_flg & STOP_ENEMIES) {
        G.Stop_flg &= ~STOP_ENEMIES;
        D2 = 1;
    } else {
        D2 = 0;
    }
    for (ppEm = &G.pEnemy[1]; ppEm != G.ppEnemy_end; ppEm++) {
        pEm = *ppEm;
        G.pEm = pEm;
        if (pEm->Be_flg & EM_BE_ACTIVE) {
            D1 = pEm->Timer0;
            D0 = pEm->Type & EM_TYPE_STOPPED;
            pEm->Type &= ~EM_TYPE_STOPPED;
            G.Em_move_tbl[pEm->Id - 0x10](pEm);
            if (D1 != 0) {
                *(s32 *)&pEm->Routine_0 = (((D1 & 0xFF00) - 0x100) << 8) | 0x04000000;
                pEm->anim.b[0] = D1;
                pEm->Sce_flg = pEm->Timer1;
                G.Em_move_tbl[pEm->Id - 0x10](pEm);
            }
            pEm->Type |= D0;
        }
    }
    if (D2) {
        G.Stop_flg |= STOP_ENEMIES;
    }
}
