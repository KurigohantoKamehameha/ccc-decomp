#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"
#include "game/popup_dialog_funcs.h"

void FieldDialog_Update(FieldDialog *fieldDialog)
{
    PopupDialog_Update((SvtSelect *)fieldDialog->popup);
}
