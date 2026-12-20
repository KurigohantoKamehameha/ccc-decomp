#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int D_08A27468;
void func_0882E114(void * p0, float p1);
void func_0882E168(void * p0, int p1, float p2);
int func_08866618();

int func_088681C0(float param_1,int param_2,int param_3,int param_4)

{
  int iVar1;

  if ((param_3 < 0) || (iVar1 = Battle_Get(), iVar1 == 0)) {
    return 0;
  }
  iVar1 = func_08866618(param_2,param_4);
  if (iVar1 != 0) {
    if (param_3 == 0) {
      func_0882E114(D_08A27468,param_1);
    }
    else {
      func_0882E168(D_08A27468,param_3,param_1);
    }
  }
  return iVar1;
}
