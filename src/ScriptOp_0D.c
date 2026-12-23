#include "game/script.h"
#include "game/save_dialog_task.h"
#include "game/system_dialog.h"
extern SystemDialog *D_08A29B10;
void SaveDialogTask_Request(SaveDialogTask *s, int on);
int SystemDialog_IsBusy(SystemDialog *m);
int SaveDialog_GetMode(void *p, int a);
int *ScriptOp_0D(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        SaveDialogTask_Request(((SaveDialogTask *)D_08A29B10->saveDialog), 1);
        s->pc++;
        break;
    case 1:
        SaveDialogTask_Request(((SaveDialogTask *)D_08A29B10->saveDialog), 0);
        s->pc++;
        break;
    case 2: {
        int v = SystemDialog_IsBusy(D_08A29B10);
        s->res = v;
        s->res2 = v;
        s->pc++;
        break;
    }
    case 3:
        s->res = 0;
        s->res2 = 0;
        if (SaveDialog_GetMode(((SaveDialogTask *)D_08A29B10->saveDialog)->f48, 0) == 0) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc++;
        break;
    }
    return s->pc;
}
