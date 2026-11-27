/* 0x0880701C — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_088057F4(int, int);
int func_08806764(int);
void func_08806FC0(void);
M2C_UNK func_0898D2BC(M2C_UNK *, M2C_UNK, M2C_UNK *);
extern M2C_UNK D_08AF5E18;
extern M2C_UNK D_67410;
void func_0880701C(void)
{
  s32 new_var;
  func_0898D2BC(&D_08AF5E18, 0, &D_67410);
  func_08806FC0();
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x7C)) = 1;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x6C)) = -1;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 8)) = -1;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x24)) = -1;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x10)) = 1;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x14)) = 1;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x18)) = 1;
  *((s16 *) (((s8 *) (&D_08AF5E18)) + 0x1C)) = 0;
  *((s16 *) (((s8 *) (&D_08AF5E18)) + 0x1E)) = 0;
  *((s16 *) (((s8 *) (&D_08AF5E18)) + 0x20)) = 0;
  *((s16 *) (((s8 *) (&D_08AF5E18)) + 0x22)) = 0;
  new_var = 1;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0xCDC)) = 0;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0xCE0)) = func_08806764(1);
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 8)) = new_var;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0xC)) = new_var;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x24)) = 0x11;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x28)) = new_var;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x38)) = 0x11;
  *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x3C)) = new_var;
  func_088057F4(0x12, new_var);
  func_088057F4(0x13, *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x28)));
  func_088057F4(0x15, new_var = *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x24)));
}

}

