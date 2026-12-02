/* 0x0880682C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
int func_08805944(void);
void func_08806790(void);
void func_089685D0(int, int);
extern M2C_UNK D_08B5D228;
void func_0880682C(void)
{
  if (func_08805944() == 0)
  {
    func_08806790();
 do { } while (0);
    return;
  }
  if (func_08805944() == 8)
  {
    func_089685D0(2, 0);
 do { } while (0);
    return;
  }
  *((s32 *) (((s8 *) (&D_08B5D228)) + 0xC)) = 6;
  *((s32 *) (((s8 *) (&D_08B5D228)) + 4)) = (s32) ((*((s32 *) (((s8 *) (&D_08B5D228)) + 4))) | 0x400);
  func_089685D0(0x16, 0);
}

}

