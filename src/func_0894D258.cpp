/* 0x0894D258 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
int func_0894D7F8(int);
int func_0894D820(int);
void func_0894D258(void *arg0)
{
  s16 var_s1;
  s32 new_var;
  s16 var_s2;
  var_s1 = *((s16 *) (((s8 *) arg0) + 6));
  if (var_s1 >= 0)
  {
    var_s2 = var_s1;
    do
    {
      new_var = (s32) var_s2;
      var_s1 = *((s16 *) (((s8 *) func_0894D820((s32) var_s1)) + 0x240));
      func_0894D7F8(new_var);
      var_s2 = var_s1;
    }
    while (var_s1 >= 0);
  }
  *((s16 *) (((s8 *) arg0) + 6)) = -1;
  *((s16 *) (((s8 *) arg0) + 8)) = -1;
  *((s16 *) (((s8 *) arg0) + 0xA)) = 0;
}

}

