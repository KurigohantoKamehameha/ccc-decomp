#include "game/actor_motion.h"

extern "C" {

void LookAt_SetRange(void *, float);
void LookAt_EnablePitch(void *);
void LookAt_EnableYaw(void *);
void LookAt_ClearHold(void *);
void LookAt_EnableBody(void *);
int LookAt_SyncToPose(void *);
int LookAt_ReadHeadPose(float, void *, int);

void LookAt_Resume(ActorMotion *motion)
{
    int new_var;
    float temp_f12;
    if (motion->suspended != 0) {
        motion->active = 0;
        motion->disabled = (unsigned char)motion->savedDisabled;
        LookAt_SetRange(motion, 3.0f);
        LookAt_SyncToPose(motion);
        LookAt_ClearHold(motion);
        LookAt_EnablePitch(motion);
        LookAt_EnableYaw(motion);
        LookAt_EnableBody(motion);
        new_var = (int)motion->savedState;
        temp_f12 = motion->savedRangeSq;
        motion->state = new_var;
        motion->rangeSq = temp_f12;
        motion->ignoreRange = 0;
        motion->suspended = 0U;
        LookAt_ReadHeadPose(temp_f12, motion, motion->model);
    }
}
}
