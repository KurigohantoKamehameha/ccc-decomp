#include "game/vec.h"
#include "game/actor.h"
extern "C" void Actor_GetPos(Actor *, Vec3A *);
extern "C" void Vfpu_Vec3Sub(Vec4A *, const Vec3A *, const Vec3A *);
extern "C" float sceVfpuScalarAtan2(float, float);
extern "C" float Actor_GetYaw(Actor *);
extern "C" float Angle_AbsDiffRad(float, float);
extern "C" double fabs(double);
inline void Sub(Vec3A &o, const Vec3A &a, const Vec3A &b)
{
    Vec4A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

extern "C" int Actor_TurnTowardPosition(Actor *actor, const Vec3A *target, float speed)
{
    Vec3A delta;
    Vec3A facing;
    Vec3A position;
    float yaw = Actor_GetYaw(actor);
    Actor_GetPos(actor, &position);
    Sub(delta, *target, position);
    facing = delta;
    float direction = sceVfpuScalarAtan2(facing.x, facing.z);
    float angle = Angle_AbsDiffRad(direction, yaw);
    speed *= 0.01745329252f;
    actor->turnSpeed = speed;
    actor->moveTime = fabs(angle) / speed;
    if (angle < 0.0f)
        actor->turnSpeed = -speed;
    actor->turnYaw = angle + yaw;
    actor->moving = 1;
    unsigned motion = actor->moveFlags;
    actor->moveFlags = motion | 2;
    unsigned flags = actor->flags;
    actor->flags = flags | 0x10;
    if (fabs(angle) >= 0.2617994f) return 1;
    return 0;
}
