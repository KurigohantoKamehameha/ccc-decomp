#include "game/effect_camera_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/camera_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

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
