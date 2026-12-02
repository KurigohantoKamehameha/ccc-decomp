/* 0x089A41A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void *func_089A41A8(void *arg0)
{
  int new_var;
  *((f32 *) (((s8 *) arg0) + 0)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 4)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 8)) = 0.0f;
  *((s32 *) (((s8 *) arg0) + 0x10)) = -1;
  new_var = 0xFF;
  *((s32 *) (((s8 *) arg0) + 0x20)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x24)) = -1;
  *((s32 *) (((s8 *) arg0) + 0x28)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x14)) = -1;
  *((s32 *) (((s8 *) arg0) + 0x18)) = -1;
  *((s32 *) (((s8 *) arg0) + 0x1C)) = -1;
  *((s8 *) (((s8 *) arg0) + 0x2C)) = new_var;
  *((s8 *) (((s8 *) arg0) + 0x2D)) = 0;
  return arg0;
}

}

