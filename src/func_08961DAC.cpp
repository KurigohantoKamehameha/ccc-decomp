/* 0x08961DAC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
int func_0895DFB8(void);
void func_0895F64C(void *, int, int, int);
void func_08961DAC(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var;
  s32 temp_v0;
  new_var = arg2 & 0xFF;
  temp_v0 = func_0895DFB8();
  if (temp_v0 != 0)
  {
    func_0895F64C((void *) temp_v0, arg0, arg1, new_var);
  }
}

}

