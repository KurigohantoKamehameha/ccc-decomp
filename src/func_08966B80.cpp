/* 0x08966B80 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
int func_088249FC(int);
s32 func_08820C68(M2C_UNK);
s32 func_088286D4(s32, s32, M2C_UNK);
extern s32 D_08A2B618;
extern M2C_UNK D_08B5D228;
extern M2C_UNK D_08B6CE40;
inline void *inline_fn()
{
  return *((void **) (((s8 *) (&D_08B6CE40)) + 4));
}

s32 func_08966B80(void)
{
  s32 temp_s0;
  s32 temp_v0;
  s32 var_s1;
  s32 var_s2;
  void *temp_a2;
  void *var_a0;
  var_s1 = 0;
  if ((*((s32 *) (((s8 *) (&D_08B5D228)) + 4))) & 0x40)
  {
    temp_s0 = func_08820C68(0);
    if (D_08A2B618 != 0)
    {
      var_a0 = inline_fn();
      if (var_a0 != (&D_08B6CE40))
      {
        do
        {
          temp_a2 = *((void **) (((s8 *) var_a0) + 0));
          var_a0 = *((void **) (((s8 *) var_a0) + 4));
          var_s1 |= *((s32 *) (((s8 *) temp_a2) + 0xC));
        }
        while (var_a0 != (&D_08B6CE40));
      }
    }
    var_s2 = 0;
    if (temp_s0 != 0)
    {
      do
      {
        temp_v0 = func_088249FC(func_088286D4(temp_s0, var_s2, 2));
        switch (temp_v0)
        {
          if (1)
          {
            case 0x6A:
              var_s1 |= 0x40;
              break;

            if (var_s2)
            {
            }
            case 0x6C:
              var_s1 |= 0x100;
              break;

          }
          case 0x6B:
            var_s1 |= 0x80;
            break;

        }

        var_s2 += 1;
      }
      while (var_s2 < 2);
    }
  }
  return var_s1;
}

}

