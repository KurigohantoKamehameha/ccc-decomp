#ifndef GAME_SAVE_DIALOG_FUNCS_H
#define GAME_SAVE_DIALOG_FUNCS_H

#include "game/bool.h"

typedef struct SaveDataParams SaveDataParams;
typedef struct SaveDialog SaveDialog;

#ifdef __cplusplus
extern "C" {
#endif
SaveDialog *SaveDialog_Ctor(SaveDialog *saveDialog);
void SaveDialog_Dtor(SaveDialog *self, int flags);
void SaveDialog_Finish(SaveDialog *saveDialog);
void SaveDialog_FreeIcons(SaveDialog *saveDialog);
void SaveDialog_SetupDelete(SaveDialog *saveDialog, void *params);
void SaveDialog_SetupLoad(SaveDialog *saveDialog, void *params);
void SaveDialog_SetupSave(SaveDialog *saveDialog, SaveDataParams *params);
int SaveDialog_Start(SaveDialog *saveDialog, int mode);
void SaveDialog_Update(SaveDialog *saveDialog);
#ifdef __cplusplus
int SaveDialog_GetResult(SaveDialog *saveDialog, bool raw);
}
#endif

#endif
