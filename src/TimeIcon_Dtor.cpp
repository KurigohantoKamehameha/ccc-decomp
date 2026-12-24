#include "game/layout.h"
#include "game/time_icon.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/time_icon_funcs.h"
extern "C" char TimeIcon_vtable[1];
extern "C" void __vec_delete(void *, int, int, void *, int, int);

void TimeIcon_Dtor(TimeIcon *icon, int f)
{
    if (icon) {
        icon->vtable = (void *)TimeIcon_vtable;
        Layout_Release(&icon->layout);
        LayoutRes_Unload(0x21);
        __vec_delete(((char *)&icon->digits), 3, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&icon->layout, 2);
        Task_Dtor((Task *)icon, 0);
        if (f & 1)
            Mem_Free(icon);
    }
}
