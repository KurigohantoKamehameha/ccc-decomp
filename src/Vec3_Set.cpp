#include "game/vec.h"
#include "game/vec3_funcs.h"

Vec3 *Vec3_Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}
