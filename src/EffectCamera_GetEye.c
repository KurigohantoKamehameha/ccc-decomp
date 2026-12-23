#include "game/vec.h"

typedef struct S { char pad[0x340]; float x, y, z; } S;
extern S *g_Camera;
Vec3 *EffectCamera_GetEye(Vec3 *out) {
    if (out && g_Camera) {
        Vec3 v;
        Vec3 *pv = &v;
        v.x = g_Camera->x;
        v.y = g_Camera->y;
        v.z = g_Camera->z;
        out->x = pv->x;
        out->y = pv->y;
        out->z = pv->z;
        return out;
    }
    return 0;
}
