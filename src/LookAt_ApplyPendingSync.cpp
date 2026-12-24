#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_ApplyPendingSync(ActorMotion *motion)
{
    if (!((motion->pendingFlags & 0x10) == 0)) {
        if (!(motion->model == 0)) {
            LookAt_ReadHeadPose(motion, motion->model);
            LookAt_ResetTurns(motion);
            LookAt_ReadBodyYaw(motion);
        }
        motion->pendingFlags = (motion->pendingFlags & -17);
    }
}
