#include "game/save_dialog.h"
#include "game/save_dialog_funcs.h"

int SaveDialog_GetResult(SaveDialog *saveDialog, bool raw)
{
    int m;
    if (raw) {
        m = saveDialog->result;
    } else {
        m = saveDialog->result == 2 ? saveDialog->cancelResult : saveDialog->result;
    }
    return m;
}
