#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/progress.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int Progress_LoadPack_method;
extern int g_TaskList;
extern int Progress_vtable;
void Task_SetPriority(int param_1,int param_2);
undefined4 * ProgressState_Ctor(undefined4 *param_1);
void Progress_SetState(undefined4 param_1,undefined4 *param_2,undefined1 param_3);

int Progress_Ctor(Progress *param_1,undefined4 param_2)

{
  List_Init(param_1,0);
  param_1->vtable = &Progress_vtable;
  Layout_Init((Layout *)((char *)&param_1->layout));
  ProgressState_Ctor((char *)&param_1->state);
  param_1->kind = param_2;
  List_PushBack(g_TaskList,param_1);
  Task_SetPriority(param_1,7);
  Progress_SetState( (char *)&param_1->state,&Progress_LoadPack_method,0);
  return param_1;
}
