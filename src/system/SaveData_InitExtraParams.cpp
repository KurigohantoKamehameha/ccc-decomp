#include "game/save_data_funcs.h"
#include "game/save_data_globals.h"
#include "game/system_dialog_globals.h"

extern "C" {
typedef int int3;
typedef unsigned int uint3;
typedef long long int5;
typedef long long int6;
typedef long long int7;
typedef unsigned long long uint5;
typedef unsigned long long uint6;
typedef unsigned long long uint7;
typedef unsigned long long undefined5;
typedef unsigned long long undefined6;
typedef unsigned long long undefined7;

typedef struct S_SaveData_InitExtraParams_p1 {
    int size;
    char pad4[0x34];
    int overwriteMode;
    unsigned char gameName;
    char pad3D[0xF];
    unsigned char saveName;
    char pad4D[0x13];
    int saveNameList;
    unsigned char fileName;
    char pad65[0x1B];
    unsigned char title;
    char pad81[0x4FF];
    unsigned char parentalLevel;
    char pad581[0x47];
    int focus;
    char pad5CC[0x10];
    unsigned char key;
    char pad5DD[0xF];
    int secureVersion;
} S_SaveData_InitExtraParams_p1;

extern int D_08A1C848;
extern char D_08A1D09C[1];
extern int D_08A29A54;
int memcpy(...);
int memset(...);
int strcpy(...);

void SaveData_InitExtraParams(SaveDialog *saveDialog, void *paramsArg, int mode)
{
    int unused = (int)saveDialog;
    S_SaveData_InitExtraParams_p1 *params = (S_SaveData_InitExtraParams_p1 *)paramsArg;
    memset((int)params, 0, 0x600);
    SaveData_SetSystemParams((int)g_SystemDialog, (Param *)params);
    params->size = 0x600;
    params->overwriteMode = 1;
    strcpy(&params->gameName, D_08A1D09C);
    strcpy(&params->saveName, D_08A1D03C);
    params->saveNameList = (int)D_08A1C858;
    strcpy(&params->fileName, D_08A1D090);
    strcpy(&params->title, D_08A29A54);
    params->parentalLevel = '\x05';
    memcpy(&params->key, &D_08A1C848, 0x10);
    params->secureVersion = 0;
    params->focus = 3;
    return;
}
}
