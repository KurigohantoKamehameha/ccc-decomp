/* 0x08919A74 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
f32 func_08919A74(f32 arg0, f32 arg1)
{
  f32 temp_f0;
  f32 temp_f14;
  f32 temp_f15;
  f32 new_var[2];
  f32 var_f16;
  temp_f15 = (arg0 + 3.1415927f) - (arg1 + 3.1415927f);
  temp_f14 = temp_f15 + 6.2831855f;
  new_var[0] = temp_f15;
  temp_f0 = temp_f15 - 6.2831855f;
  if (new_var[0] < 0.0f)
  {
    new_var[0] = -temp_f15;
  }
  var_f16 = temp_f14;
  if (var_f16 < 0.0f)
  {
    var_f16 = -temp_f14;
  }
  new_var[1] = temp_f0;
  if (new_var[1] < 0.0f)
  {
    new_var[1] = -temp_f0;
  }
  if ((!(new_var[0] < var_f16)) || (!(new_var[0] < new_var[1])))
  {
    if (var_f16 < new_var[1])
    {
      return temp_f14;
    }
    return temp_f0;
  }
  return temp_f15;
}

}

