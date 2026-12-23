typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
undefined4 BattleEffectLoader_FindHouguFieldId(undefined4 param_1,int param_2);

undefined4 BattleEffectLoader_GetFieldId(int param_1)

{
  undefined4 uVar1;
  int iVar2;

  iVar2 = *(int *)(param_1 + 0x39c);
  if (iVar2 == 0) {
    if (*(int *)(param_1 + 0x390) == 0) {
      return 0xffffffff;
    }
    return *(undefined4 *)(*(int *)(param_1 + 0x390) + 0x78);
  }
  if (iVar2 == 1) {
    uVar1 = BattleEffectLoader_FindHouguFieldId(param_1,0);
    return uVar1;
  }
  if (iVar2 == 2) {
    uVar1 = BattleEffectLoader_FindHouguFieldId(param_1,1);
    return uVar1;
  }
  return 0xffffffff;
}
