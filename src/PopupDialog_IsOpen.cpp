#include "game/popup_dialog.h"
#include "game/popup_dialog_funcs.h"

int PopupDialog_IsOpen(PopupDialog *dialog)
{
    return (dialog->state != 0);
}
