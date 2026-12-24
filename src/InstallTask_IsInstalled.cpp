#include "game/install_task.h"
extern "C" void Install_IsInstalled(Install *);

extern "C" void InstallTask_IsInstalled(InstallTask *w)
{
    Install_IsInstalled(&w->install);
}
