#include "game/layout.h"
#include "game/option_menu.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/option_menu_state_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
extern "C" char OptionMenu_vtable[1];
extern "C" void Layout_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);

void OptionMenu_Dtor(OptionMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)OptionMenu_vtable;
        OptionMenuState_Dtor(((char *)&menu->state), 2);
        FileBuf_Dtor((int)((char *)&menu->text), 2);
        Layout_Dtor(((char *)&menu->indicator), 2);
        __vec_delete(((char *)&menu->surfaces750), 2, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->surfaces430), 0xA, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(((char *)&menu->surfaces110), 0xA, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&menu->layoutB0, 2);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (f & 1)
            Mem_Free(menu);
    }
}
