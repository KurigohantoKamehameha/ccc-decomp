/* 0x08918BE4 — matches SNC 1.2.7503.0 -O2 CPP. */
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
int func_08918C88(void *);
int func_08918CC0(void *);
s32 func_08918BE4(void *arg0, s32 arg1)
{
  int new_var;
  new_var = 0;
  func_08918C88(arg0);
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) ((*((s32 *) (((s8 *) arg0) + 4))) | arg1);
  func_08918CC0(arg0);
  return new_var;
}

}

