#include "game/task.h"
#include "game/backlog_funcs.h"
extern "C" Task *g_Backlog;

void Backlog_DestroyInstance(int arg0, int arg1, int arg2, int arg3)
{
    if (g_Backlog) {
        delete g_Backlog;
        g_Backlog = 0;
    }
}
