#include "game/backlog.h"

extern "C" int Backlog_Push(Backlog *, int, int);

extern "C" int Backlog_AddBreak(Backlog *p0, int p1)
{
    int r0 = Backlog_Push(p0, 0, 0);
    if (p1 == 0) {
        return r0;
    }
    p0->state = 0x2;
    return r0;
}
