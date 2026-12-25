#include "game/volatile_mem_funcs.h"
#include "game/volatile_mem_globals.h"

extern "C" {
int sceKernelVolatileMemLock(...);
extern int sceKernelVolatileMemUnlock(int);
}

unsigned int VolatileMem_Lock(unsigned int *param_1, unsigned int *param_2)
{
    int iVar1;

    iVar1 = sceKernelVolatileMemLock(0, &g_VolatileMemBase, &g_VolatileMemSize);
    if (iVar1 < 0) {
        g_VolatileMemBase = 0;
        *param_1 = 0;
        g_VolatileMemSize = 0;
        *param_2 = 0;
        return 0;
    }
    *param_1 = g_VolatileMemBase;
    *param_2 = g_VolatileMemSize;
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
