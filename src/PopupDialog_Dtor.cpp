#include "game/layout_funcs.h"

struct PopupDialog {
    char pad0[0x10];
    Layout layout;
    Layout icons;
};
extern "C" void Layout_Dtor(Layout *, int);
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void PopupDialog_Dtor(PopupDialog *s, int flags)
{
    if (!s)
        return;
    Layout_Dtor(&s->icons, 2);
    Layout_Delete(&s->layout, 2);
    FileBuf_Dtor(s, 2);
    if (flags & 1)
        Mem_Free(s);
}
