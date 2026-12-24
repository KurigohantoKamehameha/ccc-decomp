#include "game/binder.h"

extern "C" Binder *Binder_Get(void);

extern "C" int Binder_IsSwitching(void)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (g->switching != 0)
        r = 1;
    return r;
}
