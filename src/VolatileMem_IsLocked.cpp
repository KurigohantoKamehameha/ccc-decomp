#include "game/volatile_mem_funcs.h"

extern "C" int g_VolatileMemBase;

int VolatileMem_IsLocked(void)
{
    return g_VolatileMemBase != 0;
}
