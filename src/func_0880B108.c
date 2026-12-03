typedef unsigned int uint;
int func_0880D020();
int func_0880D284();
int func_0880D698();
void func_0880B108(void *param_1)
{
  uint uVar1;
  if ((*((uint **) (((int) param_1) + 0x948))) != ((uint *) 0x0))
  {
    uVar1 = *(*((uint **) (((int) param_1) + 0x948)));
    if ((uVar1 & 0x10) != 0)
    {
      func_0880D020(param_1);
 do { } while (0);
      return;
    }
    if ((uVar1 & 0x4000) != 0)
    {
      func_0880D284((int) param_1);
      if (((!uVar1) && (!uVar1)) && (!uVar1))
      {
      }
      return;
    }
    if ((uVar1 & 0x10000) != 0)
    {
      func_0880D698(param_1);
    }
  }
  return;
}
