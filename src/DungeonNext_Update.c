#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int g_LayoutHidden;
bool Layout_HasFlags(Layout *param_1,uint param_2);
void Layout_Update(Layout *param_1);

void DungeonNext_Update(int param_1)

{
  int iVar1;
  int iVar2;

  iVar2 = param_1 + 0x50;
  iVar1 = Layout_HasFlags(iVar2,g_LayoutHidden);
  if (iVar1 == 0) {
    if ((*(int *)(param_1 + 0x58) == 0x13) && (iVar1 = Layout_IsMotionStop(iVar2), iVar1 != 0)) {
      Layout_SetFlags(iVar2,g_LayoutHidden);
      return;
    }
    Layout_Update(iVar2);
  }
  return;
}
