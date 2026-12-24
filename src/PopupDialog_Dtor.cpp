#include "game/layout_funcs.h"
#include "game/popup_dialog.h"
#include "game/file_buf_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
extern "C" void Layout_Dtor(Layout *, int);

void PopupDialog_Dtor(PopupDialog *dialog, int flags)
{
    if (!dialog)
        return;
    Layout_Dtor(&dialog->indicator, 2);
    Layout_Delete(&dialog->layout, 2);
    FileBuf_Dtor((int)dialog, 2);
    if (flags & 1)
        Mem_Free(dialog);
}
