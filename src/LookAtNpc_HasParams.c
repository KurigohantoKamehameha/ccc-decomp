unsigned int LookAtNpc_FindInTable1(int param_1,unsigned int *param_2,unsigned int *param_3);
unsigned int LookAtNpc_FindInTable2(int param_1,unsigned int *param_2,unsigned int *param_3);

unsigned int LookAtNpc_HasParams(unsigned int param_1)
{
  int iVar1;
  unsigned int uVar2;
  unsigned int local_20;
  unsigned int local_1c;

  local_20 = 0;
  local_1c = 0;
  iVar1 = LookAtNpc_FindInTable1(param_1,&local_20,&local_1c);
  if (iVar1 == 1) {
    return 1;
  }
  uVar2 = LookAtNpc_FindInTable2(param_1,&local_20,&local_1c);
  return uVar2;
}
