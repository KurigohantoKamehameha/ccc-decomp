#include "game/actor.h"

extern "C" float Actor_GetYaw(Actor *);
extern "C" float func_08919A74(float, float);
extern "C" double fabs(double);

extern "C" int func_0880A5B8(Actor *actor, float direction, float speed)
{
    float yaw = Actor_GetYaw(actor);
    direction *= 0.01745329252f;
    float angle = func_08919A74(direction, yaw);
    speed *= 0.01745329252f;
    actor->turnSpeed = speed;
    actor->turnTime = fabs(angle) / speed;
    if (angle < 0.0f)
        actor->turnSpeed = -speed;
    actor->turnYaw = direction;
    actor->turning = 1;
    unsigned motion = actor->fA80;
    actor->fA80 = motion | 2;
    unsigned flags = actor->flags;
    actor->flags = flags | 0x10;
    if (fabs(angle) >= 0.2617994f) return 1;
    return 0;
}
