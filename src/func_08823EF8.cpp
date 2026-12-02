/* 0x08823EF8 — matches SNC 1.2.7503.0 -O2 CPP. */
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
s32 func_08823E1C(s32);
s32 func_08823EF8(s32 arg0)
{
  s32 var_s1;
  s32 var_s2;
  var_s2 = -(1 & 0xFFFFFFFFFFFFFFFF);
  var_s1 = 0;
  loop_1:
  if (!(func_08823E1C(var_s1) != arg0))
  {
    var_s2 = var_s1;
  }
  else
  {
    var_s1 += 1;
    if (var_s1 < 0x100)
    {
      goto loop_1;
    }
  }

  return var_s2;
}

}

