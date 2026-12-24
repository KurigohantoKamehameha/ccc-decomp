#include "game/save_data_funcs.h"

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
extern char D_08A1C858[1];
extern char D_08A1D03C[1];
extern char D_08A1D090[1];
extern char D_08A1D09C[1];
extern int D_08A29A54;
extern int g_SystemDialog;
int memcpy(...);
int memset(...);
int strcpy(...);

void SaveData_InitExtraParams(SaveDialog *saveDialog, void *p1Arg, int mode)
{
    int p0 = (int)saveDialog;
    S_SaveData_InitExtraParams_p1 *p1 = (S_SaveData_InitExtraParams_p1 *)p1Arg;
    memset((int)p1, 0, 0x600);
    SaveData_SetSystemParams(g_SystemDialog, (Param *)p1);
    p1->size = 0x600;
    p1->overwriteMode = 1;
    strcpy(&p1->gameName, D_08A1D09C);
    strcpy(&p1->saveName, D_08A1D03C);
    p1->saveNameList = (int)D_08A1C858;
    strcpy(&p1->fileName, D_08A1D090);
    strcpy(&p1->title, D_08A29A54);
    p1->parentalLevel = '\x05';
    memcpy(&p1->key, &D_08A1C848, 0x10);
    p1->secureVersion = 0;
    p1->focus = 3;
    return;
}
}
