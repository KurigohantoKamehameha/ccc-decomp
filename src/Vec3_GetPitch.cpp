#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
float Vec3_GetPitch(Vec3 *v)
{
    return sceVfpuScalarAtan2(-v->y, Vfpu_Sqrtf(v->x * v->x + v->z * v->z));
}
}
