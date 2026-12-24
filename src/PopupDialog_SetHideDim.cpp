#include "game/popup_dialog.h"

extern "C" void PopupDialog_SetHideDim(PopupDialog *dialog, unsigned char hideDim)
{
    dialog->hideDim = hideDim;
}
