/* 0x0880BAEC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" {

typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void func_0880BAEC(void *arg0)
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

