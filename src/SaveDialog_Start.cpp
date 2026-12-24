#include "game/save_dialog.h"

extern "C" {
void SaveData_InitExtraParams(SaveDialog *d, void *params, int mode);
void SaveData_InitParams(SaveDialog *d, void *params);
void SaveDialog_SetupSave(SaveDialog *d, void *params);
void SaveDialog_SetupLoad(SaveDialog *d, void *params);
void SaveDialog_SetupDelete(SaveDialog *d, void *params);
int sceUtilitySavedataInitStart(void *params);
void SaveDialog_FreeIcons(SaveDialog *d);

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
        SaveData_InitParams(saveDialog, saveDialog->params);
    switch (mode) {
    case 0:
        SaveDialog_SetupSave(saveDialog, saveDialog->params);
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
        int r = 1;
        saveDialog->active = r;
        return r;
    }
}
}
