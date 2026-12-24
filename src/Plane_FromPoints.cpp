#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/plane_funcs.h"
#include "game/vfpu_funcs.h"

struct Plane {
    float x, y, z, d;
};

inline void Sub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

inline void Normalize(Vec3W &o, const Vec3W &v)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &v);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

Plane *Plane_FromPoints(Plane *pl, const Vec3Copy *a, const Vec3Copy *b, const Vec3Copy *c)
{
    Vec3W n;
    Vec3Copy e1, e2;
    Vec3W q;
    Sub(e1, *a, *b);
    Sub(e2, *a, *c);
    Vfpu_Vec3Cross(&n, &e1, &e2);
    q = n;
    Normalize(n, q);
    q = n;
    float d = q.x * a->x + q.y * a->y + q.z * a->z;
    pl->x = q.x;
    pl->y = q.y;
    pl->z = q.z;
    pl->d = -d;
    return pl;
}
