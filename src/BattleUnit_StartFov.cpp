#include "game/battle_unit_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/camera_globals.h"

extern "C" {

unsigned int BattleUnit_StartFov(float fov, BattleUnit *unit, int fovFrames, int param_4)
{
    int iVar1;
    int new_var;
    new_var = 0;
    if (fovFrames < 0) {
        return 0;
    }
    iVar1 = BattleUnit_CheckCond(unit, param_4);
    if (iVar1 != 0) {
        if (fovFrames == 0) {
            GameCamera_SetFov((GameCamera *)g_Camera, fov);
        } else {
            GameCamera_StartFovStep((GameCamera *)g_Camera, fovFrames, fov);
        }
    }
    return new_var;
}
}
