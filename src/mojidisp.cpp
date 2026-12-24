#include "common.h"
#include "game.h"
#include "draw.h"
#include "main.h"
#include "mojidisp.h"
#include "player.h"
#include "snd.h"
#include "status.h"
#include "tm_rt.h"

extern const char gMojiUnused[4] = ""; /* 4 zero bytes in the game; nothing reads them */

/* What Branch_disp reads: a count, a first x, a step, and where its strings start. */
typedef struct BRANCH_TBL {
    /* 0x0 */ u8 Select_num;
    /* 0x1 */ u8 Mess_ofs;
    /* 0x2 */ u8 Skip_size;
    /* 0x3 */ u8 Home_pos;
    /* 0x4 */ u16 Str_no;
} BRANCH_TBL;

s8 Prop_tbl[] = {
    0, 8, 2, 5, 4, 7, 4, 6, 5, 6, 5, 7, 3, 7, 3, 8,
    4, 7, 6, 8, 1, 8, 2, 10, 1, 12, 1, 12, 1, 12, 1, 12,
    1, 12, 1, 12, 1, 12, 1, 12, 1, 12, 1, 12, 4, 7, 0, 14,
    2, 5, 2, 11, 4, 6, 2, 10, 1, 13, 0, 14, 1, 13, 1, 12,
    1, 12, 1, 12, 2, 11, 1, 13, 0, 14, 4, 7, 1, 13, 1, 13,
    1, 13, 0, 15, 0, 14, 1, 12, 1, 12, 0, 13, 0, 14, 1, 12,
    1, 13, 1, 13, 1, 13, 0, 15, 1, 13, 1, 13, 1, 13, 3, 8,
    0, 15, 3, 8, 4, 7, 0, 14, 0, 14, 2, 10, 2, 10, 3, 9,
    2, 10, 3, 9, 3, 9, 2, 10, 2, 11, 4, 6, 4, 6, 2, 11,
    4, 6, 0, 14, 2, 11, 2, 10, 2, 10, 2, 10, 3, 8, 3, 9,
    3, 8, 2, 11, 2, 11, 0, 14, 2, 11, 2, 11, 3, 9, 0, 0,
};

BRANCH_TBL Branch_tbl[] = {
    { 2, 0xBC, 0x46, 0, 0 },
    { 3, 0x92, 0x2A, 0, 2 },
    { 6, 0x84, 0x1C, 0, 5 },
    { 2, 0xCA, 0x2A, 0, 0xB },
    { 3, 0x84, 0x2A, 0, 0xD },
    { 3, 0x5A, 0x46, 0, 0x10 },
    { 2, 0x5A, 0x62, 0, 0x13 },
};

BRANCH_TBL Branch_u_tbl[] = {
    { 2, 0xD2, 0x32, 0, 0 },
    { 3, 0x7E, 0x46, 0, 2 },
    { 6, 0x84, 0x1C, 0, 5 },
    { 2, 0xC4, 0x2A, 0, 0xB },
    { 3, 0x5A, 0x46, 0, 0xD },
    { 3, 0x70, 0x38, 0, 0x10 },
    { 2, 0x30, 0x90, 0, 0x13 },
};

/* The common messages, in English (SYS_ENGLISH). The letters and commands are charmap.txt's. */
u8 mess_u_data[] = _(
    /*  0 */ "\nIt's an old typewriter.{PAGE 0}"
             "If I had an {COLOR 1}Ink Ribbon{COLOR 0}, I\n"
             "could save my progress...{END 0}",
    /*  1 */ "\nIt's an old typewriter.{PAGE 0}"
             "You can save your progress\n"
             "with this.{PAGE 0}"
             "Will you use the\n"
             "{COLOR 1}Ink Ribbon{COLOR 0}?{CHOICE 0}{END 0}",
    /*  2 */ "\nThe desk is locked.{END 0}",
    /*  3 */ "\nThe desk is locked.{PAGE 0}"
             "Will you use the {COLOR 1}{NAME 0}{COLOR 0}?\n"
             "{CHOICE 0}{END 0}",
    /*  4 */ "\nThere's nothing more.{END 0}",
    /*  5 */ "You have used the\n{COLOR 1}{NAME 0}{COLOR 0}.{END 0}",
    /*  6 */ "Doors can be unlocked\nby a card key.{END 0}",
    /*  7 */ "Will you use the\n"
             "{COLOR 1}{NAME 0}{COLOR 0}?{CHOICE 0}{END 0}",
    /*  8 */ "\nI can't leave Sherry alone.{END 0}",
    /*  9 */ "This key is useless now.\nDiscard?{CHOICE 0}{END 0}",
    /* 10 */ "\nYou unlocked it.{END 0}",
    /* 11 */ "\nIt's locked from inside.{END 0}",
    /* 12 */ "\nIt's locked.{END 0}",
    /* 13 */ "\nIt's locked.{PAGE 0}"
             "A spade is etched under\n"
             "the key hole.{END 0}",
    /* 14 */ "\nIt's locked.{PAGE 0}"
             "A diamond is etched under\n"
             "the key hole.{END 0}",
    /* 15 */ "\nIt's locked.{PAGE 0}"
             "A heart is etched under\n"
             "the key hole.{END 0}",
    /* 16 */ "\nIt's locked.{PAGE 0}"
             "A club is etched under\n"
             "the key hole.{END 0}",
    /* 17 */ "\n    ダミーメッセージ{END 0}",
    /* 18 */ "\n    ダミーメッセージ{END 0}",
    /* 19 */ "\nIt's locked.{PAGE 0}"
             "The door is marked\n"
             "“Power Room”.{END 0}",
    /* 20 */ "\n    ダミーメッセージ{END 0}",
    /* 21 */ "The door is opened with a\ncard key.{END 0}",
    /* 22 */ "\nIt's locked.{PAGE 0}"
             "It's a keyhole for the\n"
             "{COLOR 1}Master Key{COLOR 0}.{END 0}",
    /* 23 */ "\nIt's locked.{END 0}"
);

u16 mess_u_ofs[] = { _offsets(mess_u_data) };

/* The common messages, in Japanese. */
u8 mess_tbl_data[] = _(
    /*  0 */ "\n    古いタイプライターだ{PAGE 0}"
             "  {COLOR 1}インクリボン{COLOR 0}があれば\n"
             "  調査状況をセーブできるのだが{END 0}",
    /*  1 */ "   古いタイプライターだ\n"
             "   調査状況をセーブできます{PAGE 0}"
             "{COLOR 1}インクリボン{COLOR 0}を使いますか?\n"
             "{CHOICE 0}{END 0}",
    /*  2 */ "\n   机にカギがかかっている{END 0}",
    /*  3 */ "\n   机にカギがかかっている{PAGE 0}"
             "{COLOR 1}{NAME 0}{COLOR 0}を使いますか?\n"
             "{CHOICE 0}{END 0}",
    /*  4 */ "\n      もう何もない{END 0}",
    /*  5 */ "\n{COLOR 1}{NAME 0}{COLOR 0}を使った{END 0}",
    /*  6 */ " カードキーがあればドアロックを\n 解除できます{END 0}",
    /*  7 */ "{COLOR 1}{NAME 0}{COLOR 0}を使いますか?\n{CHOICE 0}{END 0}",
    /*  8 */ "\n  シェリーを置いては行けない{END 0}",
    /*  9 */ "このカギはもう必要ないようだ\nすてますか?{CHOICE 0}{END 0}",
    /* 10 */ "\n      カギを外した{END 0}",
    /* 11 */ "\n  向こうからカギがかかっている{END 0}",
    /* 12 */ "\n    カギがかかっている{END 0}",
    /* 13 */ "\n    カギがかかっている{PAGE 0}"
             " カギ穴の下にスペードのマークが\n"
             " 刻まれている{END 0}",
    /* 14 */ "\n    カギがかかっている{PAGE 0}"
             " カギ穴の下にダイヤのマークが\n"
             " 刻まれている{END 0}",
    /* 15 */ "\n    カギがかかっている{PAGE 0}"
             " カギ穴の下にハートのマークが\n"
             " 刻まれている{END 0}",
    /* 16 */ "\n    カギがかかっている{PAGE 0}"
             " カギ穴の下にクラブのマークが\n"
             " 刻まれている{END 0}",
    /* 17 */ "\n    ダミーメッセージ{END 0}",
    /* 18 */ "\n    ダミーメッセージ{END 0}",
    /* 19 */ "\n    カギがかかっている{PAGE 0}\n   “動力室”と書かれている{END 0}",
    /* 20 */ "\n   シャッターの開閉パネルだ{PAGE 0}"
             "    特{F0 07}なカギがなければ\n"
             "    開かないようだ{END 0}",
    /* 21 */ "\n  カードで開くタイプのドアだ{END 0}",
    /* 22 */ "\n    カギがかかっている{PAGE 0}"
             "\n {COLOR 1}マスターキー{COLOR 0}をセットする穴がある{END 0}",
    /* 23 */ "\n    カギがかかっている{END 0}"
);

u16 mess_tbl_ofs[] = { _offsets(mess_tbl_data) };

