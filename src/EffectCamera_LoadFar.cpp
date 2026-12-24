#include "game/game_camera.h"

struct S2;

struct S2 {
    float farPlane;
};

extern "C" GameCamera *g_Camera;

extern "C" float EffectCamera_LoadFar(S2 *p0)
{
    if (!(g_Camera == 0)) {
        p0->farPlane = g_Camera->camera.zFar;
    }
    return p0->farPlane;
}
