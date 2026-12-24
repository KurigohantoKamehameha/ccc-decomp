#include "game/save.h"
struct BattleUnit;
extern "C" int BattleUnit_CheckCond(int, int);

extern "C" int BattleUnit_SetBloom(BattleUnit *unit, int ev, int p2, int p3, int p4, int p5)
{
    int result = BattleUnit_CheckCond((int)unit, p5);
    if (result == 0) {
        return 0;
    }
    g_GameState.screenParams[0] = ev;
    g_GameState.screenParams[1] = p2;
    g_GameState.screenParams[2] = p3;
    g_GameState.screenParams[3] = p4;
    return 1;
}
