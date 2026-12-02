/* 0x08808C24 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void func_0880878C(int, int);
void func_08808C24(void *arg0, s32 arg1)
{
  int new_var2;
  s32 temp_a0;
  s32 *new_var;
  ;
  if (((*(&arg1)) >= 0) && ((*(&arg1)) < 2))
  {
    new_var2 = (*((s32 *) (((s8 *) arg0) + 0x9E4))) ^ 0;
    temp_a0 = new_var2;
    if (temp_a0 != 0)
    {
      func_0880878C(temp_a0, 3);
      *((s32 *) (((s8 *) arg0) + 0x9E4)) = 0;
    }
  }
}

}

