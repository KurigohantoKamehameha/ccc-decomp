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

typedef struct MsgParam {
    int f0[0xA7];
} MsgParam;

extern "C" {
void MsgDialogTask_Start(MsgDialogTask *, MsgParam);
}

void MsgDialogTask_Request(MsgDialogTask *obj, MsgParam p)
{
    if (obj->busy == 0 && obj->dialog.active == 0 && SystemDialog_IsBusy((SystemDialog *)g_SystemDialog) == 0) {
        MsgDialogTask_Start(obj, p);
    }
}

static inline unsigned char Ready(MsgDialog *m)
{
    return m->active && m->finished;
}

void MsgDialogTask_UpdateDialog(MsgDialogTask *msgDialogTask)
{
    if (msgDialogTask->busy && Ready(&msgDialogTask->dialog))
        MsgDialog_Update(&msgDialogTask->dialog);
}

extern void MsgDialogTask_End(MsgDialogTask *msgDialogTask)
{
    MsgDialogTask *new_var3;
    int new_var2;
    char (*new_var)[1];
    unsigned char new_var4;
    new_var3 = msgDialogTask;
    new_var3->busy = 0;
    new_var4 = 0x1;
    new_var = (char (*)[1]) & g_Pad;
    new_var2 = 0x0;
    Pad_SetEnabled((PadRepeat *)new_var, new_var4, new_var2);
}

int MsgDialogTask_ReturnFalse(void)
{
    return 0;
}
