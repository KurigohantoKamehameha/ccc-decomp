/* 0x0896F2B0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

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
void func_0896ED08(void *);
extern void *D_08AF0D30;
void func_0896F2B0(s32 arg0)
{
  void *temp_a0;
  s8 *new_var;
  void *temp_a1;
  void *temp_v1;
  s8 *new_var2;
  void *var_s0;
  void *var_s2;
  var_s2 = 0;
  var_s0 = *(*((void ***) (((s8 *) D_08AF0D30) - -0x3C)));
  if (var_s0 != 0)
  {
    do
    {
      temp_v1 = var_s0;
      new_var2 = (new_var = (s8 *) var_s0);
      temp_a0 = var_s0;
      var_s0 = *((void **) (((s8 *) var_s0) + 4));
      if ((*((s32 *) (new_var2 + 0x30))) != arg0)
      {
        if (var_s2 == 0)
        {
          var_s2 = temp_v1;
        }
      }
      else
      {
        temp_a1 = *((void **) (((s8 *) temp_v1) + 0));
        if (temp_a1 != 0)
        {
          *((void ***) (((s8 *) temp_a1) + 4)) = (void **) (*((void ***) (((s8 *) temp_v1) + 4)));
        }
        if ((*((void ***) (((s8 *) temp_v1) + 4))) != 0)
        {
          *(*((void ***) (((s8 *) temp_v1) + 4))) = temp_a1;
        }
        func_0896ED08(temp_a0);
      }
    }
    while (var_s0 != 0);
  }
  *(*((void ***) (((s8 *) D_08AF0D30) + 0x3C))) = var_s2;
}

