#include "game/actor_motion.h"

extern "C" int LookAt_ReadHeadPose(ActorMotion*, int);
extern "C" int LookAt_ResetTurns(ActorMotion*);
extern "C" int LookAt_ReadBodyYaw(ActorMotion*);
extern "C" void LookAt_ApplyPendingSync(ActorMotion* p0){ if (!((p0->f280 & 0x10) == 0)) { if (!(p0->f4 == 0)) { LookAt_ReadHeadPose(p0, p0->f4); LookAt_ResetTurns(p0); LookAt_ReadBodyYaw(p0); } p0->f280 = (p0->f280 & -17); } return; }
