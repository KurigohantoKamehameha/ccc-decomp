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

typedef struct S_List_Init_p0 {
    int f0;
    int f4;
    signed char pad8[0x8];
    int f10;
    unsigned char f14;
    unsigned char f15;
    signed char pad16[0xE];
    unsigned char f24;
    unsigned char f25;
    signed char pad26[0x2];
    int f28;
    signed char pad2C[0x8];
    unsigned char f34;
    unsigned char f35;
    signed char pad36[0x2];
    int f38;
    int f3C;
    int f40;
    int f44;
} S_List_Init_p0;

int SystemDialog_Ctor(SystemDialog *systemDialog)
{
    MsgDialogTask *saveMem;
    MsgDialogTask *msgMem;
    MsgDialogTask *saveDialog;
    MsgDialogTask *msgDialog;

    Task_Ctor((Task *)((S_List_Init_p0 *)systemDialog), 0);
    systemDialog->vtable = &SystemDialog_vtable;
    g_SystemDialog = systemDialog;
    Task_AddChild(g_RootTask, (Task *)((MsgDialogTask *)systemDialog));
    saveDialog = 0;
    saveMem = (MsgDialogTask *)Mem_New(0x694U);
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
    return (int)systemDialog;
}

void SystemDialog_Dtor(SystemDialog *systemDialog, int flag)
{
    if (systemDialog) {
        systemDialog->vtable = (void *)SystemDialog_vtable;
        g_SystemDialog = 0;
        systemDialog->saveDialog = (void *)0;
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
    char *vt;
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
    if (((SaveDialogTask *)systemDialog->saveDialog)->busy)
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
