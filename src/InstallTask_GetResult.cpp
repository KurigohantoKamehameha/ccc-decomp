#include "game/install_task.h"
#include "game/install_funcs.h"
#include "game/install_task_funcs.h"

void InstallTask_GetResult(InstallTask *installTask)
{
    Install_GetResult(&installTask->install);
}
