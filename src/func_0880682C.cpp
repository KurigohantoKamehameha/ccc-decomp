extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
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
