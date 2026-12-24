#include "game/install_task.h"
#include "game/install_funcs.h"
#include "game/install_task_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/install_task_globals.h"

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
