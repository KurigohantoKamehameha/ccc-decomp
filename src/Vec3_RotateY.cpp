#include "game/vec.h"

extern "C" {
float Vfpu_Cosf(float);
float Vfpu_Sinf(float);

void Vec3_RotateY(struct Vec3 *o, struct Vec3 *v, float a)
{
    o->x = v->x * Vfpu_Cosf(a) + v->z * Vfpu_Sinf(a);
    o->y = v->y;
    o->z = v->z * Vfpu_Cosf(a) - v->x * Vfpu_Sinf(a);
}
}
