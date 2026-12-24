#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "player.h"
#include "room.h"
#include "sched.h"
#include "snd.h"
#include "status.h"

u16 gRoomCutPictures_Room100[] = {
    0xFDC, 0xFDD, 0xFDE, 0xFDF, 0xFE0, 0xFE1, 0xFE2, 0xFE3, 0xFE4, 0,
};

u16 gRoomCutPictures_Room101[] = {
    0xFE5, 0xFE6, 0xFE7, 0xFE8, 0xFE9, 0xFEA, 0xFEB, 0xFEC, 0xFED, 0xFEE, 0xFEF, 0xFF0,
    0xFF1, 0,
};

u16 gRoomCutPictures_Room102[] = {
    0xFF2, 0xFF3, 0xFF4, 0xFF5, 0xFF6, 0xFF7, 0xFF8, 0xFF9,
};

u16 gRoomCutPictures_Room103[] = {
    0xFFF, 0x1000, 0x1001, 0x1002, 0x1003, 0x1004, 0x1005, 0x1006, 0x1007, 0x1008, 0x1009, 0x100A,
    0x100B, 0x100C, 0x100D, 0x100E,
};

u16 gRoomCutPictures_Room104[] = {
    0x100F, 0x1010, 0x1011, 0x1012, 0x1013, 0x1014, 0x1015, 0,
};

u16 gRoomCutPictures_Room105[] = {
    0x1016, 0x1017, 0x1018, 0x1019, 0x101A, 0x101B, 0x101C, 0,
};

u16 gRoomCutPictures_Room106[] = {
    0x101D, 0x101E, 0x101F, 0x14A7, 0x1020, 0x14A8,
};

u16 gRoomCutPictures_Room107[] = {
    0x1021, 0x1022, 0x1023, 0x1024, 0x1025, 0x1026, 0x1027, 0x1028,
};

u16 gRoomCutPictures_Room108[] = {
    0x1029, 0x102A, 0x102B, 0x102C, 0x102D, 0x102E, 0x102F, 0x1030, 0x1031, 0x1032, 0x1033, 0x1034,
    0x1035, 0x1036, 0x1037, 0x1038,
};

u16 gRoomCutPictures_Room109[] = {
    0x1039, 0x103A, 0x103B, 0x103C, 0x103D, 0x103E, 0x103F, 0x1040, 0x1041, 0x1042, 0x1043, 0x1044,
    0x1045, 0x1046, 0x1047, 0x1048,
};

u16 gRoomCutPictures_Room10A[] = {
    0x1049, 0x104A, 0x104B, 0x104C, 0x104D, 0x104E, 0x104F, 0x1050, 0x1051, 0x1052, 0x1053, 0x1054,
    0x1055, 0x1056, 0x1057, 0x1058,
};

u16 gRoomCutPictures_Room10B[] = {
    0x1059, 0x105A, 0x105B, 0x105C, 0x105D, 0x105E, 0x105F, 0x1060, 0x1061, 0x1062, 0x1063, 0x1064,
    0x105B, 0x1065, 0x1066, 0x105E,
};

u16 gRoomCutPictures_Room10C[] = {
    0x1067, 0x1068, 0x1069, 0x106A, 0xFD7, 0x106B, 0x106C, 0x106D, 0x106E, 0x106F,
};

u16 gRoomCutPictures_Room10D[] = {
    0x1070, 0x1071, 0x1072, 0x1073, 0x1074, 0,
};

u16 gRoomCutPictures_Room10E[] = {
    0x1075, 0x1076, 0x1077, 0x1078, 0x1079, 0x107A, 0x107B, 0x107C, 0x107D, 0x107E, 0x107F, 0x1080,
    0x1081, 0x1082,
};

u16 gRoomCutPictures_Room10F[] = {
    0x1083, 0x1084, 0x1085, 0x1086,
};

u16 gRoomCutPictures_Room110[] = {
    0x1087, 0x1088, 0x1089, 0x108A, 0x108B, 0x108C, 0x108D, 0x108E, 0x108F, 0x1090, 0x1091, 0x1092,
    0x1093, 0x1094, 0x1095, 0,
};

u16 gRoomCutPictures_Room111[] = {
    0x1096, 0x1097, 0x1098, 0x1099, 0x109A, 0x109B, 0x109C, 0x109D, 0x109E, 0x109F, 0x10A0, 0,
};

u16 gRoomCutPictures_Room112[] = {
    0x10A1, 0x10A2, 0x10A3, 0x10A4, 0x10A5, 0x10A6, 0x10A7, 0x10A8, 0x10A9, 0x10AA, 0x10AB, 0x10AC,
    0x10AD, 0x10AE, 0x10AF, 0x10B0,
};

u16 gRoomCutPictures_Room113[] = {
    0x10B1, 0x10B2, 0x10B3, 0x10B4, 0x10B5, 0x10B6, 0x10B7, 0x10B8,
};

u16 gRoomCutPictures_Room114[] = {
    0x10B9, 0x10BA, 0x10BB, 0x10BC, 0x10BD, 0x10BE, 0x10BF, 0,
};

u16 gRoomCutPictures_Room115[] = {
    0x10C0, 0x10C1, 0x10C2, 0x10C3, 0x10C4, 0x10C5, 0x10C6, 0x10C7, 0x10C8, 0x10C9, 0x10CA, 0x10CB,
    0x10CC, 0x10CD,
};

u16 gRoomCutPictures_Room116[] = {
    0x10CE, 0x10CF, 0x10D0, 0,
};

u16 gRoomCutPictures_Room117[] = {
    0x10D1, 0x10D2, 0x10D3, 0x10D4, 0x10D5, 0x10D6, 0xFD7, 0xFD7,
};

u16 gRoomCutPictures_Room118[] = {
    0x10D7, 0x10D8, 0x10D9, 0x10DA, 0x10DB, 0x10DC, 0x10DD, 0x10DE, 0x10DF, 0x10E0, 0x10E1, 0x10E2,
};

u16 gRoomCutPictures_Room119[] = {
    0x10E3, 0x10E4, 0x10E5, 0x10E6, 0x10E7, 0x10E8,
};

u16 gRoomCutPictures_Room11A[] = {
    0x10E9, 0x10EA, 0x10EB, 0x10EC,
};

u16 gRoomCutPictures_Room11B[] = {
    0x10ED, 0x10EE, 0x10EF, 0x10F0, 0x10F1, 0,
};

u16 gRoomCutPictures_Room11C[] = {
    0x10F8, 0x10F9, 0x10FA, 0x10FB, 0x10FC, 0x10FD, 0x10FE, 0x10FF, 0x1100, 0x1101, 0x1102, 0x1103,
    0x1104, 0,
};

u16 gRoomCutPictures_Room11D[] = {
    0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0,
};

u16 gRoomCutPictures_Room200[] = {
    0x1107, 0x1108, 0x1109, 0x110A, 0x110B, 0x110C, 0x110D, 0x110E, 0x110F, 0x1110, 0x1111, 0x1112,
    0x1114, 0x1115, 0x1116, 0x1117,
};

u16 gRoomCutPictures_Room201[] = {
    0x1118, 0x1119, 0x111A, 0x111B, 0x111C, 0x111D, 0x111E, 0,
};

u16 gRoomCutPictures_Room202[] = {
    0x111F, 0x1120, 0x1121, 0x1122, 0x1123, 0x1124, 0x1125, 0x1126, 0x1127, 0x1128, 0x1129, 0x112A,
};

u16 gRoomCutPictures_Room203[] = {
    0x112B, 0x112C, 0x112D, 0x112E, 0x112F, 0,
};

u16 gRoomCutPictures_Room204[] = {
    0x1130, 0x1131, 0x1132, 0x1133, 0x1134, 0x1135, 0x1136, 0x1137, 0x1138, 0x1139,
};

u16 gRoomCutPictures_Room205[] = {
    0x113A, 0x113B, 0x113C, 0x113D, 0x113E, 0x113F, 0x1140, 0x1141, 0x1142, 0x1143, 0x1144, 0,
};

u16 gRoomCutPictures_Room206[] = {
    0x1145, 0x1146, 0x1147, 0x1148, 0x1149, 0x114A, 0x114B, 0x114C, 0x114D, 0x114E, 0x114F, 0x1150,
    0x1151, 0,
};

