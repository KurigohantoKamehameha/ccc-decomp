typedef unsigned int undefined4;
extern int D_08A27468;
int func_0882C544(void *, float);
void func_0882C5A0(void *, int, float);
int func_08866618();
undefined4 func_08868498(float param_1, int param_2, int param_3, int param_4)
{
  int iVar1;
  int new_var;
  new_var = 0;
  if (param_3 < 0)
  {
    return 0;
  }
  iVar1 = func_08866618(param_2, param_4);
  if (iVar1 != 0)
  {
    if (param_3 == 0)
    {
      func_0882C544(D_08A27468, param_1);
    }
    else
    {
      func_0882C5A0(D_08A27468, param_3, param_1);
    }
  }
  return new_var;
}
