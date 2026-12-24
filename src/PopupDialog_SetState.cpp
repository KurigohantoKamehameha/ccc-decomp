#include "game/popup_dialog.h"

extern "C" void PopupDialog_SetState(PopupDialog *dialog, int state)
{
    dialog->state = state;
}
