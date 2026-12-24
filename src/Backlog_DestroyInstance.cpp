#include "game/task.h"
extern "C" Task *g_Backlog;

extern "C" void Backlog_DestroyInstance(void)
{
    if (g_Backlog) {
        delete g_Backlog;
        g_Backlog = 0;
    }
}
