#include "game/vec_copy.h"
#include "game/vec.h"

extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const Vec3Copy *, const Vec3Copy *);
extern "C" float Vfpu_Sqrtf(float);

inline void Sub(Vec3W &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

extern "C" int Sphere_GetOverlap(const Vec3Copy *a, const Vec3Copy *b, float *out, float r0, float r1)
{
    Vec3W d, q;
    Sub(d, *a, *b);
    q = d;
    float l = Vfpu_Sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
    if (r0 + r1 < l)
        return 0;
    *out = r0 + r1 - l;
    return 1;
}
