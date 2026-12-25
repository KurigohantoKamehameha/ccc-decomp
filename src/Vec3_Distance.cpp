#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

float Vec3_Distance(Vec3 *a, Vec3 *b)
{
    return Vfpu_Sqrtf(Vec3_DistanceSq(a, b));
}
