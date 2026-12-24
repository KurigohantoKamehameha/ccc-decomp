#include "game/actor_motion.h"

extern "C" int LookAt_ReadHeadPose(ActorMotion*, int);
extern "C" int LookAt_ResetTurns(ActorMotion*);
extern "C" int LookAt_ReadBodyYaw(ActorMotion*);
extern "C" int LookAt_SyncToPose(ActorMotion* p0){ LookAt_ReadHeadPose(p0, p0->model); LookAt_ResetTurns(p0); int r2 = LookAt_ReadBodyYaw(p0); return r2; }
