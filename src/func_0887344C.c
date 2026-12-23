#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned int undefined4;
extern int D_089B4CC8;
extern int D_08A29A48;
extern int D_08A2C5E8;
int Task_SetPriority();
int DeadEndState_Ctor();
int DeadEnd_SetState();
undefined4 *func_0887344C(undefined4 *param_1, undefined4 param_2, undefined4 param_3)
{
  undefined4 *new_var3;
  undefined4 new_var2;
  int new_var;
  List_Init(param_1, 0);
  new_var2 = param_2;
  param_1[0x11] = &D_08A2C5E8;
  new_var3 = param_1;
  new_var3 = new_var3 + 0x14;
  Surface_Ctor(new_var3);
  DeadEndState_Ctor(param_1 + 0x28);
  param_1[0x2e] = 0;
  param_1[0x2f] = new_var2;
  param_1[0x30] = param_3;
  new_var = D_08A29A48;
  List_PushBack(new_var, (int) param_1);
  Task_SetPriority((int) param_1, 7);
  DeadEnd_SetState(param_1 + 0x28, (undefined4 *) (&D_089B4CC8), '\0');
  if (((int) param_1[0x2f]) <= (1 - 1))
  {
    param_1[0x2f] = 1;
  }
  return param_1;
}