u16 gRoomCutPictures_Room207[] = {
    0x1152, 0x1153, 0x1154, 0x1155, 0x1156, 0xFD7,
};

u16 gRoomCutPictures_Room208[] = {
    0x1157, 0x1158, 0x1159, 0x115A, 0x115B, 0x115C, 0x115D, 0x115E, 0x115F, 0x1160, 0x1161, 0,
};

u16 gRoomCutPictures_Room209[] = {
    0x1162, 0x1163, 0x1164, 0x1165, 0x1166, 0x1167, 0x1168, 0x1169,
};

u16 gRoomCutPictures_Room20A[] = {
    0x116A, 0x116B, 0x116C, 0x116D, 0x116E, 0x116F, 0x1170, 0,
};

u16 gRoomCutPictures_Room20B[] = {
    0x1171, 0x1172, 0x1173, 0x1174, 0x1175, 0x1176, 0x1177, 0x1178, 0x1179, 0x117A, 0x117B, 0x117C,
    0x117D, 0x117E, 0x117F, 0xFD7,
};

u16 gRoomCutPictures_Room20C[] = {
    0x1180, 0x1181, 0x1182, 0x1183, 0x1184, 0x1185, 0x1186, 0x1187, 0x1188, 0x1189, 0x118A, 0x118B,
};

u16 gRoomCutPictures_Room20D[] = {
    0x118C, 0x118D, 0x118E, 0x118F, 0x1190, 0x1191, 0x1192, 0x1193,
};

u16 gRoomCutPictures_Room20E[] = {
    0x1195, 0x1196, 0x1197, 0x1198, 0x1199, 0x119A, 0x119B, 0,
};

u16 gRoomCutPictures_Room20F[] = {
    0x119C, 0x119D, 0x119E, 0x119F, 0x11A0, 0x11A1, 0x11A2, 0x11A3, 0x14A2, 0,
};

u16 gRoomCutPictures_Room210[] = {
    0x11A4, 0x11A5, 0x11A6, 0x11A7, 0xFD7, 0,
};

u16 gRoomCutPictures_Room211[] = {
    0x11A8, 0x11A9, 0x11AA, 0x11AB, 0x11AC, 0x11AD, 0x11AE, 0x11AF, 0x11B0, 0x11B1, 0x11B2, 0x11B3,
    0x11B4, 0,
};

u16 gRoomCutPictures_Room212[] = {
    0x11B5, 0x11B6, 0x11B7, 0x11B8, 0x11B9, 0,
};

u16 gRoomCutPictures_Room213[] = {
    0x11BA, 0x11BB, 0x11BC, 0x11BD, 0x11BE, 0x11BF, 0x11C0, 0x11C1, 0x14A9, 0,
};

u16 gRoomCutPictures_Room214[] = {
    0x11C2, 0x11C3, 0x11C4, 0x11C5, 0x11C6, 0,
};

u16 gRoomCutPictures_Room215[] = {
    0x11C7, 0x11C8, 0x11C9, 0x11CA, 0x11CB, 0x11CC, 0x11CD, 0,
};

u16 gRoomCutPictures_Room216[] = {
    0x11CE, 0x11CF, 0x11D0, 0x11D1, 0x11D2, 0x11D3, 0x11D4, 0x11D5, 0x14AA, 0x11D6, 0x11D7, 0x11D8,
};

u16 gRoomCutPictures_Room219[] = {
    0x11D9, 0x11DA, 0x11DB, 0x11DC, 0x11DD, 0x11DE, 0x11DF, 0x11E0, 0x11E1, 0,
};

u16 gRoomCutPictures_Room21A[] = {
    0x11E2, 0x11E3, 0x11E4, 0x11E5, 0x11E6, 0x11E7, 0x11E8, 0x11E9,
};

u16 gRoomCutPictures_Room21B[] = {
    0x11EA, 0x11EB, 0x11EC, 0x11ED, 0x11EE, 0x11EF, 0x11F0, 0x11F1, 0x11F2, 0x11F3, 0x11F4, 0x11F5,
    0x11F6, 0x11F7, 0x11F8, 0x11F9,
};

u16 gRoomCutPictures_Room300[] = {
    0x11FA, 0x11FB, 0x11FC, 0x11FD, 0x11FE, 0x11FF, 0x1200, 0x1201, 0x1202, 0x1203, 0x1204, 0x1205,
};

u16 gRoomCutPictures_Room301[] = {
    0x1209, 0x120A, 0x120B, 0x120C, 0x120D, 0x120E, 0x120F, 0x1210, 0x1211, 0x1212, 0x1213, 0x1214,
    0x1215, 0x1216, 0x1217, 0,
};

u16 gRoomCutPictures_Room302[] = {
    0x1218, 0x1219, 0x121A, 0x121B, 0x121C, 0x121D,
};

u16 gRoomCutPictures_Room303[] = {
    0x121E, 0x121F, 0x1220, 0x1221, 0x1222, 0x14AC, 0x1223, 0x14AD, 0x1224, 0x1225,
};

u16 gRoomCutPictures_Room304[] = {
    0x1226, 0x1227, 0x1228, 0x1229, 0x122A, 0x122B, 0x122C, 0x122D,
};

u16 gRoomCutPictures_Room305[] = {
    0x122E, 0x122F, 0x1230, 0x1231, 0x1232, 0x1233,
};

u16 gRoomCutPictures_Room306[] = {
    0x1234, 0x1235, 0x1236, 0x1237, 0x1238, 0x1239, 0x123A, 0x123B, 0x123C, 0x123D,
};

u16 gRoomCutPictures_Room307[] = {
    0x123F, 0x1240, 0x1241, 0x1242, 0x1243, 0x1244, 0x1245, 0x1246, 0x1247, 0x1248,
};

u16 gRoomCutPictures_Room308[] = {
    0x1249, 0x124A, 0x124B, 0x124C, 0x124D, 0x124E, 0x124F, 0x1250, 0x1251, 0,
};

u16 gRoomCutPictures_Room309[] = {
    0x1252, 0x1253, 0x1254, 0x1255, 0x1256, 0x1257, 0x1258, 0,
};

u16 gRoomCutPictures_Room30A[] = {
    0x1259, 0x125A, 0x125B, 0x125C, 0x125D, 0x125E, 0x125F, 0x1260,
};

u16 gRoomCutPictures_Room30B[] = {
    0x1261, 0x1262, 0x1263, 0x1264, 0x1265, 0x1266, 0x1267, 0x1268, 0x1269, 0,
};

u16 gRoomCutPictures_Room30C[] = {
    0x126A, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7,
    0xFD7, 0xFD7, 0xFD7, 0xFD7, 0xFD7, 0,
};

u16 gRoomCutPictures_Room30D[] = {
    0x126B, 0xFD7,
};

u16 gRoomCutPictures_Room400[] = {
    0x14AE, 0x126C, 0x126D, 0x126E, 0x126F, 0x1270, 0x1271, 0x1272, 0x1273, 0x1274, 0x1275, 0,
};

u16 gRoomCutPictures_Room401[] = {
    0x14AF, 0x1276, 0x1277, 0x1278, 0x1279, 0x127A, 0x127B, 0x127C, 0x127D, 0x127E, 0x127F, 0,
};

u16 gRoomCutPictures_Room402[] = {
    0x1280, 0x1281, 0x1282, 0x1283, 0x1284, 0,
};

u16 gRoomCutPictures_Room403[] = {
    0x1285, 0x1286, 0x1287, 0x1288, 0x1289, 0x128A, 0x128B, 0x128C, 0x128D, 0x128E, 0x128F, 0x1290,
    0x1291, 0x1292, 0x1293, 0,
};

u16 gRoomCutPictures_Room404[] = {
    0x1294, 0x1295, 0x1296, 0x1297, 0x1298, 0x1299, 0x129A, 0x129B, 0x129C, 0x129D, 0x129E, 0,
};

u16 gRoomCutPictures_Room405[] = {
    0x129F, 0x12A0, 0x12A1, 0x12A2, 0x12A3, 0x12A4, 0x12A5, 0x12A6, 0x12A7, 0x12A8,
};

