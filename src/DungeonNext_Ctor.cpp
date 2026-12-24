#include "game/dungeon_next_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/task_funcs.h"
#include "game/layout_globals.h"
#include "game/task_globals.h"
#include "game/dungeon_next_globals.h"

extern "C" {
extern int D_089B8530;
extern char s_interface_dungeon_i_dun_next_dat[1];
extern char s_interface_dungeon_msg_bin[1];

int DungeonNext_Ctor(DungeonNext *dungeonNext)
{
    int iVar1;
    unsigned char **ppuVar2;
    unsigned int uVar3;
    int iVar4;

    Task_Ctor((Task *)dungeonNext, 0);
    iVar4 = ((int)dungeonNext) + 0x50;
    *(unsigned char **)(((int)dungeonNext) + 0x44) = (unsigned char *)&DungeonNext_vtable;
    Layout_Init((Layout *)iVar4);
    *(unsigned int *)(((int)dungeonNext) + 0xb0) = 0;
    *(unsigned int *)(((int)dungeonNext) + 0xb4) = 0;
    FileBuf_Ctor((FileRef *)(void *)(((int)dungeonNext) + 0xb8));
    *(unsigned char *)(((int)dungeonNext) + 0xc4) = 0;
    iVar1 = (int)LayoutRes_Load(s_interface_dungeon_i_dun_next_dat, 0x4e, (void *)1);
    if ((iVar1 == 0) || (iVar1 = FileRef_Load((int)s_interface_dungeon_msg_bin,
                             (FileRef *)(void *)(((int)dungeonNext) + 0xb0), ((int)dungeonNext) + 0xb4),
                            iVar1 == 0)) {
        return ((int)dungeonNext);
    }
    FileRef_Set((PopupDialog *)(void *)(((int)dungeonNext) + 0xb8), *(unsigned int *)(((int)dungeonNext) + 0xb0),
        *(unsigned int *)(((int)dungeonNext) + 0xb4));
    Layout_Setup((Layout *)iVar4, 0x4e, 0, 0x10, 1, 1);
    uVar3 = 0;
    ppuVar2 = (unsigned char **)&D_089B8530;
    do {
        Layout_SetPartNamed((Layout *)iVar4, (const char *)((int)*ppuVar2), (int)ppuVar2[1]);
        uVar3 = uVar3 + 1;
        ppuVar2 = ppuVar2 + 2;
    } while (uVar3 < 2);
    Layout_SetFlags((Layout *)iVar4, g_LayoutHidden);
    Task_AddChild((Task *)g_RootTask, (Task *)dungeonNext);
    Task_SetPriority((Task *)dungeonNext, 7);
    return ((int)dungeonNext);
}
}
