/* 0x088C8E88 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void func_0890F1EC(void *, int);
void func_088C8E88(void *arg0)
{
  s32 temp_a0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0xAC));
  switch (temp_a0)
  {
    case 0:
      *((s32 *) (((s8 *) arg0) + 0xAC)) = 0xA;
      return;
      return;

    case 10:
      func_0890F1EC(arg0, 0);
      *((s32 *) (((s8 *) arg0) + 0xA0)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0xA0))) | 1);

  }

}

}

