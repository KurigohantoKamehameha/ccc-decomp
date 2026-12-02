/* 0x088A30FC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
int func_088B6C88(void *);
void func_088B87AC(void *, int);
int func_088B8838(void *, int);
M2C_UNK func_088B8F00(void *);
extern s32 D_089BB8A4;
extern s32 D_08A29338;
void func_088A30FC(void *arg0)
{
  u32 var_a0;
  void *temp_s2;
  temp_s2 = (void *) (((s8 *) arg0) + 0x50);
  if (func_088B8838(temp_s2, D_08A29338) == 0)
  {
    if (((*((s32 *) (((s8 *) arg0) + 0x58))) == 0xD) && (func_088B6C88(temp_s2) != 0))
    {
      func_088B87AC(temp_s2, D_08A29338);
      var_a0 = 0;
      arg0 = (void *) (((s8 *) arg0) + 0xB0);
      do
      {
        var_a0 += 1;
        *((s32 *) (((s8 *) arg0) + 0x34)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x34))) | D_089BB8A4);
        arg0 = (void *) (((s8 *) arg0) + 0x50);
      }
      while (var_a0 < 3U);
    }
    func_088B8F00(temp_s2);
  }
}

}

