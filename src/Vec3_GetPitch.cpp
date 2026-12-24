#include "game/vec.h"

extern "C" {
float Vfpu_Sqrtf(float);
float sceVfpuScalarAtan2(float, float);

float Vec3_GetPitch(struct Vec3 *v)
{
    return sceVfpuScalarAtan2(-v->y, Vfpu_Sqrtf(v->x * v->x + v->z * v->z));
}
}
