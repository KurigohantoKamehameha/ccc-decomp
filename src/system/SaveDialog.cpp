#include "game/save_dialog.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/mem_funcs.h"
#include "game/save_data_funcs.h"
#include "game/save_data_params.h"
#include "game/save_dialog_funcs.h"

extern "C" {
int sceUtilitySavedataGetStatus(void);
int sceUtilitySavedataShutdownStart(void);
int sceUtilitySavedataInitStart(void *params);
extern int sceUtilitySavedataUpdate(int);
}

struct Holder {
    int flags;
    SaveDialog *self;

    Holder(SaveDialog *s, int f)
    {
        self = s;
        flags = f;
    }
};

void SaveDialog_Dtor(SaveDialog *self, int flags)
{
    int g = flags;
    SaveDialog *dialog = self;
    if (dialog) {
        Holder holder(dialog, g);
        void *heap = Heap_Get(3);
        dialog = holder.self;
        Heap_FreeOrFail(heap, dialog->info);
        SaveDialog_FreeIcons(holder.self);
        dialog = holder.self;
        g = holder.flags;
        if (g & 1)
            Mem_Free(dialog);
    }
}

void SaveDialog_Finish(SaveDialog *saveDialog)
{
    if (!saveDialog->active)
        return;
    if (saveDialog->mode == -1 || saveDialog->mode == 4)
        return;
    switch (sceUtilitySavedataGetStatus()) {
    case 1:
        break;
    case 2:
        saveDialog->done = 1;
        break;
    case 3:
        saveDialog->done = 0;
        sceUtilitySavedataShutdownStart();
        break;
    case 4:
        break;
    case 0:
        saveDialog->mode = -1;
        saveDialog->active = 0;
        SaveDialog_FreeIcons(saveDialog);
        break;
    }
}

int SaveDialog_Start(SaveDialog *saveDialog, int mode)
{
    saveDialog->mode = mode;
    if (saveDialog->active)
        return 0;
    if (saveDialog->mode == -1 || saveDialog->mode == 4)
        return 0;
    if (mode == 3)
        SaveData_InitExtraParams(saveDialog, saveDialog->params, mode);
    else
        SaveData_InitParams((int *)saveDialog, saveDialog->params);
    switch (mode) {
    case 0:
        SaveDialog_SetupSave(saveDialog, (Param *)saveDialog->params);
        break;
    case 1:
        SaveDialog_SetupLoad(saveDialog, saveDialog->params);
        break;
    case 2:
        SaveDialog_SetupDelete(saveDialog, saveDialog->params);
        break;
    case 3:
        SaveDialog_SetupLoad(saveDialog, saveDialog->params);
        break;
    default:
        return 0;
    }
    if (sceUtilitySavedataInitStart(saveDialog->params) != 0) {
        SaveDialog_FreeIcons(saveDialog);
        return 0;
    }
    {
        int active = 1;
        saveDialog->active = active;
        return active;
    }
}

void SaveDialog_Update(void)
{
    sceUtilitySavedataUpdate(2);
}

int SaveDialog_GetResult(SaveDialog *saveDialog, bool raw)
{
    int result;
    if (raw) {
        result = saveDialog->result;
    } else {
        result = saveDialog->result == 2 ? saveDialog->cancelResult : saveDialog->result;
    }
    return result;
}

void SaveDialog_SetupLoad(SaveDialog *saveDialog, void *paramsArg)
{
    int unused = (int)saveDialog;
    SaveDataParams *params = (SaveDataParams *)paramsArg;
    params->mode = 0x4;
}

void SaveDialog_SetupDelete(SaveDialog *saveDialog, void *paramsArg)
{
    int unused = (int)saveDialog;
    SaveDataParams *params = (SaveDataParams *)paramsArg;
    params->mode = 0x7;
}

void SaveDialog_FreeIcons(SaveDialog *saveDialog)
{
    if (!(saveDialog->dataBuffer == 0)) {
        File_Free((void *)saveDialog->dataBuffer);
        saveDialog->dataBuffer = 0;
    }
    if (!(saveDialog->icon0Buffer == 0)) {
        File_Free((void *)saveDialog->icon0Buffer);
        saveDialog->icon0Buffer = 0;
    }
    if (!(saveDialog->icon1Buffer == 0)) {
        File_Free((void *)saveDialog->icon1Buffer);
        saveDialog->icon1Buffer = 0;
    }
    if (!(saveDialog->pictureBuffer == 0)) {
        File_Free((void *)saveDialog->pictureBuffer);
        saveDialog->pictureBuffer = 0;
    }
    if (!(saveDialog->soundBuffer == 0)) {
        File_Free((void *)saveDialog->soundBuffer);
        saveDialog->soundBuffer = 0;
    }
}
