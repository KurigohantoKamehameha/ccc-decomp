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

void *SaveDialogTask_Ctor(void *taskPtr)
{
    SaveDialogTask *task = (SaveDialogTask *)taskPtr;
    Task_Ctor((Task *)task, 0);
    task->vtable = &SaveDialogTask_vtable;
    SaveDialog_Ctor((SaveDialog *)task->dialog);
    task->locked = 0;
    task->mode = -1;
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
    if (((SaveDialogTask *)task)->locked != 0) {
        dialog = ((SaveDialogTask *)task)->dialog;
        SaveDialog_Finish((SaveDialog *)dialog);
        if (((SaveDialogTask *)task)->busy == 0) {
            SaveDialogTask_End(task);
            if ((SaveDialog_GetResult((SaveDialog *)dialog, 1) == 2) &&
                ((*((int *)(((signed char *)task) + 0x620))) == 1)) {
                SaveDialogTask_Request((SaveDialogTask *)task, ((SaveDialogTask *)task)->mode);
            }
        }
    }
}

void SaveDialogTask_Draw(int task)
{
    if (((SaveDialogTask *)task)->locked != 0) {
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
    unsigned char off;
    int zero = 0;
    if (SaveDialog_Start((SaveDialog *)saveDialogTask->dialog, mode) != zero) {
        saveDialogTask->locked = 1;
        Pad_SetEnabled(&g_Pad, off = zero, zero);
    }
}

int SaveDialogTask_ReturnFalse(void)
{
    return 0;
}
