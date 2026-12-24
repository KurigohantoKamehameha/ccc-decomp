#include "game/popup_dialog.h"

extern "C" void PopupDialog_SetState(PopupDialog *dialog, int x)
{
    dialog->state = x;
}
