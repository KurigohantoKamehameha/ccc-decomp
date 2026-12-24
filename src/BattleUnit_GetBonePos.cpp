extern "C" {
#include "game/types.h"

extern void BattleUnit_GetEffectMatrix(Mat4 *m, void *a);

void BattleUnit_GetBonePos(void *unit, Vec3 *out)
{
    Mat4 m;
    BattleUnit_GetEffectMatrix(&m, unit);
    float x = m.m[12], y = m.m[13], z = m.m[14];
    out->x = x;
    out->y = y;
    out->z = z;
}
}
