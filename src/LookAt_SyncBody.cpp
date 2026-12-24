#include "game/look_at_funcs.h"

void LookAt_SyncBody(ActorMotion *motion)
{
    int r0 = LookAt_IsMotionAllowed(motion);
    if (r0 == 0) {
        return;
    }
    int r1 = LookAt_IsBodyAllowed(motion);
    if (r1 == 0) {
        return;
    }
    LookAt_ReadBodyYaw(motion);
}
