#include "game/funcs.h"
#include "game/protos.h"
#include "game/title_screen.h"

extern int g_RootTask;
void Task_SetPriority(int param_1, int param_2);

void Title_CreateMobs(Title *title)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = LayoutRes_Get(0x43, 1);
    iVar2 = Mob_CreateOrFail(1, uVar1, 0xffffffff, 0, 0);
    title->mob = iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    uVar1 = LayoutRes_Get(0x42, 1);
    iVar2 = Mob_CreateOrFail(1, uVar1, 0xffffffff, 0, 0);
    title->menuMob = iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    Task_AddChild(g_RootTask, title);
    Task_SetPriority(title, 2);
    return;
}
