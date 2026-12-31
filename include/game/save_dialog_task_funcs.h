#ifndef GAME_SAVE_DIALOG_TASK_FUNCS_H
#define GAME_SAVE_DIALOG_TASK_FUNCS_H

#include "game/addr.h"

typedef struct SaveDialogTask SaveDialogTask;

#ifdef __cplusplus
extern "C" {
#endif
void *SaveDialogTask_Ctor(void *taskPtr);
void SaveDialogTask_Draw(Addr task);
void SaveDialogTask_Dtor(SaveDialogTask *saveDialogTask, int flag);
void SaveDialogTask_End(void *task);
void SaveDialogTask_Request(SaveDialogTask *saveDialogTask, int mode);
int SaveDialogTask_ReturnFalse(void);
void SaveDialogTask_Start(SaveDialogTask *saveDialogTask, int mode);
void SaveDialogTask_Update(void *task);
void SaveDialogTask_UpdateDialog(SaveDialogTask *saveDialogTask);
#ifdef __cplusplus
}
#endif

#endif
