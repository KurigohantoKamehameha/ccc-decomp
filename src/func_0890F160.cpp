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
M2C_UNK func_0890F6DC(void *, s32, s32);
void func_0890F160(void *arg0, s32 arg1)
{
  s32 var_a1;
  s32 var_s3;
  void *temp_s1;
  void *var_s2;
  arg0 = arg0;
  var_a1 = 0;
  temp_s1 = arg0;
  do
  {
    *((s32 *) (((s8 *) arg0) + 0x28)) = arg1;
    var_a1 += 1;
    arg0 = (void *) (((s8 *) arg0) + 8);
  }
  while (var_a1 < 2);
  var_s3 = 0;
  var_s2 = temp_s1;
  do
  {
    func_0890F6DC(temp_s1, arg1, ((*((u8 *) (((s8 *) var_s2) + 0x15))) | (arg1 == var_s3)) != 0);
    var_s3 += 1;
    var_s2 = (void *) (((s8 *) var_s2) + 2);
    if (!var_s2)
    {
    }
  }
  while (var_s3 < 8);
}

}
