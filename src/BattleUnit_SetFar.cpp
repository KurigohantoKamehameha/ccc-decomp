#include "game/camera_funcs.h"
#include "game/camera_globals.h"

extern "C" int BattleUnit_CheckCond();

extern "C" int BattleUnit_SetFar(float x0, int arg1, float arg2)
{
    int ret = 0;
    int r0 = BattleUnit_CheckCond();
    if (r0 != 0) {
        Camera_SetFar((Camera *)((char *)g_Camera + 80), x0);
    }
    return ret;
}
