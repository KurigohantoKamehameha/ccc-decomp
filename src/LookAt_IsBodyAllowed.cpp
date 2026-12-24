#include "game/actor_motion.h"

extern "C" {
float LookAt_ReadBodyYaw(ActorMotion *);

int LookAt_IsBodyAllowed(ActorMotion *motion)
{
    int allowed;
    if (!motion->model || (motion->flags & 0x20))
        return 0;
    allowed = 1;
    switch (motion->motionId) {
    case 13:
    case 14:
    case 40:
    case 41:
    case 42:
        allowed = 0;
    }
    if (!allowed)
        LookAt_ReadBodyYaw(motion);
    return allowed;
}
}
