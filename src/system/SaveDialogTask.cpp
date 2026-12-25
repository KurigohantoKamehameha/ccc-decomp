#include "game/save_dialog_task.h"
#include "game/gfx_funcs.h"
#include "game/mem_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/save_dialog.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_dialog_task_globals.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task_funcs.h"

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

void SaveDialogTask_Update(void *task)
{
    void *dialog;
    if (((SaveDialogTask *)task)->locked != 0) {
        dialog = ((SaveDialogTask *)task)->dialog;
        SaveDialog_Finish((SaveDialog *)dialog);
        if (((SaveDialogTask *)task)->busy == 0) {
            SaveDialogTask_End(task);
            if ((SaveDialog_GetResult((SaveDialog *)dialog, 1) == 2) &&
                ((*((int *)(((signed char *)task) + 0x620))) == 1)) {
                SaveDialogTask_Request((SaveDialogTask *)task, ((SaveDialogTask *)task)->mode);
            }
        }
    }
}

void SaveDialogTask_Request(SaveDialogTask *saveDialogTask, int mode)
{
    if (!saveDialogTask->locked && !saveDialogTask->busy && !SystemDialog_IsBusy((SystemDialog *)g_SystemDialog)) {
        int ok;
        switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
            ok = 1;
            break;
        default:
            ok = 0;
            break;
        }
        if (ok) {
            SaveDialogTask_Start(saveDialogTask, mode);
            saveDialogTask->mode = mode;
        }
    }
}

void SaveDialogTask_End(void *taskArg)
{
    SaveDialogTask *task = (SaveDialogTask *)taskArg;
    int new_var;
    int new_var3;
    new_var3 = 0x1;
    new_var = 0x0 ^ 0;
    task->locked = 0;
    Pad_SetEnabled((PadRepeat *)&g_Pad, new_var3, new_var);
}

int SaveDialogTask_ReturnFalse(void)
{
    return 0;
}
