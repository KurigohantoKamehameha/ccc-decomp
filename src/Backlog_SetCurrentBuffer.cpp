#include "game/backlog_funcs.h"

void Backlog_SetCurrentBuffer(int a)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_SetBuffer((Backlog *)p, a);
}
