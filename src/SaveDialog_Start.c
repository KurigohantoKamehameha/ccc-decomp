#include "game/save_dialog.h"

void SaveData_InitExtraParams(SaveDialog *d, void *params, int mode);
void SaveData_InitParams(SaveDialog *d, void *params);
void SaveDialog_SetupSave(SaveDialog *d, void *params);
void SaveDialog_SetupMode4(SaveDialog *d, void *params);
void SaveDialog_SetupMode7(SaveDialog *d, void *params);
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
        SaveData_InitExtraParams(d, d->fC, mode);
    else
        SaveData_InitParams(d, d->fC);
    switch (mode) {
    case 0:
        SaveDialog_SetupSave(d, d->fC);
        break;
    case 1:
        SaveDialog_SetupMode4(d, d->fC);
        break;
    case 2:
        SaveDialog_SetupMode7(d, d->fC);
        break;
    case 3:
        SaveDialog_SetupMode4(d, d->fC);
        break;
    default:
        return 0;
    }
    if (sceUtilitySavedataInitStart(d->fC) != 0) {
        SaveDialog_FreeIcons(d);
        return 0;
    }
    {
        int r = 1;
        d->active = r;
        return r;
    }
}
