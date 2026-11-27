/* 0x089556BC — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
extern M2C_UNK D_08AF0CA8;
s32 func_089556BC(s32 arg0)
{
  s32 var_v0;
  int new_var;
  new_var = ((s16) arg0) * 0x4C;
  var_v0 = 0;
  if ((((s16) arg0) >= 0) && (((s16) arg0) < (*((s32 *) (((s8 *) (&D_08AF0CA8)) + 4)))))
  {
    var_v0 = (*((s32 *) (((s8 *) (&D_08AF0CA8)) + 0))) + new_var;
  }
  return var_v0;
}

}

