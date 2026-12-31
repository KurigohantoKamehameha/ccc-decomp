#include "game/ref.h"
#include "game/addr.h"
#include "game/system_dialog.h"
#include "game/mem_funcs.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_globals.h"
#include "game/msg_dialog_task.h"
#include "game/msg_dialog_task_funcs.h"
#include "game/save_dialog_task.h"
#include "game/save_dialog_task_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

Addr SystemDialog_Ctor(SystemDialog *systemDialog)
{
    SaveDialogTask *saveMem;
    MsgDialogTask *msgMem;
    SaveDialogTask *saveDialog;
    MsgDialogTask *msgDialog;

    Task_Ctor((Task *)systemDialog, 0);
    systemDialog->vtable = &SystemDialog_vtable;
    g_SystemDialog = systemDialog;
    Task_AddChild(g_RootTask, (Task *)((MsgDialogTask *)systemDialog));
    saveDialog = 0;
    saveMem = (SaveDialogTask *)Mem_New(0x694U);
    if (saveMem != 0) {
        SaveDialogTask_Ctor(saveMem);
        saveDialog = saveMem;
    }
    systemDialog->saveDialog = saveDialog;
    Task_AddChild((Task *)g_SystemDialog, (Task *)saveDialog);
    msgDialog = 0;
    msgMem = (MsgDialogTask *)Mem_New(0x318U);
    if (msgMem != 0) {
        MsgDialogTask_Ctor(msgMem);
        msgDialog = msgMem;
    }
    systemDialog->msgDialog = msgDialog;
    Task_AddChild((Task *)g_SystemDialog, (Task *)msgDialog);
    return (Addr)systemDialog;
}

void SystemDialog_Dtor(SystemDialog *systemDialog, int flag)
{
    if (systemDialog) {
        systemDialog->vtable = (void *)SystemDialog_vtable;
        g_SystemDialog = 0;
        systemDialog->saveDialog = 0;
        systemDialog->msgDialog = (void *)0;
        Task_Dtor((Task *)systemDialog, 0);
        if (flag & 1)
            Mem_Free(systemDialog);
    }
}

void SystemDialog_Update(void)
{
}

void SystemDialog_Draw(void)
{
}

void SystemDialog_UpdateDialogs(SystemDialog *systemDialog)
{
    SaveDialogTask_UpdateDialog(systemDialog->saveDialog);
    MsgDialogTask_UpdateDialog((MsgDialogTask *)systemDialog->msgDialog);
}

typedef struct Data {
    int w[0xB1];
} Data;

typedef struct Req {
    unsigned char a, b;
    Data d;
    REF(char) vt;
} Req;

typedef struct Src {
    char pad[0x48];
    unsigned char a, b;
    Data d;
} Src;

int SystemDialog_IsBusy(SystemDialog *systemDialog)
{
    Req req;
    int result = 0;
    int active;
    if (systemDialog->saveDialog->dialog.active)
        result = 1;
    Src *source = ((Src *)systemDialog->msgDialog);
    req.vt = MsgDialog_vtable;
    req.a = source->a;
    req.b = source->b;
    req.d = source->d;
    active = req.a;
    MsgDialog_Dtor((MsgDialog *)&req, 2);
    if (active)
        result = 1;
    return result;
}

int SystemDialog_ReturnFalse(void)
{
    return 0;
}
