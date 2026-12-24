#include "game/install_task_funcs.h"

extern "C" void *g_InstallTask;

void *InstallTask_Get(void)
{
    return g_InstallTask;
}
