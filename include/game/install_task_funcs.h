#ifndef GAME_INSTALL_TASK_FUNCS_H
#define GAME_INSTALL_TASK_FUNCS_H

typedef struct InstallTask InstallTask;

#ifdef __cplusplus
extern "C" {
#endif
int InstallTask_Create(int a, int b, int c, int d, int e, int f, int g, unsigned short h);
int InstallTask_Ctor(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned short uStackX_0);
void InstallTask_Destroy(void);
void InstallTask_Dtor(InstallTask *installTask, int flag);
void *InstallTask_Get(void);
void InstallTask_GetResult(InstallTask *installTask);
void InstallTask_IsInstalled(InstallTask *installTask);
void InstallTask_Start(InstallTask *installTask);
void InstallTask_Update(InstallTask *installTask);
void InstallTask_UpdateDialog(InstallTask *installTask);
#ifdef __cplusplus
}
#endif

#endif
