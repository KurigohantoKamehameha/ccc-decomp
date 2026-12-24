#include "game/poem_task_state_funcs.h"
#include "game/poem_task_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/poem_task_globals.h"
#include "game/task_globals.h"

extern "C" {
extern const ScreenStateFunc D_089BD5D0;
extern int PoemTask_vtable;

int PoemTask_Ctor(PoemTask *poemTask)
{
    int param_1 = (int)poemTask;
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&PoemTask_vtable;
    *(unsigned char **)(param_1 + 0x48) = (unsigned char *)&PoemTask_ifaceVtable;
    Layout_Init((Layout *)(void *)(param_1 + 0x50));
    PoemTaskState_Ctor((ScreenState *)(unsigned int *)(param_1 + 0xb0));
    *(unsigned int *)(param_1 + 200) = 0;
    *(unsigned char *)(param_1 + 0xcc) = 0;
    *(unsigned char *)(param_1 + 0xcd) = 0;
    *(unsigned int *)(param_1 + 0xd0) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    PoemTask_SetState((ScreenState *)(param_1 + 0xb0), D_089BD5D0, 0);
    return param_1;
}
}
