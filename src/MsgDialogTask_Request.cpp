#include "game/msg_dialog_task.h"

extern "C" {

typedef struct MsgParam {
    int f0[0xA7];
} MsgParam;

extern void *g_SystemDialog;
int SystemDialog_IsBusy(void *);
void MsgDialogTask_Start(MsgDialogTask *, MsgParam);

void MsgDialogTask_Request(MsgDialogTask *obj, MsgParam p)
{
    if (obj->busy == 0 && obj->dialog.active == 0 && SystemDialog_IsBusy(g_SystemDialog) == 0) {
        MsgDialogTask_Start(obj, p);
    }
}
}
