/* 0x08811498 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
inline s8 *inline_fn(void *arg0)
{
  return ((s8 *) arg0) + 0x28;
}

void func_08811498(void *arg0)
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

