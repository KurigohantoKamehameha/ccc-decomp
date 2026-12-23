#include "game/vec.h"

struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Plane { float x, y, z, d; };
extern "C" void Vfpu_Vec3Sub(Vec *, const Vec *, const Vec *);
extern "C" void Vfpu_Vec3Normalize(Vec *, const Vec3W *);
extern "C" void func_08998984(Vec3W *, const Vec *, const Vec *);
inline void Sub(Vec &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); o = r; }
inline void Normalize(Vec3W &o, const Vec3W &v) { Vec r; Vfpu_Vec3Normalize(&r, &v); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" Plane *Plane_FromPoints(Plane *pl, const Vec *a, const Vec *b, const Vec *c)
{
    Vec3W n;
    Vec e1, e2;
    Vec3W q;
    Sub(e1, *a, *b);
    Sub(e2, *a, *c);
    func_08998984(&n, &e1, &e2);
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
