/* 0x088B75CC — matches SNC 1.2.7503.0 -O2. */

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
int func_088B89C8(void *, int);
int func_088B8A24(void *, int);
extern s32 D_08A29364;
extern s32 D_08A29368;
void func_088B75CC(s32 arg0, s32 arg1, unsigned int arg2)
{
  s32 *temp_v0_2;
  s32 temp_v0;
  void *temp_v0_3;
  temp_v0 = func_088B8A24((void *) arg0, arg1);
  if (temp_v0 != 0)
  {
    *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x20))) & (~arg2));
    if (arg2 & D_08A29364)
    {
      temp_v0_2 = func_088B89C8((void *) arg0, arg1);
      *temp_v0_2 &= ~0x200;
    }
    if (arg2 & D_08A29368)
    {
      temp_v0_3 = func_088B89C8((void *) arg0, arg1);
      *((s32 *) (((s8 *) temp_v0_3) + 8)) = (s32) ((*((s32 *) (((s8 *) temp_v0_3) + 8))) & (~0x100));
    }
  }
}

