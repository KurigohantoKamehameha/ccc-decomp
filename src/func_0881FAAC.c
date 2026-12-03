typedef unsigned char undefined1;
typedef unsigned int undefined4;
int func_08809BA8();
int func_08810C50();
int func_0882025C();
void func_0881FAAC(unsigned int param_1, undefined4 param_2, undefined4 param_3)
{
  int new_var;
  undefined4 uVar1;
  undefined1 auStack_20[16];
  new_var = param_1 + 0x630;
  func_0882025C(param_1, auStack_20);
  uVar1 = func_08809BA8(param_1);
  func_08810C50(new_var, param_3, auStack_20, uVar1);
  return;
}
