#include "game/save_dialog.h"

extern "C" int SaveDialog_GetMode(SaveDialog *a, bool raw)
{
    int m;
    if (raw) {
        m = a->utilityMode;
    } else {
        m = a->utilityMode == 2 ? a->f5D8 : a->utilityMode;
    }
    return m;
}
