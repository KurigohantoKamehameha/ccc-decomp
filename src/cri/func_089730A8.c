/* 0x089730A8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fpsp-store-order. */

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
M2C_UNK criCs_Enter(s32);
M2C_UNK criCs_Leave(s32);
extern s32 D_08AF0D54;
s32 func_089730A8(void *arg0, void *arg1)
{
  s32 var_v0;
  void *new_var;
  s8 *new_var2;
  void *var_a0;
  s32 var_s1;
  var_v0 = -1;
  new_var = arg1;
  var_s1 = 0;
  if (arg1 != 0)
  {
    if (arg0 != 0)
    {
      *((s32 *) (((s8 *) new_var) + 0)) = (s32) (*((s32 *) (((s8 *) arg0) + 0x18)));
      criCs_Enter(D_08AF0D54);
      var_a0 = *((void **) (((s8 *) arg0) + 8));
      var_v0 = var_a0 != 0;
      if (var_v0)
      {
        do
        {
          var_a0 = *((void **) (((s8 *) var_a0) + 4));
          var_s1 += 1;
        }
        while (var_a0 != 0);
      }
      new_var2 = ((s8 *) arg1) + 4;
      *((s32 *) new_var2) = var_s1;
      criCs_Leave(D_08AF0D54);
      var_v0 = 0;
    }
    else
    {
      *((s32 *) (((s8 *) new_var) + 4)) = 0;
      *((s32 *) (((s8 *) new_var) + 0)) = 0;
    }
  }
  return var_v0;
}

