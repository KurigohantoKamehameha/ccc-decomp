#include "game/install_task.h"
#include "game/funcs.h"

extern "C" void InstallTask_UpdateDialog(InstallTask *w)
{
    Install_Update(&w->install);
}
