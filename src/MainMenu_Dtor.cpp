#include "game/layout.h"

extern "C" {
extern void MainMenuState_Dtor(void *, int), FileBuf_Dtor(void *, int), Gauge_Dtor(void *, int),
    Surface_Dtor(void *, int), Layout_Delete(void *, int), LayoutSet_Dtor(void *, int), Mem_Free(void *);
extern void __vec_delete(void *, int, int, void (*)(void *, int), int, int);

void MainMenu_Dtor(char *s, int flags)
{
    if (s) {
        MainMenuState_Dtor(s + 0x4B4, 2);
        Layout *base = (Layout *)(s + 0x120);
        if (base) {
            FileBuf_Dtor(s + 0x480, 2);
            __vec_delete(s + 0x3C0, 3, 0x40, Gauge_Dtor, 0, 0);
            Surface_Dtor(s + 0x370, 2);
            Surface_Dtor(s + 0x320, 2);
            Surface_Dtor(s + 0x2D0, 2);
            __vec_delete(s + 0x1E0, 3, 0x50, Surface_Dtor, 0, 0);
            Layout_Delete((Layout *)(s + 0x180), 2);
            Layout_Delete(base, 2);
        }
        LayoutSet_Dtor(s, 2);
        if (flags & 1)
            Mem_Free(s);
    }
}
}
