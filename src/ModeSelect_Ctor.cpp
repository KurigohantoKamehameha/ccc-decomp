#include "game/layout.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/task_funcs.h"
#include "game/mode_select_globals.h"
#include "game/task_globals.h"

extern "C" {
extern int ModeSelect_vtable;
int PopupDialog_CtorEx(int param_1, unsigned int param_2, unsigned int param_3);

int ModeSelect_Ctor(int menu)
{
    Task_Ctor((Task *)menu, 0);
    *(unsigned char **)(menu + 0x44) = (unsigned char *)&ModeSelect_vtable;
    Layout_Ctor((Layout *)(menu + 0x50));
    FileBuf_Ctor((FileRef *)(unsigned int *)(menu + 0xb0));
    PopupDialog_CtorEx(menu + 0xc0, 2, 1);
    *(unsigned int *)(menu + 0x48) = 0;
    *(unsigned int *)(menu + 500) = 1;
    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    ModeSelect_LoadAssets((ModeSelect *)menu);
    g_ModeSelect = (ModeSelect *)menu;
    return menu;
}
}
