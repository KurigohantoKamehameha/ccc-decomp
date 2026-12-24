#include "game/funcs.h"
#include "game/protos.h"
#include "game/choice_funcs.h"

extern "C" {
extern int g_RootTask;
void Task_SetPriority(int param_1, int param_2);
void Task_SetEnabled(int param_1, unsigned char param_2);

void Choice_LoadAssets(int param_1)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = LayoutRes_Get(0x41, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (void *)uVar1, 0xffffffff, 0, 0);
    *(int *)(param_1 + 0x48) = iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x18;
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 4);
    Task_SetEnabled(param_1, 0);
    return;
}
}
