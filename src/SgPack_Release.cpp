extern "C" void *g_SgPack;
extern "C" void SgPack_Free(void *);

extern "C" void SgPack_Release(void)
{
    if (g_SgPack)
        SgPack_Free(g_SgPack);
}
