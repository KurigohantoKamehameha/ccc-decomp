#include "game/field_dialog.h"

extern "C" int FieldDialog_IsYes(FieldDialog *fieldDialog)
{
    if (fieldDialog->choice != 0) {
        return 0;
    }
    return 0x1;
}
