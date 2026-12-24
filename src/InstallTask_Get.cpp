#include "game/install_task_funcs.h"
#include "game/install_task_globals.h"

void *InstallTask_Get(void)
{
    return g_InstallTask;
}
