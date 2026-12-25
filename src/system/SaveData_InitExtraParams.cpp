#include "game/save_data_funcs.h"
#include "game/save_data_globals.h"
#include "game/save_data_params.h"
#include "game/system_dialog_globals.h"

extern "C" {
extern int D_08A1C848;
extern int D_08A29A54;
int memcpy(...);
int memset(...);
int strcpy(...);

void SaveData_InitExtraParams(SaveDialog *saveDialog, void *paramsArg, int mode)
{
    int unused = (int)saveDialog;
    SaveDataParams *params = (SaveDataParams *)paramsArg;
    memset((int)params, 0, 0x600);
    SaveData_SetSystemParams((int)g_SystemDialog, (Param *)params);
    params->size = 0x600;
    params->overwriteMode = 1;
    strcpy(params->gameName, "NPJH50247");
    strcpy(params->saveName, D_08A1D03C);
    params->saveNameList = D_08A1C858;
    strcpy(params->fileName, D_08A1D090);
    strcpy(params->title, D_08A29A54);
    params->parentalLevel = '\x05';
    memcpy(params->key, &D_08A1C848, 0x10);
    params->secureVersion = 0;
    params->focus = 3;
    return;
}
}
