#include "game/save_dialog.h"
#include "game/save_data_funcs.h"
#include "game/save_dialog_funcs.h"

extern "C" {
int sceUtilitySavedataInitStart(void *params);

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
        int r = 1;
        saveDialog->active = r;
        return r;
    }
}
}
