#include "game/funcs.h"

extern "C" {
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
extern int g_RootTask;
extern int InstallTask_vtable;
void Task_SetPriority(int param_1, int param_2);
undefined4 *Install_Init(undefined4 *param_1, undefined1 *param_2, int param_3);
void Install_SetTitleId(int param_1, char *param_2);
void Install_SetDirName(int param_1, char *param_2);
void Install_SetTitle(int param_1, char *param_2);
void Install_SetSaveTitle(int param_1, char *param_2);
void Install_SetDetail(int param_1, char *param_2);
void Install_SetParentalLevel(int param_1, volatile unsigned int param_2);

int InstallTask_Ctor(int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5,
    undefined4 param_6, undefined4 param_7, undefined4 param_8, undefined2 uStackX_0)
{
    int iVar1;
    Task_Ctor((void *)param_1, 0);
    *((undefined **)(param_1 + 0x44)) = (undefined *)&InstallTask_vtable;
    iVar1 = param_1 + 0x48;
    Install_Init((undefined4 *)iVar1, (undefined1 *)param_2, param_3);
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
