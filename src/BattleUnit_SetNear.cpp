#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/game_camera.h"

int BattleUnit_SetNear(BattleUnit *unit, int cond, float value)
{
    int ret = 0;
    if (BattleUnit_CheckCond(unit, cond)) {
        Camera_SetNear(&g_Camera->camera, value);
    }
    return ret;
}
