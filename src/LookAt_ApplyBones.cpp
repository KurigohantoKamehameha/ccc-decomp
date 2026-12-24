#include "game/actor_motion.h"

extern "C" {
int LookAt_ReadHeadPose(...);
int LookAt_SyncBody(...);
int LookAt_ApplyBody(...);
int LookAt_ApplyHead(...);

void LookAt_ApplyBones(ActorMotion *motion, int on)
{
    LookAt_ReadHeadPose((int)motion, on);
    if ((((motion->flags & 2) == 0) && ((motion->flags & 8) == 0)) && (motion->hasTarget == '\x01')) {
        LookAt_ApplyBody(motion);
    } else {
        LookAt_SyncBody((int)motion);
    }
    LookAt_ApplyHead((int)motion);
    return;
}
}
