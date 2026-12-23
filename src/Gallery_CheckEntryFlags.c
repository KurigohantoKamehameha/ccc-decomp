#include "game/funcs.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;

undefined4 Gallery_CheckEntryFlags(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;

  if (param_2 != 0) {
    iVar3 = 0;
    iVar2 = 0;
    if (iVar3 < *(int *)(param_2 + 0xc)) {
      do {
        iVar1 = Flag_Get(*(undefined4 *)(*(int *)(param_2 + 8) + iVar2));
        if (iVar1 != 0) {
          return 1;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 0x14;
      } while (iVar3 < *(int *)(param_2 + 0xc));
    }
  }
  return 0;
}
