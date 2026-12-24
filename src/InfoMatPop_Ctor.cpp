#include "game/screen_state.h"
#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/info_mat_pop.h"
#include "game/file_buf_funcs.h"
#include "game/surface_funcs.h"
#include "game/info_mat_pop_state_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/flag_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern const char InfoMatPop_vtable[1];
extern const ScreenStateFunc InfoMatPop_UpdateOpen_method;
extern void __vec_new(Surface *, int, unsigned int, void (*)(Surface *));

InfoMatPop *InfoMatPop_Ctor(InfoMatPop *menu, int kind, int selection, int arg)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = (void *)InfoMatPop_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Surface), (void (*)(Surface *))Surface_Ctor);
    void *sequence = ((char *)&menu->state);
    InfoMatPopState_Ctor((ScreenState *)sequence);
    FileBuf_Ctor(&menu->text);

    menu->level = selection;
    menu->delay = 90;
    menu->iconCount = 0;
    menu->kind = arg;
    menu->f224 = kind;

    int flags[6] = {-1};
    int values[6] = {-1};
    if (InfoMatPop_GetFlagTables(InfoMatPop_GetIndex(kind), (unsigned int *)flags, (unsigned int *)values)) {
        int i;
        for (i = 0; i <= selection && i < 5; ++i) {
            if (flags[i] != -1)
                Flag_Set(flags[i], 1);
        }
    }

    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    InfoMatPop_SetState((ScreenState *)sequence, InfoMatPop_UpdateOpen_method, 0);
    return menu;
}
}
