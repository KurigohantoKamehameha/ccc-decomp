#include "game/layout.h"
#include "game/item_menu.h"
extern "C" char ItemMenu_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void ScrollBar_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void ListCursor_Dtor(void *, int);
extern "C" void Task_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void ItemMenuState_Dtor(void *, int);
extern "C" void ItemMenuRow_Dtor(void);
extern "C" void ItemMenuIcon_Dtor(void);
extern "C" void Mem_Free(void *);

extern "C" void ItemMenu_Dtor(struct ItemMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)ItemMenu_vtable;
        ItemMenuState_Dtor(((char *)&menu->state), 2);
        FileBuf_Dtor(((char *)&menu->text), 2);
        ScrollBar_Dtor(((char *)&menu->scrollBar), 2);
        ListCursor_Dtor(((char *)&menu->equipCursor), 2);
        ListCursor_Dtor(((char *)&menu->itemCursor), 2);
        Layout_Dtor(((char *)&menu->indicator), 2);
        __vec_delete(((char *)&menu->icons), 2, 0xA0, ItemMenuIcon_Dtor, 0, 0);
        __vec_delete(((char *)&menu->rows), 6, 0x140, ItemMenuRow_Dtor, 0, 0);
        Layout_Delete(((char *)&menu->layout), 2);
        Task_Dtor(menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}
