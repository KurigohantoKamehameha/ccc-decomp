#include "game/game_camera.h"
#include "game/effect_camera_funcs.h"

struct S2;

struct S2 {
    float nearPlane;
};

extern "C" GameCamera *g_Camera;

float EffectCamera_LoadNear(float *p0)
{
    if (!(g_Camera == 0)) {
        ((S2 *)p0)->nearPlane = g_Camera->camera.zNear;
    }
    return ((S2 *)p0)->nearPlane;
}
