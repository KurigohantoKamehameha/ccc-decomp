/* 0x0884CAB8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
extern s8 D_08A285D8;
s32 func_0884CAB8(void *arg0, s32 arg1)
{
  unsigned long new_var;
  int new_var2;
  new_var = 0;
  new_var2 = arg1 & 0xFF;
  *((s32 *) (((s8 *) arg0) + 0xDC)) = 2;
  D_08A285D8 = new_var2;
  return new_var;
}

}