/* The items' and files' names, in Japanese. */
u8 namelist_data[] = _(
    /*   0 */ "{NAME_END}",
    /*   1 */ "コンバットナイフ{NAME_END}",
    /*   2 */ "ハンドガン{NAME_END}",
    /*   3 */ "ハンドガン{NAME_END}",
    /*   4 */ "カスタムハンドガン{NAME_END}",
    /*   5 */ "マグナム{NAME_END}",
    /*   6 */ "カスタムマグナム{NAME_END}",
    /*   7 */ "ショットガン{NAME_END}",
    /*   8 */ "カスタムショットガン{NAME_END}",
    /*   9 */ "グレネードランチャー{NAME_END}",
    /*  10 */ "グレネードランチャー{NAME_END}",
    /*  11 */ "グレネードランチャー{NAME_END}",
    /*  12 */ "ボウガン{NAME_END}",
    /*  13 */ "コルトS.A.A.{NAME_END}",
    /*  14 */ "スパークショット{NAME_END}",
    /*  15 */ "サブマシンガン{NAME_END}",
    /*  16 */ "火炎放射器{NAME_END}",
    /*  17 */ "ロケットランチャー{NAME_END}",
    /*  18 */ "ガトリングガン{NAME_END}",
    /*  19 */ "マシンガン{NAME_END}",
    /*  20 */ "ハンドガンの弾{NAME_END}",
    /*  21 */ "ショットガンの弾{NAME_END}",
    /*  22 */ "マグナムの弾{NAME_END}",
    /*  23 */ "燃料{NAME_END}",
    /*  24 */ "グレネード弾{NAME_END}",
    /*  25 */ "火炎弾{NAME_END}",
    /*  26 */ "硫酸弾{NAME_END}",
    /*  27 */ "サブマシンガンの弾{NAME_END}",
    /*  28 */ "スパークショット弾{NAME_END}",
    /*  29 */ "ボウガンの矢{NAME_END}",
    /*  30 */ "インクリボン{NAME_END}",
    /*  31 */ "小さなカギ{NAME_END}",
    /*  32 */ "ハンドガンパーツ{NAME_END}",
    /*  33 */ "マグナムパーツ{NAME_END}",
    /*  34 */ "ショットガンパーツ{NAME_END}",
    /*  35 */ "救急スプレー{NAME_END}",
    /*  36 */ "薬品FR-W09{NAME_END}",
    /*  37 */ "薬品AC-W24{NAME_END}",
    /*  38 */ "グリーンハーブ{NAME_END}",
    /*  39 */ "レッドハーブ{NAME_END}",
    /*  40 */ "ブルーハーブ{NAME_END}",
    /*  41 */ "調合したハーブ{NAME_END}",
    /*  42 */ "調合したハーブ{NAME_END}",
    /*  43 */ "調合したハーブ{NAME_END}",
    /*  44 */ "調合したハーブ{NAME_END}",
    /*  45 */ "調合したハーブ{NAME_END}",
    /*  46 */ "調合したハーブ{NAME_END}",
    /*  47 */ "ライター{NAME_END}",
    /*  48 */ "キーピック{NAME_END}",
    /*  49 */ "写真{NAME_END}",
    /*  50 */ "バルブハンドル{NAME_END}",
    /*  51 */ "赤い宝石{NAME_END}",
    /*  52 */ "レッドカードキー{NAME_END}",
    /*  53 */ "ブルーカードキー{NAME_END}",
    /*  54 */ "サーペントストーン{NAME_END}",
    /*  55 */ "ジャガーストーン{NAME_END}",
    /*  56 */ "青い石{NAME_END}",
    /*  57 */ "青い石{NAME_END}",
    /*  58 */ "イーグルストーン{NAME_END}",
    /*  59 */ "ビショッププラグ{NAME_END}",
    /*  60 */ "ルークプラグ{NAME_END}",
    /*  61 */ "ナイトプラグ{NAME_END}",
    /*  62 */ "キングプラグ{NAME_END}",
    /*  63 */ "武器ボックスのカギ{NAME_END}",
    /*  64 */ "信管{NAME_END}",
    /*  65 */ "プラスチック爆弾{NAME_END}",
    /*  66 */ "プラスチック爆弾{NAME_END}",
    /*  67 */ "クランク{NAME_END}",
    /*  68 */ "フィルム{NAME_END}",
    /*  69 */ "フィルム{NAME_END}",
    /*  70 */ "フィルム{NAME_END}",
    /*  71 */ "ユニコーンのメダル{NAME_END}",
    /*  72 */ "オオワシのメダル{NAME_END}",
    /*  73 */ "オオカミのメダル{NAME_END}",
    /*  74 */ "金の歯車{NAME_END}",
    /*  75 */ "マンホールオープナー{NAME_END}",
    /*  76 */ "メインヒューズ{NAME_END}",
    /*  77 */ "ヒューズケース{NAME_END}",
    /*  78 */ "ワクチン{NAME_END}",
    /*  79 */ "ワクチンカートリッジ{NAME_END}",
    /*  80 */ "フィルム{NAME_END}",
    /*  81 */ "ワクチンベース{NAME_END}",
    /*  82 */ "G-ウイルス{NAME_END}",
    /*  83 */ "スペシャルキー{NAME_END}",
    /*  84 */ "ジョイント・Sプラグ{NAME_END}",
    /*  85 */ "ジョイント・Nプラグ{NAME_END}",
    /*  86 */ "電気コード{NAME_END}",
    /*  87 */ "写真{NAME_END}",
    /*  88 */ "小屋のカギ{NAME_END}",
    /*  89 */ "警察署のカギ{NAME_END}",
    /*  90 */ "警察署のカギ{NAME_END}",
    /*  91 */ "警察署のカギ{NAME_END}",
    /*  92 */ "警察署のカギ{NAME_END}",
    /*  93 */ "エ場のカギ{NAME_END}",
    /*  94 */ "エ場のカギ{NAME_END}",
    /*  95 */ "動力室のカギ{NAME_END}",
    /*  96 */ "MOディスク{NAME_END}",
    /*  97 */ "ラボカードキー{NAME_END}",
    /*  98 */ "マスターキー{NAME_END}",
    /*  99 */ "ホームのカギ{NAME_END}",
    /* 100 */ "no item{NAME_END}",
    /* 101 */ "no item{NAME_END}",
    /* 102 */ "no item{NAME_END}",
    /* 103 */ "no item{NAME_END}",
    /* 104 */ "クリスの日記{NAME_END}",
    /* 105 */ "クリスあての調査報告書{NAME_END}",
    /* 106 */ "レオンあてのメモ{NAME_END}",
    /* 107 */ "署内回覧{NAME_END}",
    /* 108 */ "作戦報告書1{NAME_END}",
    /* 109 */ "署長あてのメール{NAME_END}",
    /* 110 */ "署長あてのメールの写し{NAME_END}",
    /* 111 */ "秘書の日記A{NAME_END}",
    /* 112 */ "秘書の日記B{NAME_END}",
    /* 113 */ "作戦報告書2{NAME_END}",
    /* 114 */ "ユーザー登録方法{NAME_END}",
    /* 115 */ "フィルムA{NAME_END}",
    /* 116 */ "フィルムB{NAME_END}",
    /* 117 */ "フィルムC{NAME_END}",
    /* 118 */ "パトロール報告書{NAME_END}",
    /* 119 */ "ジョージの日記{NAME_END}",
    /* 120 */ "署長の手記{NAME_END}",
    /* 121 */ "下水管理{EF 9D}の日報{NAME_END}",
    /* 122 */ "下水管理{EF 9D}ヘのFAX{NAME_END}",
    /* 123 */ "フィルムD{NAME_END}",
    /* 124 */ "GワクチンDEVIL生成方法{NAME_END}",
    /* 125 */ "研究施設保安マニュアル{NAME_END}",
    /* 126 */ "ガスに{EF 9E}する調査報告{NAME_END}",
    /* 127 */ "ルーキーファイル{NAME_END}",
    /* 128 */ "ルーキーファイル{NAME_END}",
    /* 129 */ "no item{NAME_END}",
    /* 130 */ "スペードのカギ{NAME_END}",
    /* 131 */ "ダイヤのカギ{NAME_END}",
    /* 132 */ "机のカギ{NAME_END}",
    /* 133 */ "ハートのカギ{NAME_END}",
    /* 134 */ "クラブのカギ{NAME_END}",
    /* 135 */ "バージンハート{NAME_END}",
    /* 136 */ "4角クランク{NAME_END}",
    /* 137 */ "「DOWN」キー{NAME_END}",
    /* 138 */ "「UP」キー{NAME_END}",
    /* 139 */ "ロッカーのカギ{NAME_END}"
);

u16 namelist_ofs[] = { _offsets(namelist_data) };

/* The items' and files' names, in English. */
u8 gEnglishNameData[] = _(
    /*   0 */ "{NAME_END}",
    /*   1 */ "Knife{NAME_END}",
    /*   2 */ "Hand Gun{NAME_END}",
    /*   3 */ "Hand Gun{NAME_END}",
    /*   4 */ "C. Hand Gun{NAME_END}",
    /*   5 */ "Magnum{NAME_END}",
    /*   6 */ "C. Magnum{NAME_END}",
    /*   7 */ "Shotgun{NAME_END}",
    /*   8 */ "C. Shotgun{NAME_END}",
    /*   9 */ "G. Launcher{NAME_END}",
    /*  10 */ "G. Launcher{NAME_END}",
    /*  11 */ "G. Launcher{NAME_END}",
    /*  12 */ "Bow Gun{NAME_END}",
    /*  13 */ "Colt S.A.A.{NAME_END}",
    /*  14 */ "Spark Shot{NAME_END}",
    /*  15 */ "S. Machine Gun{NAME_END}",
    /*  16 */ "Flamethrower{NAME_END}",
    /*  17 */ "R. Launcher{NAME_END}",
    /*  18 */ "Gatling Gun{NAME_END}",
    /*  19 */ "Machine Gun{NAME_END}",
    /*  20 */ "H. Gun Bullets{NAME_END}",
    /*  21 */ "Shotgun Shells{NAME_END}",
    /*  22 */ "M. Bullets{NAME_END}",
    /*  23 */ "Fuel{NAME_END}",
    /*  24 */ "G. Rounds{NAME_END}",
    /*  25 */ "Flame Rounds{NAME_END}",
    /*  26 */ "Acid Rounds{NAME_END}",
    /*  27 */ "M.G. Bullets{NAME_END}",
    /*  28 */ "S. Shot Bullets{NAME_END}",
    /*  29 */ "Bow Gun Bolts{NAME_END}",
    /*  30 */ "Ink Ribbon{NAME_END}",
    /*  31 */ "Small Key{NAME_END}",
    /*  32 */ "H. Gun Parts{NAME_END}",
    /*  33 */ "Magnum Parts{NAME_END}",
    /*  34 */ "Shotgun Parts{NAME_END}",
    /*  35 */ "F. Aid Spray{NAME_END}",
    /*  36 */ "Chemical FR-W09{NAME_END}",
    /*  37 */ "Chemical AC-W24{NAME_END}",
    /*  38 */ "Green Herb{NAME_END}",
    /*  39 */ "Red Herb{NAME_END}",
    /*  40 */ "Blue Herb{NAME_END}",
    /*  41 */ "Mixed Herb{NAME_END}",
    /*  42 */ "Mixed Herb{NAME_END}",
    /*  43 */ "Mixed Herb{NAME_END}",
    /*  44 */ "Mixed Herb{NAME_END}",
    /*  45 */ "Mixed Herb{NAME_END}",
    /*  46 */ "Mixed Herb{NAME_END}",
    /*  47 */ "Lighter{NAME_END}",
    /*  48 */ "Lockpick{NAME_END}",
    /*  49 */ "Picture{NAME_END}",
    /*  50 */ "Valve Handle{NAME_END}",
    /*  51 */ "Red Jewel{NAME_END}",
    /*  52 */ "Red Card Key{NAME_END}",
    /*  53 */ "Blue Card Key{NAME_END}",
    /*  54 */ "Serpent Stone{NAME_END}",
    /*  55 */ "Jaguar Stone{NAME_END}",
    /*  56 */ "Blue Stone{NAME_END}",
    /*  57 */ "Blue Stone{NAME_END}",
    /*  58 */ "Eagle Stone{NAME_END}",
    /*  59 */ "Bishop Plug{NAME_END}",
    /*  60 */ "Rook Plug{NAME_END}",
    /*  61 */ "Knight Plug{NAME_END}",
    /*  62 */ "King Plug{NAME_END}",
    /*  63 */ "W. Box Key{NAME_END}",
    /*  64 */ "Detonator{NAME_END}",
    /*  65 */ "Plastic Bomb{NAME_END}",
    /*  66 */ "Bomb & Det.{NAME_END}",
    /*  67 */ "Crank{NAME_END}",
    /*  68 */ "Film{NAME_END}",
    /*  69 */ "Film{NAME_END}",
    /*  70 */ "Film{NAME_END}",
    /*  71 */ "Unicorn Medal{NAME_END}",
    /*  72 */ "Eagle Medal{NAME_END}",
    /*  73 */ "Wolf Medal{NAME_END}",
    /*  74 */ "G. Cogwheel{NAME_END}",
    /*  75 */ "Manhole Opener{NAME_END}",
    /*  76 */ "Main Fuse{NAME_END}",
    /*  77 */ "Fuse Case{NAME_END}",
    /*  78 */ "Vaccine{NAME_END}",
    /*  79 */ "Vaccine Cart.{NAME_END}",
    /*  80 */ "Film{NAME_END}",
    /*  81 */ "Base Vaccine{NAME_END}",
    /*  82 */ "G-virus{NAME_END}",
    /*  83 */ "Special Key{NAME_END}",
    /*  84 */ "Joint S Plug{NAME_END}",
    /*  85 */ "Joint N Plug{NAME_END}",
    /*  86 */ "Cord{NAME_END}",
    /*  87 */ "Film{NAME_END}",
    /*  88 */ "Cabin Key{NAME_END}",
    /*  89 */ "Precinct Key{NAME_END}",
    /*  90 */ "Precinct Key{NAME_END}",
    /*  91 */ "Precinct Key{NAME_END}",
    /*  92 */ "Precinct Key{NAME_END}",
    /*  93 */ "C. Panel Key{NAME_END}",
    /*  94 */ "C. Panel Key{NAME_END}",
    /*  95 */ "P. Room Key{NAME_END}",
    /*  96 */ "MO disk{NAME_END}",
    /*  97 */ "Lab Card Key{NAME_END}",
    /*  98 */ "Master Key{NAME_END}",
    /*  99 */ "Platform Key{NAME_END}",
    /* 100 */ "no item{NAME_END}",
    /* 101 */ "no item{NAME_END}",
    /* 102 */ "no item{NAME_END}",
    /* 103 */ "no item{NAME_END}",
    /* 104 */ "CHRIS's diary{NAME_END}",
    /* 105 */ "Mail to Chris{NAME_END}",
    /* 106 */ "Memo to LEON{NAME_END}",
    /* 107 */ "Police memorandum{NAME_END}",
    /* 108 */ "Operation report 1{NAME_END}",
    /* 109 */ "Mail to the chief{NAME_END}",
    /* 110 */ "Mail to the chief{NAME_END}",
    /* 111 */ "Secretary's diary A{NAME_END}",
    /* 112 */ "Secretary's diary B{NAME_END}",
    /* 113 */ "Operation report 2{NAME_END}",
    /* 114 */ "User registration{NAME_END}",
    /* 115 */ "Film A{NAME_END}",
    /* 116 */ "Film B{NAME_END}",
    /* 117 */ "Film C{NAME_END}",
    /* 118 */ "Patrol report{NAME_END}",
    /* 119 */ "Watchman's diary{NAME_END}",
    /* 120 */ "Chief's diary{NAME_END}",
    /* 121 */ "Sewer manager diary{NAME_END}",
    /* 122 */ "Sewer manager fax{NAME_END}",
    /* 123 */ "Film D{NAME_END}",
    /* 124 */ "Vaccine synthesis{NAME_END}",
    /* 125 */ "Lab security manual{NAME_END}",
    /* 126 */ "P-epsilon report{NAME_END}",
    /* 127 */ "Rookie files{NAME_END}",
    /* 128 */ "Rookie files{NAME_END}",
    /* 129 */ "Jill's Report{NAME_END}",
    /* 130 */ "Progress Report{NAME_END}",
    /* 131 */ "Op Instructions{NAME_END}",
    /* 132 */ "Robert's Note{NAME_END}",
    /* 133 */ "Dario's Note{NAME_END}",
    /* 134 */ "Mercenary's log{NAME_END}",
    /* 135 */ "David's letter{NAME_END}",
    /* 136 */ "Jill's Note{NAME_END}",
    /* 137 */ "Rebecca's Report{NAME_END}",
    /* 138 */ "Brad's Note{NAME_END}",
    /* 139 */ "Umbrella Memo{NAME_END}",
    /* 140 */ "Journalist's Note{NAME_END}",
    /* 141 */ "Mother Virus Report{NAME_END}",
    /* 142 */ "Chris's Report{NAME_END}",
    /* 143 */ "Want ad{NAME_END}",
    /* 144 */ "City pamphlet{NAME_END}",
    /* 145 */ "no item{NAME_END}",
    /* 146 */ "Spade Key{NAME_END}",
    /* 147 */ "Diamond Key{NAME_END}",
    /* 148 */ "Desk Key{NAME_END}",
    /* 149 */ "Heart Key{NAME_END}",
    /* 150 */ "Club Key{NAME_END}",
    /* 151 */ "Virgin Heart{NAME_END}",
    /* 152 */ "Square Crank{NAME_END}",
    /* 153 */ "Down Key{NAME_END}",
    /* 154 */ "Up Key{NAME_END}",
    /* 155 */ "Locker Key{NAME_END}"
);

