#include "game/layout_funcs.h"
#include "game/popup_dialog.h"
extern "C" void Layout_Dtor(Layout *, int);
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void PopupDialog_Dtor(PopupDialog *s, int flags)
{
    if (!s)
        return;
    Layout_Dtor(&s->indicator, 2);
    Layout_Delete(&s->layout, 2);
    FileBuf_Dtor(s, 2);
    if (flags & 1)
        Mem_Free(s);
}
