#include "game/actor.h"

extern "C" int LookPose_Dtor(void *, int);
extern "C" void Actor_DeleteLookPose(Actor* p0){ if (p0->lookPose == 0) { return; } LookPose_Dtor(p0->lookPose, 0x3); p0->lookPose = 0; return; }
