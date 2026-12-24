#include "game/save_dialog.h"

extern "C" {
void SaveData_InitExtraParams(SaveDialog *d, void *params, int mode);
void SaveData_InitParams(SaveDialog *d, void *params);
void SaveDialog_SetupSave(SaveDialog *d, void *params);
void SaveDialog_SetupLoad(SaveDialog *d, void *params);
void SaveDialog_SetupDelete(SaveDialog *d, void *params);
int sceUtilitySavedataInitStart(void *params);
void SaveDialog_FreeIcons(SaveDialog *d);

int SaveDialog_Start(SaveDialog *d, int mode)
{
    d->mode = mode;
    if (d->active)
        return 0;
    if (d->mode == -1 || d->mode == 4)
        return 0;
    if (mode == 3)
        SaveData_InitExtraParams(d, d->params, mode);
    else
        SaveData_InitParams(d, d->params);
    switch (mode) {
    case 0:
        SaveDialog_SetupSave(d, d->params);
        break;
    case 1:
        SaveDialog_SetupLoad(d, d->params);
        break;
    case 2:
        SaveDialog_SetupDelete(d, d->params);
        break;
    case 3:
        SaveDialog_SetupLoad(d, d->params);
        break;
    default:
        return 0;
    }
    if (sceUtilitySavedataInitStart(d->params) != 0) {
        SaveDialog_FreeIcons(d);
        return 0;
    }
    {
        int r = 1;
        d->active = r;
        return r;
    }
}
}
