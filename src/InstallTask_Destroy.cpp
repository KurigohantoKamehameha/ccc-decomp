#include "game/install_task.h"
#include "game/install_task_funcs.h"

extern "C" InstallTask *g_InstallTask;

void InstallTask_Destroy(void)
{
    if (g_InstallTask)
        g_InstallTask->done = 1;
    g_InstallTask = 0;
}
