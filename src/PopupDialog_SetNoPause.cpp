#include "game/popup_dialog.h"

extern "C" void PopupDialog_SetNoPause(PopupDialog *dialog, int noPause)
{
    dialog->noPause = noPause;
}
