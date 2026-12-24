#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Vec3_RotateY(Vec3 *o, Vec3 *v, float a)
{
    o->x = v->x * Vfpu_Cosf(a) + v->z * Vfpu_Sinf(a);
    o->y = v->y;
    o->z = v->z * Vfpu_Cosf(a) - v->x * Vfpu_Sinf(a);
}
}
