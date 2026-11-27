/* 0x088D5814 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
M2C_UNK func_08987F38(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_08A2962C;
extern M2C_UNK D_08B65660;
void func_088D5814(void)
{
  *((s32 *) (((s8 *) (&D_08B65660)) + 4)) = (*((s32 *) (((s8 *) (&D_08B65660)) + 0)) = 0);
  func_08987F38(&D_08A2962C, &D_08B65660);
}

}

