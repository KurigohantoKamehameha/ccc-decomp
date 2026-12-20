#include "game/funcs.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;

undefined4 TextField_CalcHeight(int param_1,undefined4 param_2)

{
  undefined4 local_10;

  if (param_1 == 0) {
    return 0;
  }
  local_10 = 0;
  Text_Parse(param_1,0xf,0xf,param_2,0xffffffff,0,&local_10,0,0,0,10);
  return local_10;
}
