#include "game/actor_funcs.h"
#include "game/look_pose_funcs.h"

void Actor_DeleteLookPose(Actor *actor)
{
    if (actor->lookPose == 0) {
        return;
    }
    LookPose_Dtor(actor->lookPose, 3);
    actor->lookPose = 0;
}
