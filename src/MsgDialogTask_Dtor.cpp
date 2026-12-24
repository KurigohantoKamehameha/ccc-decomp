#include "game/msg_dialog.h"
#include "game/msg_dialog_task.h"
#include "game/mem_funcs.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_task_funcs.h"
#include "game/task_funcs.h"
#include "game/msg_dialog_task_globals.h"

void MsgDialogTask_Dtor(MsgDialogTask *msgDialogTask, int flag)
{
    if (msgDialogTask) {
        msgDialogTask->vtable = MsgDialogTask_vtable;
        MsgDialog_Dtor(&msgDialogTask->dialog, 2);
        Task_Dtor((Task *)msgDialogTask, 0);
        if (flag & 1)
            Mem_Free(msgDialogTask);
    }
}
