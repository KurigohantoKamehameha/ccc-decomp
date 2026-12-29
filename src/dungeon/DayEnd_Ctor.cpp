#include "game/day_end_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/day_end_globals.h"
struct DayEnd;

extern "C" {
extern int DayEnd_LoadAssets_method;
void DayEnd_SetState(unsigned int param_1, unsigned int *param_2, unsigned char param_3);

int DayEnd_Ctor(DayEnd *dayEnd)
{
    int param_1 = (int)dayEnd;
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&DayEnd_vtable;
    Layout_Init((Layout *)(void *)(param_1 + 0x50));
    DayEndState_Ctor((ScreenState *)(unsigned int *)(param_1 + 0xb0));
    *(unsigned int *)(param_1 + 200) = 0;
    *(unsigned char *)(param_1 + 0xcc) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    DayEnd_SetState(param_1 + 0xb0, (unsigned int *)&DayEnd_LoadAssets_method, 0);
    return param_1;
}
}
