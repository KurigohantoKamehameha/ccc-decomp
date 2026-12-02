/* 0x0894D820 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
extern M2C_UNK D_08AF08E8;
s32 func_0894D820(s32 arg0)
{
  s32 new_var;
  if ((((s16) arg0) >= 0) && (((s16) arg0) < (*((s32 *) (((s8 *) (&D_08AF08E8)) + 4)))))
  {
    new_var = *((s32 *) (((s8 *) (&D_08AF08E8)) + 0));
    return new_var + (((s16) arg0) * 0x250);
  }
  return 0;
}

}

