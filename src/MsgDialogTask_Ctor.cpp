#include "game/funcs.h"
#include "game/msg_dialog_task.h"
#include "game/msg_dialog_task_funcs.h"

struct M {
    unsigned char b0, b1;
    char p[2];
};

extern "C" char MsgDialogTask_vtable[];
extern "C" void MsgDialog_Ctor(M *);

MsgDialogTask *MsgDialogTask_Ctor(MsgDialogTask *msgDialogTask)
{
    Task_Ctor(msgDialogTask, 0);
    msgDialogTask->vtable = MsgDialogTask_vtable;
    MsgDialog_Ctor(((M *)&msgDialogTask->dialog));
    msgDialogTask->busy = 0;
    return msgDialogTask;
}
