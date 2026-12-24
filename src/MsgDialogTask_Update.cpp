#include "game/msg_dialog_task.h"
#include "game/funcs.h"
extern "C" void MsgDialogTask_End(MsgDialogTask *);

extern "C" void MsgDialogTask_Update(MsgDialogTask *msgDialogTask)
{
    if (msgDialogTask->busy) {
        MsgDialog_Finish(&msgDialogTask->dialog);
        if (!msgDialogTask->dialog.active)
            MsgDialogTask_End(msgDialogTask);
    }
}
