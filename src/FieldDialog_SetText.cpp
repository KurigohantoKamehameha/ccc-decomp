#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"

extern "C" void PopupDialog_SetText(void *);

void FieldDialog_SetText(FieldDialog *fieldDialog, int arg1, int arg2)
{
    PopupDialog_SetText(fieldDialog->popup);
}
