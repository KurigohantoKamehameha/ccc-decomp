#include "game/install_task.h"
extern "C" void Install_IsInstalled(Install *);

extern "C" void InstallTask_IsInstalled(InstallTask *installTask)
{
    Install_IsInstalled(&installTask->install);
}
