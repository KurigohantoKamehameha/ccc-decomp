/* 0x08868C30 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
M2C_UNK func_0880ADEC(s32, s32, s32, M2C_UNK);
s32 func_08866618(s32 *, M2C_UNK);
s32 func_08868C30(s32 *arg0, s32 arg1, s32 arg2, M2C_UNK arg3)
{
  s32 new_var;
  new_var = arg1;
  if (((arg2 | new_var) >= 0) && (func_08866618(arg0, arg3) != 0))
  {
    func_0880ADEC(*arg0, arg1, arg2, 0);
  }
  return 0;
}

}

