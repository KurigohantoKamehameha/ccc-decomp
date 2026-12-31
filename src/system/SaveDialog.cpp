#include "game/ref.h"
#include "game/addr.h"
#include "game/save_dialog.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/save.h"
#include "game/save_data_funcs.h"
#include "game/save_data_params.h"
#include "game/save_dialog_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/utility_status.h"

extern "C" {
int sceUtilitySavedataGetStatus(void);
int sceUtilitySavedataShutdownStart(void);
int sceUtilitySavedataInitStart(void *params);
extern int sceUtilitySavedataUpdate(int);
}

SaveDialog *SaveDialog_Ctor(SaveDialog *saveDialog)
{
    saveDialog->info = Heap_NewOrFail(Heap_Get(HEAP_GAME), 0x67418, 2, 4, HEAP_FILE, 0x9D);
    memset(saveDialog->info, 0, 0x67418);
    saveDialog->mode = SAVE_DIALOG_NONE;
    saveDialog->active = 0;
    saveDialog->done = 0;
    saveDialog->icon0Buffer = 0;
    saveDialog->icon0Size = 0;
    saveDialog->icon1Buffer = 0;
    saveDialog->icon1Size = 0;
    saveDialog->pictureBuffer = 0;
    saveDialog->pictureSize = 0;
    saveDialog->soundBuffer = 0;
    saveDialog->soundSize = 0;
    saveDialog->dataSize = 0;
    return saveDialog;
}

struct Holder {
    int flags;
    REF(SaveDialog) self;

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
        void *heap = Heap_Get(HEAP_GAME);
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
    if (saveDialog->mode == SAVE_DIALOG_NONE || saveDialog->mode == 4)
        return;
    switch (sceUtilitySavedataGetStatus()) {
    case UTILITY_STARTING:
        break;
    case UTILITY_RUNNING:
        saveDialog->done = 1;
        break;
    case UTILITY_QUIT:
        saveDialog->done = 0;
        sceUtilitySavedataShutdownStart();
        break;
    case UTILITY_FINISHED:
        break;
    case UTILITY_NONE:
        saveDialog->mode = SAVE_DIALOG_NONE;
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
    if (saveDialog->mode == SAVE_DIALOG_NONE || saveDialog->mode == 4)
        return 0;
    if (mode == SAVE_DIALOG_LOAD_EXTRA)
        SaveData_InitExtraParams(saveDialog, (SaveDataParams *)saveDialog->params, mode);
    else
        SaveData_InitParams(saveDialog, (SaveDataParams *)saveDialog->params);
    switch (mode) {
    case SAVE_DIALOG_SAVE:
        SaveDialog_SetupSave(saveDialog, (SaveDataParams *)saveDialog->params);
        break;
    case SAVE_DIALOG_LOAD:
        SaveDialog_SetupLoad(saveDialog, saveDialog->params);
        break;
    case SAVE_DIALOG_DELETE:
        SaveDialog_SetupDelete(saveDialog, saveDialog->params);
        break;
    case SAVE_DIALOG_LOAD_EXTRA:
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

void SaveDialog_Update(SaveDialog *saveDialog)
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

struct SaveFile {
    char pad0[8];
    Save save;
};

void SaveDialog_SetupSave(SaveDialog *saveDialog, SaveDataParams *params)
{
    params->mode = SAVE_DATA_LIST_SAVE;
    // Copies 8 bytes too many: the end lies behind g_Save and behind the buffer.
    sceVfpuMemcpy((unsigned int *)&((SaveFile *)saveDialog->info)->save, (const unsigned int *)&g_Save, 0x67418);
    SaveData_FormatSfo((int *)saveDialog, (Addr)params);
    sceVfpuMemset((unsigned char *)&saveDialog->dataBuffer, 0, 0x14);
    saveDialog->dataBuffer = SaveData_LoadIconFile(saveDialog, 2, &saveDialog->dataSize);
    saveDialog->dataBufferSize = saveDialog->dataSize;
    saveDialog->dataFileSize = saveDialog->dataSize;
    saveDialog->f63C = 0;
    params->newData = (SaveDataFile *)&saveDialog->dataBuffer;
    if (!((SaveFile *)saveDialog->info)->save.clearCount)
        saveDialog->icon0Buffer = SaveData_LoadIconFile(saveDialog, 0, &saveDialog->icon0Size);
    else
        saveDialog->icon0Buffer = SaveData_LoadIconFile(saveDialog, 1, &saveDialog->icon0Size);
    saveDialog->icon1Buffer = 0;
    saveDialog->pictureBuffer = SaveData_LoadIconFile(saveDialog, 4, &saveDialog->pictureSize);
    saveDialog->soundBuffer = 0;
    params->icon0.buffer = saveDialog->icon0Buffer;
    params->icon0.bufferSize = saveDialog->icon0Size;
    params->icon0.size = saveDialog->icon0Size;
    params->icon1.buffer = saveDialog->icon1Buffer;
    params->icon1.bufferSize = 0;
    params->icon1.size = 0;
    params->picture.buffer = saveDialog->pictureBuffer;
    params->picture.bufferSize = saveDialog->pictureSize;
    params->picture.size = saveDialog->pictureSize;
    params->sound.buffer = saveDialog->soundBuffer;
    params->sound.bufferSize = 0;
    params->sound.size = 0;
}

void SaveDialog_SetupLoad(SaveDialog *saveDialog, void *paramsArg)
{
    Addr unused = (Addr)saveDialog;
    SaveDataParams *params = (SaveDataParams *)paramsArg;
    params->mode = SAVE_DATA_LIST_LOAD;
}

void SaveDialog_SetupDelete(SaveDialog *saveDialog, void *paramsArg)
{
    Addr unused = (Addr)saveDialog;
    SaveDataParams *params = (SaveDataParams *)paramsArg;
    params->mode = SAVE_DATA_LIST_DELETE;
}

void SaveDialog_FreeIcons(SaveDialog *saveDialog)
{
    if (!(saveDialog->dataBuffer == 0)) {
        File_Free(saveDialog->dataBuffer);
        saveDialog->dataBuffer = 0;
    }
    if (!(saveDialog->icon0Buffer == 0)) {
        File_Free(saveDialog->icon0Buffer);
        saveDialog->icon0Buffer = 0;
    }
    if (!(saveDialog->icon1Buffer == 0)) {
        File_Free(saveDialog->icon1Buffer);
        saveDialog->icon1Buffer = 0;
    }
    if (!(saveDialog->pictureBuffer == 0)) {
        File_Free(saveDialog->pictureBuffer);
        saveDialog->pictureBuffer = 0;
    }
    if (!(saveDialog->soundBuffer == 0)) {
        File_Free(saveDialog->soundBuffer);
        saveDialog->soundBuffer = 0;
    }
}
