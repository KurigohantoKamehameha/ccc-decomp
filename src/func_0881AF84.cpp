/* 0x0881AF84 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void func_08807764(void *);
int func_0881AF08(void *);
M2C_UNK func_0881ADB8(void *, M2C_UNK);
M2C_UNK func_0893AAD4(void *, M2C_UNK);
void func_0881AF84(void *arg0)
{
  s32 temp_v0;
  int new_var;
  func_08807764(arg0);
  new_var = func_0881AF08(arg0);
  temp_v0 = new_var;
  if (temp_v0 != (new_var = -1))
  {
    *((s32 *) (((s8 *) arg0) + 0x2C)) = temp_v0;
  }
  func_0881ADB8(arg0, new_var);
  func_0893AAD4((void *) (((s8 *) arg0) + 0x100), 1);
}

}