u16 gEnglishNameOffsets[] = { _offsets(gEnglishNameData) };

/* The status screen's messages, in Japanese. */
u8 mess_sub_data[] = _(
    /*   0 */ "「{COLOR 1}{NAME 0}{COLOR 0}」\n"
              "を取りますか?\n"
              "{GAP}{GAP}{GAP}{GAP}{GAP}{GAP}{CHOICE 128}{END 0}",
    /*   1 */ "このままでは\nアイテムを取れません{END 0}",
    /*   2 */ "弾はじゅうぶん\nセットされている{END 0}",
    /*   3 */ "この2つは組み合わす事が\n出来ない{END 0}",
    /*   4 */ "このアイテムを取るには\nスペースが2つ必要です{END 0}",
    /*   5 */ "弾だけでは使いようが無い{END 0}",
    /*   6 */ "「{COLOR 1}{NAME 0}{COLOR 0}」を\n取りました{END 0}",
    /*   7 */ "{EF 9B}は使う必要はなさそうだ{END 0}",
    /*   8 */ "アイテムを入れる\nスペースがありません{END 0}",
    /*   9 */ "つかってない{END 0}{END 0}",
    /*  10 */ "「{COLOR 1}{NAME 0}{COLOR 0}」を\nファイルにとじました{END 0}",
    /*  11 */ "ハーブを調合しますか?\n"
              "\n{GAP}{GAP}{GAP}{GAP}{GAP}{GAP}{CHOICE 128}{END 0}",
    /*  12 */ "つかってない{END 0}",
    /*  13 */ "つかってない{END 0}",
    /*  14 */ "つかってない{END 0}",
    /*  15 */ "つかってない{END 0}",
    /*  16 */ "\n{END 0}",
    /*  17 */ "ミリタリー用ナイフ     \n"
              "いざという時に役立つ武器だ \n"
              "{END 0}",
    /*  18 */ "H&K VP70      \n"
              "9mmパラベラム弾を使用する\n"
              "ドイツH&K社の大型拳銃だ \n"
              "{END 0}",
    /*  19 */ "ブローニングHP      \n"
              "9mmパラベラム弾を使用する\n"
              "ベルギーFN社製の大型拳銃だ\n"
              "{END 0}",
    /*  20 */ "H&K VP70バースト  \n"
              "VP70にストックホルスター\n"
              "を付けたもの 3連射が出来る\n"
              "{END 0}",
    /*  21 */ "デザートイーグル50A.E \n"
              "イスラエル製の軍用大型拳銃で\n"
              "強力なDOT50A.E弾を {PAGE 0}"
              "使用する          \n"
              "イスラエルのIMIによって \n"
              "開発された         \n"
              "{END 0}",
    /*  22 */ "D.E50A.E10インチ \n"
              "ノーマルのデザートイーグルの\n"
              "バレル部分を10インチにし {PAGE 0}"
              "DOT50A.E弾を    \n"
              "より強力に発射出来る    \n"
              "(木製グリップ付き)    \n"
              "{END 0}",
    /*  23 */ "レミントンM1100-P  \n"
              "12ゲージショットシェルを \n"
              "使用する事が出来る     {PAGE 0}"
              "ノーマルのM1100のバレル\n"
              "をカットしているのでサイズが\n"
              "小さい           \n"
              "{END 0}",
    /*  24 */ "レミントンM1100    \n"
              "M1100フルサイズ    \n"
              "セミオートマチックモデル  {PAGE 0}"
              "バレルが長く弾がまとまる  \n"
              "ので強力である       \n"
              "{END 0}",
    /*  25 */ "M79グレネードランチャー \n"
              "多様な弾を使用する事が出来る\n"
              "武器である(アメリカ製)  {PAGE 0}"
              "ストックが切れているので  \n"
              "撃った後の反動が大きい   \n"
              "{END 0}",
    /*  26 */ "M79グレネードランチャー \n"
              "多様な弾を使用する事が出来る\n"
              "武器である(アメリカ製)  {PAGE 0}"
              "ストックが切れているので  \n"
              "撃った後の反動が大きい   \n"
              "{END 0}",
    /*  27 */ "M79グレネードランチャー \n"
              "多様な弾を使用する事が出来る\n"
              "武器である(アメリカ製)  {PAGE 0}"
              "ストックが切れているので  \n"
              "撃った後の反動が大きい   \n"
              "{END 0}",
    /*  28 */ "おもにハンティング用に   \n"
              "使用される強力なボウガンだ \n"
              "{END 0}",
    /*  29 */ "コルト S.A.A.  \n"
              "アーティラリーモデル \n"
              "カウボーイが使っていた銃だ{PAGE 0}"
              "クイックドローが出来る{END 0}",
    /*  30 */ "実験動物撃退用高電圧銃   \n"
              "スパークショット弾を使用する\n"
              "対実験動物用に開発された  {PAGE 0}"
              "射程は3mほどまでだ    \n"
              "{END 0}",
    /*  31 */ "DOT380弾を使用する  \n"
              "ミリタリーアーマメント社の \n"
              "MAC11とよばれている銃だ\n"
              "{END 0}",
    /*  32 */ "化学燃料火炎放射器     \n"
              "アンブレラ社の開発によるもの\n"
              "燃料は小型カートリッジを使用\n"
              "{END 0}",
    /*  33 */ "いわゆるバズーカとよばれる \n"
              "ロケットランチャーである  {PAGE 0}"
              "これならどんなヤツでも   \n"
              "一撃でたおせるだろう    \n"
              "{END 0}",
    /*  34 */ "ワントリガーで大量の弾を\n"
              "バラまける強力な武器だ{PAGE 0}"
              "これならどんなヤツらでも\n"
              "たおせるだろう{END 0}",
    /*  35 */ "ましんがん \n"
              "マシンガンである  {PAGE 0}"
              "これならどんなヤツでも   \n"
              "5、60ぱつでたおせるだろう{PAGE 0}"
              "こんなとこまでよんでも\n"
              "ムダですよ\n"
              "{END 0}",
    /*  36 */ "9×19パラベラム弾    \n"
              "H&K VP70または   \n"
              "ブローニングHPに使用する \n"
              "{END 0}",
    /*  37 */ "ショットシェル       \n"
              "レミントンM1100シリーズ\n"
              "に使用される        \n"
              "{END 0}",
    /*  38 */ "DOT50A.E弾     \n"
              "デザートイーグルに使用する \n"
              "強力な弾だ         \n"
              "{END 0}",
    /*  39 */ "化学燃料\n"
              "火炎放射器に使用する    \n"
              "{END 0}",
    /*  40 */ "グレネードベアリング弾   \n"
              "M79グレネードランチャーに\n"
              "使用する バラまくタイプの弾\n"
              "{END 0}",
    /*  41 */ "グレネード火炎弾      \n"
              "M79グレネードランチャーに\n"
              "使用出来る         \n"
              "{END 0}",
    /*  42 */ "グレネード硫酸弾      \n"
              "M79グレネードランチャーに\n"
              "使用出来る         \n"
              "{END 0}",
    /*  43 */ "DOT380弾       \n"
              "イングラムM11用マガジンだ\n"
              "{END 0}",
    /*  44 */ "スパークショット用の弾   \n"
              "中には電気を撃てる小型ピンが\n"
              "入っている         \n"
              "{END 0}",
    /*  45 */ "ボウガンに使用する事が出来る\n"
              "鉄製のコンパクトな矢だ   \n"
              "{END 0}",
    /*  46 */ "タイプライターに使えば   \n行動を記録する事が出来る  {END 0}",
    /*  47 */ "簡単なカギを開ける事が出来る\n{END 0}",
    /*  48 */ "銃の部品のようだ      \n{END 0}",
    /*  49 */ "マグナムの部品のようだ   \n{END 0}",
    /*  50 */ "ショットガンの部品のようだ \n{END 0}",
    /*  51 */ "体力を全回復する事が出来る \n"
              "スプレーだ         \n"
              "{END 0}",
    /*  52 */ "グレネード弾を火炎弾にかえる\n"
              "事が出来る薬品だ      \n"
              "{END 0}",
    /*  53 */ "グレネード弾を硫酸弾にかえる\n"
              "事が出来る薬品だ      \n"
              "{END 0}",
    /*  54 */ "ここラクーンに生えている  \nめずらしいハーブだ     {END 0}",
    /*  55 */ "ここラクーンに生えている  \nめずらしいハーブだ     {END 0}{END 0}",
    /*  56 */ "ここラクーンに生えている  \nめずらしいハーブだ     {END 0}{END 0}",
    /*  57 */ "グリーンハーブを2つ調合した\n"
              "ものだ           \n"
              "{END 0}",
    /*  58 */ "グリーンハーブとレッドハーブ\nを調合したものだ      {END 0}",
    /*  59 */ "グリーンハーブとブルーハーブ\nを調合したものだ      {END 0}",
    /*  60 */ "グリーンハーブを3つ調合した\nものだ           {END 0}",
    /*  61 */ "グリーンハーブ2つに    \nブルーハーブを調合したものだ{END 0}",
    /*  62 */ "グリーン、ブルー、レッドの \n3つを調合したものだ    {END 0}",
    /*  63 */ "オイルライターだ      \n{END 0}",
    /*  64 */ "キーピック         \n"
              "簡単なカギなら外す事が出来る\n"
              "{END 0}",
    /*  65 */ "まだあたらしい写真だ    {END 0}",
    /*  66 */ "これでバルブを開け閉め出来る{END 0}",
    /*  67 */ "血のように赤い宝石だ    \n"
              "にぎりこぶしぐらいの大きさ\n"
              "がある  \n"
              "{END 0}",
    /*  68 */ "プラスチック製のカード \n"
              "『武器庫』と書いてある \n"
              "{END 0}",
    /*  69 */ "プラスチック製のカード   \n"
              "『ホール 電{F0 46}ロック』 \n"
              "と書いてある        \n"
              "{END 0}",
    /*  70 */ "15cmぐらいの大きさの石だ\n"
              "蛇のすがたが刻まれている  \n"
              "{END 0}",
    /*  71 */ "15cmぐらいの大きさの石だ\n"
              "ジャガーのすがたが刻んである\n"
              "{END 0}",
    /*  72 */ "何かの動物が刻まれている  \n"
              "われたようにいびつな形をして\n"
              "いる            \n"
              "{END 0}",
    /*  73 */ "何かの動物が刻まれている  \n"
              "われたようにいびつな形をして\n"
              "いる            \n"
              "{END 0}",
    /*  74 */ "15cmぐらいの大きさの石だ\n"
              "ワシのすがたが刻まれている \n"
              "{END 0}",
    /*  75 */ "何かのプラグのようだ    \n"
              "チェスの「ビショップ」の形が\n"
              "かたどられている      {END 0}",
    /*  76 */ "何かのプラグのようだ    \n"
              "チェスの「ルーク」の形がかた\n"
              "どられている        {END 0}",
    /*  77 */ "何かのプラグのようだ    \n"
              "チェスの「ナイト」の形がかた\n"
              "どられている        {END 0}",
    /*  78 */ "何かのプラグのようだ    \n"
              "チェスの「キング」の形がかた\n"
              "どられている        {END 0}",
    /*  79 */ "かわった形をしているカギだ \n"
              "プレートにアンブレラのマーク\n"
              "がみえるが・・・      {END 0}",
    /*  80 */ "爆弾を爆発させるためのものだ\n"
              "これだけで使っても意味が無い\n"
              "{END 0}",
    /*  81 */ "この量なら、もろくなったカベ\n"
              "ぐらいは爆破できるだろう  \n"
              "爆発させるには信管がいる  \n"
              "{END 0}",
    /*  82 */ "これで、もろくなっている  \n"
              "ところを爆破する事が出来る \n"
              "{END 0}",
    /*  83 */ "先が4角形になっている   \n{END 0}",
    /*  84 */ "このままではどんな写真が  \n写っているかわからない   {END 0}",
    /*  85 */ "このままではどんな写真が  \n写っているかわからない   {END 0}",
    /*  86 */ "このままではどんな写真が  \n写っているかわからない   {END 0}",
    /*  87 */ "裏に何か刻まれている    {PAGE 0}"
              "“どうかみちびいて下さい  \n"
              " 石像になるまで待っていた \n"
              " 美しきおとめの下ヘ・・・”{END 0}",
    /*  88 */ "オオワシの姿が刻まれている \n"
              "何か特殊な使いみちでもあるの\n"
              "だろうか?         {END 0}",
    /*  89 */ "オオカミの姿が刻まれている \n"
              "何か特殊な使いみちでもあるの\n"
              "だろうか?         {END 0}",
    /*  90 */ "メッキがぬられている    \n"
              "大きいが、時計などに使われて\n"
              "いるものと大差無くみえる  {END 0}",
    /*  91 */ "マンホールを開けるツールだ {END 0}",
    /*  92 */ "これで研究所の電源を回復する\nことができる        {END 0}",
    /*  93 */ "大型ヒューズのケースだ   \n"
              "超電導体を入れるため特殊な \n"
              "ケースになっている     {END 0}",
    /*  94 */ "これでシェリーを救う事が  \n出来るはずだ        {END 0}",
    /*  95 */ "ワクチンを作るためのものだ \n"
              "まずワクチンベースを作らなく\n"
              "てはならない        {END 0}",
    /*  96 */ "このままではどんな写真が  \n写っているかわからない   {END 0}",
    /*  97 */ "カートリッジを処理機に \n入れて処理したものだ    {END 0}",
    /*  98 */ "ゲル状でパープルカラーの  \n物体が入っている      {END 0}",
    /*  99 */ "どこかに開かないロッカーが \nあるはずだ         {END 0}",
    /* 100 */ "大電力プラグ        \n"
              "大がかりな発電装置を動かすの\n"
              "に必要なものだ       {END 0}",
    /* 101 */ "大電力プラグ        \n"
              "大がかりな発電装置を動かすの\n"
              "に必要なものだ       {END 0}",
    /* 102 */ "小電力用のケーブルコードだ \n"
              "コードが切れているところに \n"
              "使えるはずだ        {END 0}",
    /* 103 */ "ジョンと写っている写真だ  \n{END 0}",
    /* 104 */ "これで裏の小屋に出入り出来る\n{END 0}",
    /* 105 */ "「スペード」の形がかたどられ\nている           {END 0}",
    /* 106 */ "トランプに使われる「ダイヤ」\nの形がかたどられている   {END 0}",
    /* 107 */ "トランプに使われる「ハート」\nの形がかたどられている   {END 0}",
    /* 108 */ "トランプに使われる「クラブ」\nの形がかたどられている   {END 0}",
    /* 109 */ "コントロールパネルを    \n"
              "動かすためのカギだ     \n"
              "“D”と刻まれている    {END 0}",
    /* 110 */ "コントロールパネルを    \n"
              "動かすためのカギだ     \n"
              "“U”と刻まれている    {END 0}",
    /* 111 */ "特殊な形をしている     \n"
              "これで動力室に入る事が出来る\n"
              "だろう           {END 0}",
    /* 112 */ "ラベルに          \n"
              "“カーゴルーム・チェック用”\n"
              "と書いてある        \n"
              "{END 0}",
    /* 113 */ "実験室に入るためのカードキー\nのようだ          {END 0}",
    /* 114 */ "かなり重要なカギのようだ  \n{END 0}",
    /* 115 */ "{F0 02}車の発車の{F0 16}備を     \n急がなければ!       {END 0}"
);

