/* 0x088073C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_088071C8(void);
M2C_UNK memcpy(void *, M2C_UNK *, M2C_UNK *);
extern unsigned char D_08AF5E18;
extern M2C_UNK D_08B2984C;
extern M2C_UNK D_339D8;
void func_088073C0(void)
{
  M2C_UNK *new_var;
  new_var = &D_08B2984C;
  memcpy((&D_08AF5E18) + 0x5C, &D_08B2984C, &D_339D8);
  func_088071C8();
}

}

