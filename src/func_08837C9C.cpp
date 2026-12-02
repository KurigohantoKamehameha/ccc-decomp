/* 0x08837C9C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
s32 func_08837C9C(s32 arg0, s32 arg1)
{
  int new_var;
  s32 var_a0;
  var_a0 = (*((s32 *) (((s8 *) (arg0 + (arg1 * 0x10C))) + 0x1D4))) - 1;
  new_var = 0;
  if (var_a0 < new_var)
  {
    var_a0 = new_var;
  }
  return (var_a0 % 3) >= 2;
}

}

