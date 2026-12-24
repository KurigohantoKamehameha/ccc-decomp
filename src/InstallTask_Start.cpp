#include "game/install_task.h"
#include "game/funcs.h"

extern "C" void InstallTask_Start(InstallTask *w)
{
    Install_Start(&w->install);
}