u16 mess_sub_ofs[] = { _offsets(mess_sub_data) };

/* The status screen's messages, in English. */
u8 gEnglishSubMessageData[] = _(
    /*   0 */ "Will you take the\n"
              "{COLOR 1}{NAME 0}{COLOR 0}?\n"
              "{GAP}{GAP}{GAP}{GAP}{GAP}{GAP}{CHOICE 128}{END 0}",
    /*   1 */ "You can't carry any\nmore items.{END 0}",
    /*   2 */ "It's already\nfully loaded.{END 0}",
    /*   3 */ "You can't combine\nthese items.{END 0}",
    /*   4 */ "You need two item \n"
              "spaces to obtain \n"
              "this item.{END 0}",
    /*   5 */ "These bullets can't\n"
              "be used by\n"
              "themselves.{END 0}",
    /*   6 */ "You've taken the\n{COLOR 1}{NAME 0}{COLOR 0}.{END 0}",
    /*   7 */ "You don't need to\nuse this right now.{END 0}",
    /*   8 */ "You need more\n"
              "inventory space to\n"
              "hold this item.{END 0}",
    /*   9 */ "UNUSED{END 0}{END 0}",
    /*  10 */ "The {COLOR 1}{NAME 0}{COLOR 0}\nhas been filed.{END 0}",
    /*  11 */ "Will you mix \n"
              "the herb?\n"
              "{GAP}{GAP}{GAP}{GAP}{GAP}{GAP}{CHOICE 128}{END 0}",
    /*  12 */ "UNUSED{END 0}",
    /*  13 */ "UNUSED{END 0}",
    /*  14 */ "UNUSED{END 0}",
    /*  15 */ "UNUSED{END 0}",
    /*  16 */ "\n{END 0}",
    /*  17 */ "A combat knife.\n"
              "It could come in\n"
              "handy...{END 0}",
    /*  18 */ "H&K VP70.\n"
              "Manufactured by\n"
              "H&K, Germany.{PAGE 0}"
              "It uses 9mm\n"
              "parabellum rounds.{END 0}",
    /*  19 */ "Browning HP.\n"
              "Manufactured by\n"
              "FN, Belgium.{PAGE 0}"
              "It uses 9mm\n"
              "parabellum rounds.{END 0}",
    /*  20 */ "H&K VP70 Burst.\n"
              "VP70 with a stock\n"
              "holster.{PAGE 0}"
              "Capable of firing\n"
              "three round auto\n"
              "bursts.{END 0}",
    /*  21 */ "Desert Eagle 50A.E.\n"
              "A high caliber\n"
              "magnum pistol.{PAGE 0}"
              "It uses powerful\n"
              "DOT50A.E rounds.\n"
              "By IMI, Israel.{END 0}",
    /*  22 */ "D.E.50A.E. 10 inch\n"
              "10 inch barrel is\n"
              "put on to D.E.50A.E.\n"
              "{PAGE 0}"
              "it can fire DOT50A.E.\n"
              "rounds more \n"
              "powerfully.{END 0}",
    /*  23 */ "Remington M1100-P.\n"
              "It uses 12 gauge\n"
              "rounds.{PAGE 0}"
              "Smaller than a\n"
              "standard M1100, as\n"
              "its barrel is cut.{END 0}",
    /*  24 */ "Remington M1100.\n"
              "M1100 full size\n"
              "semi-automatic.{PAGE 0}"
              "The longer barrel\n"
              "results in more\n"
              "concentrated blasts.{END 0}",
    /*  25 */ "M79 Grenade\n"
              "Launcher. Various\n"
              "rounds can be used.{PAGE 0}"
              "The cut stock causes\n"
              "a greater recoil.\n"
              "Made in the USA.{END 0}",
    /*  26 */ "M79 Grenade\n"
              "Launcher. Various\n"
              "rounds can be used.{PAGE 0}"
              "The cut stock causes\n"
              "a greater recoil.\n"
              "Made in the USA.{END 0}",
    /*  27 */ "M79 Grenade\n"
              "Launcher. Various\n"
              "rounds can be used.{PAGE 0}"
              "The cut stock causes\n"
              "a greater recoil.\n"
              "Made in the USA.{END 0}",
    /*  28 */ "A powerful bow gun\n"
              "primarily used to\n"
              "hunt large game.{END 0}",
    /*  29 */ "Colt S.A.A.\n"
              "Artillery model.\n"
              "{PAGE 0}"
              "Used by cowboys\n"
              "in the Wild West.\n"
              "Designed for a\n"
              "{PAGE 0}"
              "quick draw.{END 0}",
    /*  30 */ "High voltage gun to\n"
              "repel experimental\n"
              "animals.{PAGE 0}"
              "It uses Spark Shot\n"
              "rounds and has a\n"
              "range of 10 feet.{END 0}",
    /*  31 */ "MAC11. Manufactured\n"
              "by Military\n"
              "Armament CORP.{PAGE 0}"
              "It uses DOT380\n"
              "rounds.{END 0}",
    /*  32 */ "Chemical fuel flame-\n"
              "thrower made by\n"
              "Umbrella Inc.{PAGE 0}"
              "The fuel is fed\n"
              "from a small\n"
              "cartridge.{END 0}",
    /*  33 */ "A rocket launcher.{PAGE 0}"
              "One shot from this\n"
              "should kill any\n"
              "enemy.{END 0}",
    /*  34 */ "A powerful weapon\n"
              "that sprays bullets\n"
              "into targets.{PAGE 0}"
              "I should be able to\n"
              "defeat any enemy\n"
              "with this.{END 0}",
    /*  35 */ " \n"
              " {PAGE 0}"
              " \n"
              " \n"
              "{END 0}",
    /*  36 */ "9x19 parabellum\n"
              "rounds that can be\n"
              "used for either the{PAGE 0}"
              "H&K VP70 or\n"
              "Browning HP.{END 0}",
    /*  37 */ "Shotgun shells.\n"
              "For the Remington\n"
              "M1100 series.{END 0}",
    /*  38 */ "DOT50A.E. rounds.\n"
              "Magnum rounds for\n"
              "the Desert Eagle.{END 0}",
    /*  39 */ "Chemical fuel that\n"
              "can be used with the\n"
              "flamethrower.{END 0}",
    /*  40 */ "Grenade bearing\n"
              "rounds. Used for M79\n"
              "Grenade Launcher.{END 0}",
    /*  41 */ "Grenade Flame\n"
              "Rounds. For the M79\n"
              "Grenade Launcher.{END 0}",
    /*  42 */ "Grenade Acid Rounds.\n"
              "For the M79 Grenade\n"
              "Launcher.{END 0}",
    /*  43 */ "DOT380 rounds.\n"
              "A magazine for the\n"
              "Ingram M11.{END 0}",
    /*  44 */ "Spark Shot rounds\n"
              "that house a small\n"
              "pin used to conduct{PAGE 0}"
              "electric current.{END 0}",
    /*  45 */ "Compact iron bolts\n"
              "that can be used\n"
              "with a bow gun.{END 0}",
    /*  46 */ "I can type in my\nprogress with this.{END 0}",
    /*  47 */ "It looks like the\nkey to a desk.{END 0}",
    /*  48 */ "They look like\nparts for a gun.{END 0}",
    /*  49 */ "They look like\n"
              "parts for a\n"
              "magnum.{END 0}",
    /*  50 */ "They look like\n"
              "parts for a\n"
              "shotgun.{END 0}",
    /*  51 */ "This will completely\nrestore my vitality.{END 0}",
    /*  52 */ "It converts grenade\n"
              "rounds into flame \n"
              "rounds.{END 0}",
    /*  53 */ "It converts grenade\n"
              "rounds into acid \n"
              "rounds.{END 0}",
    /*  54 */ "Special herbs that\n"
              "grow in the Raccoon\n"
              "City region.{END 0}",
    /*  55 */ "Special herbs that\n"
              "grow in the Raccoon\n"
              "City region.{END 0}",
    /*  56 */ "Special herbs that\n"
              "grow in the Raccoon\n"
              "City region.{END 0}",
    /*  57 */ "A mixture of 2 green\nherbs.{END 0}",
    /*  58 */ "A mixture of 1 green\nherb and 1 red herb.{END 0}",
    /*  59 */ "A mixture of 1 green\n"
              "herb and 1 blue\n"
              "herb.{END 0}",
    /*  60 */ "A mixture of 3 green\nherbs.{END 0}",
    /*  61 */ "A mixture of 2 green\n"
              "herbs and 1 blue\n"
              "herb.{END 0}",
    /*  62 */ "A mixture of 1 green\n"
              "herb, 1 blue herb\n"
              "and 1 red herb.{END 0}",
    /*  63 */ "An oil lighter.\n{END 0}",
    /*  64 */ "A lockpick. I can\n"
              "unlock the simple\n"
              "locks with this.\n"
              "{END 0}",
    /*  65 */ "A picture taken\nfairly recently.{END 0}",
    /*  66 */ "I can open/close the\nvalves with this.{END 0}",
    /*  67 */ "A blood-red jewel\n"
              "about the size of\n"
              "a fist.\n"
              "{END 0}",
    /*  68 */ "A plastic card.\n"
              "It reads:\n"
              "Weapon Storage.\n"
              "{END 0}",
    /*  69 */ "A plastic card.\n"
              "It reads: Hall \n"
              "electronic lock.\n"
              "{END 0}",
    /*  70 */ "A six inch stone\n"
              "with a snake etched\n"
              "on the side.\n"
              "{END 0}",
    /*  71 */ "A six inch stone\n"
              "with a jaguar\n"
              "etched.\n"
              "{END 0}",
    /*  72 */ "Half of an animal\n"
              "is etched on the\n"
              "stone fragment.{END 0}",
    /*  73 */ "Half of an animal\n"
              "is etched on the\n"
              "stone fragment.{END 0}",
    /*  74 */ "A six inch stone\n"
              "with an eagle\n"
              "etched.\n"
              "{END 0}",
    /*  75 */ "A plug of some sort\n"
              "in the shape of\n"
              "a bishop.{END 0}",
    /*  76 */ "A plug of some sort\n"
              "in the shape of\n"
              "a rook.{END 0}",
    /*  77 */ "A plug of some sort\n"
              "in the shape of\n"
              "a knight.{END 0}",
    /*  78 */ "A plug of some sort\n"
              "in the shape of\n"
              "a king.{END 0}",
    /*  79 */ "An odd-shaped key.\n"
              "Umbrella's logo is\n"
              "on the key ring...{END 0}",
    /*  80 */ "It's a charge\n"
              "detonator. It's\n"
              "useless by itself.\n"
              "{END 0}",
    /*  81 */ "Enough C4 to clear\n"
              "the wall, but it\n"
              "needs a detonator.\n"
              "{END 0}",
    /*  82 */ "I can clear the\n"
              "wreckage away\n"
              "with this.\n"
              "{END 0}",
    /*  83 */ "The end is\nsquare-shaped.{END 0}",
    /*  84 */ "I can't tell what's\n"
              "on the film until\n"
              "I develop it.{END 0}",
    /*  85 */ "I can't tell what's\n"
              "on the film until\n"
              "I develop it.{END 0}",
    /*  86 */ "I can't tell what's\n"
              "on the film until\n"
              "I develop it.{END 0}",
    /*  87 */ "Something is\n"
              "engraved on\n"
              "the back.{PAGE 0}"
              "“Please guide me to\n"
              "the beautiful maiden\n"
              "who turned into{PAGE 0}"
              "stone as she\n"
              "waited for me.”{END 0}",
    /*  88 */ "An eagle is etched.{END 0}",
    /*  89 */ "A wolf is etched.{END 0}",
    /*  90 */ "It's gold-plated. It\n"
              "looks like a large\n"
              "clock cog.{END 0}",
    /*  91 */ "A tool to open the\nmanhole lid.{END 0}",
    /*  92 */ "I can restore the\n"
              "power to the lab\n"
              "with this.{END 0}",
    /*  93 */ "A case for\n"
              "industrial fuses.{PAGE 0}"
              "It's been designed\n"
              "for superconductor\n"
              "fuses.{END 0}",
    /*  94 */ "I can save Sherry\nwith this.{END 0}",
    /*  95 */ "Used to create the\n"
              "vaccine. I need the\n"
              "base vaccine first.{END 0}",
    /*  96 */ "I can't tell what's\n"
              "on the film until\n"
              "I develop it.{END 0}",
    /*  97 */ "Vaccine cartridge\n"
              "processed with\n"
              "the activator.{END 0}",
    /*  98 */ "A purple object in a\ngel-like state.{END 0}",
    /*  99 */ "There must be an\n"
              "unopened locker\n"
              "somewhere.{END 0}",
    /* 100 */ "High power plug.\n"
              "Used to activate\n"
              "large generators.{END 0}",
    /* 101 */ "High power plug.\n"
              "Used to activate\n"
              "large generators.{END 0}",
    /* 102 */ "A cord to connect\n"
              "wires on small\n"
              "electric devices.{END 0}",
    /* 103 */ "A picture taken\n"
              "fairly recently.\n"
              "{END 0}",
    /* 104 */ "I can access the\n"
              "cabin in the rear\n"
              "with this.{END 0}",
    /* 105 */ "It's in the shape of\na spade.{END 0}",
    /* 106 */ "It's in the shape of\na diamond.{END 0}",
    /* 107 */ "It's in the shape of\na heart.{END 0}",
    /* 108 */ "It's in the shape of\na club.{END 0}",
    /* 109 */ "A control panel key.\n"
              "The letter “D” is\n"
              "etched.{END 0}",
    /* 110 */ "A control panel key.\n"
              "The letter “U” is\n"
              "etched.{END 0}",
    /* 111 */ "It looks unique.\n"
              "Now I can access\n"
              "the power room.{END 0}",
    /* 112 */ "The label says\n"
              "“For Cargo Room\n"
              "Verification”.{END 0}",
    /* 113 */ "It looks like a\n"
              "card key for lab\n"
              "access.{END 0}",
    /* 114 */ "It looks very\nimportant.{END 0}",
    /* 115 */ "I have to hurry and\n"
              "get that train\n"
              "operational!{END 0}"
);

