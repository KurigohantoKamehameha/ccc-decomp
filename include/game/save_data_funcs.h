#ifndef GAME_SAVE_DATA_FUNCS_H
#define GAME_SAVE_DATA_FUNCS_H

#include "game/addr.h"

typedef struct Param Param;
typedef struct Save Save;
typedef struct SaveDialog SaveDialog;

#ifdef __cplusplus
extern "C" {
#endif
void SaveData_FormatDetail(void *self, char *out, Save *save);
void SaveData_FormatSfo(int *dataPtr, Addr outParams);
void SaveData_FormatTitle(Addr unused, char *out, void *save);
unsigned char SaveData_GetNameShift(void);
void SaveData_InitExtraParams(SaveDialog *saveDialog, struct SaveDataParams *params, int mode);
void SaveData_InitParams(SaveDialog *saveDialog, struct SaveDataParams *params);
unsigned char SaveData_IsClearData(void);
void *SaveData_LoadIconFile(SaveDialog *saveDialog, int index, int *outSize);
void SaveData_SetIsClearData(unsigned char isClearData);
void SaveData_SetNameShift(unsigned char nameShift);
void SaveData_SetSystemParams(Addr dialog, Param *param);
#ifdef __cplusplus
}
#endif

#endif
