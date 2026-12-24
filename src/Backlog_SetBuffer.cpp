#include "game/backlog.h"

extern "C" int Backlog_ClearLines();

extern "C" void Backlog_SetBuffer(Backlog *p0, int p1)
{
    p0->state = 0;
    p0->log = (void *)(p1);
    if (p1 == 0) {
        return;
    }
    Backlog_ClearLines();
    return;
}