u16 gRoomCutPictures_Room407[] = {
    0x12A9, 0x12AA, 0x12AB, 0x12AC, 0x12AD, 0x12AE, 0x12AF, 0,
};

u16 gRoomCutPictures_Room408[] = {
    0x12B0, 0x12B1, 0x12B2, 0x12B3, 0x12B4, 0x12B5, 0x12B6, 0x12B7, 0x12B8, 0x12B9, 0x12BA, 0x12BB,
    0x12BC, 0x12BD, 0x12BE, 0x12BF,
};

u16 gRoomCutPictures_Room409[] = {
    0x12C0, 0x12C1, 0x12C2, 0x12C3, 0x12C4, 0x12C5, 0x12C6, 0x12C7, 0x12C8, 0x12C9, 0x12CA, 0x12CB,
    0x12CC, 0x12CD, 0x12CE, 0x12CF,
};

u16 gRoomCutPictures_Room40A[] = {
    0x12D0, 0x12D1, 0x12D2, 0x12D3, 0x12D4, 0x12D5, 0x12D6, 0x12D7, 0x12D8, 0x12D9, 0x12DA, 0x12DB,
    0x12DC, 0x12DD, 0x12DE, 0,
};

u16 gRoomCutPictures_Room40B[] = {
    0x12DF, 0x12E0, 0x12E1, 0x12E2,
};

u16 gRoomCutPictures_Room40C[] = {
    0x12E3, 0x12E4, 0x12E5, 0x12E6,
};

u16 gRoomCutPictures_Room40D[] = {
    0x12E7, 0x12E8, 0x12E9, 0x12EA, 0x12EB, 0,
};

u16 gRoomCutPictures_Room40E[] = {
    0x12F0, 0x12F1, 0x12F2, 0x12F3, 0x12F4, 0x12F5, 0x12F6, 0x12F7, 0x12F8, 0x12F9, 0x12FA, 0x12FB,
    0x12FC, 0x12FD, 0x12FE, 0x12FF,
};

u16 gRoomCutPictures_Room40F[] = {
    0x1300, 0x1301, 0x1302, 0x1303,
};

u16 gRoomCutPictures_Room410[] = {
    0x1304, 0x1305, 0x1306, 0x1307, 0x1308, 0x1309, 0x130A, 0x130B,
};

u16 gRoomCutPictures_Room500[] = {
    0x14B0, 0x130C, 0x130D, 0x130E, 0x130F, 0x1310, 0x1311, 0x1312, 0x14B1, 0x14B2,
};

u16 gRoomCutPictures_Room501[] = {
    0x1313, 0x1314, 0x1315, 0x1316, 0x1317, 0x1318, 0x1319, 0x131A, 0x131B, 0x131C, 0x131D, 0x131E,
    0x131F, 0,
};

u16 gRoomCutPictures_Room502[] = {
    0x1321, 0x1322, 0x1323, 0x1324, 0x1325, 0x1326, 0x1327, 0x1328, 0x1329, 0x132A, 0x132B, 0x132C,
    0x132D, 0,
};

u16 gRoomCutPictures_Room503[] = {
    0x132E, 0x132F, 0x1330, 0,
};

u16 gRoomCutPictures_Room504[] = {
    0x1331, 0x1332, 0x1333, 0x1334, 0x1335, 0x1336, 0x1337, 0x1338, 0x1339, 0x133A,
};

u16 gRoomCutPictures_Room505[] = {
    0x133B, 0x133C, 0x133D, 0x133E, 0x133F, 0x14B3, 0x14B4, 0x14B5, 0x14B6, 0x14B7, 0x1340, 0x1341,
    0x1342, 0x14A3,
};

u16 gRoomCutPictures_Room506[] = {
    0x1343, 0x1344, 0x1345, 0x1346, 0x1347, 0x1348, 0x1349, 0,
};

u16 gRoomCutPictures_Room507[] = {
    0x134A, 0x134B, 0x134C, 0x134D, 0x134E, 0x134F, 0x1350, 0x1351, 0x1352, 0,
};

u16 gRoomCutPictures_Room508[] = {
    0x1354, 0x1355, 0x1356, 0x1357, 0x1358, 0x1359, 0x135A, 0x135B, 0x135C, 0x135D, 0x135E, 0x135F,
    0x1360, 0,
};

u16 gRoomCutPictures_Room509[] = {
    0x1361, 0x1362, 0x1363, 0x1364, 0x1365, 0x1366, 0x1367, 0x1368, 0x1369, 0,
};

u16 gRoomCutPictures_Room600[] = {
    0x14B8, 0x136A, 0x136B, 0x136C, 0x136D, 0x136E, 0x136F, 0x1370, 0x1371, 0,
};

u16 gRoomCutPictures_Room601[] = {
    0x1372, 0x1373, 0x1374, 0x1375, 0x1376, 0xFD7,
};

u16 gRoomCutPictures_Room602[] = {
    0x1377, 0x1378, 0x1379, 0x137A, 0x137B, 0x137C, 0x137D, 0x137E, 0x137F, 0,
};

u16 gRoomCutPictures_Room603[] = {
    0x1380, 0x1381, 0x1382, 0x1383, 0x1384, 0x1385, 0x1386, 0x1387, 0x1388, 0x1389, 0x138A, 0x138B,
    0x138C, 0x138D, 0x138E, 0x138F,
};

u16 gRoomCutPictures_Room604[] = {
    0x1390, 0x1391, 0x1392, 0x1393, 0x1394, 0x1395, 0x1396, 0x1397, 0x1398, 0x1399, 0x139A, 0x139B,
    0x139C, 0x139D, 0x139E, 0x139F,
};

u16 gRoomCutPictures_Room605[] = {
    0x13A0, 0x13A1, 0x13A2, 0x13A3, 0x13A4, 0x13A5, 0x13A6, 0x13A7, 0x13A8, 0x13A9,
};

u16 gRoomCutPictures_Room606[] = {
    0x13AC, 0x13AD, 0x13AE, 0x13AF, 0x13B0, 0x13B1, 0x13B2, 0x13B3, 0x13B4, 0x13B5,
};

u16 gRoomCutPictures_Room607[] = {
    0x13B6, 0x13B7, 0x13B8, 0x13B9, 0x13BA, 0x13BB, 0x13BC, 0x13BD, 0x13BE, 0x13BF, 0x13C0, 0x13C1,
    0x13C2, 0x13C3,
};

u16 gRoomCutPictures_Room608[] = {
    0x13C4, 0x13C5, 0x13C6, 0x13C7, 0x13C8, 0x13C9, 0x13CA, 0x13CB, 0x13CC, 0x13CD, 0x13CE, 0x14A4,
    0x13CF, 0x13D0, 0x13D1, 0x13D2,
};

u16 gRoomCutPictures_Room609[] = {
    0x13D3, 0x13D4, 0x13D5, 0x13D6,
};

u16 gRoomCutPictures_Room60A[] = {
    0x13D7, 0x13D8, 0x13D9, 0,
};

u16 gRoomCutPictures_Room60B[] = {
    0x13DA, 0x13DB, 0x13DC, 0x13DD, 0x13DE, 0x13DF, 0x13E0, 0x13E1, 0x13E2, 0,
};

u16 gRoomCutPictures_Room60C[] = {
    0x13E3, 0x13E4, 0x13E5, 0x13E6, 0x13E7, 0x13E8, 0x13E9, 0x13EA, 0x13EB, 0x13EC,
};

u16 gRoomCutPictures_Room60D[] = {
    0x13ED, 0x13EE, 0x13EF, 0x13F0, 0x13F1, 0x13F2,
};

u16 gRoomCutPictures_Room60E[] = {
    0x13F4, 0x13F5,
};

u16 gRoomCutPictures_Room60F[] = {
    0x13F6, 0x13F7, 0x13F8, 0x13F9, 0x13FA, 0,
};

u16 gRoomCutPictures_Room610[] = {
    0x13FB, 0x13FC, 0x13FD, 0x13FE, 0x13FF, 0x1400, 0x1401, 0x1402, 0x1403, 0x1404, 0x1405, 0,
};

