#include "game/layout.h"
#include "game/item_menu.h"
#include "game/file_buf_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/item_menu_icon_funcs.h"
#include "game/item_menu_row_funcs.h"
#include "game/item_menu_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"
extern "C" char ItemMenu_vtable[1];
extern "C" void Layout_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);

void ItemMenu_Dtor(ItemMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)ItemMenu_vtable;
        ItemMenuState_Dtor(((char *)&menu->state), 2);
        FileBuf_Dtor((int)((char *)&menu->text), 2);
        ScrollBar_Dtor(((char *)&menu->scrollBar), 2);
        ListCursor_Dtor(((char *)&menu->equipCursor), 2);
        ListCursor_Dtor(((char *)&menu->itemCursor), 2);
        Layout_Dtor(((char *)&menu->indicator), 2);
        __vec_delete(((char *)&menu->icons), 2, 0xA0, ItemMenuIcon_Dtor, 0, 0);
        __vec_delete(((char *)&menu->rows), 6, 0x140, ItemMenuRow_Dtor, 0, 0);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}
