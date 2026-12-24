#include "game/save_dialog_task.h"
#include "game/save_dialog_task_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"

extern "C" {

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
}