u16 gEnglishSubMessageOffsets[] = { _offsets(gEnglishSubMessageData) };

/* The third message table (the PlayStation reads it for attribute 0xC00), and where each of its 18 strings starts.
   Nothing in this game reads it. In this game's letters the sixth says ダッシュ (dash), the twelfth キャンセル (cancel), then
   STEREO and MONO; the others make no words. */
u8 mess_etc_data[] = {
    0x0A, 0x77, 0x0A, 0x48, 1, 0,
    0x0A, 0x31, 0x0A, 0x94, 1, 0,
    0x09, 0x1F, 0x09, 0x32, 0x0A, 0xA5, 1, 0,
    0x09, 0x21, 0x09, 0x32, 0x0A, 0xA5, 1, 0,
    0x0A, 0xA0, 0x0A, 0x41, 0x38, 0x0A, 0x36, 0x0A, 0x2C, 1, 0,
    0xDF, 0xF6, 0xB2, 0xF4, 1, 0,
    0x0A, 0x30, 0x5A, 0x7F, 1, 0,
    0x0B, 0x3C, 0x0A, 0x66, 0x0A, 0xDC, 1, 0,
    0x09, 0x1E, 0x0A, 0x0A, 0x0A, 0x30, 0x5A, 1, 0,
    0x09, 0x20, 0x0A, 0x0A, 0x0A, 0x30, 0x5A, 1, 0,
    0x0A, 0x24, 0x0A, 0xA6, 1, 0,
    0xAD, 0xF3, 0xD4, 0xB4, 0xCF, 1, 0,
    0x2F, 0x30, 0x21, 0x2E, 0x21, 0x2B, 1, 0,
    0x29, 0x2B, 0x2A, 0x2B, 1, 0,
    0x09, 0x1E, 1, 0,
    0x09, 0x20, 1, 0,
    0x09, 0x1F, 1, 0,
    0x09, 0x21, 1, 0,
};

u16 mess_etc_ofs[] = {
    0, 6, 0xC, 0x14, 0x1C, 0x27, 0x2D, 0x33, 0x3B, 0x44, 0x4D, 0x53, 0x5A, 0x62, 0x68, 0x6C, 0x70, 0x74,
};

/* The answers to a question, each in Japanese and then in English. */
u8 branch_data[] = _(
    /*  0 */ "Yes{END 0}",
    /*  1 */ "Yes{END 0}",
    /*  2 */ "No{END 0}",
    /*  3 */ "No{END 0}",
    /*  4 */ "左{END 0}",
    /*  5 */ "Left{END 0}",
    /*  6 */ "右{END 0}",
    /*  7 */ "Right{END 0}",
    /*  8 */ "{EF E1}さない{END 0}",
    /*  9 */ "No{END 0}",
    /* 10 */ "1{END 0}",
    /* 11 */ "1{END 0}",
    /* 12 */ "2{END 0}",
    /* 13 */ "2{END 0}",
    /* 14 */ "3{END 0}",
    /* 15 */ "3{END 0}",
    /* 16 */ "4{END 0}",
    /* 17 */ "4{END 0}",
    /* 18 */ "5{END 0}",
    /* 19 */ "5{END 0}",
    /* 20 */ "6{END 0}",
    /* 21 */ "6{END 0}",
    /* 22 */ "上{END 0}",
    /* 23 */ "Up{END 0}",
    /* 24 */ "下{END 0}",
    /* 25 */ "Down{END 0}",
    /* 26 */ "左{END 0}",
    /* 27 */ "Left{END 0}",
    /* 28 */ "右{END 0}",
    /* 29 */ "Right{END 0}",
    /* 30 */ "{F0 42}がえない{END 0}",
    /* 31 */ "Cancel{END 0}",
    /* 32 */ "Yes{END 0}",
    /* 33 */ "Yes{END 0}",
    /* 34 */ "No{END 0}",
    /* 35 */ "No{END 0}",
    /* 36 */ "{F0 41}を{F0 40}す{END 0}",
    /* 37 */ "Original{END 0}",
    /* 38 */ "マシンガン{END 0}",
    /* 39 */ "Machine Gun{END 0}",
    /* 40 */ "サイドパック{END 0}",
    /* 41 */ "Side Pack{END 0}"
);

