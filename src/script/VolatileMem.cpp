#include "game/volatile_mem_funcs.h"
#include "game/volatile_mem_globals.h"

extern "C" {
int sceKernelVolatileMemLock(int, unsigned int *, unsigned int *);
int sceKernelVolatileMemUnlock(int);
}

unsigned int VolatileMem_Lock(unsigned int *base, unsigned int *size)
{
    if (sceKernelVolatileMemLock(0, &g_VolatileMemBase, &g_VolatileMemSize) < 0) {
        g_VolatileMemBase = 0;
        *base = 0;
        g_VolatileMemSize = 0;
        *size = 0;
        return 0;
    }
    *base = g_VolatileMemBase;
    *size = g_VolatileMemSize;
    return 1;
}

void VolatileMem_Unlock(void)
{
    g_VolatileMemBase = 0;
    g_VolatileMemSize = 0;
    sceKernelVolatileMemUnlock(0);
}

int VolatileMem_IsLocked(void)
{
    return g_VolatileMemBase != 0;
}
