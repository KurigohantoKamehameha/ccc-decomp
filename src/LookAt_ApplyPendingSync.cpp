#include "game/actor_motion.h"

extern "C" int LookAt_ReadHeadPose(ActorMotion *, int);
extern "C" int LookAt_ResetTurns(ActorMotion *);
extern "C" int LookAt_ReadBodyYaw(ActorMotion *);

extern "C" void LookAt_ApplyPendingSync(ActorMotion *motion)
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
