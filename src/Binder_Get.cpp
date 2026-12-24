#include "game/binder.h"

extern "C" Binder *Binder_Get(void);
extern "C" Binder g_Binder;

extern "C" Binder *Binder_Get(void)
{
    return &g_Binder;
}
