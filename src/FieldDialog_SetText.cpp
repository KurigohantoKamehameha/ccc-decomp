#include "game/field_dialog.h"

extern "C" void PopupDialog_SetText(void *);

extern "C" void FieldDialog_SetText(FieldDialog *s)
{
    PopupDialog_SetText(s->popup);
}
