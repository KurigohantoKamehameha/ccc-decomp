#include "game/layout.h"

typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int Layout_ReadPartPos3();
int Layout_GetPartColor();

void Layout_ReadPartPosColor(Layout *param_1,int param_2,int param_3,undefined4 *param_4)

{
  undefined4 uVar1;

  Layout_ReadPartPos3(param_1,param_2,param_3);
  uVar1 = Layout_GetPartColor(param_1,param_2);
  *param_4 = uVar1;
  return;
}
