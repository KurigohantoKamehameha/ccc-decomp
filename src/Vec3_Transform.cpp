#include "game/vec.h"

extern "C" {
void Vfpu_Mat4TransformVec4(struct Vec4 *, void *, struct Vec4 *);

struct Vec3 *Vec3_Transform(struct Vec3 *o, void *m, struct Vec3 *v)
{
    struct Vec4 r, t;
    t.x = v->x;
    t.y = v->y;
    t.z = v->z;
    t.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, m, &t);
    if (r.w != 0.0f) {
        o->x = r.x / r.w;
        o->y = r.y / r.w;
        o->z = r.z / r.w;
    } else {
        o->x = r.x;
        o->y = r.y;
        o->z = r.z;
    }
    return o;
}
}
