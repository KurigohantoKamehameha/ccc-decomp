#include "game/install_task.h"
#include "game/install_task_funcs.h"
#include "game/install_task_globals.h"

void InstallTask_Destroy(void)
{
    if (g_InstallTask)
        g_InstallTask->done = 1;
    g_InstallTask = 0;
}
