#include "game/layout.h"
#include "game/time_icon.h"
extern "C" char TimeIcon_vtable[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void Task_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);

extern "C" void TimeIcon_Dtor(struct TimeIcon *icon, int f)
{
    if (icon) {
        icon->vtable = (void *)TimeIcon_vtable;
        Layout_Release(((char *)&icon->layout));
        LayoutRes_Unload(0x21);
        __vec_delete(((char *)&icon->digits), 3, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(((char *)&icon->layout), 2);
        Task_Dtor(icon, 0);
        if (f & 1)
            Mem_Free(icon);
    }
}
