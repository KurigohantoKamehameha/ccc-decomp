/* 0x08911574 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
extern void *D_08A29A98;
void func_08911574(void)
{
  s32 var_a1;
  void *var_a0;
  if (!var_a1)
  {
  }
  var_a0 = D_08A29A98;
  var_a1 = 0;
  *((s32 *) (((s8 *) var_a0) + 4)) = 0;
  do
  {
    *((s8 *) (((s8 *) var_a0) + 0x28)) = 0;
    *((s32 *) (((s8 *) var_a0) + 8)) = 0;
    *((s32 *) (((s8 *) var_a0) + 0xC)) = 0;
    *((s32 *) (((s8 *) var_a0) + 0x10)) = 0;
    *((s32 *) (((s8 *) var_a0) + 0x14)) = 0;
    *((s32 *) (((s8 *) var_a0) + 0x18)) = 0;
    *((s8 *) (((s8 *) var_a0) + 0x30)) = 0;
    *((s8 *) (((s8 *) var_a0) + 0x31)) = 0;
    *((s8 *) (((s8 *) var_a0) + 0x32)) = 0;
    var_a1 = var_a1 + 1;
    var_a0 = (void *) (((s8 *) var_a0) + 0x2C);
  }
  while (var_a1 < 0x20);
}

}

