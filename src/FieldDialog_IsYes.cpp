#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"

int FieldDialog_IsYes(FieldDialog *fieldDialog)
{
    if (fieldDialog->choice != 0) {
        return 0;
    }
    return 0x1;
}
