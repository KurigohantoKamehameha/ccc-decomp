/* 0x0888E974 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_088B6B50(void *, int, int, int);
void func_088B87F0(void *, int);
extern s32 D_08A29338;
void func_0888E974(void *arg0)
{
  s32 temp_a1;
  s8 *new_var2;
  s32 new_var;
  void *temp_s0;
  temp_a1 = *((s32 *) (((s8 *) arg0) - -0x58));
  new_var = temp_a1;
  if (new_var != 9)
  {
    new_var2 = (s8 *) arg0;
    ;
    if (new_var != 0xB)
    {
      func_088B87F0((void *) (new_var2 + 0x50), D_08A29338);
      func_088B6B50((void *) (new_var2 + 0x50), 9, 1, 0);
    }
  }
}

}