u16 branch_ofs[] = { _offsets(branch_data) };

u8 ascii_tbl[2][17] = { "0123456789ABCDEF", "0123456789abcdef" };

u32 Moji_count;
u32 Sprt_count;
u32 Sprt8_count;
s32 gIsChoiceShown;
MOJIDISP Moji;
TexImageHeader gFontTex;

/* Prints a line in the small font at x, y in colour c, for this frame only; %c, %s and %d as in Print_main. */
void Print8(u32 x, u32 y, u32 c, u32 p, const char *pPtr, ...) {
    Print_main(x, y, (c << 4) | p, (s32 *)&pPtr);
}

/* Prints a line in the 14-high font at x, y in colour c, for this frame only; %c, %s and %d as in Print_main. */
void Print14(u32 x, u32 y, u32 c, u32 p, const char *pPtr, ...) {
    Print_main(x, y, (c << 4) | MOJI_FONT_14 | p, (s32 *)&pPtr);
}

/* A small sprintf: %c, %s, %d with an optional width; writes x, y, flags, then the text into Moji's
   command list, and returns the text's length. One variable, i, is the % position, the
   divisor, the count and the result. */
s32 Print_main(u32 x, u32 y, u32 attr, s32 *pSave) {
    u8 *pPtr;
    s32 *ap;
    s32 H_ctr;
    u8 *pBp;
    s32 Hikisu;
    s32 i;
    s32 Loop_ctr;
    s32 Keta;
    s32 pm;
    s32 j;
    u8 *tp;

    pPtr = (u8 *)*pSave;
    ap = pSave + 1;
    H_ctr = 0;
    if (*pPtr == 0 || (pBp = Moji.pBuff_ptr) >= &Moji.Moji_buff[0x3E0]) {
        return 0;
    }
    ((s16 *)pBp)[0] = byteswap16((s16)x);
    ((s16 *)pBp)[1] = byteswap16((s16)y);
    ((s16 *)pBp)[2] = byteswap16((s16)attr);
    pBp += 6;
    tp = ascii_tbl[0];
    do {
        if (*pPtr == '%') {
            H_ctr++;
            ap++;
            i = (s32)pPtr++;
            Hikisu = ap[-1];
            Loop_ctr = 0;
            while ((u32)(*pPtr - '0') < 10) {
                Loop_ctr *= 10;
                Loop_ctr += *pPtr++ - '0';
            }
            switch (*pPtr++) {
            case 's':
                while (*(u8 *)Hikisu != 0) {
                    *pBp++ = *(u8 *)Hikisu;
                    Hikisu++;
                }
                break;
            case 'c':
                *pBp++ = Hikisu;
                break;
            case 'd':
                pm = 1;
                if (Hikisu < 0) {
                    pm = -1;
                    *pBp++ = '-';
                }
                for (i = Keta = 1; Hikisu * pm / i >= 10; Keta++) {
                    i *= 10;
                }
                if (Loop_ctr != 0) {
                    j = Loop_ctr - Keta;
                    if (pm == -1) {
                        j--;
                        Loop_ctr--;
                        for (; j > 0; j--, Loop_ctr--) {
                            *pBp = '-';
                            pBp[-1] = ' ';
                            pBp++;
                        }
                    } else {
                        for (; j > 0; j--, Loop_ctr--) {
                            *pBp++ = ' ';
                        }
                    }
                    while (Loop_ctr != 0) {
                        *pBp++ = tp[(Hikisu / i % 10) * pm];
                        Hikisu %= i;
                        i /= 10;
                        Loop_ctr--;
                    }
                } else {
                    do {
                        *pBp++ = tp[(Hikisu / i % 10) * pm];
                        Hikisu %= i;
                        i /= 10;
                        Keta--;
                    } while (Keta != 0);
                }
                break;
            default:
                ap = pSave + 1;
                H_ctr--;
                for (i = 0; i < H_ctr; i++) {
                    ap++;
                }
                pPtr = (u8 *)i; /* the game's own slip: the count, where the % position was meant */
                goto literal;
            }
        } else {
        literal:
            *pBp++ = *pPtr++;
        }
    } while (*pPtr != 0);
    *pBp++ = 0;
    i = pBp - (u8 *)Moji.pBuff_ptr - 7;
    Moji.pBuff_ptr = (void *)(((u32)pBp + 1) / 2 * 2);
    return i;
}

/* Starts message Mess_no. MESS_ATTR_PLACE_MASK of Attr gives its table and a fixed place; with
   MESS_ATTR_PLACE_GIVEN Pos_xy is the place and MESS_ATTR_TABLE_MASK picks the table.
   Stop_data stop the game while it shows. -1 when a message is already up. */
s32 Mess_set(u32 Pos_xy, u16 Attr, u32 Mess_no, u32 Stop_data) {
    MOJIDISP *pMoji = &Moji;
    Global *g = &G;

    if (pMoji->Mess_flg & MESS_ACTIVE) {
        return -1;
    }
    pMoji->Stop_data = Stop_data;
    pMoji->Mess_flg = MESS_ACTIVE;
    pMoji->Mess_r_no0 = 0;
    pMoji->Mess_attr = 3;
    g->Status_flg |= STATUS_NO_MENU;
    pMoji->Stop_keep = g->Stop_flg;
    switch (Attr & MESS_ATTR_PLACE_MASK) {
    case MESS_ATTR_PLACE_COMMON:
        pMoji->Pos_x_def = 0x22;
        pMoji->Pos_y_def = 0xB9;
        pMoji->Mess_type = 0x80;
        pMoji->Mess_attr = MESS_ATTR_CHOICE_SOUND | 3;
        if (g->System_flg & SYS_ENGLISH) {
            pMoji->Mess_attr = MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | 3;
            pMoji->Mess_top = mess_u_ofs[Mess_no] + mess_u_data;
        } else {
            pMoji->Mess_top = mess_tbl_ofs[Mess_no] + mess_tbl_data;
        }
        break;
    case MESS_ATTR_PLACE_SUB:
        pMoji->Pos_x_def = 0x22;
        pMoji->Pos_y_def = 0xBA;
        pMoji->Mess_type = 0x80;
        pMoji->Mess_attr = MESS_ATTR_TABLE_SUB | 3;
        if (g->System_flg & SYS_ENGLISH) {
            pMoji->Mess_attr = MESS_ATTR_TABLE_SUB | MESS_ATTR_PROPORTIONAL | 3;
            pMoji->Mess_top = gEnglishSubMessageOffsets[Mess_no] + gEnglishSubMessageData;
        } else {
            pMoji->Mess_top = mess_sub_ofs[Mess_no] + mess_sub_data;
        }
        break;
    case MESS_ATTR_PLACE_ROOM:
        pMoji->Pos_x_def = 0x22;
        pMoji->Pos_y_def = 0xB9;
        pMoji->Mess_attr = MESS_ATTR_TABLE_ROOM | 3;
        pMoji->Mess_type = 0x80;
        if (Attr & MESS_ATTR_ROOM_PROPORTIONAL) {
            pMoji->Mess_attr = MESS_ATTR_TABLE_ROOM | MESS_ATTR_PROPORTIONAL | 3;
        }
        if (g->System_flg & SYS_ENGLISH) {
            pMoji->Mess_attr |= MESS_ATTR_PROPORTIONAL;
            pMoji->Mess_top = g->pRoom->pMessage;
        } else {
            pMoji->Mess_top = g->pRoom->pMessage;
        }
        goto indexed;
    default:
        pMoji->Pos_y_def = Pos_xy >> 16;
        pMoji->Mess_type = (Attr & MESS_ATTR_HURRY) >> 8;
        pMoji->Pos_x_def = Pos_xy;
        pMoji->Mess_attr = Attr;
        switch (Attr & MESS_ATTR_TABLE_MASK) {
        case MESS_ATTR_TABLE_COMMON:
            if (G.System_flg & SYS_ENGLISH) {
                pMoji->Mess_attr = Attr | MESS_ATTR_PROPORTIONAL;
                pMoji->Mess_top = mess_u_ofs[Mess_no] + mess_u_data;
            } else {
                pMoji->Mess_top = mess_tbl_ofs[Mess_no] + mess_tbl_data;
            }
            break;
        case MESS_ATTR_TABLE_SUB:
            if (G.System_flg & SYS_ENGLISH) {
                pMoji->Mess_attr = Attr | MESS_ATTR_PROPORTIONAL;
                pMoji->Mess_top = gEnglishSubMessageOffsets[Mess_no] + gEnglishSubMessageData;
            } else {
                pMoji->Mess_top = mess_sub_ofs[Mess_no] + mess_sub_data;
            }
            break;
        case MESS_ATTR_TABLE_ROOM:
            if (G.System_flg & SYS_ENGLISH) {
                pMoji->Mess_attr = Attr | MESS_ATTR_PROPORTIONAL;
                pMoji->Mess_top = g->pRoom->pMessage;
            } else {
                pMoji->Mess_top = g->pRoom->pMessage;
            }
        indexed:
            pMoji->Mess_top += (s16) byteswap16(*(s16 *) (pMoji->Mess_top + (Mess_no << 1)));
            break;
        case MESS_ATTR_TABLE_NONE:
            pMoji->Mess_top = (u8 *) Mess_no;
            break;
        }
        break;
    }
    return 0;
}

/* Runs the message writer and the command list, keeps the most ever used of the three lists, then
   empties them. size is a variable because the game divides by it at run time. */
void Moji_trans_main(void) {
    MOJIDISP *pMoji = &Moji;
    u8 *base;
    u32 size;
    u32 n;

    if (pMoji->Mess_flg & MESS_ACTIVE) {
        Mess_disp(pMoji);
    }
    moji_trans_main(pMoji);
    base = (u8 *) pMoji;
    size = 20;
    n = (u32) pMoji->pSprt_keep;
    n = (n - (u32) base) / size;
    if (Sprt_count < n) {
        Sprt_count = n;
    }
    base += sizeof(pMoji->Prim_sprt);
    n = (u32) pMoji->pSprt_8_keep;
    n = (n - (u32) base) / size;
    if (Sprt8_count < n) {
        Sprt8_count = n;
    }
    base = (u8 *) pMoji->Moji_buff;
    n = (u8 *) pMoji->pBuff_ptr - base;
    if (Moji_count < n) {
        Moji_count = n;
    }
    Moji_buff_init();
}

void Branch_disp(MOJIDISP *pMoji, BRANCH_TBL *pBtbl, u32 Flg, u32 Mode);
void *name_ptr_set(u8 Item_id);
void mess_trans(MOJIDISP *pMoji);

