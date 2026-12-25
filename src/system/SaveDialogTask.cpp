#include "game/save_dialog_task.h"
#include "game/gfx_funcs.h"
#include "game/mem_funcs.h"
#include "game/pad.h"
#include "game/save_dialog.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_dialog_task_globals.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task_funcs.h"

extern "C" {
extern int D_08A29AB0;
void Pad_SetEnabled(void *, int, int);
}

void *SaveDialogTask_Ctor(void *task)
{
    Task_Ctor((Task *)task, 0);
    (*(int **)((char *)task + 0x44)) = (int *)&SaveDialogTask_vtable;
    SaveDialog_Ctor((SaveDialog *)(void *)((signed char *)task + 0x48));
    (*(signed char *)((char *)task + 0x690)) = 0;
    (*(int *)((char *)task + 0x68C)) = -1;
    return task;
}

void SaveDialogTask_Dtor(SaveDialogTask *saveDialogTask, int flag)
{
    if (saveDialogTask) {
        saveDialogTask->vtable = SaveDialogTask_vtable;
        SaveDialog_Dtor(((SaveDialog *)&saveDialogTask->dialog), 2);
        Task_Dtor((Task *)saveDialogTask, 0);
        if (flag & 1)
            Mem_Free(saveDialogTask);
    }
}

void SaveDialogTask_Update(void *task)
{
    void *dialog;
    if ((*((unsigned char *)(((signed char *)task) + 0x690))) != 0) {
        dialog = (void *)(((signed char *)task) + 0x48);
        SaveDialog_Finish((SaveDialog *)dialog);
        if ((*((unsigned char *)(((signed char *)task) + 0x50))) == 0) {
            SaveDialogTask_End(task);
            if ((SaveDialog_GetResult((SaveDialog *)dialog, 1) == 2) &&
                ((*((int *)(((signed char *)task) + 0x620))) == 1)) {
                SaveDialogTask_Request((SaveDialogTask *)task, *((int *)(((signed char *)task) + 0x68C)));
            }
        }
    }
}

void SaveDialogTask_Draw(int task)
{
    if (*(unsigned char *)(task + 0x690) != '\0') {
        Gfx_DrawPoly((TexColorVertex *)&D_08A29AB0, 0, 0, 0xffffffff, 2, 0, 0.0, 0.0);
    }
}

void SaveDialogTask_Request(SaveDialogTask *saveDialogTask, int mode)
{
    if (!saveDialogTask->locked && !saveDialogTask->busy && !SystemDialog_IsBusy((SystemDialog *)g_SystemDialog)) {
        int ok;
        switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
            ok = 1;
            break;
        default:
            ok = 0;
            break;
        }
        if (ok) {
            SaveDialogTask_Start(saveDialogTask, mode);
            saveDialogTask->mode = mode;
        }
    }
}

void SaveDialogTask_Start(SaveDialogTask *saveDialogTask, int mode)
{
    unsigned char new_var2;
    int new_var;
    new_var = 0;
    if (SaveDialog_Start((SaveDialog *)(void *)(((signed char *)saveDialogTask) + 0x48), mode) != new_var) {
        *((signed char *)(((signed char *)saveDialogTask) + 0x690)) = 1;
        Pad_SetEnabled(&g_Pad, new_var2 = new_var, new_var);
    }
}

int SaveDialogTask_ReturnFalse(void)
{
    return 0;
}
