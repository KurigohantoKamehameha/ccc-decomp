#include "game/layout_funcs.h"
#include "game/popup_dialog.h"
extern "C" void Layout_Dtor(Layout *, int);
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Mem_Free(void *);

extern "C" void PopupDialog_Dtor(PopupDialog *dialog, int flags)
{
    if (!dialog)
        return;
    Layout_Dtor(&dialog->indicator, 2);
    Layout_Delete(&dialog->layout, 2);
    FileBuf_Dtor(dialog, 2);
    if (flags & 1)
        Mem_Free(dialog);
}
