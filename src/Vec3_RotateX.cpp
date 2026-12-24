#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Vec3_RotateX(Vec3 *o, Vec3 *v, float a)
{
    o->x = v->x;
    o->y = v->y * Vfpu_Cosf(a) - v->z * Vfpu_Sinf(a);
    o->z = v->y * Vfpu_Sinf(a) + v->z * Vfpu_Cosf(a);
}
}