/* The message writer's frame: reads the control codes from 0xEE up, then shows n characters. */
void Mess_disp(MOJIDISP *pMoji) {
    s32 d;
    u8 *s;
    s32 k;
    s32 n;
    u32 v;
    s32 id;

    s = pMoji->Mess_end;
    k = Main.vsync_wait == 0;
    switch (pMoji->Mess_r_no0) {
    case 0:
        pMoji->Mess_r_no0 = 1;
        pMoji->Mess_wait = pMoji->Mess_time = 1 << k;
        pMoji->Mcol_init = 0;
        pMoji->Mcol_next = 0;
        s = pMoji->Mess_top;
        G.Status_flg &= ~STATUS_NO_MENU;
        G.Stop_flg |= pMoji->Stop_data;
        /* fallthrough */
    case 1:
        n = 1;
        pMoji->Mess_time--;
        if (pMoji->Mess_type != 0 && (G.Key & (KEY_OK | KEY_CANCEL))) {
            pMoji->Mess_time -= 3;
            if (pMoji->Mess_time > 0) {
                break;
            }
            switch (pMoji->Mess_wait) {
            case 0:
            case 1:
                n = 4;
                break;
            case 2:
                n = 2;
                break;
            case 3:
                n = 2;
                break;
            default:
                n = 1;
                break;
            }
        }
        if (pMoji->Mess_time > 0) {
            break;
        }
    next:
            while ((u8)(*s - 1) >= 0xED) {
                switch (*s) {
                case 0xFE:
                    s++;
                    if (*s != 0) {
                        goto wait;
                    }
                    pMoji->Mess_r_no0 = 5;
                    goto done;
                case 0xFD:
                    s++;
                    if (*s != 0) {
                        pMoji->Mess_r_no0 = 3;
                        pMoji->Mess_time = *s << k;
                    } else {
                        pMoji->Mess_r_no0 = 2;
                    }
                    s++;
                    goto done;
                case 0xFB:
                    pMoji->Mess_r_no0 = 4;
                    pMoji->Timer = 8 << k;
                    goto done;
                case 0xFA:
                    s++;
                    v = *s;
                    if (v == 0) {
                        s++;
                        while (*s != 0xFA) {
                            d = *s;

                            if (d >= 0xEE) {
                                if (d < 0xF1) {
                                    s++;
                                } else if (d < 0xFA) {
                                    if (d >= 0xF8) {
                                        s++;
                                    }
                                }
                            }
                            s++;
                        }
                        s++;
                        v = *s;
                    }
                    if (v >= 2) {
                        pMoji->Mess_wait = (*s >> 1) << k;
                    } else {
                        pMoji->Mess_wait = 1 << k;
                    }
                    s++;
                    break;
                case 0xF9:
                    s++;
                    pMoji->Mcol_next = *s;
                    s++;
                    break;
                case 0xF8:
                    pMoji->Mess_svp = s;
                    s++;
                    s = name_ptr_set(*s ? *s : pMoji->Mess_item);
                    break;
                case 0xF7:
                    s = pMoji->Mess_svp + 2;
                    break;
                case 0xEE:
                case 0xEF:
                case 0xF0:
                    s++;
                    goto out;
                case 0:
                case 0xF5:
                case 0xFC:
                    s++;
                    break;
                }
            }
        out:
            if (*s != 0) {
                pMoji->Mess_flg |= MESS_TEXT_BEGUN;
            }
            s++;
            if (pMoji->Mess_flg & MESS_TEXT_BEGUN) {
                n--;
            }
        if (n != 0) {
            goto next;
        }
        pMoji->Mess_time = pMoji->Mess_wait;
        break;
    case 2:
        if (G.Key_trg & KEY_OK) {
            G.Key = KEY_ALL;
            pMoji->Mess_r_no0 = 1;
            pMoji->Mess_top = s;
            pMoji->Mess_time = 1 << k;
            pMoji->Mcol_init = pMoji->Mcol_next;
            break;
        }
        if (--pMoji->Mess_time & (0x18 << k)) {
            if (pMoji->Mess_attr & MESS_ATTR_TABLE_SUB) {
                Print14(0x6B, pMoji->Pos_y_def + 0x2A, 0, 3, "/", 0);
            } else {
                Print14(0x99, pMoji->Pos_y_def + 0x1C, 0, 3, "/", 0);
            }
        }
        break;
    case 3:
        if (--pMoji->Mess_time == 0) {
            pMoji->Mess_r_no0 = 1;
            pMoji->Mess_top = s;
            pMoji->Mess_time = pMoji->Mess_wait << k;
            pMoji->Mcol_init = pMoji->Mcol_next;
        }
        break;
    case 4:
        id = s[1];
        if (G.System_flg & SYS_ENGLISH) {
            Branch_disp(pMoji, &Branch_u_tbl[id & CHOICE_TABLE_MASK], id, 1);
        } else {
            Branch_disp(pMoji, &Branch_tbl[id & CHOICE_TABLE_MASK], id, 0);
        }
        break;
    case 5:
        if (G.Key_trg & (KEY_OK | KEY_CANCEL)) {
            G.Key = KEY_ALL;
            pMoji->Mess_flg &= ~MESS_ACTIVE;
            G.Stop_flg = pMoji->Stop_keep;
            return;
        }
        break;
    case 6:
        if (--pMoji->Mess_time != 0) {
            break;
        }
        pMoji->Mess_flg &= ~MESS_ACTIVE;
        if (G.Stop_flg != 0) {
            G.Stop_flg = pMoji->Stop_keep;
        }
        return;
    wait:
        pMoji->Mess_r_no0 = 6;
        pMoji->Mess_time = *s << k;
        break;
    }
done:
    pMoji->Mess_end = s;
    mess_trans(pMoji);
}

/* The choice at the end of a message: KEY_CHOICE_RIGHT and KEY_CHOICE_LEFT step the index in Mess_flg's low bits,
   KEY_OK takes it; draws the cursor and the strings. */
void Branch_disp(MOJIDISP *pMoji, BRANCH_TBL *pBtbl, u32 Flg, u32 Mode) {
    u32 Num;
    u32 Skip;
    u32 M_ofs;
    u32 Pos_x;
    u32 Pos_y;
    u32 Sel_no;
    s32 flash;
    u32 D0;
    u32 i;

    gIsChoiceShown = 1;
    Num = pBtbl->Select_num;
    Skip = pBtbl->Skip_size;
    M_ofs = pBtbl->Mess_ofs;
    Pos_x = pMoji->Mess_pos_x;
    Sel_no = pMoji->Mess_flg & MESS_CHOICE_MASK;
    Pos_y = pMoji->Mess_pos_y;
    if (pMoji->Timer != 0) {
        pMoji->Timer--;
    }
    if (G.Key_trg & KEY_OK) {
        if (pMoji->Timer == 0) {
            G.Key = KEY_ALL;
            pMoji->Mess_flg &= ~MESS_ACTIVE;
            G.Stop_flg = pMoji->Stop_keep;
            if ((pMoji->Mess_attr & MESS_ATTR_CHOICE_SOUND) || (Flg & (CHOICE_FIRST_SILENT | CHOICE_SOUND))) {
                switch (pMoji->Mess_flg & MESS_CHOICE_MASK) {
                case 0:
                    if (Flg & CHOICE_FIRST_SILENT) {
                        return;
                    }
                    Snd_se_stad(0x04060000, NULL);
                    break;
                case 1:
                    Snd_se_stad(0x04050000, NULL);
                    break;
                default:
                    Snd_se_stad(0x04060000, NULL);
                    break;
                }
            }
            return;
        }
    } else {
        if (G.Key_trg & KEY_CHOICE_RIGHT) {
            Snd_se_stad(0x04040000, NULL);
            if (Num - 1 == Sel_no) {
                Sel_no = 0;
            } else {
                Sel_no++;
            }
            pMoji->Mess_time = 0;
        }
        if (G.Key_trg & KEY_CHOICE_LEFT) {
            Snd_se_stad(0x04040000, NULL);
            if (Sel_no == 0) {
                Sel_no = Num - 1;
            } else {
                Sel_no--;
            }
            pMoji->Mess_time = 0;
        }
    }
    flash = --pMoji->Mess_time;
    if (Main.vsync_wait == 0) {
        flash = (flash & 0x30) != 0;
    } else {
        flash = (flash & 0x18) != 0;
    }
    if (flash != 0) {
        if (Flg & CHOICE_AT_TEXT) {
            Print14(Pos_x - 14 + Skip * Sel_no, Pos_y, 0, 0, "&", 0);
        } else {
            Print14(M_ofs - 14 + Skip * Sel_no, pMoji->Pos_y_def + 0x10, 0, 0, "&", 0);
        }
    }
    D0 = pBtbl->Str_no * 2;
    if (Flg & CHOICE_AT_TEXT) {
        for (i = 0; i < Num; i++) {
            Mess_print(Pos_x + i * Skip, Pos_y, branch_ofs[D0 + i * 2 + Mode] + branch_data,
                                 (Mode << 14) | 3);
        }
    } else {
        for (i = 0; i < Num; i++) {
            Mess_print(M_ofs + i * Skip, pMoji->Pos_y_def + 0x10, branch_ofs[D0 + i * 2 + Mode] + branch_data,
                                 (Mode << 14) | 3);
        }
    }
    pMoji->Mess_flg = (pMoji->Mess_flg & (MESS_TEXT_BEGUN | MESS_ACTIVE | 0x30)) | Sel_no;
}

/* The text of name `Item_id` in the language in use. An item with its flag set in Item_c_flg has another
   name, at its Item_attribute + 0x91. */
void *name_ptr_set(u8 Item_id) {
    u32 id;

    id = 0;
    if (Item_id < 100) {
        id = Item_data_tbl[Item_id].Item_attribute;
    }
    if (G.System_flg & SYS_ENGLISH) {
        if (id != 0 && Flg_ck(G.Item_c_flg, id) != 0) {
            return gEnglishNameOffsets[id + 0x91] + gEnglishNameData;
        }
        return gEnglishNameOffsets[Item_id] + gEnglishNameData;
    }
    if (id != 0 && Flg_ck(G.Item_c_flg, id) != 0) {
        return namelist_ofs[id + 0x91] + namelist_data;
    }
    return namelist_ofs[Item_id] + namelist_data;
}

/* Draws the message as far as it has got: from Mess_top up to Mess_end, following the control codes. */
void mess_trans(MOJIDISP *pMoji) {
    SPRT *pP;
    u8 *pMp;
    u8 *pMp_keep;
    u32 Pos_xy;
    u32 Attr;
    u32 Clt = 0;
    u32 Size;
    u8 c;
    u32 k;
    u32 m;
    MOJIDISP *g = &Moji;
    SPRT *pP_limit = Moji.Prim_sprt + 0x100;

    pP = g->pSprt_keep;
    pMp = pMoji->Mess_top;
    pMoji->Mess_pos_y = pMoji->Pos_y_def;
    Pos_xy = pMoji->Pos_x_def | (pMoji->Mess_pos_y << 16);
    Attr = pMoji->Mess_attr & MESS_ATTR_PROPORTIONAL;
    while (pMp != pMoji->Mess_end) {
        Size = 14;
        if (*pMp != 0) {
            switch (*pMp) {
            case 0xFD:
                pMoji->Mess_pos_y = pMoji->Pos_y_def;
                /* fallthrough */
            case 0xFA:
                pMp++;
                /* fallthrough */
            case 0xFE:
                pMp++;
                pMoji->Mess_pos_y = pMoji->Pos_y_def;
                continue;
            case 0xF9:
                pMp++;
                Clt = (*pMp++ & 0xF) << 7;
                continue;
            case 0xFC:
                pMp++;
                pMoji->Mess_pos_y += 0x10;
                Pos_xy = pMoji->Pos_x_def | (pMoji->Mess_pos_y << 16);
                continue;
            case 0xEE:
                pMp++;
                pP->v = (*pMp / 18) * 14 - 0x2E;
                break;
            case 0xEF:
                pMp++;
                pP->v = (*pMp / 18) * 14;
                break;
            case 0xF0:
                pMp++;
                pP->v = (*pMp / 18) * 14 - 0x3C;
                break;
            case 0xF8:
                pMp_keep = pMp;
                pMp++;
                k = *pMp ? *pMp : pMoji->Mess_item;
                pMp = name_ptr_set(k);
                continue;
            case 0xF7:
                pMp = pMp_keep + 2;
                continue;
            case 0xF5:
                goto next;
            default:
                pP->v = (*pMp / 18) * 14 + 0x1C;
                break;
            }
            if (Attr) {
                k = *pMp;
                if (k < 0x57 && (u32) (pMp[-1] - 0xEE) >= 3) {
                    k *= 2;
                    Pos_xy -= Prop_tbl[k];
                    Size = Prop_tbl[k + 1] + Prop_tbl[k];
                }
            }
            *(u32 *)&pP->x = (Pos_xy << 16) | (Pos_xy >> 16);
            pP->col.w = 0x64808080;
            m = *pMp;
            pP->clut = Clt;
            pP->col.c.code = 0;
            pP->tex = &gFontTex;
            pP->u = (u8)(m % 18) * 14;
            *(s32 *)&pP->w = 0xE000E;
            pP++;
            if (pP == pP_limit) {
                break;
            }
        } else if (Attr) {
            Pos_xy -= Prop_tbl[0];
            Size = Prop_tbl[1] + Prop_tbl[0];
        }
    next:
        pMp++;
        Pos_xy += Size;
    }
    if (Moji.pSprt_keep != pP) {
        G.task2_gdl =
            prim_draw_sprt_list(G.task2_gdl, Moji.pSprt_keep, pP);
    }
    Moji.pSprt_keep = pP;
    pMoji->Mess_pos_x = Pos_xy;
}

