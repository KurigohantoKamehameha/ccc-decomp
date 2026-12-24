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
void LookAt_Resume(void *arg0)
{
  s32 new_var;
  f32 temp_f12;
  if ((*((u8 *) (((s8 *) arg0) + 0x242))) != 0)
  {
    *((s8 *) (((s8 *) arg0) + 0x241)) = 0;
    *((u8 *) (((s8 *) arg0) + 0x23E)) = (u8) (*((u8 *) (((s8 *) arg0) + 0x23F)));
    LookAt_SetRange(arg0, 3.0f);
    LookAt_SyncToPose(arg0);
    LookAt_ClearHold(arg0);
    LookAt_EnablePitch(arg0);
    LookAt_EnableYaw(arg0);
    LookAt_EnableBody(arg0);
    new_var = (s32) (*((s32 *) (((s8 *) arg0) + 0x224)));
    temp_f12 = *((f32 *) (((s8 *) arg0) + 0x234));
    *((s32 *) (((s8 *) arg0) + 0x220)) = new_var;
    *((f32 *) (((s8 *) arg0) + 0x230)) = temp_f12;
    *((s8 *) (((s8 *) arg0) + 0x23C)) = 0;
    *((u8 *) (((s8 *) arg0) + 0x242)) = 0U;
    LookAt_ReadHeadPose(temp_f12, arg0, *((s32 *) (((s8 *) arg0) + 4)));
  }
}

}
