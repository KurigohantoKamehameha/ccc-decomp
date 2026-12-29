#include "game/sphere_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

inline void Sub(Vec3W &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

int Sphere_GetOverlap(const Vec3Copy *from, const Vec3Copy *to, float r0, float r1, float *out)
{
    Vec3W d, q;
    Sub(d, *from, *to);
    q = d;
    float l = Vfpu_Sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
    if (r0 + r1 < l)
        return 0;
    *out = r0 + r1 - l;
    return 1;
}

int Sphere_Overlaps(const Vec3Copy *from, const Vec3Copy *to, float r0, float r1)
{
    Vec3W d, q;
    Sub(d, *from, *to);
    q = d;
    float l = q.x * q.x + q.y * q.y + q.z * q.z;
    if (r0 * r0 + r1 * r1 < l)
        return 0;
    return 1;
}
