#include "game/save_dialog.h"

extern "C" int SaveDialog_GetResult(SaveDialog *a, bool raw)
{
    int m;
    if (raw) {
        m = a->result;
    } else {
        m = a->result == 2 ? a->cancelResult : a->result;
    }
    return m;
}
