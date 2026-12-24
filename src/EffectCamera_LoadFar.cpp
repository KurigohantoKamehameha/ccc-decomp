#include "game/game_camera.h"
#include "game/effect_camera_funcs.h"

struct S2;

struct S2 {
    float farPlane;
};

extern "C" GameCamera *g_Camera;

float EffectCamera_LoadFar(float *p0)
{
    if (!(g_Camera == 0)) {
        ((S2 *)p0)->farPlane = g_Camera->camera.zFar;
    }
    return ((S2 *)p0)->farPlane;
}
