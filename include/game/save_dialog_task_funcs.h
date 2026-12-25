#ifndef GAME_SAVE_DIALOG_TASK_FUNCS_H
#define GAME_SAVE_DIALOG_TASK_FUNCS_H

typedef struct SaveDialogTask SaveDialogTask;

#ifdef __cplusplus
extern "C" {
#endif
void *SaveDialogTask_Ctor(void *arg0);
void SaveDialogTask_Draw(int param_1);
void SaveDialogTask_Dtor(SaveDialogTask *saveDialogTask, int flag);
void SaveDialogTask_End(void *p0Arg);
void SaveDialogTask_Request(SaveDialogTask *saveDialogTask, int mode);
int SaveDialogTask_ReturnFalse(void);
void SaveDialogTask_Start(SaveDialogTask *saveDialogTask, int arg1);
void SaveDialogTask_Update(void *arg0);
void SaveDialogTask_UpdateDialog(SaveDialogTask *saveDialogTask);
#ifdef __cplusplus
}
#endif

#endif
