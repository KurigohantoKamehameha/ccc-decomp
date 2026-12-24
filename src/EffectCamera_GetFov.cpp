#include "game/effect_camera_funcs.h"
#include "game/game_camera_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_Camera;

float EffectCamera_GetFov(void)
{
    if (g_Camera != 0) {
        return GameCamera_GetFov((GameCamera *)g_Camera);
    }
    return 0.0f;
}

#ifdef __cplusplus
}
#endif
