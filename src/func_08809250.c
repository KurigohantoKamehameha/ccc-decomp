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
void func_088E3D3C(void *);
void func_088E3D6C(void *);
void func_08901354(void *);
void func_08809250(s32 arg0)
{
  s32 var_s1_2;
  s32 var_s2;
  void *var_s0;
  void *var_s1;
  var_s2 = 0;
  var_s1_2 = arg0;
  var_s1 = var_s1_2 + 0xAE0;
  do
  {
    func_088E3D3C(var_s1);
    var_s2 += 1;
    var_s1 += 0x420;
  }
  while (var_s2 < 4);
  func_08901354(arg0 + 0x3F0);
  var_s1_2 = 0;
  var_s0 = arg0 + 0xAE0;
  do
  {
    func_088E3D6C(var_s0);
    var_s1_2 += 1;
    var_s0 += 0x420;
  }
  while (var_s1_2 < 4);
}
