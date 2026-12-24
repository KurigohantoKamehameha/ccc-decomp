#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int StaffRoll_LoadPack_method;
extern int g_TaskList;
extern int StaffRoll_vtable;
void Task_SetPriority(int param_1,int param_2);
undefined4 * StaffRollState_Ctor(undefined4 *param_1);
void StaffRoll_SetState(undefined4 param_1,undefined4 *param_2,undefined1 param_3);

int StaffRoll_Ctor(int param_1)

{
  int iVar1;
  uint uVar2;

  List_Init(param_1,0);
  *(undefined **)(param_1 + 0x44) = &StaffRoll_vtable;
  Layout_Init((Layout *)(param_1 + 0x50));
  Layout_Init((Layout *)(param_1 + 0xb0));
  StaffRollState_Ctor(param_1 + 0x110);
  *(undefined4 *)(param_1 + 0x128) = 0;
  *(undefined4 *)(param_1 + 300) = 0;
  *(undefined4 *)(param_1 + 0x14c) = 0;
  uVar2 = 0;
  iVar1 = param_1;
  do {
    *(undefined4 *)(iVar1 + 0x130) = 0;
    uVar2 = uVar2 + 1;
    iVar1 = iVar1 + 4;
  } while (uVar2 < 7);
  List_PushBack(g_TaskList,param_1);
  Task_SetPriority(param_1,2);
  StaffRoll_SetState(param_1 + 0x110,&StaffRoll_LoadPack_method,0);
  return param_1;
}
