typedef unsigned int undefined4;
int func_08917538();
void func_089173B4(void *param_1, undefined4 *param_2)
{
  int iVar1;
  iVar1 = func_08917538(param_1);
  if (!(iVar1 < 1))
  {
    *param_2 = *((undefined4 *) ((*((int *) (((int) param_1) + 8))) + ((*((int *) (((int) param_1) + 0x14))) * 4)));
  }
  else
  {
    *param_2 = 0;
    if (!param_2)
    {
    }
  }
  return;
}
