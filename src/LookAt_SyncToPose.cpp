#include "game/actor_motion.h"

extern "C" int LookAt_ReadHeadPose(ActorMotion *, int);
extern "C" int LookAt_ResetTurns(ActorMotion *);
extern "C" int LookAt_ReadBodyYaw(ActorMotion *);

extern "C" void LookAt_SyncToPose(ActorMotion *motion)
{
    LookAt_ReadHeadPose(motion, motion->model);
    LookAt_ResetTurns(motion);
    LookAt_ReadBodyYaw(motion);
}
