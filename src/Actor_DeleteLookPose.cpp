#include "game/actor.h"

extern "C" int LookPose_Dtor(void *, int);
extern "C" void Actor_DeleteLookPose(Actor *actor)
{
    if (actor->lookPose == 0) {
        return;
    }
    LookPose_Dtor(actor->lookPose, 3);
    actor->lookPose = 0;
}
