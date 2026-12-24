#include "game/layout.h"
#include "game/equip_menu.h"
extern "C" char EquipMenu_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void PopupDialog_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void ScrollBar_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void ListCursor_Dtor(void *, int);
extern "C" void Task_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void EquipMenuState_Dtor(void *, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);

extern "C" void EquipMenu_Dtor(struct EquipMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)EquipMenu_vtable;
        PopupDialog_Dtor(((char *)&menu->dialog), 2);
        ScrollBar_Dtor(((char *)&menu->scrollBar), 2);
        FileBuf_Dtor(((char *)&menu->text), 2);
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
        Layout_Delete(((char *)&menu->layout), 2);
        Task_Dtor(menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}
