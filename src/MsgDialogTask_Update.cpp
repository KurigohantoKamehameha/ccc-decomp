#include "game/msg_dialog_task.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_task_funcs.h"

void MsgDialogTask_Update(MsgDialogTask *msgDialogTask)
{
    if (msgDialogTask->busy) {
        MsgDialog_Finish(&msgDialogTask->dialog);
        if (!msgDialogTask->dialog.active)
            MsgDialogTask_End(msgDialogTask);
    }
}
