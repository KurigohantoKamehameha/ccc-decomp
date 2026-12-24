#include "game/game_camera.h"
#include "game/effect_camera_funcs.h"

extern "C" GameCamera *g_Camera;

float EffectCamera_GetNear(void)
{
    if (!(g_Camera == 0)) {
        return g_Camera->camera.zNear;
    }
    return 0.0f;
}
