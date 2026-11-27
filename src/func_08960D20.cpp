/* 0x08960D20 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
s32 func_08960D20(void *arg0)
{
  s32 temp_v0;
  if (arg0)
  {
    temp_v0 = *((s32 *) (((s8 *) arg0) + 0x154));
  }
  else
  {
    temp_v0 = *((s32 *) (((s8 *) arg0) + 0x154));
  }
  if ((((s32) (temp_v0 - (*((s32 *) (((s8 *) arg0) + 0x150))))) / 48) == 0)
  {
    return 0;
  }
  return temp_v0;
}

}

