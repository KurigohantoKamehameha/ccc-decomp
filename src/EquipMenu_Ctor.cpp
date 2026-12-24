#include "game/screen_state.h"
#include "game/layout.h"
#include "game/popup_dialog_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/equip_menu_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/surface_funcs.h"
#include "game/layout_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/equip_menu_globals.h"

extern "C" {
extern const ScreenStateFunc EquipMenu_LoadPack_method;
int __vec_new(...);
int EquipMenuState_Ctor(...);

int EquipMenu_Ctor(EquipMenu *equipMenu, unsigned int param_2, unsigned int param_3)
{
    int param_1 = (int)equipMenu;
    int iVar1;

    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&EquipMenu_vtable;
    Layout_Init((Layout *)(param_1 + 0x50));
    __vec_new(param_1 + 0xb0, 5, 0x50, Surface_Ctor);
    __vec_new(param_1 + 0x240, 2, 0x50, Surface_Ctor);
    __vec_new(param_1 + 0x2e0, 2, 0x50, Surface_Ctor);
    __vec_new(param_1 + 0x380, 2, 0x50, Surface_Ctor);
    __vec_new(param_1 + 0x420, 6, 0x50, Surface_Ctor);
    __vec_new(param_1 + 0x600, 6, 0x50, Surface_Ctor);
    __vec_new(param_1 + 0x7e0, 2, 0x50, Surface_Ctor);
    Layout_Ctor((Layout *)(param_1 + 0x880));
    ListCursor_Ctor((void *)(param_1 + 0x8e0));
    EquipMenuState_Ctor(param_1 + 0x8ec);
    FileBuf_Ctor((FileRef *)(param_1 + 0x91c));
    ScrollBar_Ctor((ScrollBar *)(param_1 + 0x930));
    iVar1 = param_1 + 0x9c0;
    PopupDialog_Ctor((PopupDialog *)iVar1);
    *(unsigned int *)(param_1 + 0xaf0) = 0;
    *(unsigned int *)(param_1 + 0xaf4) = param_2;
    *(unsigned int *)(param_1 + 0xaf8) = param_3;
    *(unsigned int *)(param_1 + 0xafc) = 4;
    *(unsigned char *)(param_1 + 0xb00) = 0;
    *(unsigned int *)(param_1 + 0xb04) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    PopupDialog_SetNoPause((PopupDialog *)iVar1, 1);
    PopupDialog_SetMode((PopupDialog *)iVar1, 1);
    PopupDialog_SetLayer((PopupDialog *)iVar1, 1);
    Task_SetState((ScreenState *)(param_1 + 0x8ec), EquipMenu_LoadPack_method, 0);
    return param_1;
}
}
