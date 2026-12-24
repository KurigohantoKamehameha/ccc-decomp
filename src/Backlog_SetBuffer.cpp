#include "game/backlog.h"
#include "game/backlog_funcs.h"

void Backlog_SetBuffer(Backlog *p0, int p1)
{
    p0->state = 0;
    p0->log = (void *)(p1);
    if (p1 == 0) {
        return;
    }
    Backlog_ClearLines(p0);
    return;
}
