#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct __attribute__((aligned(16))) M4 { Vec4 r[4]; } M4;
typedef struct View { M4 view; M4 rot; char pad80[0x190 - 0x80]; float dist; float depth; Vec3 corner[4]; } View;
extern "C" View g_EffectContext;
extern "C" float func_08998954(Vec3 *, Vec3 *);
extern "C" bool EffectContext_IsOutsideView(float x, float y, float z, float r)
{
    Vec3 p;
    Vec3 n;
    float d;
    p.x = x;
    p.y = y;
    p.z = z;
    d = r - z;
    if (d < g_EffectContext.dist)
        return true;
    if (!(d <= g_EffectContext.depth))
        return true;
    n = g_EffectContext.corner[0];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    n = g_EffectContext.corner[1];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    n = g_EffectContext.corner[2];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    n = g_EffectContext.corner[3];
    Vfpu_Vec3Normalize(&n, &n);
    if (func_08998954(&n, &p) < -r)
        return true;
    return false;
}
