/* 0x0888E7DC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void func_0888E78C(void *);
void func_0888E79C(void *);
void func_0888E974(void *);
void func_0888E9CC(void *);
void func_088B6BD0(void *, int, int, int);
int func_088B6CB4(void *, int);
int func_08967710(void);
void func_089A1B9C(void *, int);
M2C_UNK func_088B8F00(void *);
void func_0888E7DC(void *arg0)
{
  unsigned int temp_a0;
  s32 temp_v0;
  void *temp_s1;
  func_089A1B9C((void *) (((s8 *) arg0) + 0xB0), (s32) arg0);
  temp_s1 = (void *) (((s8 *) arg0) + 0x50);
  if (func_088B6CB4(temp_s1, 9) != 0)
  {
    func_088B6BD0(temp_s1, 0xB, 0, 0);
  }
  temp_v0 = func_08967710();
  if (temp_v0 != 0)
  {
    if ((*((u8 *) (((s8 *) temp_v0) + 0x1F1))) != 0)
    {
      func_0888E78C(arg0);
    }
    else
    {
      func_0888E79C(arg0);
    }
  }
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0xC8));
  if ((temp_a0 & 0x20) || (temp_a0 & 8))
  {
    func_0888E974(arg0);
  }
  else
    if ((temp_a0 & 0x10) || (temp_a0 & 0x40))
  {
    func_0888E9CC(arg0);
  }
  func_088B8F00(temp_s1);
}

}

