/* 0x0891A0D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
float func_08999498(float);
void func_0891A0D0(void *arg0, void *arg1)
{
  f32 new_var2;
  f32 temp_f12;
  f32 new_var;
  f32 temp_f13;
  f32 var_f13;
  temp_f12 = *((f32 *) (((s8 *) arg0) + 0));
  temp_f13 = *((f32 *) (((s8 *) arg0) + 8));
  var_f13 = func_08999498((temp_f12 * temp_f12) + (temp_f13 * temp_f13));
  if (var_f13 != 0.0f)
  {
    var_f13 = 1.0f / var_f13;
  }
  new_var2 = (f32) ((*((f32 *) (((s8 *) arg0) + 0))) * var_f13);
  new_var = (f32) ((*((f32 *) (((s8 *) arg0) + 8))) * var_f13);
  *((f32 *) (((s8 *) arg1) + 4)) = 0.0f;
 *((f32 *) (((s8 *) arg1) + 0)) = new_var2; *((f32 *) (((s8 *) arg1) + 8)) = new_var;
}

}

