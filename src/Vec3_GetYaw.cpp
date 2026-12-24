#include "game/vec.h"

extern "C" void sceVfpuScalarAtan2(float, float);

extern "C" void Vec3_GetYaw(Vec3 *v)
{
    sceVfpuScalarAtan2(v->x, v->z);
}
