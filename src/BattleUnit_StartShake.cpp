#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_globals.h"

extern "C" {
struct O;
void GameCamera_StartShake(void *, int, int, float, float);

int BattleUnit_StartShake(BattleUnit *unit, int mode, int duration, int cond, float c, float d)
{
    int r;
    if (!Battle_Get())
        return 0;
    r = BattleUnit_CheckCond((BattleUnit *)((O *)unit), cond);
    if (r)
        GameCamera_StartShake(g_Camera, mode, duration, c, d);
    return r;
}
}
