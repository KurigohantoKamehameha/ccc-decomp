#include "game/msg_dialog_task.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_task_funcs.h"

static inline unsigned char Ready(MsgDialog *m)
{
    return m->active && m->finished;
}

void MsgDialogTask_UpdateDialog(MsgDialogTask *msgDialogTask)
{
    if (msgDialogTask->busy && Ready(&msgDialogTask->dialog))
        MsgDialog_Update(&msgDialogTask->dialog);
}
