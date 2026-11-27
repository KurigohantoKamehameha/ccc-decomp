/* 0x0882DDB0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_0882DDB0(void *arg0)
{
  u32 var_a1_2;
  int new_var;
  u32 var_a3;
  void *var_a0;
  void *var_a1;
  var_a0 = arg0;
  var_a3 = 0;
  new_var = -1;
  var_a1 = var_a0;
  do
  {
    *((s32 *) (((s8 *) var_a1) + 0x448)) = new_var;
    var_a3 += 1;
    var_a1 = (void *) (((s8 *) var_a1) + 4);
  }
  while (var_a3 < 8U);
  var_a1_2 = 0;
  do
  {
    *((f32 *) (((s8 *) var_a0) + 0x468)) = 0.25f;
    var_a1_2 += 1;
    var_a0 = (void *) (((s8 *) var_a0) + 4);
  }
  while (var_a1_2 < 8U);
}

}

