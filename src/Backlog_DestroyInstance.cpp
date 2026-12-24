#include "game/task.h"
#include "game/backlog_funcs.h"
#include "game/backlog_globals.h"

void Backlog_DestroyInstance(void)
{
    if (g_Backlog) {
        delete g_Backlog;
        g_Backlog = 0;
    }
}
