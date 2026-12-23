extern "C" int D_08A296F0;
extern "C" int D_08A296F4;
extern "C" int sceKernelVolatileMemUnlock(int);

extern "C" void VolatileMem_Unlock(void)
{
    D_08A296F0 = 0;
    D_08A296F4 = 0;
    sceKernelVolatileMemUnlock(0);
}
