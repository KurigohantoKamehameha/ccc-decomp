#include "game/layout.h"
#include "game/option_menu.h"
#include "game/task_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/option_config_funcs.h"
#include "game/layout_funcs.h"
#include "game/option_menu_funcs.h"

extern "C" {
extern char OptionMenu_vtable[1], OptionMenu_LoadPack_method[1], Surface_Ctor[];
extern void *g_RootTask;
void Task_Ctor(struct OptionMenu *, int);
void __vec_new(void *, int, int, void *);
void Layout_Ctor(Layout *);
void OptionMenuState_Ctor(void *);
void Task_AddChild(void *, struct OptionMenu *);
void OptionMenu_SetState(void *, char *, void *);

OptionMenu *OptionMenu_Ctor(OptionMenu *menu, int k)
{
    Task_Ctor(menu, 0);
    menu->vtable = OptionMenu_vtable;
    Layout_Init(&menu->layout);
    Layout_Init(&menu->layoutB0);
    __vec_new(((char *)&menu->surfaces110), 10, 0x50, Surface_Ctor);
    __vec_new(((char *)&menu->surfaces430), 10, 0x50, Surface_Ctor);
    __vec_new(((char *)&menu->surfaces750), 2, 0x50, Surface_Ctor);
    Layout_Ctor(&menu->indicator);
    FileBuf_Ctor(&menu->text);
    OptionMenuState_Ctor(((char *)&menu->state));
    OptionConfig_Ctor(&menu->config);
    menu->cursor = 0;
    menu->helpChars = 0;
    menu->layer = k;
    Task_AddChild(g_RootTask, menu);
    Task_SetPriority((Backlog *)menu, 7);
    OptionMenu_SetState(((char *)&menu->state), OptionMenu_LoadPack_method, 0);
    return menu;
}
}
