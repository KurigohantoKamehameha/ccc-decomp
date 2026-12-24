#include "game/choice_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {

void Choice_LoadAssets(int param_1)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = (unsigned int)LayoutRes_Get(0x41, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (Script *)uVar1, 0xffffffff, 0, 0);
    *(int *)(param_1 + 0x48) = iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x18;
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 4);
    Task_SetEnabled((Task *)param_1, 0);
    return;
}
}
