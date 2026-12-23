typedef unsigned int undefined4;
int __vec_new();
int FieldModelSlot_Ctor();
void FieldMap_NewModels(int *param_1)
{
  int iVar1;
  int iVar2;
  ;
  *param_1 = __vec_new(0, 5, 0x6c0, FieldModelSlot_Ctor);
  iVar1 = (iVar2 = 0);
  do
  {
    iVar2 = iVar2 + 1;
    *((undefined4 *) ((*param_1) + iVar1)) = 0;
    iVar1 = iVar1 + 0x6c0;
  }
  while (iVar2 < 5);
  return;
}
