#include "game/funcs.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
undefined4 InfoMatPop_GetFlagTables(undefined4 param_1,undefined4 *param_2,undefined4 *param_3);

undefined4 InfoMatrix_IsCharaKnown(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int local_40 [12];

  local_40[0] = -1;
  local_40[1] = 0xffffffff;
  local_40[2] = 0xffffffff;
  local_40[3] = 0xffffffff;
  local_40[4] = 0xffffffff;
  local_40[5] = 0xffffffff;
  local_40[6] = 0xffffffff;
  local_40[7] = 0xffffffff;
  local_40[8] = 0xffffffff;
  local_40[9] = 0xffffffff;
  local_40[10] = 0xffffffff;
  local_40[0xb] = 0xffffffff;
  iVar1 = InfoMatPop_GetFlagTables(param_2,local_40,local_40 + 6);
  if (iVar1 != 0) {
    iVar2 = local_40[0] + -1;
    iVar1 = Flag_Get(local_40[0]);
    if (iVar1 != 0) {
      return 1;
    }
    iVar1 = Flag_Get(iVar2);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}