/* Draws name `Item_id` of name_ptr_set at (x, y), up to its 0xF7: each character is one 14x14 sprite. */
void Name_disp(s32 Pos_x, s32 Pos_y, u32 Attr, u32 Item_id) {
    SPRT *pP;
    SPRT *pP_limit;
    u8 *Name_ptr;
    u32 Size;
    u32 Clt;
    u32 D0;
    u8 c;

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt + 0x100;
    Clt = (Attr & 0x30) * 4;
    Name_ptr = name_ptr_set(Item_id);
    Attr &= MESS_ATTR_PROPORTIONAL;
    for (; *Name_ptr != 0xF7; Name_ptr++, Pos_x += Size) {
        Size = 14;
        switch (*Name_ptr) {
        case 0:
            if (Attr) {
                Pos_x -= Prop_tbl[0];
                Size = Prop_tbl[1] + Prop_tbl[0];
            }
            continue;
        case 0xEE:
            Name_ptr++;
            pP->v = (*Name_ptr / 18) * 14 - 0x2E;
            break;
        case 0xEF:
            Name_ptr++;
            pP->v = (*Name_ptr / 18) * 14;
            break;
        case 0xF0:
            Name_ptr++;
            pP->v = (*Name_ptr / 18) * 14 - 0x3C;
            break;
        default:
            pP->v = (*Name_ptr / 18) * 14 + 0x1C;
            if (Attr) {
                D0 = *Name_ptr;
                if (D0 < 0x57) {
                    D0 <<= 1;
                    Pos_x -= Prop_tbl[D0];
                    Size = Prop_tbl[D0 + 1] + Prop_tbl[D0];
                }
            }
            break;
        }
        pP->col.w = 0x64808080;
        *(s32 *)&pP->x = (Pos_y & 0xFFFF) | (Pos_x << 16);
        *(s32 *)&pP->w = 0xE000E;
        c = *Name_ptr;
        pP->u = (c % 18) * 14;
        pP->col.c.code = 0;
        pP->clut = Clt;
        pP->tex = &gFontTex;
        pP++;
        if (pP == pP_limit) {
            break;
        }
    }
    if (Moji.pSprt_keep != pP) {
        G.task2_gdl =
            prim_draw_sprt_list(G.task2_gdl, Moji.pSprt_keep, pP);
    }
    Moji.pSprt_keep = pP;
}

/* Draws a string of the font table at (x, y) up to 0xFE, Name_disp's other reader: 0xEE-0xF0 pick a row
   band for the next code, 0xF6 moves on 7, 0xF7 and 0xFE end it. */
void Mess_print(u32 Pos_x, u32 Pos_y, u8 *pMess, u32 Attr) {
    SPRT *p;
    SPRT *end;
    s32 clut;
    s32 w;
    u32 k;
    u32 m;
    s32 band;
    u8 c;

    band = Attr & MESS_ATTR_CLUT_MASK;
    Attr &= MESS_ATTR_PROPORTIONAL;
    p = Moji.pSprt_keep;
    end = Moji.Prim_sprt + 0x100;
    clut = band * 8;
    for (; (c = *pMess) != 0xFE; pMess++) {
        w = 14;
        if (c != 0) {
            switch (*pMess) {
            case 0xF6:
                Pos_x += 7;
                continue;
            case 0xF5:
                continue;
            case 0xF7:
            case 0xFE:
                return;
            case 0xEE:
                pMess++;
                p->v = (*pMess / 18) * 14 - 0x2E;
                break;
            case 0xEF:
                pMess++;
                p->v = (*pMess / 18) * 14;
                break;
            case 0xF0:
                pMess++;
                p->v = (*pMess / 18) * 14 - 0x3C;
                break;
            default:
                p->v = (*pMess / 18) * 14 + 0x1C;
                if (Attr) {
                    k = *pMess;
                    if (k < 0x57) {
                        k <<= 1;
                        Pos_x -= Prop_tbl[k];
                        w = Prop_tbl[k + 1] + Prop_tbl[k];
                    }
                }
                break;
            }
            p->col.w = 0x64808080;
            *(s32 *)&p->w = 0xE000E;
            *(s32 *)&p->x = Pos_y | (Pos_x << 16);
            m = *pMess;
            p->col.c.code = 0;
            p->clut = clut;
            p->u = (u8)(m % 18) * 14;
            p->tex = &gFontTex;
            p++;
            if (p == end) {
                break;
            }
        } else if (Attr) {
            Pos_x -= Prop_tbl[0];
            w = Prop_tbl[1] + Prop_tbl[0];
        }
        Pos_x += w;
    }
    if (Moji.pSprt_keep != p) {
        G.task2_gdl =
            prim_draw_sprt_list(G.task2_gdl, Moji.pSprt_keep, p);
    }
    Moji.pSprt_keep = p;
}

/* runs the command list: each command is x, y (packed into one word) and a flags word whose
   MOJI_FONT_14 picks the handler; a handler returns where the next command starts */
void moji_trans_main(MOJIDISP *pMoji) {
    s16 *q;
    s16 *end;
    s32 xy;

    if (pMoji->pBuff_ptr == pMoji->Moji_buff) {
        return;
    }
    q = pMoji->Moji_buff;
    end = pMoji->pBuff_ptr;
    do {
        xy = (s16)byteswap16(*q++);
        xy += byteswap16(*q++) << 16;
        if (byteswap16(*q) & MOJI_FONT_14) {
            q = moji_trans_14((u8 *)q, xy, pMoji);
        } else {
            q = moji_trans_8((u8 *)q, xy, pMoji);
        }
    } while (q < end);
}

/* a text command with its characters in a separate sheet: a flags halfword, then the characters up
   to a 0, each one 8 wide, its u and v from byteswap16. */
s16 *moji_trans_8(u8 *pBuff0, u32 Pos, MOJIDISP *pMoji) {
    SPRT *e;
    SPRT *end;
    u32 v;
    u32 hi;
    s32 clut;
    u32 c;

    e = Moji.pSprt_8_keep;
    end = Moji.Prim_sprt_8 + 0x400;
    if (e == end) {
        return ((MOJIDISP *)pMoji)->pBuff_ptr;
    }
    v = (s16)byteswap16(*(s16 *)pBuff0);
    hi = v >> 8;
    hi &= 1;
    clut = (((v & MESS_ATTR_CLUT_MASK) >> 3) + hi) << 6;
    pBuff0 += 2;
    do {
        if (*pBuff0 != ' ') {
            e->col.w = 0x80808000;
            e->col.c.code = 0;
            *(u32 *)&e->x = (Pos << 16) | (Pos >> 16);
            c = *pBuff0 - 0x20;
            *(u16 *)&e->u = byteswap16(((c & 0x1F) << 3) | ((c & 0xE0) << 6));
            if (e->v == 0x10) {
                e->h = 11;
            } else {
                e->h = 8;
            }
            e->w = 8;
            e->clut = clut;
            e->tex = &gFontTex;
            e++;
            if (e == end) {
                break;
            }
        }
        pBuff0++;
        Pos += 8;
    } while (*pBuff0 != 0);
    if (Moji.pSprt_8_keep != e) {
        G.task2_gdl =
            prim_draw_sprt_list(G.task2_gdl, Moji.pSprt_8_keep, e);
    }
    Moji.pSprt_8_keep = e;
    return (s16 *)(((u32)(pBuff0 + 2) >> 1) << 1);
}

/* A text command: a flags halfword (MESS_ATTR_PROPORTIONAL, the palette in MESS_ATTR_CLUT_MASK and MOJI_CLUT_HALF),
   then the characters up to a 0, each one 14x14 sprite of the font, 18 to a row. */
s16 *moji_trans_14(u8 *pBuff0, u32 Pos, MOJIDISP *pMoji) {
    u32 D0;
    SPRT *pP;
    SPRT *pP_limit;
    u32 D1;
    u32 Moji_back;
    u32 Prop;
    u32 Clt;
    s32 Size;

    pP = Moji.pSprt_keep;
    pP_limit = Moji.Prim_sprt + 0x100;
    if (pP == pP_limit) {
        return ((MOJIDISP *)pMoji)->pBuff_ptr;
    }
    D1 = (s16)byteswap16(*(s16 *)pBuff0);
    pBuff0 += 2;
    Moji_back = (D1 & MOJI_CLUT_HALF) != 0;
    Prop = D1 & MESS_ATTR_PROPORTIONAL;
    Clt = (((D1 & MESS_ATTR_CLUT_MASK) >> 3) + Moji_back) << 6;
    do {
        Size = 14;
        if (*pBuff0 != ' ') {
            D0 = *pBuff0 - 0x24;
            if (Prop && D0 < 0x57) {
                D0 <<= 1;
                Pos -= Prop_tbl[D0];
                Size = Prop_tbl[D0 + 1] + Prop_tbl[D0];
            }
            pP->col.w = 0x80808000;
            pP->col.c.code = 0;
            *(u32 *)&pP->x = (Pos << 16) | (Pos >> 16);
            pP->u = (*pBuff0 % 18) * 14;
            pP->v = (*pBuff0 / 18) * 14;
            pP->clut = Clt;
            *(u32 *)&pP->w = 0xE000E;
            pP->tex = &gFontTex;
            pP++;
            if (pP == pP_limit) {
                break;
            }
        } else if (Prop) {
            Pos -= Prop_tbl[0];
            Size = Prop_tbl[1] + Prop_tbl[0];
        }
        pBuff0++;
        Pos += Size;
    } while (*pBuff0 != 0);
    if (Moji.pSprt_keep != pP) {
        G.task2_gdl =
            prim_draw_sprt_list(G.task2_gdl, Moji.pSprt_keep, pP);
    }
    Moji.pSprt_keep = pP;
    return (s16 *)((u32)(pBuff0 + 2) / 2 * 2);
}

/* Empties the list of lines to print, after each frame's are drawn. */
void Moji_buff_init(void) {
    s32 i;
    s32 *q = (s32 *)Moji.Moji_buff;

    for (i = 0x200; i != 0; i--) {
        *q++ = 0;
    }
    Moji.pBuff_ptr = Moji.Moji_buff;
}

/* The PlayStation's two sprite packets, a tag word and then the colour and code. Moji_init still fills the lists as
   if they held these; the N64 draws from them as SPRT, which has no tag here. */
typedef struct {
    /* 0x00 */ s32 tag;
    /* 0x04 */ s32 code; /* 0x64 */
    /* 0x08 */ u8 pad8[0x14 - 0x8];
} TaggedSprt;

typedef struct {
    /* 0x00 */ s32 tag;
    /* 0x04 */ s32 code; /* 0x74 */
    /* 0x08 */ u8 pad8[0x10 - 0x8];
} TaggedSprt8;

/* Sets up Moji's sprite packets, then its other parts. The empty loop is over Moji's 16 DR_MODE pairs, which only
   the PlayStation fills. */
void Moji_init(void) {
    u32 D0;
    u32 D1;
    s32 i;
    TaggedSprt *pP0;
    TaggedSprt8 *pP1;

    i = 16;
    do {
    } while (--i != 0);
    pP0 = (TaggedSprt *)Moji.Prim_sprt;
    pP1 = (TaggedSprt8 *)Moji.Prim_sprt_8;
    D0 = 0x200;
    D1 = 0x800;
    do {
        pP0->tag = 0x4000000;
        pP0->code = 0x64808080;
        pP0++;
    } while (--D0 != 0);
    do {
        pP1->tag = 0x3000000;
        pP1->code = 0x74808080;
        pP1++;
    } while (--D1 != 0);
    Moji_buff_init();
    Moji_mode_init();
}

/* Points pSprt_keep and pSprt_8_keep back at the start of their sprite lists; the loop before does nothing. */
void Moji_mode_init(void) {
    u32 i;

    for (i = 8; i != 0; i--) {
    }
    Moji.pSprt_keep = Moji.Prim_sprt;
    Moji.pSprt_8_keep = Moji.Prim_sprt_8;
}
