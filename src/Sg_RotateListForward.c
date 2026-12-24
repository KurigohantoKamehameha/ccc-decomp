#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/sg.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int D_089B9518;
undefined4 IntRing_Get(int *param_1,undefined4 *param_2,uint param_3);
void IntRing_RotateForward(int *param_1);

void Sg_RotateListForward(Sg *param_1)

{
  undefined **ppuVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 local_20;

  IntRing_RotateForward((char *)param_1->rings);
  IntRing_RotateForward((char *)&param_1->rings[1]);
  iVar2 = 0;
  ppuVar1 = &D_089B9518;
  do {
    puVar3 = *ppuVar1;
    local_20 = 0xffffffff;
    IntRing_Get( (char *)param_1->rings,&local_20,iVar2);
    Layout_SetPartNamed((Layout *)((char *)&param_1->layout),puVar3,local_20);
    iVar2 = iVar2 + 1;
    ppuVar1 = ppuVar1 + 2;
  } while (iVar2 < 9);
  return;
}
