#include "game/binder.h"
#include "game/binder_funcs.h"

int Binder_IsSwitching(void)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (g->switching != 0)
        r = 1;
    return r;
}
