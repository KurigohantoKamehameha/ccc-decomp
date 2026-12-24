#include "game/funcs.h"
#include "game/protos.h"
#include "game/title_screen.h"
#include "game/title_funcs.h"

extern "C" {
extern int g_RootTask;
void Task_SetPriority(int param_1, int param_2);

void Title_CreateMobs(Title *title)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = LayoutRes_Get(0x43, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (void *)uVar1, 0xffffffff, 0, 0);
    title->mob = (Mob *)iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    uVar1 = LayoutRes_Get(0x42, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (void *)uVar1, 0xffffffff, 0, 0);
    title->menuMob = (Mob *)iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    Task_AddChild(g_RootTask, (int)title);
    Task_SetPriority((int)title, 2);
    return;
}
}
