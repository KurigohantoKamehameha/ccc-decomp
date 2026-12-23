#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef unsigned char undefined1;
typedef unsigned int undefined4;
typedef unsigned int uint;
extern int g_TaskList;
void MenuIndicator_Init(undefined4 param_1);
void func_088B81F8(Layout *param_1, undefined4 param_2);
void func_088B8848(Layout *param_1, undefined4 param_2);
void Task_SetPriority(int param_1, int param_2);
void Task_SetEnabled(int param_1, undefined1 param_2);
void Select_CreateMob(int param_1)
{
  undefined4 uVar1;
  int new_var;
  int iVar2;
  uVar1 = LayoutRes_Get(0x33, 1);
  iVar2 = Mob_CreateOrFail(1, uVar1, 0xffffffff, 0, 0);
  new_var = 0x18;
  *((int *) (param_1 + 0x4c)) = iVar2;
  *(*((undefined4 **) (iVar2 + 0x1c))) = new_var;
  iVar2 = param_1 + 0x50;
  MenuIndicator_Init(iVar2);
  func_088B8848(iVar2, *((undefined4 *) ((*((int *) ((*((int *) ((*((int *) (param_1 + 0x4c))) + 4))) + 0x88))) + 0x10)));
  func_088B81F8(iVar2, *((undefined4 *) ((*((int *) ((*((int *) (param_1 + 0x4c))) + 4))) + 0xd0)));
  List_PushBack(g_TaskList, param_1);
  Task_SetPriority(param_1, 4);
  Task_SetEnabled(param_1, 0);
  return;
}
