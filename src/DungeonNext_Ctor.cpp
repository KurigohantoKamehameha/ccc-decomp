#include "game/funcs.h"
#include "game/protos.h"
#include "game/dungeon_next_funcs.h"

extern "C" {
extern int D_089B8530;
extern char s_interface_dungeon_i_dun_next_dat[1];
extern char s_interface_dungeon_msg_bin[1];
extern int g_LayoutHidden;
extern int g_RootTask;
extern int DungeonNext_vtable;
int Layout_Setup(...);
int Task_SetPriority(...);

int DungeonNext_Ctor(DungeonNext *dungeonNext)
{
    int iVar1;
    unsigned char **ppuVar2;
    unsigned int uVar3;
    int iVar4;

    Task_Ctor((void *)((int)dungeonNext), 0);
    iVar4 = ((int)dungeonNext) + 0x50;
    *(unsigned char **)(((int)dungeonNext) + 0x44) = (unsigned char *)&DungeonNext_vtable;
    Layout_Init((void *)iVar4);
    *(unsigned int *)(((int)dungeonNext) + 0xb0) = 0;
    *(unsigned int *)(((int)dungeonNext) + 0xb4) = 0;
    FileBuf_Ctor((void *)(((int)dungeonNext) + 0xb8));
    *(unsigned char *)(((int)dungeonNext) + 0xc4) = 0;
    iVar1 = (int)LayoutRes_Load(s_interface_dungeon_i_dun_next_dat, 0x4e, (void *)1);
    if ((iVar1 == 0) ||
        (iVar1 = FileRef_Load((int)s_interface_dungeon_msg_bin, (void *)(((int)dungeonNext) + 0xb0), ((int)dungeonNext) + 0xb4), iVar1 == 0)) {
        return ((int)dungeonNext);
    }
    FileRef_Set((void *)(((int)dungeonNext) + 0xb8), *(unsigned int *)(((int)dungeonNext) + 0xb0), *(unsigned int *)(((int)dungeonNext) + 0xb4));
    Layout_Setup(iVar4, 0x4e, 0, 0x10, 1, 1);
    uVar3 = 0;
    ppuVar2 = (unsigned char **)&D_089B8530;
    do {
        Layout_SetPartNamed((void *)iVar4, (int)*ppuVar2, (int)ppuVar2[1]);
        uVar3 = uVar3 + 1;
        ppuVar2 = ppuVar2 + 2;
    } while (uVar3 < 2);
    Layout_SetFlags((void *)iVar4, g_LayoutHidden);
    Task_AddChild(g_RootTask, (int)dungeonNext);
    Task_SetPriority((int)dungeonNext, 7);
    return ((int)dungeonNext);
}
}
