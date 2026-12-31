#include "game/addr.h"
#include "game/save_dialog_task.h"
#include "game/gfx_funcs.h"
#include "game/mem_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/save_dialog.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_dialog_task_globals.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task_funcs.h"

extern "C" {
extern int D_08A29AB0;
}

void *SaveDialogTask_Ctor(void *taskPtr)
{
    SaveDialogTask *task = (SaveDialogTask *)taskPtr;
    Task_Ctor((Task *)task, 0);
    task->vtable = &SaveDialogTask_vtable;
    SaveDialog_Ctor(&task->dialog);
    task->locked = 0;
    task->mode = SAVE_DIALOG_NONE;
    return task;
}

void SaveDialogTask_Dtor(SaveDialogTask *saveDialogTask, int flag)
{
    if (saveDialogTask) {
        saveDialogTask->vtable = SaveDialogTask_vtable;
        SaveDialog_Dtor(&saveDialogTask->dialog, 2);
        Task_Dtor((Task *)saveDialogTask, 0);
        if (flag & 1)
            Mem_Free(saveDialogTask);
    }
}

void SaveDialogTask_Update(void *task)
{
    SaveDialog *dialog;
    if (((SaveDialogTask *)task)->locked != 0) {
        dialog = &((SaveDialogTask *)task)->dialog;
        SaveDialog_Finish(dialog);
        if (((SaveDialogTask *)task)->dialog.active == 0) {
            SaveDialogTask_End(task);
            if ((SaveDialog_GetResult(dialog, 1) == 2) && ((SaveDialogTask *)task)->dialog.cancelResult == 1) {
                SaveDialogTask_Request((SaveDialogTask *)task, ((SaveDialogTask *)task)->mode);
            }
        }
    }
}

void SaveDialogTask_Request(SaveDialogTask *saveDialogTask, int mode)
{
    if (!saveDialogTask->locked && !saveDialogTask->dialog.active &&
        !SystemDialog_IsBusy((SystemDialog *)g_SystemDialog)) {
        int ok;
        switch (mode) {
        case SAVE_DIALOG_SAVE:
        case SAVE_DIALOG_LOAD:
        case SAVE_DIALOG_DELETE:
        case SAVE_DIALOG_LOAD_EXTRA:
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

void SaveDialogTask_End(void *taskArg)
{
    SaveDialogTask *task = (SaveDialogTask *)taskArg;
    unsigned char enabled = 1;
    unsigned char preserveState = 0;
    task->locked = 0;
    Pad_SetEnabled((PadRepeat *)&g_Pad, enabled, preserveState);
}

int SaveDialogTask_ReturnFalse(void)
{
    return 0;
}

static inline unsigned char IsDone(SaveDialog *dialog)
{
    return dialog->active && dialog->done;
}

void SaveDialogTask_UpdateDialog(SaveDialogTask *saveDialogTask)
{
    if (saveDialogTask->locked && IsDone(&saveDialogTask->dialog))
        SaveDialog_Update(&saveDialogTask->dialog);
}

void SaveDialogTask_Draw(Addr task)
{
    if (((SaveDialogTask *)task)->locked != 0) {
        Gfx_DrawPoly((TexColorVertex *)&D_08A29AB0, 0.0f, 0.0f, 0, 0, -1, 2, 0);
    }
}

void SaveDialogTask_Start(SaveDialogTask *saveDialogTask, int mode)
{
    if (SaveDialog_Start(&saveDialogTask->dialog, mode) != 0) {
        saveDialogTask->locked = 1;
        unsigned char enabled = 0;
        unsigned char preserveState = 0;
        Pad_SetEnabled((PadRepeat *)&g_Pad, enabled, preserveState);
    }
}
