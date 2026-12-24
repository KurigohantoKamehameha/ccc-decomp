#include "game/task.h"
#include "game/backlog_funcs.h"
extern "C" Task *g_Backlog;

void Backlog_DestroyInstance(void)
{
    if (g_Backlog) {
        delete g_Backlog;
        g_Backlog = 0;
    }
}
