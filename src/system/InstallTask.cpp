#include "game/ref.h"
#include "game/addr.h"
#include "game/dispatch.h"
#include "game/install_task.h"
#include "game/install_funcs.h"
#include "game/install_task_funcs.h"
#include "game/install_task_globals.h"
#include "game/mem_funcs.h"
#include "game/new_size.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
unsigned int *Install_Init(unsigned int *param_1, unsigned char *param_2, int param_3);
}

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

struct X {
    char d[0x5F0];
    ORIGINAL_CTOR(X, (UAddr a, unsigned int b, UAddr c, UAddr d, UAddr e, UAddr f, UAddr g, unsigned short h),
        (void *, UAddr, unsigned int, UAddr, UAddr, UAddr, UAddr, UAddr, unsigned short),
        (self, a, b, c, d, e, f, g, h), InstallTask_Ctor);
};

int InstallTask_Create(int a, int b, int c, int d, int e, int f, int g, unsigned short h)
{
    if (!g_InstallTask)
        g_InstallTask = (InstallTask *)(new X(a, b, c, d, e, f, g, h));
    return g_InstallTask != 0;
}

void InstallTask_Destroy(void)
{
    if (g_InstallTask)
        g_InstallTask->done = 1;
    g_InstallTask = 0;
}

void *InstallTask_Get(void)
{
    return g_InstallTask;
}

void InstallTask_UpdateDialog(InstallTask *installTask)
{
    Install_Update(&installTask->install);
}

void InstallTask_Update(InstallTask *installTask)
{
    Install_GetStatus(&installTask->install);
}

void InstallTask_Start(InstallTask *installTask)
{
    Install_Start(&installTask->install);
}

int InstallTask_IsInstalled(InstallTask *installTask)
{
    return Install_IsInstalled(&installTask->install);
}

int InstallTask_GetResult(InstallTask *installTask)
{
    return Install_GetResult(&installTask->install);
}

Addr InstallTask_Ctor(Addr task, UAddr param_2, unsigned int param_3, UAddr param_4, UAddr param_5, UAddr param_6,
    UAddr param_7, UAddr param_8, unsigned short parentalLevel)
{
    Addr install;
    Task_Ctor((Task *)task, 0);
    *((REF(unsigned char) *)(task + 0x44)) = (unsigned char *)&InstallTask_vtable;
    install = task + 0x48;
    Install_Init((unsigned int *)install, (unsigned char *)param_2, param_3);
    Task_AddChild((Task *)g_RootTask, (Task *)task);
    Task_SetPriority((Task *)task, 7);
    Install_SetTitleId(install, (Addr)((char *)param_4));
    Install_SetDirName(install, (Addr)((char *)param_5));
    Install_SetTitle(install, (Addr)((char *)param_6));
    Install_SetSaveTitle(install, (Addr)((char *)param_7));
    Install_SetDetail(install, (Addr)((char *)param_8));
    Install_SetParentalLevel((Install *)install, parentalLevel);
    return task;
}

void InstallTask_Dtor(InstallTask *installTask, int flag)
{
    if (installTask) {
        installTask->vtable = InstallTask_vtable;
        Install_Dtor(&installTask->install, 2);
        Task_Dtor((Task *)installTask, 0);
        if (flag & 1)
            Mem_Free(installTask);
    }
}
