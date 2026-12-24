#include "game/save.h"
#include "game/battle_unit_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleUnit_SetZoom(BattleUnit *arg_pad, int ev, int arg2, int arg3, float arg0)
{
    if (BattleUnit_CheckCond(arg_pad, arg3) != 0) {
        g_GameState.screenParams[4] = ev;
        g_GameState.screenParams[6] = arg2;
        g_GameState.screenParams[5] = (int)arg0;
    }
}

#ifdef __cplusplus
}
#endif
