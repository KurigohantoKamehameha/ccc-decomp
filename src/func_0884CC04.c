typedef unsigned int undefined4;
undefined4 func_08857510(int param_1);
undefined4 func_0884CC04(int param_1)
{
  int iVar1;
  undefined4 uVar2;
  uVar2 = 0;
  *((undefined4 *) (param_1 + 0xdc)) = 8 & 0xFFFFu;
  if (!((*((int *) (param_1 + 0xc0))) == 0))
  {
    uVar2 = 1;
  }
  else
  {
    iVar1 = func_08857510(*((undefined4 *) (param_1 + 0x3e0)));
    if (iVar1 != 0)
    {
      uVar2 = 1;
    }
  }
  return uVar2;
}
