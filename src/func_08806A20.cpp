/* 0x08806A20 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void func_08805734(int, int);
void func_08805B58(int);
void func_08806A20(void)
{
  s32 var_a0;
  s32 var_s0;
  func_08805B58(-1);
  var_s0 = 0x707;
  var_a0 = 0x707;
  do
  {
    var_a0 = var_s0;
    func_08805734(var_a0, 0);
    var_s0 += 1;
  }
  while (var_s0 < 0x747);
}

}

