#include "game/funcs.h"
#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"

void FieldDialog_Draw(FieldDialog *fieldDialog)
{
    PopupDialog_Draw(fieldDialog->popup);
}
