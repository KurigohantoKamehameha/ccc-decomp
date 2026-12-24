#include "game/funcs.h"
#include "game/install_task_funcs.h"

extern "C" {
extern int g_RootTask;
extern int InstallTask_vtable;
void Task_SetPriority(int param_1, int param_2);
unsigned int *Install_Init(unsigned int *param_1, unsigned char *param_2, int param_3);
void Install_SetTitleId(int param_1, char *param_2);
void Install_SetDirName(int param_1, char *param_2);
void Install_SetTitle(int param_1, char *param_2);
void Install_SetSaveTitle(int param_1, char *param_2);
void Install_SetDetail(int param_1, char *param_2);
void Install_SetParentalLevel(int param_1, volatile unsigned int param_2);

int InstallTask_Ctor(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned short uStackX_0)
{
    int iVar1;
    Task_Ctor((void *)param_1, 0);
    *((unsigned char **)(param_1 + 0x44)) = (unsigned char *)&InstallTask_vtable;
    iVar1 = param_1 + 0x48;
    Install_Init((unsigned int *)iVar1, (unsigned char *)param_2, param_3);
    Task_AddChild(g_RootTask, param_1);
    Task_SetPriority(param_1, 7);
    Install_SetTitleId(iVar1, (char *)param_4);
    Install_SetDirName(iVar1, (char *)param_5);
    Install_SetTitle(iVar1, (char *)param_6);
    Install_SetSaveTitle(iVar1, (char *)param_7);
    Install_SetDetail(iVar1, (char *)param_8);
    Install_SetParentalLevel(iVar1, uStackX_0);
    return param_1;
}
}
