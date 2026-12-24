#include "game/funcs.h"
#include "game/protos.h"
#include "game/title_screen.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int g_TaskList;
void Task_SetPriority(int param_1,int param_2);

void Title_CreateMobs(Title *param_1)

{
  undefined4 uVar1;
  int iVar2;

  uVar1 = LayoutRes_Get(0x43,1);
  iVar2 = Mob_CreateOrFail(1,uVar1,0xffffffff,0,0);
  param_1->mob = iVar2;
  **(undefined4 **)(iVar2 + 0x1c) = 0x1b;
  uVar1 = LayoutRes_Get(0x42,1);
  iVar2 = Mob_CreateOrFail(1,uVar1,0xffffffff,0,0);
  param_1->menuMob = iVar2;
  **(undefined4 **)(iVar2 + 0x1c) = 0x1b;
  List_PushBack(g_TaskList,param_1);
  Task_SetPriority(param_1,2);
  return;
}
