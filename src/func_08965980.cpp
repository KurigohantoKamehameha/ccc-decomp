/* 0x08965980 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
s32 func_088E19DC(s32);
M2C_UNK func_0898D2BC(s32, M2C_UNK, s32);
extern s32 D_08A2B5F8;
extern s32 D_08A2B604;
s32 func_08965980(s32 arg0)
{
  s32 temp_s1;
  s32 new_var2;
  unsigned char new_var;
  s32 temp_v0;
  new_var = 4;
  if (arg0 != 0)
  {
    temp_s1 = arg0 * new_var;
    temp_v0 = func_088E19DC(temp_s1);
    D_08A2B5F8 = temp_v0;
    new_var2 = temp_v0;
    if (new_var2 != 0)
    {
      func_0898D2BC(new_var2, 0, temp_s1);
      D_08A2B604 = arg0;
      return 1;
    }
    return 0;
  }
  return 1;
}

}

