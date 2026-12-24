#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

void Vec3_GetYaw(Vec3 *v)
{
    sceVfpuScalarAtan2(v->x, v->z);
}
