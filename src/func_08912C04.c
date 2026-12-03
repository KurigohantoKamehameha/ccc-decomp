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
int func_08912D28(void *, int);
void func_08912D88(void *, int, int);
void func_08912C04(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  void *temp_a0;
  if ((func_08912D28((void *) arg0, arg1) != 0) && ((temp_a0 = arg0 + (arg1 * 0x10), (*((s32 *) (((s8 *) temp_a0) + 0x84))) == 2)))
  {
    if (1)
    {
    }
    if (!(arg2 != 0))
    {
      func_08912D88((void *) arg0, arg1, arg3);
    }
    else
    {
      *((s32 *) (((s8 *) temp_a0) + 0x84)) = 3;
      *((f32 *) (((s8 *) temp_a0) + 0x88)) = 0.0f;
      *((f32 *) (((s8 *) temp_a0) + 0x8C)) = (f32) (1.0f / ((f32) arg2));
      *((s32 *) (((s8 *) temp_a0) + 0x90)) = (s32) (((f32) arg3) * 0.25f);
    }
  }
}
