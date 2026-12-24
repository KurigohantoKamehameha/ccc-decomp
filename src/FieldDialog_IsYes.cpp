#include "game/field_dialog.h"

extern "C" int FieldDialog_IsYes(FieldDialog *p0)
{
    if (p0->choice != 0) {
        return 0;
    }
    return 0x1;
}
