#include "game/screen_state.h"
#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/sg_dir.h"
#include "game/file_buf_funcs.h"
#include "game/surface_funcs.h"
#include "game/sg_dir_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern const char SgDir_vtable[1];
extern const ScreenStateFunc SgDir_LoadAssets_method;
extern void __vec_new(Surface *, int, unsigned int, void (*)(Surface *));

SgDir *SgDir_Ctor(SgDir *menu, int selection)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = (void *)SgDir_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Surface), (void (*)(Surface *))Surface_Ctor);
    void *sequence = ((char *)&menu->state);
    SgDirState_Ctor((ScreenState *)sequence);
    FileBuf_Ctor(&menu->text);

    menu->kind = selection;
    menu->finished = 0;
    if (menu->kind < 0) {
        menu->kind = 0;
    } else if (menu->kind >= 3) {
        menu->kind = 2;
    }

    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    SgDir_SetState((ScreenState *)sequence, SgDir_LoadAssets_method, 0);
    return menu;
}
}
