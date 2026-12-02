/* 0x08805AD8 — matches SNC 1.2.7503.0 -O2 CPP. */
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
int func_08805870(int);
extern M2C_UNK D_08AF5E18;
s32 func_08805AD8(s32 arg0)
{
  s32 var_a0;
  s32 var_a1;
  var_a0 = arg0;
  var_a1 = var_a0 < 0xA;
  if (var_a0 == (-1))
  {
    var_a0 = *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x68));
    ;
  }
  if ((var_a0 < 0xA) == 0)
  {
    return func_08805870(var_a0) + 1;
  }
  return 0;
}

}

