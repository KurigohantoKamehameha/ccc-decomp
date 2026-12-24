#include "game/actor.h"
#include "game/actor_funcs.h"

struct __attribute__((aligned(16))) Point {
    float x, y, z;
    int w;

    Point() {}

    Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};

extern "C" {
void Vfpu_Vec3Sub(Point *, const Point *, const Point *);
float sceVfpuScalarAtan2(float, float);
}

inline void Copy(Point &o, const Point &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Point &o, const Point &a, const Point &b)
{
    Point r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline float LengthSquared(const Point &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

void Actor_SwapWithPartner(const AnyVec3 *source, const AnyVec3 *target, Actor *actor)
{
    if ((actor->flags & ACTOR_IS_MASTER) && actor->partner) {
        Point toActor, toPartner, t;
        Point *pt = &t;
        Sub(toActor, *(const Point *)source, *(Point *)&actor->position);
        Sub(toPartner, *(const Point *)source, *(Point *)&actor->partner->position);
        if (LengthSquared(toActor) < LengthSquared(toPartner)) {
            Point delta = *(Point *)&actor->partner->position;
            Actor_SetPosVec(actor->partner, (Point *)&actor->position);
            Actor_SetPosVec(actor, &delta);
            Sub(t, *(const Point *)target, *(Point *)&actor->position);
            delta = t;
            Actor_SetRotY(actor, sceVfpuScalarAtan2(delta.x, delta.z));
            Sub(t, *(const Point *)target, *(Point *)&actor->partner->position);
            delta = t;
            Actor_SetRotY(actor->partner, sceVfpuScalarAtan2(delta.x, delta.z));
        }
    }
}
