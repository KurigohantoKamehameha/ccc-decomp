#include "game/funcs.h"
#include "game/protos.h"
struct DayEnd;

extern "C" {
extern int D_089BBBD8;
extern int g_RootTask;
extern int DayEnd_vtable;
void Task_SetPriority(int param_1, int param_2);
unsigned int *DayEndState_Ctor(unsigned int *param_1);
void DayEnd_SetState(unsigned int param_1, unsigned int *param_2, unsigned char param_3);

int DayEnd_Ctor(DayEnd *dayEnd)
{
    int param_1 = (int)dayEnd;
    Task_Ctor((void *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&DayEnd_vtable;
    Layout_Init((void *)(param_1 + 0x50));
    DayEndState_Ctor((unsigned int *)(param_1 + 0xb0));
    *(unsigned int *)(param_1 + 200) = 0;
    *(unsigned char *)(param_1 + 0xcc) = 0;
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 7);
    DayEnd_SetState(param_1 + 0xb0, (unsigned int *)&D_089BBBD8, 0);
    return param_1;
}
}
