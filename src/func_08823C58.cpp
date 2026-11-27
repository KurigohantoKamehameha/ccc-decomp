/* 0x08823C58 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
M2C_UNK memcpy(void *, s32, M2C_UNK);
extern s32 D_08A28368;
s32 func_08823C58(void *arg0, s32 arg1)
{
  void *new_var;
  int new_var2;
  s16 temp_a0;
  memcpy(arg0, (new_var2 = D_08A28368) + (arg1 * 0x12), 0x12);
  temp_a0 = *((s16 *) (((s8 *) arg0) + 4));
  new_var = arg0;
  *((s16 *) (((s8 *) new_var) + 0x14)) = temp_a0;
  *((s16 *) (((s8 *) arg0) + 0x12)) = temp_a0;
  return 1;
}

}

