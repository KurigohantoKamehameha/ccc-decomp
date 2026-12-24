#include "game/popup_dialog.h"
#include "game/popup_dialog_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void PopupDialog_SetLayer(PopupDialog *dialog, int arg1)
{
    int var_a1;

    var_a1 = arg1;
    if (var_a1 < 0) {
        var_a1 = 0;
    }
    dialog->layer = var_a1;
}

#ifdef __cplusplus
}
#endif
