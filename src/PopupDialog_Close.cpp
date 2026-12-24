#include "game/funcs.h"
#include "game/popup_dialog.h"

extern "C" int PopupDialog_Close(PopupDialog *dialog)
{
    int result = Layout_Release(((char *)&dialog->layout));
    dialog->state = 0;
    return result;
}
