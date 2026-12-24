#include "game/backlog_funcs.h"

void Backlog_OpenCurrent(void)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_Open((Backlog *)p);
}
