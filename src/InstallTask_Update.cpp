#include "game/install_task.h"
#include "game/funcs.h"

extern "C" void InstallTask_Update(InstallTask *w)
{
    Install_GetStatus(&w->install);
}
