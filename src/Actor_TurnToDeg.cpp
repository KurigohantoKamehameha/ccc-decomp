#include "game/actor.h"

extern "C" float Actor_GetYaw(Actor *);
extern "C" float Angle_AbsDiffRad(float, float);
extern "C" double fabs(double);

extern "C" int Actor_TurnToDeg(Actor *actor, float direction, float speed)
{
    float yaw = Actor_GetYaw(actor);
    direction *= 0.01745329252f;
    float angle = Angle_AbsDiffRad(direction, yaw);
    speed *= 0.01745329252f;
    actor->turnSpeed = speed;
    actor->moveTime = fabs(angle) / speed;
    if (angle < 0.0f)
        actor->turnSpeed = -speed;
    actor->turnYaw = direction;
    actor->moving = 1;
    unsigned motion = actor->moveFlags;
    actor->moveFlags = motion | 2;
    unsigned flags = actor->flags;
    actor->flags = flags | 0x10;
    if (fabs(angle) >= 0.2617994f) return 1;
    return 0;
}
