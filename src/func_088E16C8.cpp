/* 0x088E16C8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Clears two globals and unlocks the volatile memory block. */
extern "C" int D_08A296F0;
extern "C" int D_08A296F4;
extern "C" int sceKernelVolatileMemUnlock(int);

extern "C" void func_088E16C8(void)
{
    D_08A296F0 = 0;
    D_08A296F4 = 0;
    sceKernelVolatileMemUnlock(0);
}
