#include "game/funcs.h"
#include "game/layout.h"

extern "C" {
extern int g_ModeSelect;
extern int g_RootTask;
extern int ModeSelect_vtable;
unsigned int *FileBuf_Ctor(unsigned int *param_1);
int PopupDialog_CtorEx(int param_1, unsigned int param_2, unsigned int param_3);
unsigned int Layout_Ctor(Layout *param_1);

int ModeSelect_Ctor(int menu)
{
    Task_Ctor((void *)menu, 0);
    *(unsigned char **)(menu + 0x44) = (unsigned char *)&ModeSelect_vtable;
    Layout_Ctor((Layout *)(menu + 0x50));
    FileBuf_Ctor((unsigned int *)(menu + 0xb0));
    PopupDialog_CtorEx(menu + 0xc0, 2, 1);
    *(unsigned int *)(menu + 0x48) = 0;
    *(unsigned int *)(menu + 500) = 1;
    Task_AddChild(g_RootTask, menu);
    ModeSelect_LoadAssets(menu);
    g_ModeSelect = menu;
    return menu;
}
}
