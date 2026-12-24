#include "game/volatile_mem_funcs.h"

extern "C" {
extern int g_VolatileMemBase;
extern int g_VolatileMemSize;
int sceKernelVolatileMemLock(...);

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
}
