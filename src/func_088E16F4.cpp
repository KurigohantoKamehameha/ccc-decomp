/* 0x088E16F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True while D_08A296F0 is set (volatile memory locked). */
extern "C" int D_08A296F0;

extern "C" int func_088E16F4(void)
{
    return D_08A296F0 != 0;
}
