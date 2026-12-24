#include "game/install_task.h"
#include "game/install_funcs.h"
#include "game/install_task_funcs.h"

void InstallTask_IsInstalled(InstallTask *installTask)
{
    Install_IsInstalled(&installTask->install);
}
