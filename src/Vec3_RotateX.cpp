#include "game/vec.h"

extern "C" {
float Vfpu_Cosf(float);
float Vfpu_Sinf(float);

void Vec3_RotateX(struct Vec3 *o, struct Vec3 *v, float a)
{
    o->x = v->x;
    o->y = v->y * Vfpu_Cosf(a) - v->z * Vfpu_Sinf(a);
    o->z = v->y * Vfpu_Sinf(a) + v->z * Vfpu_Cosf(a);
}
}
