#include "game/funcs.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
#define true 1
#define false 0
int Equip_GetOwnedAt(int param_1,undefined4 *param_2);

undefined4 Equip_GetOwnedCount(int *param_1)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 local_20;

  if (param_1 == (int *)0x0) {
    return 0;
  }
  bVar1 = false;
  local_20 = 0;
  iVar2 = Equip_CountOwned();
  iVar5 = 0;
  if (iVar5 < iVar2) {
    do {
      piVar3 = (int *)Equip_GetOwnedAt(iVar5,&local_20);
      if (((piVar3 != (int *)0x0) && (*piVar3 == *param_1)) && (piVar3[1] == param_1[1])) {
        bVar1 = true;
        break;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < iVar2);
  }
  uVar4 = 0;
  if (bVar1) {
    uVar4 = local_20;
  }
  return uVar4;
}
