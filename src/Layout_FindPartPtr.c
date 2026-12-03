int func_088B9DB0();
int Mob_FindPart();
int Layout_FindPartPtr(void *param_1, char *param_2)
{
  int iVar1;
  iVar1 = func_088B9DB0(param_1);
  if (((iVar1 <= (1 - 1)) || ((*((int *) (((int) param_1) + 4))) == 0)) || ((iVar1 = Mob_FindPart(*((int *) (((int) param_1) + 4)), param_2), iVar1 < 0)))
  {
    return 0;
  }
  return (*((int *) ((*((int *) (((int) param_1) + 4))) + 0x88))) + (iVar1 * 0x1e0);
}
