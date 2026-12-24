#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/mission.h"

extern int Mission_LoadAssets_method;
extern int g_RootTask;
extern int Mission_vtable;
void Task_SetPriority(int param_1, int param_2);
unsigned int *MissionState_Ctor(unsigned int *param_1);
void Mission_SetState(unsigned int param_1, unsigned int *param_2, unsigned char param_3);

int Mission_Ctor(Mission *mission, unsigned int kind)
{
    Task_Ctor(mission, 0);
    mission->vtable = &Mission_vtable;
    Layout_Init((Layout *)((char *)&mission->layout));
    MissionState_Ctor((char *)&mission->state);
    mission->kind = kind;
    mission->fCC = 0;
    mission->finished = 0;
    Task_AddChild(g_RootTask, mission);
    Task_SetPriority(mission, 7);
    Mission_SetState((char *)&mission->state, &Mission_LoadAssets_method, 0);
    return mission;
}
