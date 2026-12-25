#ifndef GAME_SAVE_DATA_FUNCS_H
#define GAME_SAVE_DATA_FUNCS_H

typedef struct Param Param;
typedef struct Save Save;
typedef struct SaveDialog SaveDialog;

#ifdef __cplusplus
extern "C" {
#endif
void SaveData_FormatDetail(void *self, char *out, Save *o);
void SaveData_FormatSfo(int *param_1, int param_2);
void SaveData_FormatTitle(int unused, char *out, void *o);
unsigned char SaveData_GetNameShift(void);
void SaveData_InitExtraParams(SaveDialog *saveDialog, struct SaveDataParams *params, int mode);
void SaveData_InitParams(SaveDialog *saveDialog, struct SaveDataParams *params);
unsigned char SaveData_IsClearData(void);
void SaveData_LoadIconFile(unsigned int param_1, int param_2, unsigned int param_3);
void SaveData_SetIsClearData(unsigned char x);
void SaveData_SetNameShift(unsigned char x);
void SaveData_SetSystemParams(int p0, Param *param);
#ifdef __cplusplus
}
#endif

#endif
