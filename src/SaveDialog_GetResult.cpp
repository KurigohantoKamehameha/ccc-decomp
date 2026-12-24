#include "game/save_dialog.h"

extern "C" int SaveDialog_GetResult(SaveDialog *saveDialog, bool raw)
{
    int m;
    if (raw) {
        m = saveDialog->result;
    } else {
        m = saveDialog->result == 2 ? saveDialog->cancelResult : saveDialog->result;
    }
    return m;
}
