#include "game/field_dialog.h"

extern "C" void PopupDialog_SetText(void *);

extern "C" void FieldDialog_SetText(FieldDialog *fieldDialog, int arg1, int arg2)
{
    PopupDialog_SetText(fieldDialog->popup);
}
