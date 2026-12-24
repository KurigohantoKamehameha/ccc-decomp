#include "game/vec.h"

extern "C" struct Vec3 *Vec3_Set(struct Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}
