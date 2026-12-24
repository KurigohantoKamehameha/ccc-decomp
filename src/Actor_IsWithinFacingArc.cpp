#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/actor.h"
extern "C" void Actor_GetPos(Actor *, Vec3W *);
extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const Vec3W *, const Vec3W *);
extern "C" void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3W *);
extern "C" float sceVfpuScalarAtan2(float, float);
extern "C" float Actor_GetYaw(Actor *);
extern "C" float Angle_AbsDiffRad(float, float);
extern "C" double fabs(double);
inline void Sub(Vec3W &o, const Vec3W &a, const Vec3W &b) { Vec3Copy r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Normalize(Vec3W &o, const Vec3W &v) { Vec3Copy r; Vfpu_Vec3Normalize(&r, &v); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" int Actor_IsWithinFacingArc(Actor *a, float arc)
{
    Vec3W t;
    Vec3W p;
    Actor_GetPos(a, &p);
    Vec3W q = (*(Vec3W *)&a->aiPos);
    Sub(t, q, p);
    p = t;
    Normalize(t, p);
    p = t;
    float dir = sceVfpuScalarAtan2(p.x, p.z);
    float d = Angle_AbsDiffRad(Actor_GetYaw(a), dir);
    float h = arc * 0.5f;
    if (fabs(d * 57.29578f) < h) return 1;
    return 0;
}
