#include "game/vec.h"

extern "C" {

typedef struct Vec3 Vec3;
typedef struct Vec4 Vec4;
extern void Vfpu_Vec3Normalize(struct Vec4 *, int);

extern void Vec3_Normalize(int a, struct Vec3 *o)
{
    struct Vec4 t;
    struct Vec3 *new_var;
    struct Vec4 *new_var2;
    Vfpu_Vec3Normalize(&t, a);
    new_var2 = &t;
    new_var = o;
    new_var->x = t.x;
    o->y = (*new_var2).y;
    o->z = (*new_var2).z;
}
}
