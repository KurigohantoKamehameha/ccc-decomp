/* 0x088CD960 — matches SNC 1.2.7503.0 -O2. */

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
int func_088B6C88(void *);
int func_088B8838(void *, int);
extern s32 D_08A29338;
void func_088CD960(s32 arg0)
{
  void *temp_s1;
  temp_s1 = arg0 + 0xB0;
  if (func_088B8838(temp_s1, D_08A29338) != 0)
  {
 do { func_088B6C88(arg0 + 0x50); } while (0);
    return;
  }
  func_088B6C88(temp_s1);
}

