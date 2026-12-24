#include "game/funcs.h"
#include "game/protos.h"
#include "game/poem_task_state_funcs.h"
#include "game/poem_task_funcs.h"

extern "C" {
extern int D_089BD5D0;
extern int g_RootTask;
extern int PoemTask_vtable;
extern int PoemTask_ifaceVtable;
void Task_SetPriority(int param_1, int param_2);
void PoemTask_SetState(unsigned int param_1, unsigned int *param_2, unsigned char param_3);

int PoemTask_Ctor(PoemTask *poemTask)
{
    int param_1 = (int)poemTask;
    Task_Ctor((void *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&PoemTask_vtable;
    *(unsigned char **)(param_1 + 0x48) = (unsigned char *)&PoemTask_ifaceVtable;
    Layout_Init((void *)(param_1 + 0x50));
    PoemTaskState_Ctor((ScreenState *)(unsigned int *)(param_1 + 0xb0));
    *(unsigned int *)(param_1 + 200) = 0;
    *(unsigned char *)(param_1 + 0xcc) = 0;
    *(unsigned char *)(param_1 + 0xcd) = 0;
    *(unsigned int *)(param_1 + 0xd0) = 0;
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 7);
    PoemTask_SetState(param_1 + 0xb0, (unsigned int *)&D_089BD5D0, 0);
    return param_1;
}
}
