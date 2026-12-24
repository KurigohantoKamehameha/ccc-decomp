#include "game/game_camera.h"
#include "game/vec.h"
#include "game/effect_camera_funcs.h"
#include "game/camera_globals.h"

extern "C" {

Vec3 *EffectCamera_GetEye(Vec3 *out)
{
    if (out && g_Camera) {
        Vec3 v;
        Vec3 *pv = &v;
        v.x = g_Camera->eye.x;
        v.y = g_Camera->eye.y;
        v.z = g_Camera->eye.z;
        out->x = pv->x;
        out->y = pv->y;
        out->z = pv->z;
        return out;
    }
    return 0;
}
}
