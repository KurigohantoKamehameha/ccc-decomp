#include "game/install_task.h"
#include "game/install_funcs.h"
#include "game/install_task_funcs.h"

void InstallTask_Start(InstallTask *installTask)
{
    Install_Start(&installTask->install);
}
