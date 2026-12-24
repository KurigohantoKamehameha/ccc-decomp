#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern int D_089B8530;
extern char s_interface_dungeon_i_dun_next_dat[1];
extern char s_interface_dungeon_msg_bin[1];
extern int g_LayoutHidden;
extern int g_RootTask;
extern int DungeonNext_vtable;
int Layout_Setup(...);
int Task_SetPriority(...);

int DungeonNext_Ctor(int param_1)
{
    int iVar1;
    unsigned char **ppuVar2;
    unsigned int uVar3;
    int iVar4;

    Task_Ctor((void *)param_1, 0);
    iVar4 = param_1 + 0x50;
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&DungeonNext_vtable;
    Layout_Init((void *)iVar4);
    *(unsigned int *)(param_1 + 0xb0) = 0;
    *(unsigned int *)(param_1 + 0xb4) = 0;
    FileBuf_Ctor((void *)(param_1 + 0xb8));
    *(unsigned char *)(param_1 + 0xc4) = 0;
    iVar1 = (int)LayoutRes_Load(s_interface_dungeon_i_dun_next_dat, 0x4e, (void *)1);
    if ((iVar1 == 0) ||
        (iVar1 = FileRef_Load((int)s_interface_dungeon_msg_bin, (void *)(param_1 + 0xb0), param_1 + 0xb4), iVar1 == 0)) {
        return param_1;
    }
    FileRef_Set((void *)(param_1 + 0xb8), *(unsigned int *)(param_1 + 0xb0), *(unsigned int *)(param_1 + 0xb4));
    Layout_Setup(iVar4, 0x4e, 0, 0x10, 1, 1);
    uVar3 = 0;
    ppuVar2 = (unsigned char **)&D_089B8530;
    do {
        Layout_SetPartNamed((void *)iVar4, (int)*ppuVar2, (int)ppuVar2[1]);
        uVar3 = uVar3 + 1;
        ppuVar2 = ppuVar2 + 2;
    } while (uVar3 < 2);
    Layout_SetFlags((void *)iVar4, g_LayoutHidden);
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 7);
    return param_1;
}
}
