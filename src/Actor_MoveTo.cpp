#include "game/vec.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
extern "C" {
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Normalize(Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Scale(Vec3WA *, const Vec3WA *, float);
float Vfpu_Sqrtf(float);
}

inline void Copy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Norm(Vec3WA &o, const Vec3WA &a)
{
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
}

inline Vec3WA operator*(const Vec3WA &a, float k)
{
    Vec3WA r;
    Vfpu_Vec3Scale(&r, &a, k);
    return r;
}

inline void Scale(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *p = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, p, k);
    Copy(o, r);
}

inline float Length(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

void Actor_MoveTo(Actor *actor, const AnyVec3 *target, float speed)
{
    Vec3WA t, dir, delta, pos;
    Actor_GetPos(actor, &pos);
    Sub(t, *(const Vec3WA *)target, pos);
    delta = t;
    Norm(dir, delta);
    Scale(t, dir, speed);
    actor->velocity = t;
    actor->moveTime = Length(delta) / speed;
    actor->goal = *(const Vec3WA *)target;
    actor->moving = 1;
    actor->moveFlags |= ACTOR_MOVE_POSITION;
    actor->flags |= 0x10;
}
