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
void LookAt_Resume(ActorMotion *arg0)
{
  s32 new_var;
  f32 temp_f12;
  if (arg0->suspended != 0)
  {
    arg0->active = 0;
    arg0->disabled = (u8) arg0->savedDisabled;
    LookAt_SetRange(arg0, 3.0f);
    LookAt_SyncToPose(arg0);
    LookAt_ClearHold(arg0);
    LookAt_EnablePitch(arg0);
    LookAt_EnableYaw(arg0);
    LookAt_EnableBody(arg0);
    new_var = (s32) arg0->savedState;
    temp_f12 = arg0->savedRangeSq;
    arg0->state = new_var;
    arg0->rangeSq = temp_f12;
    arg0->f23C = 0;
    arg0->suspended = 0U;
    LookAt_ReadHeadPose(temp_f12, arg0, arg0->model);
  }
}

}
