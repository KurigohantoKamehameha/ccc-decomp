#include "game/field_dialog.h"

extern "C" void PopupDialog_Update(void *);

extern "C" void FieldDialog_Update(FieldDialog *s)
{
    PopupDialog_Update(s->popup);
}
