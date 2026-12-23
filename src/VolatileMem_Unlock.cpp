extern "C" int g_VolatileMemBase;
extern "C" int g_VolatileMemSize;
extern "C" int sceKernelVolatileMemUnlock(int);

extern "C" void VolatileMem_Unlock(void)
{
    g_VolatileMemBase = 0;
    g_VolatileMemSize = 0;
    sceKernelVolatileMemUnlock(0);
}
