#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct Vec3 Vec3;
typedef struct Vec4 Vec4;

extern void Vec3_Normalize(int a, Vec3 *o)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Normalize(&t, (const void *)a);
    new_var2 = &t;
    new_var = o;
    new_var->x = t.x;
    o->y = (*new_var2).y;
    o->z = (*new_var2).z;
}
}
