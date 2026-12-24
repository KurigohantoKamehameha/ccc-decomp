extern "C" {
#include "game/types.h"
#include "game/battle_unit_funcs.h"

extern void BattleUnit_GetEffectMatrix(Mat4 *m, void *a);

void BattleUnit_GetBonePos(BattleUnit *unit, Vec3 *out, int arg2, void *arg3)
{
    Mat4 m;
    BattleUnit_GetEffectMatrix(&m, unit);
    float x = m.m[12], y = m.m[13], z = m.m[14];
    out->x = x;
    out->y = y;
    out->z = z;
}
}
