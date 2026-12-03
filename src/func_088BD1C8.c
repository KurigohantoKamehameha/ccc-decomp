typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
int Item_CountOwnedInCategory(undefined4 param_1);
int func_08804A78(int param_1,undefined4 param_2,undefined4 *param_3);

undefined4 func_088BD1C8(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 local_20;

  iVar1 = Item_CountOwnedInCategory(2);
  iVar3 = 0;
  if (iVar3 < iVar1) {
    do {
      local_20 = 0;
      piVar2 = (int *)func_08804A78(iVar3,2,&local_20);
      if (((piVar2 != (int *)0x0) && (*piVar2 == param_1)) && (piVar2[1] == param_2)) {
        return 1;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar1);
  }
  return 0;
}
