#include "game/actor_motion.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef s32 M2C_UNK;
void LookAt_SetRange(void *, float);
void LookAt_EnablePitch(void *);
void LookAt_EnableYaw(void *);
void LookAt_ClearHold(void *);
void LookAt_EnableBody(void *);
int LookAt_SyncToPose(void *);
M2C_UNK LookAt_ReadHeadPose(f32, void *, s32);
void LookAt_Resume(ActorMotion *motion)
{
  s32 new_var;
  f32 temp_f12;
  if (motion->suspended != 0)
  {
    motion->active = 0;
    motion->disabled = (u8) motion->savedDisabled;
    LookAt_SetRange(motion, 3.0f);
    LookAt_SyncToPose(motion);
    LookAt_ClearHold(motion);
    LookAt_EnablePitch(motion);
    LookAt_EnableYaw(motion);
    LookAt_EnableBody(motion);
    new_var = (s32) motion->savedState;
    temp_f12 = motion->savedRangeSq;
    motion->state = new_var;
    motion->rangeSq = temp_f12;
    motion->f23C = 0;
    motion->suspended = 0U;
    LookAt_ReadHeadPose(temp_f12, motion, motion->model);
  }
}

}
