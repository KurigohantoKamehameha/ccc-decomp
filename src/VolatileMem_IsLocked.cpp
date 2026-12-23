extern "C" int g_VolatileMemBase;

extern "C" int VolatileMem_IsLocked(void)
{
    return g_VolatileMemBase != 0;
}
