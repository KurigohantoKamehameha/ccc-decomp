#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/plane_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops_copy;

struct Plane {
    float x, y, z, d;
};

inline void Sub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

Plane *Plane_FromPoints(Plane *pl, const Vec3Copy *from, const Vec3Copy *to, const Vec3Copy *center)
{
    Vec3W n;
    Vec3Copy e1, e2;
    Vec3W q;
    Sub(e1, *from, *to);
    Sub(e2, *from, *center);
    Vfpu_Vec3Cross(&n, &e1, &e2);
    q = n;
    Normalize(n, q);
    q = n;
    float d = q.x * from->x + q.y * from->y + q.z * from->z;
    pl->x = q.x;
    pl->y = q.y;
    pl->z = q.z;
    pl->d = -d;
    return pl;
}
