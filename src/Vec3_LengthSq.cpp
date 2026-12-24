#include "game/vec.h"
#include "game/vec3_funcs.h"

float Vec3_LengthSq(Vec3 *p0)
{
    return (((p0->x * p0->x) + (p0->y * p0->y)) + (p0->z * p0->z));
}
