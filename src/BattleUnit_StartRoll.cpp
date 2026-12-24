#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/camera_globals.h"

extern "C" {

int BattleUnit_StartRoll(float roll, BattleUnit *unit, int rollFrames, int param_4)
{
    int iVar1;

    if ((rollFrames < 0) || (iVar1 = (int)Battle_Get(), iVar1 == 0)) {
        return 0;
    }
    iVar1 = BattleUnit_CheckCond(unit, param_4);
    if (iVar1 != 0) {
        if (rollFrames == 0) {
            GameCamera_SetRoll((GameCamera *)g_Camera, roll);
        } else {
            GameCamera_StartRollStep((GameCamera *)g_Camera, rollFrames, roll);
        }
    }
    return iVar1;
}
}
