#include "game/vec_copy.h"
#include "game/vec.h"

struct A { char p[0x380]; Vec3W pos; };
extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const void *, const void *);
extern "C" void Actor_GetPos(A *, Vec3Copy *);
extern "C" void *BgField_GetNavigation(void);
extern "C" int NavGrid_GetDistance(void *, const Vec3Copy *, const Vec3W *);
extern "C" float Vfpu_Sqrtf(float);
inline void Sub(Vec3W &o, const void *a, const void *b) { Vec3Copy r; Vfpu_Vec3Sub(&r, a, b); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" float Actor_GetPathDistance(A *a, float r)
{
    Vec3W h;
    Vec3Copy p;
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
