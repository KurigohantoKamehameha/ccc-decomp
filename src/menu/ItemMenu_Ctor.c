#include "game/array_funcs.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/item_menu.h"
#include "game/file_buf_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/item_menu_icon_funcs.h"
#include "game/item_menu_row_funcs.h"
#include "game/layout_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/item_menu_globals.h"

extern const ScreenStateFunc ItemMenu_LoadPack_method;
int ItemMenuState_Ctor();

int ItemMenu_Ctor(ItemMenu *menu)
{
    Task_Ctor(menu, 0);
    menu->vtable = &ItemMenu_vtable;
    Layout_Init((Layout *)((char *)&menu->layout));
    __vec_new((char *)menu->rows, 6, 0x140, ItemMenuRow_Ctor);
    __vec_new((char *)menu->icons, 2, 0xa0, ItemMenuIcon_Ctor);
    Layout_Ctor((Layout *)((char *)&menu->indicator));
    ListCursor_Ctor((char *)&menu->itemCursor);
    ListCursor_Ctor((char *)&menu->equipCursor);
    ScrollBar_Ctor((char *)&menu->scrollBar);
    FileBuf_Ctor((char *)&menu->text);
    ItemMenuState_Ctor((char *)&menu->state);
    menu->tab = 0;
    menu->helpTab = 0;
    menu->finished = 0;
    Task_AddChild(g_RootTask, menu);
    Task_SetPriority(menu, 7);
    ItemMenu_SetState((char *)&menu->state, ItemMenu_LoadPack_method, 0);
    return menu;
}
