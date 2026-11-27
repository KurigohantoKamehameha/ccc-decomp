/* 0x08914524 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_0890E8CC(void *, int, int);
s32 func_08915264(void *);
extern M2C_UNK D_08B64380;
void func_08914524(void *arg0)
{
  unsigned char new_var2;
  int new_var;
  new_var = 0;
  if (func_08915264((void *) (((s8 *) arg0) + 0x48)) != new_var)
  {
    *((s8 *) (((s8 *) arg0) + 0x690)) = 1;
    func_0890E8CC(&D_08B64380, new_var2 = new_var, new_var);
  }
}

}

