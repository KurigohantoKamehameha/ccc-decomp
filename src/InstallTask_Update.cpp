#include "game/install_task.h"
#include "game/funcs.h"

extern "C" void InstallTask_Update(InstallTask *installTask)
{
    Install_GetStatus(&installTask->install);
}
