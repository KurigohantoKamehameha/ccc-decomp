#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned int undefined4;
extern int DeadEnd_LoadPack_method;
extern int g_TaskList;
extern int DeadEnd_vtable;
int Task_SetPriority();
int DeadEndState_Ctor();
int DeadEnd_SetState();
undefined4 *DeadEnd_Ctor(undefined4 *param_1, undefined4 param_2, undefined4 param_3)
{
  undefined4 *new_var3;
  undefined4 new_var2;
  int new_var;
  List_Init(param_1, 0);
  new_var2 = param_2;
  param_1[0x11] = &DeadEnd_vtable;
  new_var3 = param_1;
  new_var3 = new_var3 + 0x14;
  Surface_Ctor(new_var3);
  DeadEndState_Ctor(param_1 + 0x28);
  param_1[0x2e] = 0;
  param_1[0x2f] = new_var2;
  param_1[0x30] = param_3;
  new_var = g_TaskList;
  List_PushBack(new_var, (int) param_1);
  Task_SetPriority((int) param_1, 7);
  DeadEnd_SetState(param_1 + 0x28, (undefined4 *) (&DeadEnd_LoadPack_method), '\0');
  if (((int) param_1[0x2f]) <= (1 - 1))
  {
    param_1[0x2f] = 1;
  }
  return param_1;
}
