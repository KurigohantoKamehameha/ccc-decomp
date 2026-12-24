#include "game/save_dialog.h"
#include "game/funcs.h"
#include "game/save_dialog_task.h"
extern "C" char SaveDialogTask_vtable[1];
extern "C" void SaveDialog_Dtor(SaveDialog *, int);

extern "C" void SaveDialogTask_Dtor(SaveDialogTask *saveDialogTask, int flag)
{
    if (saveDialogTask) {
        saveDialogTask->vtable = SaveDialogTask_vtable;
        SaveDialog_Dtor(((SaveDialog *)&saveDialogTask->dialog), 2);
        Task_Dtor(saveDialogTask, 0);
        if (flag & 1)
            Mem_Free(saveDialogTask);
    }
}
