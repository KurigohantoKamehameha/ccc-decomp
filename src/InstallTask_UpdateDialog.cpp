#include "game/install_task.h"
#include "game/funcs.h"

extern "C" void InstallTask_UpdateDialog(InstallTask *installTask)
{
    Install_Update(&installTask->install);
}
