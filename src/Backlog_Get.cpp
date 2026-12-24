#include "game/backlog_funcs.h"

extern "C" int g_Backlog;

int Backlog_Get(void)
{
    return g_Backlog;
}
