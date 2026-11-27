/* 0x0884C6D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
int func_0884C7F8(void);
s32 func_0884C6D0(void)
{
  s32 *new_var;
  s32 temp_v0;
  temp_v0 = func_0884C7F8();
  if (temp_v0 != 0)
  {
    new_var = (s32 *) (((s8 *) temp_v0) + 0xF4);
    return *new_var;
  }
  return 0;
}

}

