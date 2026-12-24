extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/battle_fade_globals.h"
}

struct G {
    int length;
    int time;
    int from;
    int to;
    int color;
    int blend;
};

int BattleUnit_StartScreenFade(BattleUnit *unit, int a, int b, int c, int mode, int k)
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
    if (!((G *)g_BattleFadeEffect))
        return 0;
    if (mode == 0) {
        ((G *)g_BattleFadeEffect)->time = 0;
        ((G *)g_BattleFadeEffect)->length = c;
        ((G *)g_BattleFadeEffect)->from = a;
        ((G *)g_BattleFadeEffect)->to = b;
        ((G *)g_BattleFadeEffect)->blend = -1;
    } else if (mode == 1) {
        PrimFilter_SetFlags(2);
        ((G *)g_BattleFadeEffect)->time = 0;
        ((G *)g_BattleFadeEffect)->length = c;
        ((G *)g_BattleFadeEffect)->from = -1;
        ((G *)g_BattleFadeEffect)->to = 0xFFFFFF;
        ((G *)g_BattleFadeEffect)->blend = 0x10003;
    }
    return 0;
}
