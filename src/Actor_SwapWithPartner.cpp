#include "game/actor.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };

extern "C" { void Vfpu_Vec3Sub(V *, const V *, const V *); float sceVfpuScalarAtan2(float, float); void Actor_SetPosVec(Actor *, const V *); void Actor_SetRotY(Actor *, float); }
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline float Len2(const V &v) { return v.x * v.x + v.y * v.y + v.z * v.z; }
extern "C" void Actor_SwapWithPartner(const V *p, const V *q, Actor *o)
{
    if ((o->flags & 0x4000) && o->partner) {
        V a, b, t; V *pt = &t;
        Sub(a, *p, (*(V *)&o->position));
        Sub(b, *p, (*(V *)&o->partner->position));
        if (Len2(a) < Len2(b)) {
            V d = (*(V *)&o->partner->position);
            Actor_SetPosVec(o->partner, ((V *)&o->position));
            Actor_SetPosVec(o, &d);
            Sub(t, *q, (*(V *)&o->position));
            d = t;
            Actor_SetRotY(o, sceVfpuScalarAtan2(d.x, d.z));
            Sub(t, *q, (*(V *)&o->partner->position));
            d = t;
            Actor_SetRotY(o->partner, sceVfpuScalarAtan2(d.x, d.z));
        }
    }
}
