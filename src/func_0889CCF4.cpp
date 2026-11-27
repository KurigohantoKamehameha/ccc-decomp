/* 0x0889CCF4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_0889CCF4(void *arg0, s32 arg1)
{
  f32 temp_f12;
  f32 new_var;
  f32 temp_f13;
  temp_f12 = *((f32 *) (((s8 *) arg0) + 0x20));
  temp_f13 = (*((f32 *) (((s8 *) arg0) + 0x24))) + (((f32) arg1) * (*((f32 *) (((s8 *) arg0) + 0x18))));
  *((f32 *) (((s8 *) arg0) + 0x24)) = temp_f13;
  new_var = temp_f13;
  if (!(new_var <= temp_f12))
  {
    *((f32 *) (((s8 *) arg0) + 0x24)) = temp_f12;
  }
}

}

