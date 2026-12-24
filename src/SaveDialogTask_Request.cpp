#include "game/save_dialog_task.h"

extern "C" {
extern void *g_SystemDialog;
int SystemDialog_IsBusy(void *);
void SaveDialogTask_Start(SaveDialogTask *, int);

void SaveDialogTask_Request(SaveDialogTask *saveDialogTask, int mode)
{
    if (!saveDialogTask->locked && !saveDialogTask->busy && !SystemDialog_IsBusy(g_SystemDialog)) {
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
