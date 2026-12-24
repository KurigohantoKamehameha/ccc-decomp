#include "game/actor_motion.h"
struct Model;

extern "C" {
int LookAt_ReadHeadPose(...);
int LookAt_SyncBody(...);
int LookAt_ApplyBody(...);
int LookAt_ApplyHead(...);

void LookAt_ApplyBones(ActorMotion *motion, Model *model)
{
    LookAt_ReadHeadPose((int)motion, model);
    if ((((motion->flags & 2) == 0) && ((motion->flags & 8) == 0)) && (motion->hasTarget == '\x01')) {
        LookAt_ApplyBody(motion);
    } else {
        LookAt_SyncBody((int)motion);
    }
    LookAt_ApplyHead((int)motion);
    return;
}
}
