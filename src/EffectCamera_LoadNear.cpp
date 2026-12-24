#include "game/game_camera.h"
#include "game/effect_camera_funcs.h"
#include "game/camera_globals.h"

struct S2;

struct S2 {
    float nearPlane;
};

float EffectCamera_LoadNear(float *p0)
{
    if (!(g_Camera == 0)) {
        ((S2 *)p0)->nearPlane = g_Camera->camera.zNear;
    }
    return ((S2 *)p0)->nearPlane;
}
