#include "game/save_dialog.h"

extern "C" {
int sceUtilitySavedataGetStatus(void);
int sceUtilitySavedataShutdownStart(void);
void SaveDialog_FreeIcons(struct SaveDialog *d);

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
}
