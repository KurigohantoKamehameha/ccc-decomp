#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"
#include "game/popup_dialog_funcs.h"

void FieldDialog_Draw(FieldDialog *fieldDialog)
{
    PopupDialog_Draw((PopupDialog *)fieldDialog->popup);
}
