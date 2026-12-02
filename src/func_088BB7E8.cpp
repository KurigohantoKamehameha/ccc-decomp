/* 0x088BB7E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
int func_088BB430(int);
int func_088BB478(int);
s32 func_088BB7E8(s32 arg0)
{
  char new_var;
  s32 temp_s0;
  temp_s0 = 0xFF;
  temp_s0 = arg0 & temp_s0;
  if (func_088BB430(temp_s0) == 1)
  {
    new_var = 1;
    return new_var;
  }
  return func_088BB478(temp_s0);
}

}

