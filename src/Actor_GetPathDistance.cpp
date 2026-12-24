#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/actor_funcs.h"
extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const void *, const void *);
extern "C" void *BgField_GetNavigation(void);
extern "C" int NavGrid_GetDistance(void *, const Vec3Copy *, const Vec3W *);
extern "C" float Vfpu_Sqrtf(float);

inline void Sub(Vec3W &o, const void *actor, const void *b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, actor, b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

float Actor_GetPathDistance(Actor *actor, float r)
{
    Vec3W h;
    Vec3Copy p;
    Vec3W q;
    Vec3W d;
    int k;
    float l;
    Actor_GetPos(actor, &p);
    q = (*(Vec3W *)&actor->aiPos);
    k = NavGrid_GetDistance(BgField_GetNavigation(), &p, &q);
    if (k == -1 || k < 4) {
        Sub(d, &p, &q);
        h = d;
        h.y = 0.0f;
        return Vfpu_Sqrtf(h.x * h.x + h.y * h.y + h.z * h.z) - r;
    }
    return k * 4 - r;
}
