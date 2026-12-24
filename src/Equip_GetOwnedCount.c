#include "game/funcs.h"

#define true 1
#define false 0
int Equip_GetOwnedAt(int param_1,unsigned int *param_2);

unsigned int Equip_GetOwnedCount(int *param_1)
{
  unsigned char bVar1;
  int iVar2;
  int *piVar3;
  unsigned int uVar4;
  int iVar5;
  unsigned int local_20;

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
