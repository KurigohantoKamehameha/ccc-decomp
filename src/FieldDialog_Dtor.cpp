#include "game/funcs.h"
#include "game/field_dialog.h"
extern "C" char FieldDialog_vtable[1];
extern "C" void PopupDialog_Dtor(void *, int);

extern "C" void FieldDialog_Dtor(FieldDialog *o, int flag)
{
    if (o) {
        o->vtable = FieldDialog_vtable;
        o->done = 1;
        PopupDialog_Dtor(o->popup, 2);
        Task_Dtor(o, 0);
        if (flag & 1)
            Mem_Free(o);
    }
}
