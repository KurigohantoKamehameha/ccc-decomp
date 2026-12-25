#include "game/save_data_funcs.h"
#include "game/save_data_globals.h"
#include "game/save_data_params.h"
#include "game/system_dialog_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
int memset(void *, int, int);
int memcpy(void *, int *, int);
int strcpy(void *, int *);
extern int D_08A1C838;
extern int D_08A1D084;
extern int *D_08A29A50;

void SaveData_InitParams(int *saveDialog, void *params)
{
    memset(params, 0, 0x600);
    SaveData_SetSystemParams((int)g_SystemDialog, (Param *)params);
    ((SaveDataParams *)params)->size = 0x600;
    ((SaveDataParams *)params)->overwriteMode = 1;
    strcpy(((SaveDataParams *)params)->gameName, &D_08A1D084);
    strcpy(((SaveDataParams *)params)->saveName, (int *)&D_08A1D03C);
    ((SaveDataParams *)params)->saveNameList = &D_08A1C858;
    strcpy(((SaveDataParams *)params)->fileName, (int *)&D_08A1D090);
    ((SaveDataParams *)params)->dataBuf = (void *)*saveDialog;
    ((SaveDataParams *)params)->dataBufSize = 0x67418;
    ((SaveDataParams *)params)->dataSize = 0x67418;
    strcpy(((SaveDataParams *)params)->title, D_08A29A50);
    ((SaveDataParams *)params)->parentalLevel = 8;
    memcpy(((SaveDataParams *)params)->key, &D_08A1C838, 0x10);
    ((SaveDataParams *)params)->secureVersion = 0;
    ((SaveDataParams *)params)->focus = 3;
}

#ifdef __cplusplus
}
#endif
