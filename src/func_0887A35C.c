int Gallery_GetEntry();

unsigned int func_0887A35C(void)

{
  int iVar1;

  iVar1 = Gallery_GetEntry();
  if (((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) ||
     (*(int *)(*(int *)(iVar1 + 8) + 4) != 0x2ee002b)) {
    return 0;
  }
  return 1;
}
