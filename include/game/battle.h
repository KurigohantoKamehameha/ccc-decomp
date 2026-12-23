#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include "game/battle_unit.h"
#include "game/task.h"

#ifdef BATTLE_UNIT_ARRAY
struct BattleUnitArray {
    BattleUnit *u[4];
    BattleUnit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; }
    int Has(int i) const { int r = At(i) != 0; return r; }
};
#define BATTLE_UNITS BattleUnitArray units
#else
#define BATTLE_UNITS BattleUnit *units[4]
#endif

typedef struct BattleSide {
    int cmd[6];
    int f18[6];
    unsigned char used[6];
    unsigned char f36[6];
    unsigned char f3C[6];
    unsigned char f42[6];
    int f48;
    int f4C;
    int f50;
    BattlePattern pattern;
    int fB8;
    int fBC;
    unsigned char fC0;
    unsigned char fC1[6];
    unsigned char fC7[6];
    char padCD[0x3];
    int fD0;
    int fD4;
    int fD8;
    int fDC[6];
    int fF4;
    int supportAction;
    int supportKind;
    int f100;
    int f104;
    int supportSkill;
} BattleSide;

typedef struct BattleTarget {
    int f0;
    int f4;
    int f8;
} BattleTarget;

typedef TASK_BEGIN(Battle)
    unsigned char f48;
    char pad49[0x3];
    int f4C;
    int f50;
    unsigned int flags;
    int slotIds[4];
    int f68[4];
    int f78[4];
    int f88[4];
    int f98[4];
    int fA8[4];
    int fB8;
    int fBC;
    int fC0;
    int fC4;
    int fC8;
    int fCC[4];
    int fDC;
    int script;
    int fE4;
    int turn;
    int fEC;
    int fF0;
    BATTLE_UNITS;
    BattleSide side[2];
    int f31C;
    int track;
    int actionIdx;
    int f328;
    int f32C;
    int f330[2];
    int f338[2];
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
    struct BattleCameraData *camera;
    int f364;
    int f368;
    int f36C;
    BattleUnit *f370;
    int f374;
    int f378;
    int f37C;
    int f380;
    int f384;
    int f388;
    int f38C;
    float f390;
    float f394;
    float f398;
    float f39C;
    float f3A0;
    float f3A4;
    float f3A8;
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
    unsigned char f3D4[2];
    char pad3D6[0x2];
    int f3D8[2];
    struct BattleHud *hud;
    BattleTarget f3E4[2];
    unsigned char f3FC[4];
    int f400;
    int f404;
    int actions[6];
    unsigned char trackPending;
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
    int f454;
    unsigned char f458;
    char pad459[0x3];
} Battle;

#ifdef __cplusplus
extern "C" {
#endif
extern Battle *g_Battle;
Battle *Battle_Get(void);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
inline BattleUnit *Battle_UnitAt(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int Battle_CurAction(Battle *b) { int *a = b->actions; return a[b->actionIdx]; }
#endif

#endif
