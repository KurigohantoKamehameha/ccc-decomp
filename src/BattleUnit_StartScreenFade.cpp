extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
}

struct G { int f0; int f4; int f8; int fC; int f10; int f14; };
extern "C" G *g_BattleFadeEffect;
extern "C" int BattleUnit_CheckCond(BattleUnit *, int); extern "C" void PrimFilter_SetFlags(int);
extern "C" int BattleUnit_StartScreenFade(BattleUnit *unit, int a, int b, int c, int mode, int k)
{
    Battle *bt = Battle_Get();
    if (bt) {
        int act = Battle_CurAction(bt);
        if (act == 11 || act == 12) {
            if (act == 11 && unit->side == 0) return 0;
            if (act == 12 && unit->side == 1) return 0;
        }
    }
    if (!BattleUnit_CheckCond(unit, k)) return 0;
    if (!g_BattleFadeEffect) return 0;
    if (mode == 0) {
        g_BattleFadeEffect->f4 = 0;
        g_BattleFadeEffect->f0 = c;
        g_BattleFadeEffect->f8 = a;
        g_BattleFadeEffect->fC = b;
        g_BattleFadeEffect->f14 = -1;
    } else if (mode == 1) {
        PrimFilter_SetFlags(2);
        g_BattleFadeEffect->f4 = 0;
        g_BattleFadeEffect->f0 = c;
        g_BattleFadeEffect->f8 = -1;
        g_BattleFadeEffect->fC = 0xFFFFFF;
        g_BattleFadeEffect->f14 = 0x10003;
    }
    return 0;
}
