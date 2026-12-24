#include "game/popup_dialog.h"
#include "game/layout_funcs.h"
#include "game/popup_dialog_funcs.h"

int PopupDialog_Close(PopupDialog *dialog)
{
    int result = Layout_Release(&dialog->layout);
    dialog->state = 0;
    return result;
}
