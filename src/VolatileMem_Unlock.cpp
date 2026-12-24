#include "game/volatile_mem_funcs.h"
#include "game/volatile_mem_globals.h"

extern "C" int sceKernelVolatileMemUnlock(int);

void VolatileMem_Unlock(void)
{
    g_VolatileMemBase = 0;
    g_VolatileMemSize = 0;
    sceKernelVolatileMemUnlock(0);
}
