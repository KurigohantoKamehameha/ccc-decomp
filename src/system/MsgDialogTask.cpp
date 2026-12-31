#include "game/ref.h"
#include "game/msg_dialog_task.h"
#include "game/mem_funcs.h"
#include "game/msg_dialog.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_task_funcs.h"
#include "game/msg_dialog_task_globals.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task_funcs.h"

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

void MsgDialogTask_Update(MsgDialogTask *msgDialogTask)
{
    if (msgDialogTask->busy) {
        MsgDialog_Finish(&msgDialogTask->dialog);
        if (!msgDialogTask->dialog.active)
            MsgDialogTask_End(msgDialogTask);
    }
}

void MsgDialogTask_Draw(void)
{
}

void MsgDialogTask_Request(MsgDialogTask *task, MsgDialogInfo params)
{
    if (task->busy == 0 && task->dialog.active == 0 && SystemDialog_IsBusy((SystemDialog *)g_SystemDialog) == 0) {
        MsgDialogTask_Start(task, params);
    }
}

static inline unsigned char Ready(MsgDialog *dialog)
{
    return dialog->active && dialog->finished;
}

void MsgDialogTask_UpdateDialog(MsgDialogTask *msgDialogTask)
{
    if (msgDialogTask->busy && Ready(&msgDialogTask->dialog))
        MsgDialog_Update(&msgDialogTask->dialog);
}

void MsgDialogTask_End(MsgDialogTask *msgDialogTask)
{
    MsgDialogTask *task;
    int arg;
    char (*pad)[1];
    unsigned char enable;
    task = msgDialogTask;
    task->busy = 0;
    enable = 0x1;
    pad = (char (*)[1]) & g_Pad;
    arg = 0x0;
    Pad_SetEnabled((PadRepeat *)pad, enable, arg);
}

int MsgDialogTask_ReturnFalse(void)
{
    return 0;
}

void MsgDialogTask_Start(MsgDialogTask *task, MsgDialogInfo params)
{
    if (MsgDialog_Start(&task->dialog, params) != 0) {
        int z1 = 0;
        int z2 = 0;
        task->busy = 1;
        Pad_SetEnabled((PadRepeat *)&g_Pad, z1, z2);
    }
}
