#include "game/install_task.h"
extern "C" void Install_GetResult(Install *);

extern "C" void InstallTask_GetResult(InstallTask *installTask)
{
    Install_GetResult(&installTask->install);
}