u16 gRoomCutPictures_Room611[] = {
    0x1406, 0x1407, 0x1408, 0x1409, 0x140A, 0x140B, 0x140C, 0x140D, 0x140E, 0x140F, 0x1410, 0x1411,
    0x1412, 0x1413, 0x1414, 0x1415,
};

u16 gRoomCutPictures_Room612[] = {
    0x1416, 0x1417, 0x1418, 0x1419, 0x141A, 0x141B, 0x141C, 0x141D, 0x141E, 0x141F, 0x1420, 0x1421,
};

u16 gRoomCutPictures_Room613[] = {
    0x1422, 0x1423, 0x1424, 0x1425, 0x1426, 0x1427, 0x1428, 0,
};

u16 gRoomCutPictures_Room614[] = {
    0x1429, 0x142A, 0x142B, 0x142C, 0x142D, 0x142E, 0x142F, 0x1430, 0x1431, 0x1432, 0x1433, 0x1434,
    0x1435, 0x1436,
};

u16 gRoomCutPictures_Room615[] = {
    0x1437, 0x1438, 0x1439, 0x143A, 0x143B, 0x143C, 0x143D, 0x143E, 0x143F, 0x1440, 0x14A5, 0x1441,
    0x1442, 0x1443,
};

u16 gRoomCutPictures_Room616[] = {
    0x1444, 0x1445, 0x1446, 0x1447, 0x1448, 0x1449, 0x144A, 0x144B, 0x144C, 0x144D, 0x144E, 0x144F,
};

u16 gRoomCutPictures_Room617[] = {
    0x1450, 0x1451, 0x1452, 0x1453, 0x1454, 0x1455, 0x1456, 0x1457, 0x1458, 0x1459, 0x145A, 0x145B,
    0x145C, 0x145D, 0x14A6, 0x145E,
};

u16 gRoomCutPictures_Room700[] = {
    0x145F, 0x1460, 0x1461, 0x1462, 0x1463, 0x1464, 0x1465, 0x1466, 0x1467, 0x1468,
};

u16 gRoomCutPictures_Room701[] = {
    0x1469, 0x146A, 0x146B, 0x146C, 0x146D, 0x146E, 0x146F, 0x1470, 0x1471, 0x1472, 0x1473, 0x1474,
};

u16 gRoomCutPictures_Room702[] = {
    0x1475, 0x1476, 0x1477, 0x1478, 0x1479, 0x147A, 0x147B, 0x147C, 0x147D, 0x147E, 0x147F, 0x1480,
    0x1481, 0x1482, 0x1483, 0x1484,
};

u16 gRoomCutPictures_Room703[] = {
    0x1485, 0x1486, 0x1487, 0x1488, 0x1489, 0x148A, 0x148B, 0x148C, 0x148D, 0x148E, 0x148F, 0x1490,
    0x1491, 0x1492,
};

u16 gRoomCutPictures_Room704[] = {
    0x1493, 0x1494, 0x1495, 0x1496, 0x1497, 0x1498, 0x1499, 0x149A, 0x149B, 0x149C, 0x149D, 0x149E,
    0x149F, 0x14A0, 0x14A1, 0,
};

u16 *gRoomCutPictures_Stage1[] = {
    gRoomCutPictures_Room100,
    gRoomCutPictures_Room101,
    gRoomCutPictures_Room102,
    gRoomCutPictures_Room103,
    gRoomCutPictures_Room104,
    gRoomCutPictures_Room105,
    gRoomCutPictures_Room106,
    gRoomCutPictures_Room107,
    gRoomCutPictures_Room108,
    gRoomCutPictures_Room109,
    gRoomCutPictures_Room10A,
    gRoomCutPictures_Room10B,
    gRoomCutPictures_Room10C,
    gRoomCutPictures_Room10D,
    gRoomCutPictures_Room10E,
    gRoomCutPictures_Room10F,
    gRoomCutPictures_Room110,
    gRoomCutPictures_Room111,
    gRoomCutPictures_Room112,
    gRoomCutPictures_Room113,
    gRoomCutPictures_Room114,
    gRoomCutPictures_Room115,
    gRoomCutPictures_Room116,
    gRoomCutPictures_Room117,
    gRoomCutPictures_Room118,
    gRoomCutPictures_Room119,
    gRoomCutPictures_Room11A,
    gRoomCutPictures_Room11B,
    gRoomCutPictures_Room11C,
    gRoomCutPictures_Room11D,
};

u16 *gRoomCutPictures_Stage2[] = {
    gRoomCutPictures_Room200,
    gRoomCutPictures_Room201,
    gRoomCutPictures_Room202,
    gRoomCutPictures_Room203,
    gRoomCutPictures_Room204,
    gRoomCutPictures_Room205,
    gRoomCutPictures_Room206,
    gRoomCutPictures_Room207,
    gRoomCutPictures_Room208,
    gRoomCutPictures_Room209,
    gRoomCutPictures_Room20A,
    gRoomCutPictures_Room20B,
    gRoomCutPictures_Room20C,
    gRoomCutPictures_Room20D,
    gRoomCutPictures_Room20E,
    gRoomCutPictures_Room20F,
    gRoomCutPictures_Room210,
    gRoomCutPictures_Room211,
    gRoomCutPictures_Room212,
    gRoomCutPictures_Room213,
    gRoomCutPictures_Room214,
    gRoomCutPictures_Room215,
    gRoomCutPictures_Room216,
    (void *) -1,
    (void *) -1,
    gRoomCutPictures_Room219,
    gRoomCutPictures_Room21A,
    gRoomCutPictures_Room21B,
};

u16 *gRoomCutPictures_Stage3[] = {
    gRoomCutPictures_Room300,
    gRoomCutPictures_Room301,
    gRoomCutPictures_Room302,
    gRoomCutPictures_Room303,
    gRoomCutPictures_Room304,
    gRoomCutPictures_Room305,
    gRoomCutPictures_Room306,
    gRoomCutPictures_Room307,
    gRoomCutPictures_Room308,
    gRoomCutPictures_Room309,
    gRoomCutPictures_Room30A,
    gRoomCutPictures_Room30B,
    gRoomCutPictures_Room30C,
    gRoomCutPictures_Room30D,
    (void *) -1,
    (void *) -1,
};

u16 *gRoomCutPictures_Stage4[] = {
    gRoomCutPictures_Room400,
    gRoomCutPictures_Room401,
    gRoomCutPictures_Room402,
    gRoomCutPictures_Room403,
    gRoomCutPictures_Room404,
    gRoomCutPictures_Room405,
    (void *) -1,
    gRoomCutPictures_Room407,
    gRoomCutPictures_Room408,
    gRoomCutPictures_Room409,
    gRoomCutPictures_Room40A,
    gRoomCutPictures_Room40B,
    gRoomCutPictures_Room40C,
    gRoomCutPictures_Room40D,
    gRoomCutPictures_Room40E,
    gRoomCutPictures_Room40F,
    gRoomCutPictures_Room410,
    (void *) -1,
    (void *) -1,
    (void *) -1,
};

u16 *gRoomCutPictures_Stage5[] = {
    gRoomCutPictures_Room500,
    gRoomCutPictures_Room501,
    gRoomCutPictures_Room502,
    gRoomCutPictures_Room503,
    gRoomCutPictures_Room504,
    gRoomCutPictures_Room505,
    gRoomCutPictures_Room506,
    gRoomCutPictures_Room507,
    gRoomCutPictures_Room508,
    gRoomCutPictures_Room509,
    (void *) -1,
    (void *) -1,
};

u16 *gRoomCutPictures_Stage6[] = {
    gRoomCutPictures_Room600,
    gRoomCutPictures_Room601,
    gRoomCutPictures_Room602,
    gRoomCutPictures_Room603,
    gRoomCutPictures_Room604,
    gRoomCutPictures_Room605,
    gRoomCutPictures_Room606,
    gRoomCutPictures_Room607,
    gRoomCutPictures_Room608,
    gRoomCutPictures_Room609,
    gRoomCutPictures_Room60A,
    gRoomCutPictures_Room60B,
    gRoomCutPictures_Room60C,
    gRoomCutPictures_Room60D,
    gRoomCutPictures_Room60E,
    gRoomCutPictures_Room60F,
    gRoomCutPictures_Room610,
    gRoomCutPictures_Room611,
    gRoomCutPictures_Room612,
    gRoomCutPictures_Room613,
    gRoomCutPictures_Room614,
    gRoomCutPictures_Room615,
    gRoomCutPictures_Room616,
    gRoomCutPictures_Room617,
};

