#include "game/backlog_funcs.h"

void Backlog_Add(int p0, int p1, int p2)
{
    int r0 = Backlog_Get();
    if (r0 == 0) {
        return;
    }
    Backlog_AddLine((void *)r0, p0, p1, p2);
    return;
}
