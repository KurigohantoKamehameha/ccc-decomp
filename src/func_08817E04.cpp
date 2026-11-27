/* 0x08817E04 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void *func_088E1994(int);
void func_088E418C(void *);
unsigned int func_088E41B8(void *, void *);
extern M2C_UNK D_08B64968;
inline s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

void func_08817E04(s32 arg0, s32 arg1, s32 arg2)
{
  void *temp_s1;
  void *temp_v0;
  temp_v0 = func_088E1994(0x18);
  *((s32 *) (((s8 *) temp_v0) + 0)) = arg0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = arg1;
  temp_s1 = (void *) (inline_fn(temp_v0) + 0xC);
  *((s32 *) (((s8 *) temp_v0) + 8)) = arg2;
  func_088E418C(temp_s1);
  *((void **) (((s8 *) temp_v0) + 0xC)) = temp_v0;
  func_088E41B8(&D_08B64968, temp_s1);
}

}

