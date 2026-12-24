#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/mission.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int Mission_LoadAssets_method;
extern int g_TaskList;
extern int Mission_vtable;
void Task_SetPriority(int param_1,int param_2);
undefined4 * MissionState_Ctor(undefined4 *param_1);
void Mission_SetState(undefined4 param_1,undefined4 *param_2,undefined1 param_3);

int Mission_Ctor(Mission *mission,undefined4 kind)
{
  List_Init(mission,0);
  mission->vtable = &Mission_vtable;
  Layout_Init((Layout *)((char *)&mission->layout));
  MissionState_Ctor((char *)&mission->state);
  mission->kind = kind;
  mission->fCC = 0;
  mission->finished = 0;
  List_PushBack(g_TaskList,mission);
  Task_SetPriority(mission,7);
  Mission_SetState( (char *)&mission->state,&Mission_LoadAssets_method,0);
  return mission;
}
