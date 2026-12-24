#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/binder_globals.h"

Binder *Binder_Get(void)
{
    return &g_Binder;
}
