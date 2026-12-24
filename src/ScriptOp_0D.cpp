#include "game/script.h"
#include "game/save_dialog_task.h"
#include "game/system_dialog.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/script_op_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"

extern "C" {

int *ScriptOp_0D(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), 1);
        s->pc++;
        break;
    case 1:
        SaveDialogTask_Request(((SaveDialogTask *)g_SystemDialog->saveDialog), 0);
        s->pc++;
        break;
    case 2: {
        int v = SystemDialog_IsBusy(g_SystemDialog);
        s->res = v;
        s->res2 = v;
        s->pc++;
        break;
    }
    case 3:
        s->res = 0;
        s->res2 = 0;
        if (SaveDialog_GetResult((SaveDialog *)(((SaveDialogTask *)g_SystemDialog->saveDialog)->dialog), 0) == 0) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc++;
        break;
    }
    return s->pc;
}
}
