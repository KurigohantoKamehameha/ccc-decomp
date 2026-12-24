#include "game/funcs.h"
#include "game/field_dialog.h"

extern "C" void FieldDialog_Draw(FieldDialog *s)
{
    PopupDialog_Draw(s->popup);
}
