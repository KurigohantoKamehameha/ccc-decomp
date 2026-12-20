#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include "game/task.h"

typedef struct BattleUnit {
    int id;
    struct BattleUnit *f4;
    char pad8[4];
    struct BattleUnit *fC;
    char pad10[8];
    int kind;
} BattleUnit;

typedef struct BattleSide {
    int cmd[6];
    int f18[6];
    unsigned char used[6];
    char pad36[0xC];
    unsigned char f42[6];
    int f48;
    char pad4C[0x4];
    int f50;
    char pad54[0x64];
    int fB8;
    char padBC[0x4];
    unsigned char fC0;
    char padC1[0x6];
    unsigned char fC7[6];
    char padCD[0x7];
    int fD4;
    char padD8[0x20];
    int fF8;
    int fFC;
    int f100;
    int f104;
    int f108;
} BattleSide;

typedef TASK_BEGIN(Battle)
    int f48;
    int f4C;
    int f50;
    unsigned int flags;
    int slotIds[4];
    int f68;
    char pad6C[0xC];
    int f78;
    char pad7C[0xC];
    int f88;
    char pad8C[0x4];
    int f90;
    int f94;
    int f98;
    int f9C;
    int fA0;
    int fA4;
    int fA8;
    int fAC;
    int fB0;
    int fB4;
    int fB8;
    int fBC;
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    int fDC;
    int fE0;
    int fE4;
    int turn;
    char padEC[0x4];
    int fF0;
    BattleUnit *units[4];
    BattleSide side[2];
    int f31C;
    int f320;
    int actionIdx;
    int f328;
    int f32C;
    int f330[2];
    char pad338[0x8];
    int f340;
    int f344;
    int f348;
    int f34C;
    int f350;
    int f354;
    unsigned char f358;
    unsigned char f359;
    char pad35A[0x2];
    int f35C;
    int f360;
    int f364;
    int f368;
    int f36C;
    int f370;
    int f374;
    int f378;
    int f37C;
    int f380;
    int f384;
    char pad388[0x24];
    int f3AC;
    int f3B0;
    int f3B4;
    int f3B8;
    int f3BC;
    int f3C0;
    int f3C4;
    unsigned char f3C8;
    char pad3C9[0x3];
    int f3CC;
    int f3D0;
    char pad3D4[0x4];
    int f3D8;
    char pad3DC[0x4];
    int f3E0;
    char pad3E4[0x1C];
    int f400;
    char pad404[0x4];
    int actions[6];
    unsigned char f420;
    char pad421[0x3];
    int f424;
    int f428;
    int f42C;
    int f430;
    unsigned char f434;
    char pad435[0x3];
    int f438;
    unsigned char f43C;
    char pad43D[0x3];
    int f440;
    int f444;
    int f448;
    float f44C;
    float f450;
    char pad454[0x8];
} Battle;

extern Battle *g_Battle;

Battle *Battle_Get(void);

#ifdef __cplusplus
inline BattleUnit *Battle_UnitAt(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int Battle_CurAction(Battle *b) { int *a = b->actions; return a[b->actionIdx]; }
#endif

#endif
