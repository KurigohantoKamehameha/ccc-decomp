/* 0x088AF750 — matches SNC 1.2.7503.0 -O2. */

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
void func_088AF710(void);
void func_089A3DCC(void *, int);
M2C_UNK func_088B8F00(s32);
void func_088AF750(s32 arg0)
{
  int new_var;
  func_089A3DCC(arg0 + 0x110, arg0);
  func_088B8F00(arg0 + 0x50);
  new_var = 0x124;
  func_088B8F00(arg0 + 0xB0);
  if ((*((u8 *) (((s8 *) (arg0 + new_var)) + 1))) == 1)
  {
    func_088AF710();
  }
}

