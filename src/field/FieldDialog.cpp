#include "game/field_dialog.h"
#include "game/field_dialog_funcs.h"
#include "game/field_dialog_globals.h"
#include "game/item_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/save.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/text_funcs.h"

bool FieldDialog_Create(void)
{
    if (!g_FieldDialog) {
        struct FieldDialog *dialog = 0;
        struct FieldDialog *p = (struct FieldDialog *)Mem_New(0x180);
        if (p) {
            FieldDialog_Ctor(p);
            dialog = p;
        }
        g_FieldDialog = dialog;
    }
    return g_FieldDialog != 0;
}

void FieldDialog_Destroy(void)
{
    if (((Task *)g_FieldDialog)) {
        delete ((Task *)g_FieldDialog);
        g_FieldDialog = 0;
    }
}

int FieldDialog_Get(void)
{
    return (int)g_FieldDialog;
}

void FieldDialog_Update(FieldDialog *fieldDialog)
{
    PopupDialog_Update((SvtSelect *)fieldDialog->popup);
}

void FieldDialog_Draw(FieldDialog *fieldDialog)
{
    PopupDialog_Draw((PopupDialog *)fieldDialog->popup);
}

void FieldDialog_Open(FieldDialog *fieldDialog, int p1, int p2, int p3)
{
    PopupDialog_SetNoPause((PopupDialog *)((char *)fieldDialog + 80), p2);
    PopupDialog_SetMode((PopupDialog *)((char *)fieldDialog + 80), p3);
    PopupDialog_SetText((PopupDialog *)((char *)fieldDialog + 80), (const char *)p1, 0);
    fieldDialog->f168 = -1;
    fieldDialog->f16C = -1;
    g_GameState.flags = (g_GameState.flags | 0x100000);
}

void FieldDialog_OpenItem(void *arg0, int arg1, int arg2, int arg3)
{
    int temp_s1;
    int temp_s3;

    temp_s3 = (int)(void *)((signed char *)arg0 + 0x50);
    PopupDialog_SetNoPause((PopupDialog *)temp_s3, arg2);
    PopupDialog_SetMode((PopupDialog *)temp_s3, arg3);
    PopupDialog_SetText((PopupDialog *)temp_s3, (const char *)arg1, 0);
    temp_s1 = Text_GetNumberVar(0);
    (*(int *)((char *)arg0 + 0x168)) = Item_GetIconImage(temp_s1, Text_GetNumberVar(1));
    (*(int *)((char *)arg0 + 0x16C)) = -1;
    g_GameState.flags = (int)(g_GameState.flags | 0x100000);
}

void FieldDialog_OpenMode3(int p0, int p1)
{
    PopupDialog_SetNoPause((PopupDialog *)(p0 + 80), 0);
    PopupDialog_SetMode((PopupDialog *)(p0 + 80), 0x3);
    PopupDialog_SetText((PopupDialog *)(p0 + 80), (const char *)p1, 0);
    g_GameState.flags = (g_GameState.flags | 0x100000);
}

void FieldDialog_OpenMode4(int p0, int p1)
{
    PopupDialog_SetNoPause((PopupDialog *)(p0 + 80), 0);
    PopupDialog_SetMode((PopupDialog *)(p0 + 80), 0x4);
    PopupDialog_SetText((PopupDialog *)(p0 + 80), (const char *)p1, 0);
    g_GameState.flags = (g_GameState.flags | 0x100000);
}

void FieldDialog_OpenMode5(int p0, int p1, int p2)
{
    PopupDialog_SetNoPause((PopupDialog *)(p0 + 80), 0);
    PopupDialog_SetMode((PopupDialog *)(p0 + 80), 0x5);
    PopupDialog_SetText((PopupDialog *)(p0 + 80), (const char *)p1, 0);
    PopupDialog_SetText((PopupDialog *)(p0 + 80), (const char *)p2, 0x1);
    g_GameState.flags = (g_GameState.flags | 0x100000);
}

void FieldDialog_OpenMode6(int p0, int p1, int p2)
{
    PopupDialog_SetNoPause((PopupDialog *)(p0 + 80), 0);
    PopupDialog_SetMode((PopupDialog *)(p0 + 80), 0x6);
    PopupDialog_SetText((PopupDialog *)(p0 + 80), (const char *)p1, 0);
    PopupDialog_SetText((PopupDialog *)(p0 + 80), (const char *)p2, 0x1);
    g_GameState.flags = (g_GameState.flags | 0x100000);
}

int FieldDialog_IsYes(FieldDialog *fieldDialog)
{
    if (fieldDialog->choice != 0) {
        return 0;
    }
    return 0x1;
}

void FieldDialog_SetText(FieldDialog *fieldDialog, int arg1, int arg2)
{
    PopupDialog_SetText((PopupDialog *)fieldDialog->popup, (const char *)arg1, arg2);
}

void *FieldDialog_Ctor(FieldDialog *fieldDialog)
{
    Task_Ctor((Task *)fieldDialog, 0);
    (*(int **)((char *)fieldDialog + 0x44)) = (int *)&FieldDialog_vtable;
    PopupDialog_Ctor((PopupDialog *)(void *)((signed char *)fieldDialog + 0x50));
    Task_AddChild((Task *)g_RootTask, (Task *)fieldDialog);
    Task_SetPriority((Task *)fieldDialog, 4);
    return fieldDialog;
}

void FieldDialog_Dtor(FieldDialog *fieldDialog, int flag)
{
    if (fieldDialog) {
        fieldDialog->vtable = FieldDialog_vtable;
        fieldDialog->done = 1;
        PopupDialog_Dtor((PopupDialog *)fieldDialog->popup, 2);
        Task_Dtor((Task *)fieldDialog, 0);
        if (flag & 1)
            Mem_Free(fieldDialog);
    }
}
