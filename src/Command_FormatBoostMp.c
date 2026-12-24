#include "game/item_param.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char D_089BB8D4[1];
int sprintf();
int memset();

undefined4 Command_FormatBoostMp(EquipParam *param_1)

{
  undefined4 uVar1;

  if (!param_1) {
    return 0;
  }
  uVar1 = param_1->maxMp;
  memset(0x8a2e2a0,0,0x100);
  sprintf(0x8a2e2a0,D_089BB8D4,uVar1);
  { int ret_v = 0x8a2e2a0; return ret_v; }
}
