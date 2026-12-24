#include "game/install_task.h"
#include "game/install_funcs.h"
#include "game/install_task_funcs.h"

int InstallTask_GetResult(InstallTask *installTask)
{
    return Install_GetResult(&installTask->install);
}
