#include "game/msg_dialog_task.h"
#include "game/msg_dialog_task_funcs.h"
#include "game/msg_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/msg_dialog_task_globals.h"

struct M {
    unsigned char b0, b1;
    char p[2];
};

MsgDialogTask *MsgDialogTask_Ctor(MsgDialogTask *msgDialogTask)
{
    Task_Ctor((Task *)msgDialogTask, 0);
    msgDialogTask->vtable = MsgDialogTask_vtable;
    MsgDialog_Ctor(((M *)&msgDialogTask->dialog));
    msgDialogTask->busy = 0;
    return msgDialogTask;
}
