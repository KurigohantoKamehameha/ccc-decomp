#include "game/backlog_funcs.h"

void Backlog_ClearCurrent(void)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_ClearLines((Backlog *)p);
}
