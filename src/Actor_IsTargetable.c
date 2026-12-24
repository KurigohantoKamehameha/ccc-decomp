int CharaId_IsNpc();
unsigned int Actor_IsTargetable(int param_1, int param_2)
{
  int iVar1;
  unsigned int uVar2;
  unsigned int uVar3;
  if (((*((unsigned int *) (param_1 + 0x1c))) & 0x80000080) != 0)
  {
    return 0;
  }
  uVar2 = *((unsigned int *) (param_1 + 0x40));
  if ((uVar2 & 0x4000000) == 0)
  {
    uVar3 = *((unsigned int *) (param_1 + 0x48));
  }
  else
  {
    if (param_2 != 0)
    {
      goto LAB_08821778;
    }
    ;
  }
  if (((*((unsigned int *) (param_1 + 0x48))) & 1) != 0)
  {
    return 0;
  }
  if ((uVar2 & 0x200) != 0)
  {
    return 0;
  }
  LAB_08821778:
  if ((((uVar2 & 0x20000) == 0) && ((iVar1 = CharaId_IsNpc(*((int *) (param_1 + 0x14))), iVar1 == 0))) && ((*((int *) (param_1 + 0xd4))) == 0))
  {
    return 1;
  }

  return 0;
}
