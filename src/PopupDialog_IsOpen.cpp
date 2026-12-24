#include "game/popup_dialog.h"

extern "C" int PopupDialog_IsOpen(PopupDialog *dialog)
{
    return (dialog->state != 0);
}
