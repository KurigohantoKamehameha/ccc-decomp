#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

float Vec3_GetYaw(Vec3 *v)
{
    return sceVfpuScalarAtan2(v->x, v->z);
}
