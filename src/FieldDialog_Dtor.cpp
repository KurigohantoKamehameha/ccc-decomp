#include "game/funcs.h"
#include "game/field_dialog.h"
extern "C" char FieldDialog_vtable[1];
extern "C" void PopupDialog_Dtor(void *, int);

extern "C" void FieldDialog_Dtor(FieldDialog *fieldDialog, int flag)
{
    if (fieldDialog) {
        fieldDialog->vtable = FieldDialog_vtable;
        fieldDialog->done = 1;
        PopupDialog_Dtor(fieldDialog->popup, 2);
        Task_Dtor(fieldDialog, 0);
        if (flag & 1)
            Mem_Free(fieldDialog);
    }
}
