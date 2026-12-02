/* 0x088A293C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
extern f32 D_089BB8B0;
extern M2C_UNK D_08A28E20;
extern M2C_UNK D_08B65540;
void func_088A293C(void)
{
  M2C_UNK *new_var;
  M2C_UNK *var_a0;
  M2C_UNK *var_a1;
  u32 var_a1_2;
  u32 var_a2;
  var_a0 = &D_08B65540;
  *((s32 *) (((s8 *) (&D_08B65540)) + 0)) = 0;
  *((s32 *) (((s8 *) (&D_08B65540)) + 4)) = 0;
  *((s32 *) (((s8 *) (&D_08B65540)) + 8)) = 0;
  *((s32 *) (((s8 *) (&D_08B65540)) + 0xC)) = 0;
  *((s32 *) (((s8 *) (&D_08B65540)) + 0x10)) = 0;
  *((s32 *) (((s8 *) (&D_08B65540)) + 0x14)) = 0;
  var_a2 = 0;
  var_a1 = &D_08B65540;
  do
  {
    *((s32 *) (((s8 *) var_a1) + 0x18)) = 0;
    var_a2 += 1;
    var_a1 = (M2C_UNK *) (((s8 *) var_a1) + 4);
  }
  while (var_a2 < 5U);
  var_a1_2 = 0;
  do
  {
    *((s32 *) (((s8 *) var_a0) + 0x2C)) = 0;
    var_a1_2 += 1;
    var_a0 = (M2C_UNK *) (((s8 *) var_a0) + 4);
  }
  while (var_a1_2 < 5U);
  new_var = &D_08A28E20;
  *((f32 *) (((s8 *) (&D_08A28E20)) + 0)) = (f32) D_089BB8B0;
  *((f32 *) (((s8 *) new_var) + 4)) = (f32) D_089BB8B0;
}

}

