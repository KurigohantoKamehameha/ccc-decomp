#include "game/layout.h"
#include "game/option_menu.h"
extern "C" char OptionMenu_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void Task_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void OptionMenuState_Dtor(void *, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);

extern "C" void OptionMenu_Dtor(struct OptionMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)OptionMenu_vtable;
        OptionMenuState_Dtor(((char *)&menu->state), 2);
        FileBuf_Dtor(((char *)&menu->text), 2);
        Layout_Dtor(((char *)&menu->indicator), 2);
        __vec_delete(((char *)&menu->surfaces750), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->surfaces430), 0xA, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->surfaces110), 0xA, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(((char *)&menu->layoutB0), 2);
        Layout_Delete(((char *)&menu->layout), 2);
        Task_Dtor(menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}
