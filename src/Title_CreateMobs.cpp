#include "game/title_screen.h"
#include "game/title_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {

void Title_CreateMobs(Title *title)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = (unsigned int)LayoutRes_Get(0x43, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (Script *)uVar1, 0xffffffff, 0, 0);
    title->mob = (Mob *)iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    uVar1 = (unsigned int)LayoutRes_Get(0x42, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (Script *)uVar1, 0xffffffff, 0, 0);
    title->menuMob = (Mob *)iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    Task_AddChild((Task *)g_RootTask, (Task *)title);
    Task_SetPriority((Task *)title, 2);
    return;
}
}
