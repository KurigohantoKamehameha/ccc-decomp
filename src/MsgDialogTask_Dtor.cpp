#include "game/msg_dialog.h"
#include "game/funcs.h"
#include "game/msg_dialog_task.h"
extern "C" char MsgDialogTask_vtable[];
extern "C" void MsgDialog_Dtor(MsgDialog *, int);

extern "C" void MsgDialogTask_Dtor(MsgDialogTask *msgDialogTask, int flag)
{
    if (msgDialogTask) {
        msgDialogTask->vtable = MsgDialogTask_vtable;
        MsgDialog_Dtor(&msgDialogTask->dialog, 2);
        Task_Dtor(msgDialogTask, 0);
        if (flag & 1)
            Mem_Free(msgDialogTask);
    }
}
