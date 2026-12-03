typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef unsigned int uint;
undefined4 func_0883CC1C(undefined4 param_1);
void Model_ShowShape(uint *param_1, char *param_2, volatile unsigned short param_3);
void func_0884A8DC(int param_1, undefined4 param_2, undefined1 param_3)
{
  undefined4 new_var2;
  int *new_var;
  int *piVar1;
  new_var2 = func_0883CC1C(0);
  new_var = (int *) new_var2;
  piVar1 = new_var;
  if (piVar1 != ((int *) 0x0))
  {
    Model_ShowShape(((*piVar1) + (param_1 * 0x6c0)) + 0x10, param_2, (0, param_3));
  }
  return;
}
