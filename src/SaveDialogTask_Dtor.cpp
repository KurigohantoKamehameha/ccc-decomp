#include "game/save_dialog.h"
#include "game/save_dialog_task.h"
#include "game/mem_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/task_funcs.h"
#include "game/save_dialog_task_globals.h"

void SaveDialogTask_Dtor(SaveDialogTask *saveDialogTask, int flag)
{
    if (saveDialogTask) {
        saveDialogTask->vtable = SaveDialogTask_vtable;
        SaveDialog_Dtor(((SaveDialog *)&saveDialogTask->dialog), 2);
        Task_Dtor((Task *)saveDialogTask, 0);
        if (flag & 1)
            Mem_Free(saveDialogTask);
    }
}
