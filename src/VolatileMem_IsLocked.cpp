#include "game/volatile_mem_funcs.h"
#include "game/volatile_mem_globals.h"

int VolatileMem_IsLocked(void)
{
    return g_VolatileMemBase != 0;
}
