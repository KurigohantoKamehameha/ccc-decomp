#include "game/vec.h"

extern "C" {
float Vec3_LengthSq(struct Vec3 *);

float Vec3_DistanceSq(struct Vec3 *a, struct Vec3 *b)
{
    struct Vec3 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    return Vec3_LengthSq(&d);
}
}
