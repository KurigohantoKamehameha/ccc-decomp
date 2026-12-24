#include "game/funcs.h"
#include "game/bpt.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int Task_SetEnabled();

void Bpt_Start(Bpt *bpt,undefined4 src,undefined4 param_3)
{
  undefined4 uVar1;

  bpt->f5C = src;
  bpt->f48 = 0;
  bpt->f50 = 0;
  bpt->f54 = 0;
  bpt->f58 = param_3;
  uVar1 = Text_Parse(src,0xffffffff,0xffffffff,0xffffffff,0xffffffff,0,0,0,0,0,10);
  bpt->f4C = uVar1;
  Task_SetEnabled(bpt,1);
  return;
}
