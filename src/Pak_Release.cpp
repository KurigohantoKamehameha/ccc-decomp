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
s32 Heap_Get(M2C_UNK);
M2C_UNK func_0890C514(void *);
M2C_UNK func_0890E5BC(void *, M2C_UNK);
M2C_UNK func_0890E5E8(void *);
M2C_UNK Heap_Free(s32, void *);
s32 strcmp(void *, s32);
extern M2C_UNK D_08B6C3E0;
void Pak_Release(s32 arg0)
{
  void *var_a0;
  void *var_s1;
  var_s1 = *((void **) (((s8 *) (&D_08B6C3E0)) + 4));
  if (var_s1 != 0)
  {
    var_a0 = (void *) (((s8 *) var_s1) + 0x18);
    loop_2:
    if (!(strcmp(var_a0, arg0) != 0))
    {
      func_0890C514(var_s1);
      func_0890E5E8(var_s1);
      func_0890E5BC(var_s1, 0);
      Heap_Free(Heap_Get(3), var_s1);
    }
    else
    {
      var_s1 = *((void **) (((s8 *) var_s1) + 4));
      var_a0 = (void *) (((s8 *) var_s1) + 0x18);
      if (var_s1 == 0)
      {
      }
      else
      {
        goto loop_2;
      }
    }

  }
}

}
