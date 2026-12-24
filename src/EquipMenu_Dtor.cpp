#include "game/layout.h"
#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"
#include "game/equip_menu_state_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
extern "C" char EquipMenu_vtable[1];
extern "C" void Layout_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);

void EquipMenu_Dtor(EquipMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)EquipMenu_vtable;
        PopupDialog_Dtor(&menu->dialog, 2);
        ScrollBar_Dtor(((char *)&menu->scrollBar), 2);
        FileBuf_Dtor((int)((char *)&menu->text), 2);
        EquipMenuState_Dtor(((char *)&menu->state), 2);
        ListCursor_Dtor(((char *)&menu->cursor), 2);
        Layout_Dtor(((char *)&menu->indicator), 2);
        __vec_delete(((char *)&menu->skillIcons), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->listEquippedMarks), 6, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->listIcons), 6, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->effectIcons), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->slotEquippedMarks), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->slotIcons), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->countMarks), 5, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}
