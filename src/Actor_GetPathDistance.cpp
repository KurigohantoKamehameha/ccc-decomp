#include "game/vec.h"

struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct A { char p[0x380]; Vec3W pos; };
extern "C" void Vfpu_Vec3Sub(Vec *, const void *, const void *);
extern "C" void Actor_GetPos(A *, Vec *);
extern "C" void *BgField_GetNavigation(void);
extern "C" int NavGrid_GetDistance(void *, const Vec *, const Vec3W *);
extern "C" float Vfpu_Sqrtf(float);
inline void Sub(Vec3W &o, const void *a, const void *b) { Vec r; Vfpu_Vec3Sub(&r, a, b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" float Actor_GetPathDistance(A *a, float r)
{
    Vec3W h;
    Vec p;
    Vec3W q;
    Vec3W d;
    int k;
    float l;
    Actor_GetPos(a, &p);
    q = a->pos;
    k = NavGrid_GetDistance(BgField_GetNavigation(), &p, &q);
    if (k == -1 || k < 4) {
        Sub(d, &p, &q);
        h = d;
        h.y = 0.0f;
        return Vfpu_Sqrtf(h.x * h.x + h.y * h.y + h.z * h.z) - r;
    }
    return k * 4 - r;
}