u16 *gRoomCutPictures_Stage7[] = {
    gRoomCutPictures_Room700,
    gRoomCutPictures_Room701,
    gRoomCutPictures_Room702,
    gRoomCutPictures_Room703,
    gRoomCutPictures_Room704,
    (void *) -1,
    (void *) -1,
    (void *) -1,
};

u16 **gRoomCutPictures[] = {
    gRoomCutPictures_Stage1,
    gRoomCutPictures_Stage2,
    gRoomCutPictures_Stage3,
    gRoomCutPictures_Stage4,
    gRoomCutPictures_Stage5,
    gRoomCutPictures_Stage6,
    gRoomCutPictures_Stage7,
};

s8 gRoomCutDrawCosts_Room100[] = {
    3, 3, 0, 3, 0, 1, 0, 0, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room111[] = {
    0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 5, 0,
};

s8 gRoomCutDrawCosts_Room112[] = {
    0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room115[] = {
    0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room119[] = {
    0, 0, 0, 0, 4, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room11B[] = {
    0, 2, 4, 2, 0, 0, 0, 0, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room202[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 1,
};

s8 gRoomCutDrawCosts_Room203[] = {
    0, 0, 0, 0, 2, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room20C[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room20D[] = {
    0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room407[] = {
    2, 1, 0, 0,
};

s8 gRoomCutDrawCosts_Room40A[] = {
    3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room410[] = {
    2, 2, 2, 0, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room500[] = {
    7, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

s8 gRoomCutDrawCosts_Room60D[] = {
    6, 6, 6, 6, 2, 0, 0, 0,
};

s8 *gRoomCutDrawCosts_Stage1[] = {
    gRoomCutDrawCosts_Room100,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room111,
    gRoomCutDrawCosts_Room112,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room115,
    NULL,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room119,
    NULL,
    gRoomCutDrawCosts_Room11B,
    NULL,
    NULL,
};

s8 *gRoomCutDrawCosts_Stage2[] = {
    NULL,
    NULL,
    gRoomCutDrawCosts_Room202,
    gRoomCutDrawCosts_Room203,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room20C,
    gRoomCutDrawCosts_Room20D,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

s8 *gRoomCutDrawCosts_Stage3[16] = { 0 };

s8 *gRoomCutDrawCosts_Stage4[] = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room407,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room40A,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room410,
    NULL,
    NULL,
    NULL,
};

s8 *gRoomCutDrawCosts_Stage5[] = {
    gRoomCutDrawCosts_Room500,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

s8 *gRoomCutDrawCosts_Stage6[] = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    gRoomCutDrawCosts_Room60D,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

s8 *gRoomCutDrawCosts_Stage7[8] = { 0 };

s8 **gRoomCutDrawCosts[] = {
    gRoomCutDrawCosts_Stage1,
    gRoomCutDrawCosts_Stage2,
    gRoomCutDrawCosts_Stage3,
    gRoomCutDrawCosts_Stage4,
    gRoomCutDrawCosts_Stage5,
    gRoomCutDrawCosts_Stage6,
    gRoomCutDrawCosts_Stage7,
};

f32 gEnemyDrawCosts[][2] = {
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 2.0f, 3.0f },
    { 0.3f, 1.0f },
    { 1.5f, 3.0f },
    { 17.0f, 16.0f },
    { 1.5f, 3.0f },
    { 2.0f, 5.0f },
    { 0.3f, 0.3f },
    { 0.3f, 0.3f },
    { 4.5f, 7.5f },
    { 0.3f, 0.3f },
    { 4.5f, 6.5f },
    { 5.0f, 6.5f },
    { 1.0f, 1.5f },
    { 0.6f, 0.6f },
    { 1.5f, 4.0f },
    { 0.3f, 0.3f },
    { 2.0f, 4.0f },
    { 2.0f, 6.5f },
    { 0.0f, 0.0f },
    { 2.0f, 7.5f },
    { 5.0f, 12.0f },
    { 0.0f, 0.0f },
    { 1e+01f, 1e+01f },
    { 1.0f, 2.0f },
    { 1.0f, 2.0f },
    { 1.5f, 4.0f },
    { 3.0f, 4.0f },
    { 0.4f, 0.4f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.5f, 0.5f },
    { 0.5f, 0.5f },
};

u8 gWeaponDrawCosts[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 3, 4, 0, 0, 0, 7,
    4, 0, 7, 7, 0, 0, 0, 0, 0, 0x10, 0, 0xF0,
};

s32 gCamTargetDist;

/* Clears the one or two buffers of gFrameBufWidth * gFrameBufHeight halfwords. */
void Vram_clr(u16 x, u16 y, u16 w, u16 h) {
    u32 *p;
    s32 n;

    p = gBgImageBuffer0;
    n = gFrameBufWidth * gFrameBufHeight / 2;
    while (--n != -1) {
        *p++ = 0;
    }
    if (gBgImageBuffer1 != NULL) {
        p = gBgImageBuffer1;
        n = gFrameBufWidth * gFrameBufHeight / 2;
        while (--n != -1) {
            *p++ = 0;
        }
    }
}

/* Copies r bytes from q to p, one at least. */
void Memcpy(u8 *p, u8 *q, s32 r) {
    u8 *end = p + r;

    do {
        *p++ = *q++;
    } while (p < end);
}

/* Clears r words from p on; r must not be 0. */
void Memclr(s32 *p, s32 r) {
    do {
        *p = 0;
        r--;
        p++;
    } while (r != 0);
}

/* Empty; the item picture screen calls it when it loads the picture and when it closes. */
void Mapping_tim(u8 *tim) {

}

/* An offset from a model's header, as a pointer; 0 stays NULL. */
#define OFFSET_TO_PTR(hdr, off) ((off) != 0 ? (void *)((u8 *)(hdr) + (s32)(off)) : NULL)

/* Turns the offsets in a loaded model into pointers, once: relocated is set at the end. */
void Mapping_tmd(ModelHeader *model) {
    PartMesh *part;
    s32 *w;
    u32 n;

    if (model->relocated == 0) {
        model->parts = (PartMesh *)((u8 *)model + (s32)model->parts);
        if (model->version > 0x12C) {
            model->unused_ptr = OFFSET_TO_PTR(model, model->unused_ptr);
            model->ptrs = OFFSET_TO_PTR(model, model->ptrs);
            w = model->ptrs;
            n = model->num_ptrs;
            if (w != NULL) {
                while (n-- != 0) {
                    *w = (s32)model + *w;
                    w++;
                }
            }
        }
        part = model->parts;
        n = model->num_parts.w;
        while (n-- != 0) {
            SubMesh *s;
            u32 i;

            if (model->version >= 0x140) {
                part->shared_verts = OFFSET_TO_PTR(model, part->shared_verts);
            }
            s = part->items = (SubMesh *)((s32)model + (s32)part->items);
            i = part->num_items;
            while (i-- != 0) {
                s->vertices = OFFSET_TO_PTR(model, s->vertices);
                s->dlist = OFFSET_TO_PTR(model, s->dlist);
                s->material = OFFSET_TO_PTR(model, s->material);
                s++;
            }
            if (part->buf_items != NULL) {
                s = part->buf_items = (SubMesh *)((s32)model + (s32)part->buf_items);
                i = part->num_items;
                while (i-- != 0) {
                    s->vertices = OFFSET_TO_PTR(model, s->vertices);
                    s->dlist = OFFSET_TO_PTR(model, s->dlist);
                    s->material = OFFSET_TO_PTR(model, s->material);
                    s++;
                }
            }
            part++;
        }
        model->relocated = 1;
    }
}

/* Copies src's model for obj, at dest upward: the shared header when no part has shared vertices, else the header, the
   part table, and of each part that has them its submeshes and their vertices, all 8-aligned. Returns the end of the
   part records made after it.
   parts is rounded up in two steps, by way of addr. (In one expression 30 instructions differ: a temporary that is set
   once is scheduled late, parts then lives over 81 instructions, not 80, and the inner loop's pointer gets s1.) */
PARTS_W *model_copy_for_obj(ENEMY_WORK *src, ENEMY_WORK *obj, void *dest) {
    void *parts;
    s32 addr; // parts + 7, to be cut down to a multiple of 8
    ModelHeader *model;
    ModelHeader *hdr;
    PartMesh *part;
    s32 count;
    PartMesh *p;
    SubMesh *sub;
    s32 n;
    s32 i;

    obj->block.tex_files = src->block.tex_files;
    obj->block.tex_handles = src->block.tex_handles;
    obj->block.tex_cols = src->block.tex_cols;
    obj->block.tex_rows = src->block.tex_rows;
    obj->block.prim_color = src->block.prim_color;
    obj->block.mesh = src->block.mesh;
    model = src->block.model;
    n = model->num_parts.w;
    p = model->parts;
    parts = dest;
    count = 0;
    while (--n != -1) {
        if (p->shared_verts != NULL) {
            count++;
        }
        p++;
    }
    if (count == 0) {
        obj->block.model = src->block.model;
        return (PARTS_W *)obj_alloc_part_records(&obj->block, (s32)parts);
    } else {
        addr = (s32)parts + 7;
        parts = (void *)(addr & ~7);
        hdr = parts;
        p = model->parts;
        *hdr = *model;
        parts = (void *)(((s32)(hdr + 1) + 7) & ~7);
        part = parts;
        memcpy(parts, p, model->num_parts.w << 4);
        n = hdr->num_parts.w;
        parts = (u8 *)parts + (model->num_parts.w << 4);
        hdr->parts = part;
        while (n-- != 0) {
            s32 size;
            SubMesh *from;

            if (part->shared_verts != NULL) {
                addr = (s32)parts + 7;
                parts = (void *)(addr & ~7);
                sub = parts;
                i = part->num_items;
                from = part->items;
                part->items = parts;
                size = i << 4;
                parts = (u8 *)parts + size;
                memcpy(sub, from, size);
                while (--i != -1) {
                    addr = (s32)parts + 7;
                    parts = (void *)(addr & ~7);
                    memcpy(parts, sub->vertices, sub->num_vertices << 4);
                    sub->vertices = parts;
                    parts = (u8 *)parts + (sub->num_vertices << 4);
                    sub++;
                }
            }
            part++;
        }
        obj->block.model = hdr;
        return (PARTS_W *)obj_alloc_part_records(&obj->block, (s32)parts);
    }
}

void util_unused_stub1(void) {

}

void util_unused_stub2(void) {

}

void util_unused_stub3(void) {

}

/* Builds the camera's matrix from an eye and a target: pitch, then yaw when the target is not
   straight above, then the translation, and hands a float copy, y and z turned over, to mtxf_to_mtx_scaled.
   mtx is never used, but the game's frame has room for it. (&f in the call instead of pf: 6 instructions differ.) */
void Set_view(s32 *pVp, s32 *pVr) {
    MtxF34 f;
    MATRIX Mat;
    Vec3i V;
    Mtx mtx;
    MtxF34 *pf;
    s32 Dx;
    s32 Dy;
    s32 Dz;
    s32 F1;
    s32 F2;
    s16 Sx;
    s16 Cx;

    gCamera.eye[0] = pVp[0];
    gCamera.eye[1] = pVp[1];
    gCamera.eye[2] = pVp[2];
    gCamera.at[0] = pVr[0];
    gCamera.at[1] = pVr[1];
    gCamera.at[2] = pVr[2];
    GsWSMATRIX = gIdentityMatrix;
    Dx = pVr[0] - pVp[0];
    Dy = pVr[1] - pVp[1];
    Dz = pVr[2] - pVp[2];
    F1 = SquareRoot0(Dx * Dx + Dy * Dy + Dz * Dz);
    Sx = (Dy << 12) / F1;
    gCamTargetDist = F1;
    F2 = SquareRoot0(Dx * Dx + Dz * Dz);
    Cx = (F2 << 12) / F1;
    Mat = gIdentityMatrix;
    Mat.m[1][1] = Cx;
    Mat.m[2][2] = Cx;
    Mat.m[1][2] = -Sx;
    Mat.m[2][1] = Sx;
    pf = &f;
    MulMatrix(&GsWSMATRIX, &Mat);
    if (F2 != 0) {
        Cx = (Dz << 12) / F2;
        Sx = (Dx << 12) / F2;
        Mat = gIdentityMatrix;
        Mat.m[0][0] = Cx;
        Mat.m[2][2] = Cx;
        Mat.m[0][2] = -Sx;
        Mat.m[2][0] = Sx;
        MulMatrix(&GsWSMATRIX, &Mat);
    }
    V.x = -pVp[0];
    V.y = -pVp[1];
    V.z = -pVp[2];
    ApplyMatrixLV(&GsWSMATRIX, &V, &GsWSMATRIX.t);
    f.m[0][0] = GsWSMATRIX.m[0][0] * 0.000244140625;
    f.m[0][1] = -GsWSMATRIX.m[1][0] * 0.000244140625;
    f.m[0][2] = -GsWSMATRIX.m[2][0] * 0.000244140625;
    f.m[1][0] = GsWSMATRIX.m[0][1] * 0.000244140625;
    f.m[1][1] = -GsWSMATRIX.m[1][1] * 0.000244140625;
    f.m[1][2] = -GsWSMATRIX.m[2][1] * 0.000244140625;
    f.m[2][0] = GsWSMATRIX.m[0][2] * 0.000244140625;
    f.m[2][1] = -GsWSMATRIX.m[1][2] * 0.000244140625;
    f.m[2][2] = -GsWSMATRIX.m[2][2] * 0.000244140625;
    f.t.x = GsWSMATRIX.t.x;
    f.t.y = -GsWSMATRIX.t.y;
    f.t.z = -GsWSMATRIX.t.z;
    mtxf_to_mtx_scaled(pf, &gCamera.view_mtx, 1);
}

void cam_get_eye_at(s32 *eye, s32 *at) {
    eye[0] = gCamera.eye[0];
    eye[1] = gCamera.eye[1];
    eye[2] = gCamera.eye[2];
    at[0] = gCamera.at[0];
    at[1] = gCamera.at[1];
    at[2] = gCamera.at[2];
}

/* Set_view into GsMWSMATRIX and &gCamera.turned_mtx, with one axis turned over. */
void cam_set_mirror_view(void *eye_pos, void *at_pos) {
    Vec3i *eye = eye_pos;
    Vec3i *at = at_pos;
    MtxF34 f;
    MATRIX Mat;
    Vec3i V;
    Mtx mtx;
    s32 Dx;
    s32 Dy;
    s32 Dz;
    s32 F1;
    s32 F2;
    s16 Sx;
    s16 Cx;

    GsMWSMATRIX = gIdentityMatrix;
    Dx = at->x - eye->x;
    Dy = at->y - eye->y;
    Dz = at->z - eye->z;
    F1 = SquareRoot0(Dx * Dx + Dy * Dy + Dz * Dz);
    Sx = (Dy << 12) / F1;
    gCamTargetDist = F1;
    F2 = SquareRoot0(Dx * Dx + Dz * Dz);
    Cx = (F2 << 12) / F1;
    Mat = gIdentityMatrix;
    Mat.m[1][1] = Cx;
    Mat.m[2][2] = Cx;
    Mat.m[1][2] = -Sx;
    Mat.m[2][1] = Sx;
    MulMatrix(&GsMWSMATRIX, &Mat);
    if (F2 != 0) {
        Cx = (Dz << 12) / F2;
        Sx = (Dx << 12) / F2;
        Mat = gIdentityMatrix;
        Mat.m[0][0] = Cx;
        Mat.m[2][2] = Cx;
        Mat.m[0][2] = -Sx;
        Mat.m[2][0] = Sx;
        MulMatrix(&GsMWSMATRIX, &Mat);
    }
    V.x = -eye->x;
    V.y = -eye->y;
    V.z = -eye->z;
    ApplyMatrixLV(&GsMWSMATRIX, &V, &GsMWSMATRIX.t);
    if (G.Mirror_flg != 2) {
        GsMWSMATRIX.m[0][0] *= -1;
        GsMWSMATRIX.m[0][1] *= -1;
        GsMWSMATRIX.m[0][2] *= -1;
        GsMWSMATRIX.t.x = -GsMWSMATRIX.t.x;
    } else {
        GsMWSMATRIX.m[1][0] *= -1;
        GsMWSMATRIX.m[1][1] *= -1;
        GsMWSMATRIX.m[1][2] *= -1;
        GsMWSMATRIX.t.y = -GsMWSMATRIX.t.y;
    }
    f.m[0][0] = GsMWSMATRIX.m[0][0] * 0.000244140625;
    f.m[0][1] = -GsMWSMATRIX.m[1][0] * 0.000244140625;
    f.m[0][2] = -GsMWSMATRIX.m[2][0] * 0.000244140625;
    f.m[1][0] = GsMWSMATRIX.m[0][1] * 0.000244140625;
    f.m[1][1] = -GsMWSMATRIX.m[1][1] * 0.000244140625;
    f.m[1][2] = -GsMWSMATRIX.m[2][1] * 0.000244140625;
    f.m[2][0] = GsMWSMATRIX.m[0][2] * 0.000244140625;
    f.m[2][1] = -GsMWSMATRIX.m[1][2] * 0.000244140625;
    f.m[2][2] = -GsMWSMATRIX.m[2][2] * 0.000244140625;
    f.t.x = GsMWSMATRIX.t.x;
    f.t.y = -GsMWSMATRIX.t.y;
    f.t.z = -GsMWSMATRIX.t.z;
    mtxf_to_mtx_scaled(&f, &gCamera.turned_mtx, 1);
}

/* Builds set from the room's three lights, each at pos: a light with Mode[i] clear fades with its
   distance over its range, one with it set is taken whole; the ambient colour is Ambient. With none
   lit, one black light. rgb is written and never read. */
void light_build_room_lights(GbiLights *set, Vec3i *pos) {
    s32 d[3];
    u8 rgb[4];
    LIGHT_CUT_DATA *light;
    s32 i;
    s32 n;
    s32 k;
    s32 j;

    light = &G.pRoom->pLight[G.Cut_no];
    n = 0;
    for (i = 0; i < 3; i++) {
        if (light->Mode[i] == 0) {
            s32 dist;
            s32 range;
            s32 level;

            d[0] = (pos->x - light->Pos[i][0]) >> 4;
            d[1] = (pos->y - light->Pos[i][1]) >> 4;
            d[2] = (pos->z - light->Pos[i][2]) >> 4;
            dist = SquareRoot0(d[0] * d[0] + d[2] * d[2]);
            range = light->L[i] >> 4;
            level = range - dist;
            if (level < 0) {
                level = 0;
            }
            if (range != 0) {
                rgb[0] = light->Col[i][0] * level / range;
                rgb[1] = light->Col[i][1] * level / (light->L[i] >> 4);
                rgb[2] = light->Col[i][2] * level / (light->L[i] >> 4);
                for (k = 0; k < 3; k++) {
                    set->l[n].col[k] = light->Col[i][k] * level / (light->L[i] >> 4);
                    set->l[n].colc[k] = light->Col[i][k] * level / (light->L[i] >> 4);
                }
                set->l[n].dir[0] = -d[0] >> 4;
                set->l[n].dir[1] = -d[1] >> 4;
                set->l[n].dir[2] = -d[2] >> 4;
                light_set_dir(set, n, -d[0], -d[1], -d[2]);
                n++;
            } else {
                *(s32 *)rgb = 0; // all four bytes
            }
        } else {
            for (k = 0; k < 3; k++) {
                set->l[n].col[k] = light->Col[i][k];
                set->l[n].colc[k] = light->Col[i][k];
            }
            light_set_dir(set, n, -light->Pos[i][0], -light->Pos[i][1], -light->Pos[i][2]);
            n++;
        }
    }
    for (j = 0; j < 3; j++) {
        set->col[j] = light->Ambient[j];
        set->colc[j] = light->Ambient[j];
    }
    if (n == 0) {
        for (k = 0; k < 3; k++) {
            set->l[n].col[k] = 0;
            set->l[n].colc[k] = 0;
        }
        set->l[n].dir[0] = 0;
        set->l[n].dir[1] = 0;
        set->l[n].dir[2] = 0;
        n++;
    }
    set->count = n;
}

void draw_set_obj_position_stub(Vec3i *pos) {

}

void util_unused_stub4(void) {

}

void Flg_on(u32 *p, u32 x) {
    p[x >> 5] |= FLG_BIT(x);
}

/* Clears flag x of the bank p; flag 0 is the top bit of the first word. */
void Flg_off(u32 *p, u32 x) {
    p[x >> 5] &= ~FLG_BIT(x);
}

/* Returns flag x of the bank p, as its bit: not 0 when it is on. */
u32 Flg_ck(u32 *p, u32 x) {
    return p[x >> 5] & FLG_BIT(x);
}

/* Turns the vector p by dir about y into q. */
void Rot_vector(s16 dir, SVECTOR *p, SVECTOR *q) {
    SVECTOR Svec = { 0, dir, 0 };
    MATRIX Tmp_matrix;

    RotMatrix(&Svec, &Tmp_matrix);
    ApplyMatrixSV(&Tmp_matrix, p, q);
}

/* Turns the vector p by dir about y and then by pM's rotation, into q. */
void Rot_vector_super(s16 dir, MATRIX *pM, SVECTOR *p, SVECTOR *q) {
    SVECTOR Svec = { 0, dir, 0 };
    MATRIX Tmp_matrix;

    RotMatrix(&Svec, &Tmp_matrix);
    MulMatrix2(pM, &Tmp_matrix);
    ApplyMatrixSV(&Tmp_matrix, p, q);
}

void Rot_add_matrix(Vec3i *pPos, SVECTOR *pDir, MATRIX *pM, SVECTOR *Add_dir) {
    MATRIX Mat;
    MATRIX Mat2;
    SVECTOR Svec;
    Vec3i Vec;
    s32 sv_y;

    Mat.t.x = pPos->x;
    Mat.t.y = pPos->y;
    Mat.t.z = pPos->z;
    RotMatrix(Add_dir, &Mat);
    MulMatrix2(&Mat, pM);
    MatrixNormal(pM, pM);
    sv_y = pM->m[0][2] * pM->m[0][2];
    sv_y += pM->m[1][2] * pM->m[1][2];
    sv_y += pM->m[2][2] * pM->m[2][2];
    sv_y = (pM->m[0][2] << 12) / (sv_y / 0x1000);
    pDir->x = ratan2(-pM->m[1][2], pM->m[2][2]);
    pDir->y = ratan2(sv_y, SquareRoot12(0x1000 - sv_y * sv_y / 0x1000));
    pDir->z = 0;
    Mat.t.x = 0;
    Mat.t.y = 0;
    Mat.t.z = 0;
    RotMatrix(pDir, &Mat);
    TransposeMatrix(&Mat, &Mat2);
    Svec.x = pM->m[0][0];
    Svec.y = pM->m[1][0];
    Svec.z = pM->m[2][0];
    ApplyMatrix(&Mat2, &Svec, &Vec);
    pDir->z = ratan2(Vec.y, Vec.x);
}

/* Sets Fpos_x and Fpos_z: the point Atd[0].W * 179 / 128 ahead of the object, by its y angle. */
void Set_front_pos(ENEMY_WORK *pEm) {
    SVECTOR Svec;

    Svec.x = (pEm->Atd[0].W * 179) >> 7;
    Svec.z = 0;
    Rot_vector(pEm->Cdir.y, &Svec, &Svec);
    pEm->Fpos_x = pEm->M.t.x + Svec.x;
    pEm->Fpos_z = pEm->M.t.z + Svec.z;
}

void game_main_loop_stub(void) {

}

void util_unused_stub5(void) {

}

void util_unused_stub6(void) {

}

void util_unused_stub7(void) {

}

void util_unused_stub8(void) {

}

void util_unused_stub9(void) {

}

void util_unused_stub10(void) {

}

/* When the player stands in an area that leads from the current cut to another, on that floor, changes to it and
   returns 1. When not, Flg set sets the current cut up again. */
s32 Cut_check(u32 Flg) {
    Global *g = &G;
    VCUT *cp = g->Cccut_next + 1;

    while (cp->Fcut == g->Cut_no) {
        if (cp->Be_flg != 0 && (cp->nFloor == 0xFF || cp->nFloor == g->Player.nFloor)) {
            if (Hit_ck_point4((Vec3i *)&g->Player.M.t.x, cp)) {
                Cut_change(cp->Tcut);
                return 1;
            }
        }
        cp++;
    }
    if (Flg != 0) {
        Cut_change(g->Cut_no);
        return 1;
    }
    return 0;
}

/* Changes to camera cut Fc at once: its view, the place the sounds are heard from, the screen mode for how much it
   has to draw, and its front pictures. */
void Cut_change(u32 Fc) {
    Global *g = &G;

    set_camera_cut(Fc);
    g->Cccut_next = Ccut_serach(Fc);
    if (g->pRoom != NULL) {
        Set_view(g->pRoom->pRcut[g->Cut_no].View_p, g->pRoom->pRcut[g->Cut_no].View_r);
        snd_set_listener((Vec3i *)g->pRoom->pRcut[g->Cut_no].View_p, (Vec3i *)g->pRoom->pRcut[g->Cut_no].View_r);
        SetGeomScreen(g->pRoom->pRcut[g->Cut_no].ViewR >> 7);
    }
    select_video_mode(calc_view_screen_mode());
    room_draw_pr2_depth(0);
}

VCUT *Ccut_serach(u32 Fc) {
    VCUT *pCcut = G.pRoom->pVcut;

    while (pCcut->Fcut != Fc) {
        pCcut++;
    }
    return pCcut;
}

/* whether point p (x, z) is inside the quad cp->Xz: the four edge cross products, the
   last two taken from corner 2 */
s32 Hit_ck_point4(Vec3i *p, VCUT *cp) {
    s32 x;
    s32 y;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;

    e = cp->Xz[0][0];
    f = cp->Xz[0][1];
    x = p->x - e;
    y = p->z - f;
    a = cp->Xz[1][0] - e;
    b = cp->Xz[1][1] - f;
    c = cp->Xz[3][0] - e;
    d = cp->Xz[3][1] - f;
    if (a * y > b * x || c * y < d * x) {
        return 0;
    }
    x -= cp->Xz[2][0] - e;
    y -= cp->Xz[2][1] - f;
    a -= cp->Xz[2][0] - e;
    b -= cp->Xz[2][1] - f;
    c -= cp->Xz[2][0] - e;
    d -= cp->Xz[2][1] - f;
    if (a * y < b * x || c * y > d * x) {
        return 0;
    }
    return 1;
}

/* Returns 1 when p is inside the box q, seen from above, its edges included. */
s32 Hit_ck_box(Vec3i *p, BOX *q) {
    if (q->W < (u32)(p->x - q->X) || q->D < (u32)(p->z - q->Z)) {
        return 0;
    }
    return 1;
}

f32 dist2_2d_f(f32 x0, f32 y0, f32 x1, f32 y1) {
    f32 dx;
    f32 dy;

    dx = x1 - x0;
    dy = y1 - y0;
    return (dx * dx) + (dy * dy);
}

f32 dist2_point_segment_f(f32 x0, f32 y0, f32 x1, f32 y1, f32 px, f32 py) {
    f32 dx = x1 - x0;
    f32 dy = y1 - y0;
    f32 dot = (px - x0) * dx + (py - y0) * dy;

    if (dot == 0.0f) {
        if (px == x0) {
            return dist2_2d_f(px, py, x0, y0);
        }
        return dist2_2d_f(px, py, x1, y1);
    }
    dot /= dx * dx + dy * dy;
    if (dot < 0.0f) {
        return dist2_2d_f(px, py, x0, y0);
    }
    if (dot > 1.0f) {
        return dist2_2d_f(px, py, x1, y1);
    }
    return dist2_2d_f(x0, y0, x0 + dot * dx, y0 + dot * dy);
}

/* A count from 1 to 20 for where the camera is: 20, less the objects' weights on the list scaled by how steep
   the camera looks (its eye-to-target height against the distance) and how near it is to the closest edge of
   G.Cccut's four-point outline, less the room's own number and three flags' amounts. */
s32 calc_view_screen_mode(void) {
    Global *g = &G;
    s32 i;
    f32 sum = 0.0f;
    f32 best = -1.0f;
    ENEMY_WORK **o;
    s32 kind;
    u32 yy;
    u32 xx;
    u32 zz;
    f32 slope;
    f32 k;
    s8 *room;
    s32 n;

    for (i = 0; i < 4; i++) {
        s32 j;
        f32 d;

        j = i == 3 ? 0 : i + 1;
        d = dist2_point_segment_f(G.Cccut->Xz[i][0], G.Cccut->Xz[i][1], G.Cccut->Xz[j][0], G.Cccut->Xz[j][1],
                                 gCamera.eye[0], gCamera.eye[2]);
        if (best == -1.0f || d < best) {
            best = d;
        }
    }
    o = &g->pEnemy[2];
    best = best / 1000000.0f;
    while (o != g->ppEnemy_end) {
        ENEMY_WORK *obj;
        u8 type;

        obj = *o;
        type = obj->Id;
        if (type != 0) {
            if (type < 0x11) {
                kind = 0;
            } else if (type >= 0x40) {
                kind = 0;
            } else {
                kind = obj->Id - 0x10;
            }
            if (obj->Be_flg & EM_BE_THROUGH_CHARACTERS) {
                sum += gEnemyDrawCosts[kind][0];
            } else {
                sum += gEnemyDrawCosts[kind][1];
            }
        }
        o++;
    }
    yy = gCamera.at[1] - gCamera.eye[1];
    yy *= yy;
    xx = gCamera.at[0] - gCamera.eye[0];
    xx *= xx;
    zz = gCamera.at[2] - gCamera.eye[2];
    zz *= zz;
    slope = (f32)yy / ((f32)xx + (f32)zz) * 1000.0f;
    if (slope < 2.25f) {
        k = 0.9f;
    } else if (slope < 16.0f) {
        k = 0.75f;
    } else if (slope < 100.0f) {
        k = 0.55f;
    } else {
        k = 0.45f;
    }
    if (gCamera.at[1] < gCamera.eye[1]) {
        k *= 1.25f;
    }
    if (best < 1.25f) {
        k += 0.35f;
    } else if (best < 2.5f) {
        k += 0.3f;
    } else if (best < 4.0f) {
        k += 0.25f;
    } else if (best < 9.0f) {
        k += 0.2f;
    } else if (best < 64.0f) {
        k += 0.15f;
    } else if (best < 144.0f) {
        k += 0.1f;
    }
    n = 20;
    n -= (s32)(k * sum);
    room = gRoomCutDrawCosts[g->Stage_no][g->Room_no];
    if (room != NULL) {
        n -= room[g->Cut_no];
    }
    if (G.Status_flg & STATUS_GREEN_TINT) {
        n -= 5;
    }
    if (G.System_flg & (SYS_TOFU | SYS_4TH_SURVIVOR)) {
        n -= 5;
    }
    if (G.Status_flg & STATUS_SCENE) {
        n -= 6;
    } else {
        n -= gWeaponDrawCosts[St.Equip_item_id];
    }
    if (n <= 0) {
        n = 1;
    } else if (n > 20) {
        n = 20;
    }
    return n;
}

void cut_request_bg_image(void) {
    Global *g = &G;

    if (Main.bg_changed != 2) {
        if (g->System_flg & SYS_KEEP_BG) {
            g->System_flg &= ~SYS_KEEP_BG;
        } else {
            request_background_picture(gRoomCutPictures[g->Stage_no][g->Room_no][g->Cut_no]);
            request_room_depth_redraw();
        }
    }
}

s32 byteswap16(s32 half) {
    return ((half & 0xFF) << 8) | ((u32) (half << 0x10) >> 0x18);
}

s32 byteswap32(u32 word) {
    return (word << 0x18) | ((word & 0xFF00) << 8) | ((word >> 8) & 0xFF00) | (word >> 0x18);
}
