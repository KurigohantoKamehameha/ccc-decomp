/* 0x0887C678 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void *func_0887BD88(void *);
M2C_UNK func_0898D2BC(void *, M2C_UNK, M2C_UNK);
void *func_0887C678(void *arg0)
{
  float new_var;
  *((s32 *) (((s8 *) arg0) + 0x8C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x210)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x214)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 0x218)) = 0.0f;
  func_0887BD88((void *) (((s8 *) arg0) + 0x224));
  func_0898D2BC(arg0, -1, 0x18);
  func_0898D2BC((void *) (((s8 *) arg0) + 0x18), -1, 0x18);
  func_0898D2BC((void *) (((s8 *) arg0) + 0x30), -1, 0x18);
  func_0898D2BC((void *) (((s8 *) arg0) - -0x4C), -1, 0x40);
  func_0898D2BC((void *) (((s8 *) arg0) + 0x90), -1, 0x180);
  new_var = 12.75f;
  *((s32 *) (((s8 *) arg0) + 0x48)) = -1;
  *((f32 *) (((s8 *) arg0) + 0x214)) = 255.0f;
  *((f32 *) (((s8 *) arg0) + 0x218)) = (f32) (-new_var);
  return arg0;
}

}

