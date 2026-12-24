#include "game/msg_dialog_task.h"
#include "game/system_dialog.h"
typedef struct S_List_Init_p0 { int f0; int f4; signed char pad8[0x8]; int f10; unsigned char f14; unsigned char f15; signed char pad16[0xE]; unsigned char f24; unsigned char f25; signed char pad26[0x2]; int f28; signed char pad2C[0x8]; unsigned char f34; unsigned char f35; signed char pad36[0x2]; int f38; int f3C; int f40; int f44; } S_List_Init_p0;
typedef struct S_List_PushBack_p0 { signed char pad0[0x4]; int f4; signed char pad8[0xD]; unsigned char f15; signed char pad16[0x12]; int f28; } S_List_PushBack_p0;


extern S_List_PushBack_p0 *g_RootTask;
extern SystemDialog *g_SystemDialog;
extern int SystemDialog_vtable;

int SystemDialog_Ctor(SystemDialog *p0) {
    MsgDialogTask *temp_v0;
    MsgDialogTask *temp_v0_2;
    MsgDialogTask *var_s1;
    MsgDialogTask *var_s3;

    Task_Ctor((S_List_Init_p0 *) p0, 0);
    p0->vtable = (int) &SystemDialog_vtable;
    g_SystemDialog = p0;
    Task_AddChild(g_RootTask, (MsgDialogTask *) p0);
    var_s1 = 0;
    temp_v0 = Mem_New(0x694U);
    if (temp_v0 != 0) {
        SaveDialogTask_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    p0->saveDialog = (int) var_s1;
    Task_AddChild((S_List_PushBack_p0 *) g_SystemDialog, var_s1);
    var_s3 = 0;
    temp_v0_2 = Mem_New(0x318U);
    if (temp_v0_2 != 0) {
        MsgDialogTask_Ctor(temp_v0_2);
        var_s3 = temp_v0_2;
    }
    p0->msgDialog = (int) var_s3;
    Task_AddChild((S_List_PushBack_p0 *) g_SystemDialog, var_s3);
    return (int) p0;
}
