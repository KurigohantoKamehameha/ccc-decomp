#include "game/popup_dialog.h"

extern "C" void PopupDialog_SetNoPause(PopupDialog *dialog, int x)
{
    dialog->noPause = x;
}
