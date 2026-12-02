/* 0x08823D18 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
M2C_UNK func_0898D2BC(void *, M2C_UNK, M2C_UNK);
M2C_UNK memcpy(void *, s32, M2C_UNK);
extern s32 D_08A2836C;
s32 func_08823D18(void *arg0, s32 arg1)
{
  s16 temp_a0;
  s16 temp_a1;
  if (arg1 < 0x96)
  {
    func_0898D2BC(arg0, 0, 0x58);
    return 0;
  }
  temp_a0 = 0x48;
  memcpy(arg0, D_08A2836C + ((arg1 - 0x96) * temp_a0), 0x48);
  temp_a0 = *((s16 *) (((s8 *) arg0) + 0x10));
  temp_a1 = *((s16 *) (((s8 *) arg0) + 0x12));
  *((s32 *) (((s8 *) arg0) + 0x50)) = (s32) temp_a0;
  *((s32 *) (((s8 *) arg0) + 0x48)) = (s32) temp_a0;
  *((s32 *) (((s8 *) arg0) + 0x54)) = (s32) temp_a1;
  *((s32 *) (((s8 *) arg0) + 0x4C)) = (s32) temp_a1;
  return 1;
}

}

