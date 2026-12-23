extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void Actor_UpdateOverlay(void *arg0)
{
  if ((*((s32 *) (((s8 *) arg0) + 0x1BA8))) > 0)
  {
    f32 temp_f12;
    temp_f12 = *((f32 *) (((s8 *) arg0) + 0x1BB8));
    if (temp_f12 < (*((f32 *) (((s8 *) arg0) + 0x1BBC))))
    {
      *((f32 *) (((s8 *) arg0) + 0x1BB8)) = (f32) (temp_f12 + 1.0f);
      if (arg0)
      {
      }
      return;
    }
    *((s32 *) (((s8 *) arg0) + 0x1BA8)) = 2;
  }
}

}
