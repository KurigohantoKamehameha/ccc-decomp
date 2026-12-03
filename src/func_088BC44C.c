typedef unsigned int undefined4;
unsigned char func_088BC44C(int *param_1, int *param_2)
{
  undefined4 uVar1;
  if ((param_1 == ((int *) 0x0)) || ((long) (param_2 == ((int *) 0x0))))
  {
    return 0;
  }
  uVar1 = 0;
  if (((*param_1) == (*param_2)) && (param_1[1] == param_2[1]))
  {
    uVar1 = 1;
  }
  return uVar1;
}
