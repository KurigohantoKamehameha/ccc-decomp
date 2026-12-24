#include "game/install_task_funcs.h"
#include "game/install_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/install_task_globals.h"

extern "C" {
unsigned int *Install_Init(unsigned int *param_1, unsigned char *param_2, int param_3);

int InstallTask_Ctor(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned short uStackX_0)
{
    int iVar1;
    Task_Ctor((Task *)param_1, 0);
    *((unsigned char **)(param_1 + 0x44)) = (unsigned char *)&InstallTask_vtable;
    iVar1 = param_1 + 0x48;
    Install_Init((unsigned int *)iVar1, (unsigned char *)param_2, param_3);
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    Install_SetTitleId(iVar1, (int)((char *)param_4));
    Install_SetDirName(iVar1, (int)((char *)param_5));
    Install_SetTitle(iVar1, (int)((char *)param_6));
    Install_SetSaveTitle(iVar1, (int)((char *)param_7));
    Install_SetDetail(iVar1, (int)((char *)param_8));
    Install_SetParentalLevel((Install *)iVar1, uStackX_0);
    return param_1;
}
}
