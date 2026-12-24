#include "game/binder.h"
#include "game/binder_funcs.h"

extern "C" Binder g_Binder;

Binder *Binder_Get(void)
{
    return &g_Binder;
}
