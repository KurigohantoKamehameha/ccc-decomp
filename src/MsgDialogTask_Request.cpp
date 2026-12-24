#include "game/msg_dialog_task.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"

extern "C" {
typedef struct MsgParam {
    int f0[0xA7];
} MsgParam;

void MsgDialogTask_Start(MsgDialogTask *, MsgParam);

void MsgDialogTask_Request(MsgDialogTask *obj, MsgParam p)
{
    if (obj->busy == 0 && obj->dialog.active == 0 && SystemDialog_IsBusy((SystemDialog *)g_SystemDialog) == 0) {
        MsgDialogTask_Start(obj, p);
    }
}
}
