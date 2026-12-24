#include "game/event_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/layout_funcs.h"
#include "game/poem_funcs.h"
#include "game/task_funcs.h"
#include "game/poem_globals.h"

extern int Poem_vtable;

int Poem_Ctor(int param_1, unsigned int param_2)

{
    int iVar1;
    unsigned int uVar2;

    Task_Ctor(param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = &Poem_vtable;
    *(unsigned char **)(param_1 + 0x48) = &Poem_ifaceVtable;
    Layout_Init(param_1 + 0x50);
    Layout_Init(param_1 + 0xb0);
    FadeRect_Ctor(param_1 + 0x110, 0xff000000, 1, 0, 0);
    *(unsigned int *)(param_1 + 0x140) = 0;
    *(unsigned int *)(param_1 + 0x144) = param_2;
    *(unsigned int *)(param_1 + 0x150) = 0;
    *(unsigned int *)(param_1 + 0x158) = 0;
    *(unsigned int *)(param_1 + 0x15c) = 0;
    *(unsigned int *)(param_1 + 0x160) = 0;
    *(unsigned int *)(param_1 + 0x164) = 0xffffffff;
    *(unsigned char *)(param_1 + 0x168) = 0;
    *(unsigned char *)(param_1 + 0x169) = 0;
    Event_SetCurrentBusy();
    uVar2 = 0;
    iVar1 = param_1;
    do {
        *(unsigned int *)(iVar1 + 0x148) = 0;
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 4;
    } while (uVar2 < 2);
    Poem_LoadAssets(param_1);
    return param_1;
}
