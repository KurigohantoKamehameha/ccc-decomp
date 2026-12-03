typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef s32 M2C_UNK;
void func_088AF710(void);
void func_089A3DCC(void *, int);
M2C_UNK func_088B8F00(s32);
void func_088AF750(s32 arg0)
{
  int new_var;
  func_089A3DCC(arg0 + 0x110, arg0);
  func_088B8F00(arg0 + 0x50);
  new_var = 0x124;
  func_088B8F00(arg0 + 0xB0);
  if ((*((u8 *) (((s8 *) (arg0 + new_var)) + 1))) == 1)
  {
    func_088AF710();
  }
}
