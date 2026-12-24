#include "game/vec.h"
#include "game/effect_view.h"
#include "game/effect_context_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_context_globals.h"

bool EffectContext_IsOutsideView(float x, float y, float z, float r)
{
    Vec3 p;
    Vec3 n;
    float d;
    p.x = x;
    p.y = y;
    p.z = z;
    d = r - z;
    if (d < g_EffectContext.distance)
        return true;
    if (!(d <= g_EffectContext.depth))
        return true;
    n = g_EffectContext.corners[0];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    n = g_EffectContext.corners[1];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    n = g_EffectContext.corners[2];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    n = g_EffectContext.corners[3];
    Vfpu_Vec3Normalize(&n, &n);
    if (Vfpu_Vec3Dot(&n, &p) < -r)
        return true;
    return false;
}
