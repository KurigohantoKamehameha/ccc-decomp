#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

void LookAt_Resume(ActorMotion *motion)
{
    if (motion->suspended) {
        motion->active = 0;
        motion->disabled = motion->savedDisabled;
        LookAt_SetRange(motion, 3.0f);
        LookAt_SyncToPose(motion);
        LookAt_ClearHold(motion);
        LookAt_EnablePitch(motion);
        LookAt_EnableYaw(motion);
        LookAt_EnableBody(motion);
        int state = motion->savedState;
        float rangeSq = motion->savedRangeSq;
        motion->state = state;
        motion->rangeSq = rangeSq;
        motion->ignoreRange = 0;
        motion->suspended = 0;
        LookAt_ReadHeadPose(motion, motion->model);
    }
}
