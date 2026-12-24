#include "game/sg_funcs.h"

struct S {
    char pad[0x4];
    char v[4];
};

void *Sg_GetEntryText(int sg, int row, int column, int d)
{
    S *p = (S *)Sg_GetAvailableEntry((Sg *)sg, row, column, d);
    if (!p)
        return 0;
    return p->v;
}
