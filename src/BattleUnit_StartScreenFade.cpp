extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
}

struct G {
    int length;
    int time;
    int from;
    int to;
    int color;
    int blend;
};

extern "C" G *g_BattleFadeEffect;
extern "C" int BattleUnit_CheckCond(BattleUnit *, int);
extern "C" void PrimFilter_SetFlags(int);

extern "C" int BattleUnit_StartScreenFade(BattleUnit *unit, int a, int b, int c, int mode, int k)
{
    Battle *bt = Battle_Get();
    if (bt) {
        int act = Battle_CurAction(bt);
        if (act == 11 || act == 12) {
            if (act == 11 && unit->side == 0)
                return 0;
            if (act == 12 && unit->side == 1)
                return 0;
        }
    }
    if (!BattleUnit_CheckCond(unit, k))
        return 0;
    if (!g_BattleFadeEffect)
        return 0;
    if (mode == 0) {
        g_BattleFadeEffect->time = 0;
        g_BattleFadeEffect->length = c;
        g_BattleFadeEffect->from = a;
        g_BattleFadeEffect->to = b;
        g_BattleFadeEffect->blend = -1;
    } else if (mode == 1) {
        PrimFilter_SetFlags(2);
        g_BattleFadeEffect->time = 0;
        g_BattleFadeEffect->length = c;
        g_BattleFadeEffect->from = -1;
        g_BattleFadeEffect->to = 0xFFFFFF;
        g_BattleFadeEffect->blend = 0x10003;
    }
    return 0;
}
