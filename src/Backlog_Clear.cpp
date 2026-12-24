#include "game/backlog_funcs.h"

void Backlog_Clear(void)
{
    void *p = (void *)Backlog_Get();
    if (p)
        Backlog_ClearFlag((Backlog *)p);
}
