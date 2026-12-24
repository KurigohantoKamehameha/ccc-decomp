#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/field_dialog_globals.h"

void FieldDialog_Dtor(FieldDialog *fieldDialog, int flag)
{
    if (fieldDialog) {
        fieldDialog->vtable = FieldDialog_vtable;
        fieldDialog->done = 1;
        PopupDialog_Dtor((PopupDialog *)fieldDialog->popup, 2);
        Task_Dtor((Task *)fieldDialog, 0);
        if (flag & 1)
            Mem_Free(fieldDialog);
    }
}
