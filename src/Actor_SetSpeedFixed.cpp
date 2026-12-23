extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void Actor_SetSpeedFixed(void *arg0, s32 arg1)
{
 *((f32 *) (((s8 *) arg0) + 0x500)) = (f32) ((((f32) arg1) * 0.00390625f) * 2.0f);
  *((s32 *) (((s8 *) arg0) + 0x104)) = arg1;
}

}
