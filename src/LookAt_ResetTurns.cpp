extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
inline s8 *inline_fn(void *arg0)
{
  return ((s8 *) arg0) + 0x28;
}

void LookAt_ResetTurns(void *arg0)
{
  *((f32 *) (((s8 *) arg0) + 0xC)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x1D0)));
  *((f32 *) (((s8 *) arg0) + 0x10)) = 0.0f;
  *((s32 *) (((s8 *) arg0) + 0x20)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x1C)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x24)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + ((unsigned short) 0x2C))) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 0x18)) = 0.0f;
  *((f32 *) inline_fn(arg0)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x3C)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x1D4)));
  *((f32 *) (((s8 *) arg0) + 0x40)) = 0.0f;
  *((s32 *) (((s8 *) arg0) + 0x50)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x4C)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x54)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 0x5C)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x48)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 0x58)) = 0.0f;
}

}
