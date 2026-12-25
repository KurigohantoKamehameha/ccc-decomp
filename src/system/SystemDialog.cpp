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

int SystemDialog_Ctor(SystemDialog *p0)
{
    MsgDialogTask *temp_v0;
    MsgDialogTask *temp_v0_2;
    MsgDialogTask *var_s1;
    MsgDialogTask *var_s3;

    Task_Ctor((Task *)((S_List_Init_p0 *)p0), 0);
    p0->vtable = &SystemDialog_vtable;
    g_SystemDialog = p0;
    Task_AddChild(g_RootTask, (Task *)((MsgDialogTask *)p0));
    var_s1 = 0;
    temp_v0 = (MsgDialogTask *)Mem_New(0x694U);
    if (temp_v0 != 0) {
        SaveDialogTask_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    p0->saveDialog = var_s1;
    Task_AddChild((Task *)g_SystemDialog, (Task *)var_s1);
    var_s3 = 0;
    temp_v0_2 = (MsgDialogTask *)Mem_New(0x318U);
    if (temp_v0_2 != 0) {
        MsgDialogTask_Ctor(temp_v0_2);
        var_s3 = temp_v0_2;
    }
    p0->msgDialog = var_s3;
    Task_AddChild((Task *)g_SystemDialog, (Task *)var_s3);
    return (int)p0;
}

void SystemDialog_Dtor(SystemDialog *systemDialog, int f)
{
    if (systemDialog) {
        systemDialog->vtable = (void *)SystemDialog_vtable;
        g_SystemDialog = 0;
        systemDialog->saveDialog = (void *)0;
        systemDialog->msgDialog = (void *)0;
        Task_Dtor((Task *)systemDialog, 0);
        if (f & 1)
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
    Req q;
    int r = 0;
    int a;
    if (((SaveDialogTask *)systemDialog->saveDialog)->busy)
        r = 1;
    Src *source = ((Src *)systemDialog->msgDialog);
    q.vt = MsgDialog_vtable;
    q.a = source->a;
    q.b = source->b;
    q.d = source->d;
    a = q.a;
    MsgDialog_Dtor((MsgDialog *)&q, 2);
    if (a)
        r = 1;
    return r;
}

int SystemDialog_ReturnFalse(void)
{
    return 0;
}
