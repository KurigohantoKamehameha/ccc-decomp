#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

extern "C" {
void LookAt_ApplyBones(ActorMotion *motion, Model *model)
{
    LookAt_ReadHeadPose(motion, (int)model);
    if ((((motion->flags & 2) == 0) && ((motion->flags & 8) == 0)) && (motion->hasTarget == '\x01')) {
        LookAt_ApplyBody((Bone *)motion);
    } else {
        LookAt_SyncBody(motion);
    }
    LookAt_ApplyHead(motion);
    return;
}
}
