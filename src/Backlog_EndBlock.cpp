#include "game/backlog_funcs.h"

void Backlog_EndBlock(int a)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_AddBreak((Backlog *)p, a);
}
