#include "game/install_task.h"

extern "C" InstallTask* g_InstallTask;
extern "C" void InstallTask_Destroy(void){ if (g_InstallTask) g_InstallTask->f34 = 1; g_InstallTask = 0; }
