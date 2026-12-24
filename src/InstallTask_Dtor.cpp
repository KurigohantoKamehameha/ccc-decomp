#include "game/install_task.h"
#include "game/funcs.h"

extern "C" char InstallTask_vtable[];
extern "C" void Install_Dtor(Install *, int);

extern "C" void InstallTask_Dtor(InstallTask *installTask, int flag)
{
    if (installTask) {
        installTask->vtable = InstallTask_vtable;
        Install_Dtor(&installTask->install, 2);
        Task_Dtor(installTask, 0);
        if (flag & 1)
            Mem_Free(installTask);
    }
}
