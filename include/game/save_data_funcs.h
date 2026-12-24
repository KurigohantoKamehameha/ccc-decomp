#ifndef GAME_SAVE_DATA_FUNCS_H
#define GAME_SAVE_DATA_FUNCS_H

struct Param;
struct Save;
struct SaveDialog;

extern "C" {
void SaveData_FormatDetail(void *self, char *out, Save *o);
void SaveData_FormatSfo(int *param_1, int param_2);
void SaveData_FormatTitle(int unused, char *out, void *o);
unsigned char SaveData_GetNameShift(void);
void SaveData_InitExtraParams(SaveDialog *saveDialog, void *p1Arg, int mode);
void SaveData_InitParams(int *saveDialog, void *arg1);
unsigned char SaveData_IsClearData(void);
void SaveData_LoadIconFile(unsigned int param_1, int param_2, unsigned int param_3);
void SaveData_SetIsClearData(unsigned char x);
void SaveData_SetNameShift(unsigned char x);
void SaveData_SetSystemParams(int p0, Param *param);
}

#endif
