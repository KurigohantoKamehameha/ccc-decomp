#include "game/funcs.h"
#include "game/protos.h"
#include "game/dead_end.h"
typedef unsigned int undefined4;
extern int DeadEnd_LoadPack_method;
extern int g_TaskList;
extern int DeadEnd_vtable;
int Task_SetPriority();
int DeadEndState_Ctor();
int DeadEnd_SetState();
undefined4 *DeadEnd_Ctor(DeadEnd *end, undefined4 param_2, undefined4 kind)
{
  undefined4 *new_var3;
  undefined4 new_var2;
  int new_var;
  List_Init(end, 0);
  new_var2 = param_2;
  end->vtable = &DeadEnd_vtable;
  new_var3 = end;
  new_var3 = new_var3 + 0x14;
  Surface_Ctor(new_var3);
  DeadEndState_Ctor((char *)&end->state);
  end->alpha = 0;
  end->fadeFrames = new_var2;
  end->kind = kind;
  new_var = g_TaskList;
  List_PushBack(new_var, (int) end);
  Task_SetPriority((int) end, 7);
  DeadEnd_SetState( (char *)&end->state, (undefined4 *) (&DeadEnd_LoadPack_method), '\0');
  if (((int) end->fadeFrames) <= (1 - 1))
  {
    end->fadeFrames = 1;
  }
  return end;
}
