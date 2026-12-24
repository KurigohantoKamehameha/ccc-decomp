#include "game/gauge_funcs.h"
#include "game/mem_funcs.h"

void Gauge_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    Gauge_Release((void *)p0);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}
