#include "game/save.h"
struct S1 { char pad0[0x50]; int f50; int f54; int f58; };
extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_SetShift(int unit, int ev, int p2, int p3, int p4)
{
    int result = BattleUnit_CheckCond(unit, p4);
    if (result == 0) {
        return result;
    }
    g_GameState.screenParams[7] = ev;
    g_GameState.screenParams[8] = p2;
    g_GameState.screenParams[9] = p2;
    return result;
}
