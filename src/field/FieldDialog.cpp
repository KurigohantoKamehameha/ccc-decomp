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
#include "game/game_flags.h"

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

void FieldDialog_Open(FieldDialog *fieldDialog, int text, int noPause, int mode)
{
    PopupDialog_SetNoPause((PopupDialog *)fieldDialog->popup, noPause);
    PopupDialog_SetMode((PopupDialog *)fieldDialog->popup, mode);
    PopupDialog_SetText((PopupDialog *)fieldDialog->popup, (const char *)text, 0);
    fieldDialog->itemIcon = -1;
    fieldDialog->secondIcon = -1;
    g_GameState.flags = (g_GameState.flags | GAME_SCREEN_OPEN);
}

void FieldDialog_OpenItem(void *dialog, int text, int noPause, int mode)
{
    int itemType;
    PopupDialog *popup;

    popup = (PopupDialog *)((FieldDialog *)dialog)->popup;
    PopupDialog_SetNoPause(popup, noPause);
    PopupDialog_SetMode(popup, mode);
    PopupDialog_SetText(popup, (const char *)text, 0);
    itemType = Text_GetNumberVar(0);
    ((FieldDialog *)dialog)->itemIcon = Item_GetIconImage(itemType, Text_GetNumberVar(1));
    ((FieldDialog *)dialog)->secondIcon = -1;
    g_GameState.flags = (int)(g_GameState.flags | GAME_SCREEN_OPEN);
}

void FieldDialog_OpenMode3(int dialog, int text)
{
    PopupDialog_SetNoPause((PopupDialog *)((FieldDialog *)dialog)->popup, 0);
    PopupDialog_SetMode((PopupDialog *)((FieldDialog *)dialog)->popup, 0x3);
    PopupDialog_SetText((PopupDialog *)((FieldDialog *)dialog)->popup, (const char *)text, 0);
    g_GameState.flags = (g_GameState.flags | GAME_SCREEN_OPEN);
}

void FieldDialog_OpenMode4(int dialog, int text)
{
    PopupDialog_SetNoPause((PopupDialog *)((FieldDialog *)dialog)->popup, 0);
    PopupDialog_SetMode((PopupDialog *)((FieldDialog *)dialog)->popup, 0x4);
    PopupDialog_SetText((PopupDialog *)((FieldDialog *)dialog)->popup, (const char *)text, 0);
    g_GameState.flags = (g_GameState.flags | GAME_SCREEN_OPEN);
}

void FieldDialog_OpenMode5(int dialog, int text1, int text2)
{
    PopupDialog_SetNoPause((PopupDialog *)((FieldDialog *)dialog)->popup, 0);
    PopupDialog_SetMode((PopupDialog *)((FieldDialog *)dialog)->popup, 0x5);
    PopupDialog_SetText((PopupDialog *)((FieldDialog *)dialog)->popup, (const char *)text1, 0);
    PopupDialog_SetText((PopupDialog *)((FieldDialog *)dialog)->popup, (const char *)text2, 0x1);
    g_GameState.flags = (g_GameState.flags | GAME_SCREEN_OPEN);
}

void FieldDialog_OpenMode6(int dialog, int text1, int text2)
{
    PopupDialog_SetNoPause((PopupDialog *)((FieldDialog *)dialog)->popup, 0);
    PopupDialog_SetMode((PopupDialog *)((FieldDialog *)dialog)->popup, 0x6);
    PopupDialog_SetText((PopupDialog *)((FieldDialog *)dialog)->popup, (const char *)text1, 0);
    PopupDialog_SetText((PopupDialog *)((FieldDialog *)dialog)->popup, (const char *)text2, 0x1);
    g_GameState.flags = (g_GameState.flags | GAME_SCREEN_OPEN);
}

int FieldDialog_IsYes(FieldDialog *fieldDialog)
{
    if (fieldDialog->choice != 0) {
        return 0;
    }
    return 0x1;
}

void FieldDialog_SetText(FieldDialog *fieldDialog, int text, int index)
{
    PopupDialog_SetText((PopupDialog *)fieldDialog->popup, (const char *)text, index);
}

void *FieldDialog_Ctor(FieldDialog *fieldDialog)
{
    Task_Ctor((Task *)fieldDialog, 0);
    fieldDialog->vtable = (int *)&FieldDialog_vtable;
    PopupDialog_Ctor((PopupDialog *)fieldDialog->popup);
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
